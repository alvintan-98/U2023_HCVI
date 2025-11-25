// BringupDlgs.cpp: implementation of the Bringup Dialogs classes
//
//////////////////////////////////////////////////////////////////////
// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#if !wxUSE_MDI_ARCHITECTURE
#error You must set wxUSE_MDI_ARCHITECTURE to 1 in setup.h!
#endif


#include "Resources_wdr.h"
#include "wx/dcclient.h"
#include "wx/window.h"
#include <wx/splitter.h>
#include <wx/spinctrl.h>
#include <wx/tglbtn.h>
#include "wx/filedlg.h"
#include "wx/button.h"
#include <wx/image.h>
#include "wx/dirdlg.h"
#include "wx/mdi.h"
#include "wx/bmpbuttn.h"
#include "wx/palette.h"
#include "wx/frame.h"
#include "wx/dynarray.h"
#include "wx/combobox.h"
#include <wx/spinbutt.h>
#include "wx/choice.h"
#include "wx/stream.h"
#include <wx/statline.h>
#include "wx/msgdlg.h"
#include "memory.h"
#include "wx/valtext.h"
#include "wx/brush.h"
#include "wx/textdlg.h"
#include "wx/dcmemory.h"
#include "wx/listbox.h"
#include "wx/statbmp.h"
#include "wx/gdicmn.h"
#include "wx/colour.h"
#include <wx/treectrl.h>
#include "wx/icon.h"
#include "wx/validate.h"
#include "wx/textctrl.h"
#include "wx/menuitem.h"
#include "wx/region.h"
#include "wx/toplevel.h"
#include "math.h"
#include "wx/utils.h"
#include "wx/choicdlg.h"
#include "wx/dc.h"
#include "wx/scrolbar.h"
#include "wx/app.h"
#include "wx/toolbar.h"
#include "wx/cursor.h"
#include "wx/slider.h"
#include "wx/ctrlsub.h"
#include "wx/pen.h"
#include "wx/checklst.h"
#include "wx/stopwatch.h"
#include "wx/settings.h"
#include "wx/scrolwin.h"
#include "wx/dataobj.h"
#include "wx/stattext.h"
#include "wx/radiobox.h"
#include "wx/gdiobj.h"
#include "wx/bitmap.h"
#include "wx/dialog.h"
#include "wx/dcscreen.h"
#include "wx/module.h"
#include "wx/statbox.h"
#include "wx/statusbr.h"
#include "wx/containr.h"
#include "wx/radiobut.h"
#include "wx/sizer.h"
#include "wx/image.h"
#include "wx/layout.h"
#include "wx/font.h"
#include "wx/control.h"
#include "wx/cmndata.h"
#include <wx/grid.h>
#include <wx/toolbar.h>
#include <wx/listctrl.h>
#include "wx/dcprint.h"
#include "wx/thread.h"
#include "wx/checkbox.h"
#include "wx/gauge.h"
#include <wx/notebook.h>
#include "SpinCtrl.h"
#include "BringupApp.h"
#include "BringupFrame.h"
#include "RegisterMap.h"

//////////////////////////////////////////////////////////////////////

//===============================================================
//       CSCBiPageDlg
//===============================================================


/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBiPageDlg, wxDialog)
   EVT_BUTTON( ID_BI_SAVE, CSCBiPageDlg::OnBiSave)
   EVT_BUTTON( ID_BI_RESTORE, CSCBiPageDlg::OnBiRestore)
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCBiPageDlg::CSCBiPageDlg(wxWindow * pParent, const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle)
{

    BiPageDlg(this);
    SetInitialSettings();

}

CSCBiPageDlg::~CSCBiPageDlg()
{

}

void
CSCBiPageDlg::SetInitialSettings()
{

    m_pInstDpin96 = (CSCInstDpin96 *) wxGetApp().GetFrame()->SelectedBoard();
    m_pTxtCurrent = (wxStaticText *) FindWindow(ID_CURRENT_VALUE);
    m_pTxtSaved = (wxStaticText *) FindWindow(ID_SAVED_VALUE);

    BiUpdate();
}

void
CSCBiPageDlg::OnBiSave(wxCommandEvent & event)
{
    wxGetApp().GetFrame()->OnSavePageReg(m_pInstDpin96->CurrentBiPage());
    BiUpdate();

    Close();
}

void
CSCBiPageDlg::OnBiRestore(wxCommandEvent & event)
{
    wxGetApp().GetFrame()->OnRestorePageReg(m_pInstDpin96->SavedBiPage());
    BiUpdate();
    Close();
}

void
CSCBiPageDlg::BiUpdate()
{

    m_pTxtCurrent->SetLabel(m_pInstDpin96->CurrentBiPage().c_str());
    m_pTxtSaved->SetLabel(m_pInstDpin96->SavedBiPage().c_str());
}

