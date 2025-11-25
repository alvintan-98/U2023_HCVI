// BPMSlotEventRoutingView.cpp: implementation of the CSBPMSlotEventRoutingView class.
//
//////////////////////////////////////////////////////////////////////

#include "BPMSlotEventRouting_wdr.h"
#include <wx/spinbutt.h>
#include <wx/listctrl.h>
#include <wx/image.h>
#include <wx/statline.h>
#include <wx/treectrl.h>
#include <wx/wx.h>
#include <wx/toolbar.h>
#include <wx/grid.h>
#include <wx/tglbtn.h>
#include <wx/spinctrl.h>
#include <wx/notebook.h>
#include <wx/splitter.h>
#include "BPMSlotEventRoutingView.h"
#include "BringupFrame.h"      
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BPMSlotEventRoutingDoc.h"
#include "SpinCtrl.h"

using namespace std;

IMPLEMENT_DYNAMIC_CLASS(CSCBPMSlotEventRoutingView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBPMSlotEventRoutingView,   CSCInteractView)    
  EVT_SPINCTRL (ID_SPINCTRL_ROUTSLOT, CSCBPMSlotEventRoutingView::OnSlotChanged)

  EVT_BUTTON( ID_BUTTON_SEL_0, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_1, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_2, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_3, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_4, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_5, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_6, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_7, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_8, CSCBPMSlotEventRoutingView::OnInputEventSelector)
  EVT_BUTTON( ID_BUTTON_SEL_9, CSCBPMSlotEventRoutingView::OnInputEventSelector)

  EVT_COMBOBOX(ID_COMBO_MODULE, CSCBPMSlotEventRoutingView::OnModuleChanged)

  EVT_RADIOBOX( ID_RADIOBOX_SYNC_0, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_1, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_2, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_3, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_4, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_5, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_6, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_7, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_8, CSCBPMSlotEventRoutingView::OnSynchChanged)
  EVT_RADIOBOX( ID_RADIOBOX_SYNC_9, CSCBPMSlotEventRoutingView::OnSynchChanged)

  EVT_SPINCTRL( ID_SPINCTRL_DELAY_0, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_1, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_2, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_3, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_4, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_5, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_6, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_7, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_8, CSCBPMSlotEventRoutingView::OnDelayEnter)
  EVT_SPINCTRL( ID_SPINCTRL_DELAY_9, CSCBPMSlotEventRoutingView::OnDelayEnter)

END_EVENT_TABLE()
 /* *INDENT-ON* */


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCBPMSlotEventRoutingView::CSCBPMSlotEventRoutingView()
{
}

CSCBPMSlotEventRoutingView::~CSCBPMSlotEventRoutingView()
{
}

void
CSCBPMSlotEventRoutingView::CreateView()
{
    CSCInstDIBU* pInstDIBU = ((CSCBPMSlotEventRoutingDoc *) GetDocument())->DocInstDIBU();

    m_pSrclWin = new wxScrolledWindow(m_pChildFrame);

    m_pPanel = new wxPanel(m_pSrclWin, -1, wxPoint(0, 0), wxSize(1500, 1500),
                    wxRAISED_BORDER | wxTAB_TRAVERSAL);
    CreateCtrls(m_pPanel);    

    m_pSrclWin->SetScrollbars(10, 10, 55, 52);
    m_pSpSlot = (CSCSpinCtrl *) m_pPanel->FindWindow(ID_SPINCTRL_ROUTSLOT);

	m_pSpSlot->SetValue(pInstDIBU->getCurrTarg());

    for(int i= 0; i< OUTPUT_EVENTS_NUM; ++i)
    {
      m_pEventButton[i] = (wxButton *) m_pPanel->FindWindow(ID_BUTTON_SEL_0 + i);
      m_pEventButton[i]->SetBackgroundColour(*wxWHITE);

	  m_pDelaySpinCtrl[i] = (wxSpinCtrl *) m_pPanel->FindWindow(ID_SPINCTRL_DELAY_0 + i);
	  m_pSynchRadioBox[i] = (wxRadioBox *) m_pPanel->FindWindow(ID_RADIOBOX_SYNC_0 + i);
	  m_pModuleComboBox = (wxComboBox *) m_pPanel->FindWindow(ID_COMBO_MODULE);
    }

	wxComboBox *pComboModule = (wxComboBox *) m_pPanel->FindWindow(ID_COMBO_MODULE);
	std::vector<unsigned int> vec;
	pInstDIBU->getModules(vec);

	for(unsigned int j = 0; j < vec.size(); j++)
		pComboModule->Append(wxString::Format("%d", vec[j]));

	pComboModule->SetSelection(0);
	pInstDIBU->setCurrModule(vec[0]);
}