//===============================================================
//       CSCPGBurstDlg
//===============================================================

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCPGBurstDlg, wxDialog)
   EVT_BUTTON( ID_PGBURST_OK, CSCPGBurstDlg::OnPGOk)
   EVT_BUTTON( ID_PGBURST_CANCEL, CSCPGBurstDlg::OnPGCancel)
   EVT_BUTTON( ID_STOP_PG, CSCPGBurstDlg::OnStopPG)
   EVT_CHECKBOX(ID_CHECKBOX_ALL, CSCPGBurstDlg::OnFlgAllChanged)
   EVT_CHECKBOX(ID_CHECKBOX_INF_LOOP, CSCPGBurstDlg::OnInfLoopChanged)
   
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCPGBurstDlg::CSCPGBurstDlg(wxWindow * pParent,
                             EOmniStatus m_eOmniStatus,
                             int iBeforeAll, 
							 bool bInfLoop, 
							 unsigned int uiBurstStartAddr,
							 const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle),
m_iBeforeAll(iBeforeAll),
m_bInfLoop(bInfLoop),
m_eOmniStat(m_eOmniStatus)
, m_uiBurstStartAddr(uiBurstStartAddr)
{

    PGBurstDlg(this);
    SetInitialSettings();

}

void
CSCPGBurstDlg::SetInitialSettings()
{

    m_pChkOmni0 = (wxRadioButton *) FindWindow(ID_PGBURST_OMNI0);
    m_pChkOmni1 = (wxRadioButton *) FindWindow(ID_PGBURST_OMNI1);
    m_pChkAll = (wxCheckBox *) FindWindow(ID_CHECKBOX_ALL);
    m_pChkInfLoop = (wxCheckBox *) FindWindow(ID_CHECKBOX_INF_LOOP);
	m_pBurstStartAddr = (wxTextCtrl *) FindWindow(ID_BURST_START_ADDR);

    switch (m_eOmniStat) {
     case ST_OMNI0:
         m_pChkOmni0->SetValue(TRUE);
         break;
     case ST_OMNI1:
         m_pChkOmni1->SetValue(TRUE);
         break;
     case ST_OMNIALL:
         m_pChkAll->SetValue(TRUE);
         break;
    }

    m_pChkInfLoop->SetValue(m_bInfLoop);

	m_pBurstStartAddr->SetValue(wxString::Format("0x%X", m_uiBurstStartAddr));

    if (m_pChkAll->GetValue()) {
        m_pChkOmni0->Disable();
        m_pChkOmni1->Disable();
        if (m_iBeforeAll == 1) {
            m_pChkOmni0->SetValue(FALSE);
            m_pChkOmni1->SetValue(TRUE);
        } else {
            m_pChkOmni0->SetValue(TRUE);
            m_pChkOmni1->SetValue(FALSE);
        }

    } else {
        m_pChkOmni0->Enable();
        m_pChkOmni1->Enable();
    }


}

CSCPGBurstDlg::~CSCPGBurstDlg()
{

}

void
CSCPGBurstDlg::OnPGOk(wxCommandEvent & event)
{

	if (m_pChkAll->GetValue()) {
		m_eOmniStat = ST_OMNIALL;
	} else if (m_pChkOmni0->GetValue())
		m_eOmniStat = ST_OMNI0;
	else if (m_pChkOmni1->GetValue())
		m_eOmniStat = ST_OMNI1;

	wxString strBurstStartAddr = m_pBurstStartAddr->GetValue();
	unsigned int uiBurstStartAddr;

	if (!CSCBuCommon::Str2Uint(uiBurstStartAddr, strBurstStartAddr.c_str())) {
		_MessageBox(wxString::
			Format(wxT("'%s' : invalid value"), strBurstStartAddr.c_str()));
		return;
	}

	if (uiBurstStartAddr > 0x7FF)  
	{
		_MessageBox("The Burst start address exceeds available size: 0x7FF");
		return;
	}

	m_uiBurstStartAddr = uiBurstStartAddr;

#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCPGBurstDlg::OnPGCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}


void
CSCPGBurstDlg::OnStopPG(wxCommandEvent & event)
{
	if (((CSCInstDpin96 *) wxGetApp().GetFrame()->SelectedBoard())->PgStop())
		_MessageBox("Error: rt_pg_stop()");

#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
	EndModal(wxID_CANCEL);
#endif
}


void
CSCPGBurstDlg::OnFlgAllChanged(wxCommandEvent & event)
{

    if (m_pChkOmni1->GetValue())
        m_iBeforeAll = 1;
    else
        m_iBeforeAll = 0;
    if (m_iBeforeAll == 1)
        m_pChkOmni1->SetValue(TRUE);

    if (m_pChkAll->GetValue()) {
        m_pChkOmni0->Disable();
        m_pChkOmni1->Disable();
    } else {
        m_pChkOmni0->Enable();
        m_pChkOmni1->Enable();
    }
}

void
CSCPGBurstDlg::OnInfLoopChanged(wxCommandEvent & event)
{
    m_bInfLoop = m_pChkInfLoop->GetValue();            
}
//===============================================================
//       CSCChanSelDlg
//===============================================================

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCChanSelDlg, wxDialog)
   EVT_BUTTON( ID_BUTTON_OK, CSCChanSelDlg::OnDiagramOk)
   EVT_BUTTON( ID_BUTTON_CANCEL, CSCChanSelDlg::OnDiagramCancel)
   
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCChanSelDlg::CSCChanSelDlg(wxWindow * pParent,
                             int iChannel, const wxString sTitle, int max)
    :
wxDialog(pParent, -1, sTitle),
m_iChannel(iChannel)
{

    SetDialogItems(this);
    SetInitialSettings(max);

}

void
CSCChanSelDlg::SetInitialSettings(int max)
{

    m_pSpinChannel = (CSCSpinCtrl *) FindWindow(ID_DIAGRAM_SPINCTRL);
    m_pSpinChannel->SetRange(0, max);
    m_pSpinChannel->SetValue(m_iChannel);

}

CSCChanSelDlg::~CSCChanSelDlg()
{

}

void
CSCChanSelDlg::OnDiagramOk(wxCommandEvent & event)
{
    m_iChannel = m_pSpinChannel->GetValue();

    if (m_iChannel >= 0 && m_iChannel <= m_pSpinChannel->GetMax()) {
#ifndef BU_WXWIN_2_8
		wxDialog::OnOK(event);
#else
        EndModal(wxID_OK);
#endif
        return;
    }
    //int iMBox = wxMessageBox("Specified channel is out of channel bounds.",
    //_T("Bringup"), wxOK, this);
    if (m_iChannel < 0)
        m_pSpinChannel->SetValue(0);
    else
        m_pSpinChannel->SetValue(m_pSpinChannel->GetMax());
}

void
CSCChanSelDlg::OnDiagramCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

//===============================================================
//       CSCClonePateDlg
//===============================================================

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCClonePateDlg, wxDialog)
   EVT_BUTTON( ID_BUTTON_OK, CSCClonePateDlg::OnCloneOk)
   EVT_BUTTON( ID_BUTTON_CANCEL, CSCClonePateDlg::OnCloneCancel)
   
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCClonePateDlg::CSCClonePateDlg(wxWindow * pParent, int iMaxChan, const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle),
m_iSourceChannel(0),
m_iDestinationChannel(0),
m_iMaxChan(iMaxChan)
{

    SetDialogItems(this);
    SetInitialSettings();

}

void
CSCClonePateDlg::SetInitialSettings()
{

    m_pSpinSourceChannel = (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_SOURCE);
    m_pSpinSourceChannel->SetRange(0, m_iMaxChan);
    m_pSpinSourceChannel->SetValue(0);

    m_pSpinDestinationChannel =
        (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_DESTINATION);
    m_pSpinDestinationChannel->SetRange(0, m_iMaxChan);
    m_pSpinDestinationChannel->SetValue(0);

}

CSCClonePateDlg::~CSCClonePateDlg()
{

}

void
CSCClonePateDlg::OnCloneOk(wxCommandEvent & event)
{
    m_iSourceChannel = m_pSpinSourceChannel->GetValue();
    m_iDestinationChannel = m_pSpinDestinationChannel->GetValue();

    if (m_iSourceChannel < 0) {
        m_pSpinSourceChannel->SetValue(0);
        return;
    } else if (m_iSourceChannel > m_iMaxChan) {
        m_pSpinSourceChannel->SetValue(m_iMaxChan);
        return;
    }

	if (m_iDestinationChannel < 0) {
        m_pSpinDestinationChannel->SetValue(0);
        return;
    } else if (m_iDestinationChannel > m_iMaxChan) {
        m_pSpinDestinationChannel->SetValue(m_iMaxChan);
        return;
    }

    if (m_iSourceChannel != m_iDestinationChannel) {
#ifndef BU_WXWIN_2_8
        wxDialog::OnOK(event);
#else
        EndModal(wxID_OK);
#endif
        return;
    }

    wxMessageBox("Source and Destination are the same.",
                 _T("Bringup"), wxOK | wxICON_WARNING, this);

}

void
CSCClonePateDlg::OnCloneCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