void
CSCBPMSlotEventRoutingView::OnInputEventSelector(wxCommandEvent & event)
{  
	CSCBPMSlotEventRoutingDoc* pDoc = ((CSCBPMSlotEventRoutingDoc *) GetDocument());
    CSCInstDIBU* pInstDIBU = pDoc->DocInstDIBU();

    unsigned int sourceInst=0;
    unsigned int sourceEvent=0;
    int iTargEvent = event.GetId() - ID_BUTTON_SEL_0;
	
	bool bTHMB = pInstDIBU->GetStateTHMB();
	
	Selection last_sel=Slot;
	unsigned int iSlot=0;
	unsigned int iEvent=0;
	int iLogic=0;
	int iTHMB=0;

	
	pDoc->getEventRouting( iTargEvent, sourceInst, sourceEvent );

	if(sourceInst>=0 && sourceInst<=9)
	{
		last_sel = Slot;
		iSlot = sourceInst;
		iEvent = sourceEvent;
	}
	else if(sourceInst == CSCInstDIBU::eThmbInstrumentNumber)
	{
		last_sel = THMB;
		iTHMB = sourceEvent;
	}
	else if(sourceInst == CSCInstDIBU::eLogicalEventSrcInstrument)
	{
		last_sel = Logic;
		iLogic = sourceEvent;
	}
	else if(sourceInst == CSCInstDIBU::eGroundSrcInstrument)
		last_sel = GND;
	else 
		assert(0);
	
	CSCInputEventSelDlg dlgInputEventSel((wxWindow *) wxGetApp().GetFrame(),
		iSlot,
		iEvent,
		iLogic,
		iTHMB,
		pInstDIBU->NumTHMBEvents(),
		last_sel,
		bTHMB);       


	dlgInputEventSel.CenterOnParent();
	if (dlgInputEventSel.ShowModal() == wxID_OK) {
	
		switch(dlgInputEventSel.GetSelection())
		{
		case Slot:  
            sourceInst = dlgInputEventSel.GetSlot(); 
            sourceEvent = dlgInputEventSel.GetEvent();   
            break;
		case THMB:
            sourceInst = CSCInstDIBU::eThmbInstrumentNumber;   
            sourceEvent = dlgInputEventSel.GetTHMB();
            break;
		case Logic:
            sourceInst = CSCInstDIBU::eLogicalEventSrcInstrument;   
            sourceEvent = dlgInputEventSel.GetLogic();
            break;
		case GND:
            sourceInst = CSCInstDIBU::eGroundSrcInstrument;   
            sourceEvent = 0;
            break;
		}
		pDoc->setEventRouting(iTargEvent,sourceInst, sourceEvent);

		ShowState(iTargEvent, sourceInst, sourceEvent);  
	}
	
}

void
CSCBPMSlotEventRoutingView::ShowState(int iTargEvnt, int iSrcInst, int iSrcEvnt)
{
	wxString strResult;
	
	if ( iSrcInst >= 0 && iSrcInst <= 9 ) {
		strResult = wxString::Format("Slot %d Event %d",iSrcInst, iSrcEvnt);
	} else if ( iSrcInst == CSCInstDIBU::eThmbInstrumentNumber ) {
		strResult = wxString::Format("THMB %d", iSrcEvnt);
	} else if ( iSrcInst == CSCInstDIBU::eLogicalEventSrcInstrument ) {
		strResult = wxString::Format("Logic %d", iSrcEvnt);
	} else if ( iSrcInst == CSCInstDIBU::eGroundSrcInstrument ) {
		strResult = "GND";
	} else {
		assert ( 0 );
	}
	
	m_pEventButton[iTargEvnt]->SetLabel(strResult);
}

void
#ifndef BU_WXWIN_2_8
CSCBPMSlotEventRoutingView::OnSlotChanged(wxCommandEvent & event)
#else
CSCBPMSlotEventRoutingView::OnSlotChanged(wxSpinEvent & event)
#endif
{
	((CSCBPMSlotEventRoutingDoc *) GetDocument())->DocInstDIBU()->setCurrTarg(m_pSpSlot->GetValue());
	((CSCBPMSlotEventRoutingDoc *) GetDocument())->DataFromHw();
}