//===============================================================
//       CSCTestPointDlg
//===============================================================

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCTestPointDlg, wxDialog)
   EVT_BUTTON( ID_BUTTON_OK, CSCTestPointDlg::OnTestPointOk)
	EVT_BUTTON( ID_BUTTON_APPLY, CSCTestPointDlg::OnTestPointApply)
   EVT_BUTTON( ID_BUTTON_CANCEL, CSCTestPointDlg::OnTestPointCancel)
   
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCTestPointDlg::CSCTestPointDlg(wxWindow * pParent, const wxString sTitle) :
	wxDialog(pParent, -1, sTitle)
{

    SetDialogItems(this);
    SetInitialSettings();

}

void
CSCTestPointDlg::SetInitialSettings()
{
	wxString strs[] = 
	{
		wxT("Local Bus ADCn"),
		wxT("Local Bus READYn"),
		wxT("Local Bus LHOLD"),
		wxT("Local Bus LHOLDn"),
		wxT("Local Bus BLASTn"),
		wxT("Local Bus Write / Read (Low)"),
		wxT("Input NSCntrl"),
		wxT("Output HSCntrl 0"),
		wxT("Input HSData 0"),
		wxT("Input HSData 1"),
		wxT("Input HSData 2"),
		wxT("Input HSData 3"),
		wxT("Input HSData 4"),
		wxT("Input HSData 5"),
		wxT("Input HSData 6"),
		wxT("Input HSData 7"),
		wxT("Control 0 from IC"),
		wxT("Control 1 from IC"),
		wxT("AnyBusy into BI"),
		wxT("Trigger input 0 to BI"),
		wxT("Trigger input 1 to BI"),
		wxT("Trigger input 2 to BI"),
		wxT("Trigger input 3 to BI"),
		wxT("Trigger input 4 to BI"),
		wxT("Trigger input 5 to BI"),
		wxT("Trigger input 6 to BI"),
		wxT("Trigger input 7 to BI"),
		wxT("Trigger output 0 from BI"),
		wxT("Trigger output 1 from BI"),
		wxT("Trigger output 2 from BI"),
		wxT("Trigger output 3 from BI"),
		wxT("Trigger output 4 from BI"),
		wxT("Trigger output 5 from BI"),
		wxT("Trigger output 6 from BI"),
		wxT("Trigger output 7 from BI"),
		wxT("S Fail from the IC"),
		wxT("S Fail to the B Plane"),
		wxT("AS Fail from the IC"),
		wxT("AS Fail to the B Plane"),
		wxT("S Fail from the B Plane"),
		wxT("S Fail to the IC"),
		wxT("AS Fail from the B Plane"),
		wxT("AS Fail to the IC")
	};

    m_pComboA = (wxComboBox *) FindWindow(ID_COMBO_A);
	 m_pComboA->Clear();

	 m_pComboB = (wxComboBox *) FindWindow(ID_COMBO_B);
	 m_pComboB->Clear();

	 int iSize = sizeof(strs) / sizeof(wxString);
	 for(int i = 0; i < iSize; i++)
	 {
		 m_pComboA->Append(strs[i]);
		 m_pComboB->Append(strs[i]);
	 }

	 m_pInstDpin96 = (CSCInstDpin96 *) wxGetApp().GetFrame()->SelectedBoard();
	 m_iSectInd = CSCRegisterMap::FindSectNameInd("BI");

	 GetData();
}

CSCTestPointDlg::~CSCTestPointDlg()
{

}

void
CSCTestPointDlg::OnTestPointOk(wxCommandEvent & event)
{
	OnTestPointApply(event);
#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCTestPointDlg::OnTestPointApply(wxCommandEvent & event)
{
	CSCBiPageSaver BiPageSaver(*m_pInstDpin96);
	SetData();
}

void
CSCTestPointDlg::OnTestPointCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

void
CSCTestPointDlg::GetData()
{
	unsigned int uiData, uiPrevData;
	m_pInstDpin96->ReadMaskReg(uiData, m_iSectInd,
									RegInd::sm_BI_SCOP_MUX_A,
										0, uiPrevData);
	m_pComboA->SetSelection(uiData > 0x12 ? uiData - 5 : uiData);

	m_pInstDpin96->ReadMaskReg(uiData, m_iSectInd,
									RegInd::sm_BI_SCOP_MUX_B,
										0, uiPrevData);
	m_pComboB->SetSelection(uiData > 0x12 ? uiData - 5 : uiData);
}

void
CSCTestPointDlg::SetData()
{
    unsigned int uiData;

    uiData = (unsigned int)m_pComboA->GetSelection();
	m_pInstDpin96->WriteReg(uiData > 0x12 ? uiData + 5 : uiData,
									 m_iSectInd, RegInd::sm_BI_SCOP_MUX_A);

    uiData = (unsigned int)m_pComboB->GetSelection();
	m_pInstDpin96->WriteReg(uiData > 0x12 ? uiData + 5 : uiData,
									 m_iSectInd, RegInd::sm_BI_SCOP_MUX_B);
}