void
CSCBPMSlotEventRoutingView::ViewDelay(unsigned int uiEvnt)
{
	unsigned int uiDelay;
	((CSCBPMSlotEventRoutingDoc *) GetDocument())->getEventDelay(uiEvnt, uiDelay);
	m_pDelaySpinCtrl[uiEvnt]->SetValue(uiDelay);
}

void
CSCBPMSlotEventRoutingView::ViewSynch(unsigned int uiEvnt)
{
	bool bSynch;
	((CSCBPMSlotEventRoutingDoc *) GetDocument())->getSyncMode(uiEvnt, bSynch);
	m_pSynchRadioBox[uiEvnt]->SetSelection(bSynch ? 1 : 0);
}

void
CSCBPMSlotEventRoutingView::OnModuleChanged(wxCommandEvent & WXUNUSED(event))
{
	unsigned long module;
	m_pModuleComboBox->GetValue().ToULong(&module);
	((CSCBPMSlotEventRoutingDoc *) GetDocument())->DocInstDIBU()->setCurrModule((unsigned int)module);
	((CSCBPMSlotEventRoutingDoc *) GetDocument())->DataFromHw();
}

void
CSCBPMSlotEventRoutingView::OnSynchChanged(wxCommandEvent & event)
{
	int iEvent = event.GetId() - ID_RADIOBOX_SYNC_0;
	wxRadioBox *pCtrl = m_pSynchRadioBox[iEvent];

	((CSCBPMSlotEventRoutingDoc *) GetDocument())->setSyncMode(iEvent, !!pCtrl->GetSelection());
}

void
#ifndef BU_WXWIN_2_8
CSCBPMSlotEventRoutingView::OnDelayEnter(wxCommandEvent & event)
#else
CSCBPMSlotEventRoutingView::OnDelayEnter(wxSpinEvent & event)
#endif
{
	int iEvent = event.GetId() - ID_SPINCTRL_DELAY_0;
	((CSCBPMSlotEventRoutingDoc *) GetDocument())->setEventDelay(iEvent, 
		(unsigned int)m_pDelaySpinCtrl[iEvent]->GetValue());
}

///////////////////////////////////////////////////////////////////////////////////////
//      CSCInputEventSelDlg



/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCInputEventSelDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCInputEventSelDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCInputEventSelDlg::OnCancel)
  
  EVT_RADIOBUTTON( ID_RADIOBUTTON_LOGIC, CSCInputEventSelDlg::OnRadio)  
  EVT_RADIOBUTTON( ID_RADIOBUTTON_THMB, CSCInputEventSelDlg::OnRadio)  
  EVT_RADIOBUTTON( ID_RADIOBUTTON_SLOT, CSCInputEventSelDlg::OnRadio)  
  EVT_RADIOBUTTON( ID_RADIOBUTTON_GND, CSCInputEventSelDlg::OnRadio)   

END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCInputEventSelDlg::CSCInputEventSelDlg(wxWindow * pParent,
                          int iSlot, int iEvent, 
                          int iLogic, int iTHMB, int iThmbEvents, Selection last_sel, bool bShowTHMB,
                          const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle),
m_iSlot(iSlot),
m_iEvent(iEvent),
m_iLogic(iLogic),
m_iTHMB(iTHMB),
m_iThmbEvents(iThmbEvents),
m_savedSel(last_sel),
m_bShowTHMB(bShowTHMB)
{
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}


CSCInputEventSelDlg::~CSCInputEventSelDlg()
{

}

void
CSCInputEventSelDlg::SetInitialSettings()
{
    m_pRadSlot = (wxRadioButton *) FindWindow(ID_RADIOBUTTON_SLOT);
    m_pSpSlot = (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_SLOT);
    m_pSpEvent = (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_EVENT);    

    m_pRadLogic = (wxRadioButton *) FindWindow(ID_RADIOBUTTON_LOGIC);
    m_pSpLogic = (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_LOGIC);            

    m_pRadGND = (wxRadioButton *) FindWindow(ID_RADIOBUTTON_GND);

    m_pRadTHMB = (wxRadioButton *) FindWindow(ID_RADIOBUTTON_THMB);
    m_pSpTHMB = (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_THMB);

    m_pSpTHMB->SetRange(0,m_iThmbEvents-1);

    wxButton *pBtnOK = (wxButton*) FindWindow(ID_BUTTON_OK);
    // only for this :void wxRadioButton::SetFocus(), src/msw/radiobut.cpp, ln 186
    pBtnOK->SetFocus();

/////////////////////////////////////////////////////////////////////////
    
    m_pSpSlot->SetValue(m_iSlot);
    m_pSpEvent->SetValue(m_iEvent);
    m_pSpLogic->SetValue(m_iLogic);
    m_pSpTHMB->SetValue(m_iTHMB);                

    ShowTHMB(m_bShowTHMB);    
    EnableChoice(m_savedSel);

    m_pRadSlot->SetValue(m_savedSel == Slot);
    m_pRadLogic->SetValue(m_savedSel == Logic);
    m_pRadGND->SetValue(m_savedSel == GND);
    m_pRadTHMB->SetValue(m_savedSel == THMB);
    
}

void
CSCInputEventSelDlg::ShowTHMB(bool bEnable)
{  
  if(bEnable)
    return;
  
  //change ID
  m_pRadGND->SetId(ID_RADIOBUTTON_GND+10);
  m_pRadTHMB->SetId(ID_RADIOBUTTON_GND);
  m_pRadGND->SetId(ID_RADIOBUTTON_THMB);
  
  //change label
  m_pRadTHMB->SetLabel(m_pRadGND->GetLabel());
  
  //change member variable
  wxRadioButton* pRad = m_pRadGND; 
  m_pRadGND = m_pRadTHMB;
  m_pRadTHMB = pRad;

  //disable THMB
  m_pSpTHMB->Show(bEnable);    
  m_pRadTHMB->Show(bEnable);          
  
}

void
CSCInputEventSelDlg::EnableChoice(Selection rad)
{
  bool bEnable[] = {false, false, false, false};
  
  switch(rad){
  case Slot: 
    bEnable[0] = true;
    break;
  case Logic: 
    bEnable[1] = true;
    break;
  case GND: 
    bEnable[2] = true;
    break;
  case THMB: 
    bEnable[3] = true;
    break;
  }
 
  m_pSpSlot->Enable(bEnable[0]);
  m_pSpEvent->Enable(bEnable[0]);
  m_pSpLogic->Enable(bEnable[1]);  
  m_pSpTHMB->Enable(bEnable[3]);  

}

void
CSCInputEventSelDlg::OnOK(wxCommandEvent & event)
{
  m_iSlot = m_pSpSlot->GetValue();
  m_iEvent = m_pSpEvent->GetValue();
  m_iLogic = m_pSpLogic->GetValue();
  m_iTHMB = m_pSpTHMB->GetValue();

#ifndef BU_WXWIN_2_8
  wxDialog::OnOK(event);
#else
  EndModal(wxID_OK);
#endif
}

void
CSCInputEventSelDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
    wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

void 
CSCInputEventSelDlg::OnRadio( wxCommandEvent &event )
{
  int iSelection = event.GetId() - ID_RADIOBUTTON_SLOT;
  m_savedSel = (Selection)iSelection;
  EnableChoice(m_savedSel);
}

//===============================================================
//       CSCBPMModuleChooseDlg
//===============================================================

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBPMModuleChooseDlg, wxDialog)
   EVT_BUTTON( ID_BUTTON_OK, CSCBPMModuleChooseDlg::OnSelectModuleOk)
   EVT_BUTTON( ID_BUTTON_CANCEL, CSCBPMModuleChooseDlg::OnSelectModuleCancel)
   
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCBPMModuleChooseDlg::CSCBPMModuleChooseDlg(wxWindow * pParent, std::vector<unsigned int>& modules, const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle)
{

    SetDialogItems(this);
    m_pModuleCombo = (wxComboBox *) FindWindow(ID_MODULE_COMBO);
	
	for(unsigned int i = 0; i < modules.size(); i++)
		m_pModuleCombo->Append(wxString::Format("%d", modules[i]));

	m_pModuleCombo->SetSelection(0);
}

CSCBPMModuleChooseDlg::~CSCBPMModuleChooseDlg()
{
}

void
CSCBPMModuleChooseDlg::OnSelectModuleOk(wxCommandEvent & event)
{
	unsigned long module;
	m_pModuleCombo->GetValue().ToULong(&module);

	m_uiModule = (unsigned int)module;

#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else//BU_WXWIN_2_8
    EndModal(wxID_OK);
#endif//BU_WXWIN_2_8
}

void
CSCBPMModuleChooseDlg::OnSelectModuleCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else//BU_WXWIN_2_8
    EndModal(wxID_CANCEL);
#endif//BU_WXWIN_2_8
}
