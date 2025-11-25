 // VenusView.cpp: implementation of the CSCVenusView class.
//
//////////////////////////////////////////////////////////////////////

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "VenusView.h"
#include "VenusDoc.h"
#include "Block.h"
#include <wx/gdicmn.h>

//===============================================================================
//              CSCVenusView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCVenusView, CSCDiagramView)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCVenusView::CSCVenusView()
{
    m_pixelsX = 900;
    m_pixelsY = 590;
}

CSCVenusView::~CSCVenusView()
{

}

#include <wx/menu.h>
void
CSCVenusView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftDClick()) return;
	
    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);

    //   ptOrig-= m_diagLeftTop;

    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);


    CSCBlock *pBlock = ((CSCVenusDoc *) GetDocument())->HitTest(ptOrig);

    if (pBlock == NULL)
        return;

    CSCBringupFrame *pMainFrame = GetMainFrame();
    CSCVenusDoc *pDoc = (CSCVenusDoc *) GetDocument();
    wxString sLabel;

    switch (pBlock->BlockType()) {
#if 0
/* case CSCBlock::BLK_DAC:
      {      
        if (event.RightDown())
        {
            long x, y;
            event.GetPosition(&x, &y);

            wxMenu    *popupMenu = new wxMenu;
            popupMenu->Append(1001, "Range");
            popupMenu->Append(1002, "Level");
  
            GetMDIChildFrame()->PopupMenu(popupMenu, (int)x, (int)y );
            delete popupMenu;
        }
        else
        {
            CSCDac* pIntBlock = (CSCDac*)pBlock;
            sLabel = pIntBlock->GetTextStr();
            
            CSCPateDacDlg dlgDac(   pDoc, pIntBlock, GetMainFrame());      
            
            dlgDac.CenterOnParent();
            if(dlgDac.ShowModal() == wxID_OK)
            {
               m_pDrawing->Refresh();
            }    
         }
         break;
      }*/
#endif
     case CSCBlock::BLK_DAC:
         {
             CSCDac *pDac = (CSCDac *) pBlock;

             CSCPateDacDlg dlgDac(pDoc, pDac, GetMainFrame());

             dlgDac.CenterOnParent();
             if (dlgDac.ShowModal() == wxID_OK) {
                 m_pDrawing->Refresh();
             }
             break;
         }

     case CSCBlock::BLK_SWITCH:
         {
             CSCSwitch *pSwitch = (CSCSwitch *) pBlock;

             sLabel = pSwitch->GetTextStr();

             bool bState = pSwitch->GetState() == CSCSwitch::SWITCHED_ON;

             CSCSwitchDlg dlgSwitch(pMainFrame, sLabel, bState);

             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 bool bOn = dlgSwitch.IsOn();
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

                 ((CSCVenusDoc *) GetDocument())->SetSwitchState(pSwitch,
                                                                 bOn);
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_VENUS_SWITCH:
         {
             CSCVenusSwitch *pSwitch = (CSCVenusSwitch *) pBlock;

             sLabel = pSwitch->GetTextStr();

             bool bState = pSwitch->GetState() & 1;
             CSCSwitchDlg dlgSwitch(GetMainFrame(), sLabel, bState);

             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 bool bOn = dlgSwitch.IsOn();

                 GetMainFrame()->EnableDebug(false);
                 pDoc->setCpuRegister(CSCDpin96PinElectronics::CR_CPU_SV, bOn);
                 GetMainFrame()->EnableDebug(true);
                 pSwitch->SetState((int) bOn);
                 m_pDrawing->Refresh();
             }
             break;
         }
     default:
         break;
    }
    event.Skip();
}

void
CSCVenusView::SetFont()
{
#ifdef BLOCK_TEST

#ifdef __WXMSW__
    m_Font = *wxSMALL_FONT;
#else
    m_Font = wxFont(6, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
#endif

#else

#ifdef __WXMSW__
    m_Font = *wxNORMAL_FONT;
#else
    m_Font = wxFont(10, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
#endif

#endif


}


//===============================================================================
//              CSCVenusDiagram 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCVenusDiagram, CSCDrawing)

    CSCVenusDiagram::CSCVenusDiagram()
{
}


CSCVenusDiagram::CSCVenusDiagram(wxView * v, wxMDIChildFrame * frame,
                                 const wxPoint & pos, const wxSize & size,
                                 long style):
CSCDrawing(v, frame, pos, size, style)
{
}

// Define the repainting behaviour
void
CSCVenusDiagram::OnDraw(wxDC & dc)
{
    if (m_pwxView)
        m_pwxView->OnDraw(&dc);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////
//            CSCDacLevelDlg

#include <wx/textctrl.h>
#include <wx/stattext.h>
#include <wx/button.h>
#include "Resources_wdr.h"
#include "wx/dcclient.h"
#include "wx/window.h"
#include <wx/splitter.h>
#include <wx/spinctrl.h>
#include <wx/tglbtn.h>
#include "wx/filedlg.h"
#include <wx/image.h>
#include "wx/dirdlg.h"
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
#include "wx/colour.h"
#include <wx/treectrl.h>
#include "wx/icon.h"
#include "wx/validate.h"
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
#include "wx/layout.h"
#include "wx/font.h"
#include "wx/control.h"
#include "wx/cmndata.h"
#include <wx/grid.h>
#include <wx/listctrl.h>
#include "wx/dcprint.h"
#include "wx/checkbox.h"
#include "wx/gauge.h"
#include <wx/notebook.h>

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDacLevelDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCDacLevelDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCDacLevelDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCDacLevelDlg::CSCDacLevelDlg(CSCPateDoc * pDoc, CSCDac * pBlock,
                               wxWindow * pParent, const wxString sLabel,
                               int iVoltageRange, const wxString sValue,
                               const wxString sTitle):
wxDialog(pParent, -1, sTitle),
m_pDoc(pDoc),
m_pBlock(pBlock),
m_iVoltageRange(iVoltageRange),
m_sLabel(sLabel),
m_sValue(sValue)
{
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}

CSCDacLevelDlg::~CSCDacLevelDlg()
{

}

void
CSCDacLevelDlg::SetInitialSettings()
{
    m_pRadioBox = (wxRadioBox *) FindWindow(ID_VOLTAGE_RANGE);
    m_pStLabel = (wxStaticText *) FindWindow(ID_DAC_NAME);
    //m_pTxtValue = (wxTextCtrl*)FindWindow(ID_DAC_LEVEL);

    //CSCVenus::EDac eDAC = (CSCVenus::EDac)m_pBlock->CircuitId();

    if (m_pBlock->CircuitId() < CSCDpin96PinElectronics::DAC_CVA_PPMU)
        m_pRadioBox->Enable(3, false);

    m_pRadioBox->SetSelection(m_iVoltageRange);

    m_pTxtValue->SetMaxLength(11);

    m_pStLabel->SetLabel(m_sLabel);
    m_pTxtValue->SetValue(m_sValue);
}

void
CSCDacLevelDlg::OnOK(wxCommandEvent & event)
{
/*
   const char* strMess = NULL;
   double dVal=0;
 
   int iSel = m_pRadioBox->GetSelection();

   m_sValue = m_pTxtValue->GetValue();

   if( sscanf(m_sValue.c_str(), "%lg", &dVal)!=1)
      strMess="Value is not floating point";
   else 
   {
      if(m_iVoltageRange == iSel)
      {
          if(!m_pDoc->SetDacLvl(m_pBlock, m_sValue, m_iVoltageRange))
            strMess="Value is not in allowable range";
      }
      else
      {
         if(m_pDoc->ValidateLvlRange(m_pBlock, dVal, iSel))
         {
            m_iVoltageRange = iSel;
            m_pDoc->SetSelectedVoltageRange(iSel, m_pBlock->CircuitId());
            m_pDoc->SetDacGroupRange(m_pBlock, iSel);
            m_pDoc->SetDacLvl(m_pBlock, m_sValue, iSel);
         }
         else
            strMess="Voltage range can not be changed!";
      }
   }
   if(strMess)
      wxMessageBox(strMess, "DAC level", wxOK, this);
   else
   {
   #ifndef BU_WXWIN_2_8
		wxDialog::OnOK(event);
    #else
        EndModal(wxID_OK);
   #endif
	}
*/
}

void
CSCDacLevelDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

//============================================================================
//            CSCPateDacDlg
//============================================================================


/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCPateDacDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCPateDacDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCPateDacDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCPateDacDlg::CSCPateDacDlg(CSCPateDoc * pDoc,
                             CSCDac * pBlock,
                             wxWindow * pParent, const wxString sTitle):
wxDialog(pParent, -1, sTitle),
m_pDoc(pDoc),
m_pBlock(pBlock),
m_iVoltageRange(pDoc->GetSelectedVoltageRange(pBlock->CircuitId())),
m_sLabel(pBlock->GetTextStr()),
m_sValue(pBlock->GetBlockDataStr()),
m_uiValue(~0U)
{
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}

CSCPateDacDlg::~CSCPateDacDlg()
{

}

void
CSCPateDacDlg::SetInitialSettings()
{
    m_pRadioBox = (wxRadioBox *) FindWindow(ID_VOLTAGE_RANGE);
    m_pStLabel = (wxStaticText *) FindWindow(ID_DAC_NAME);
    m_pTxtValue = (wxTextCtrl *) FindWindow(ID_DAC_LEVEL);

    int iId = m_pBlock->CircuitId();

    if (iId <= CSCDpin96PinElectronics::DAC_CVB || iId >= CSCDpin96PinElectronics::DAC_V_CL_HI
        && iId <= CSCDpin96PinElectronics::DAC_V_FV)
        m_pRadioBox->Enable(3, false);
    else if (iId == CSCDpin96PinElectronics::DAC_V_FI) {
        m_pRadioBox->Enable(0, false);
        m_pRadioBox->Enable(1, false);
        m_pRadioBox->Enable(2, false);
    }

    m_pRadioBox->SetSelection(m_iVoltageRange);


    m_pTxtValue->SetMaxLength(21);
    m_pTxtValue->SetValue(m_sValue);

// wxSize size=GetSize();
// int xStLabel = m_pStLabel->GetSize().x;
    m_pStLabel->SetLabel(m_sLabel);

// SetSize(size.x + (m_pStLabel->GetSize().x - xStLabel), size.y);
}

void
CSCPateDacDlg::OnOK(wxCommandEvent & event)
{
    const char *strMess = NULL;
    double dVal = 0;
    unsigned int uiVal = 0;
    char *endptr;

    int iSel = m_pRadioBox->GetSelection();

    m_sValue = m_pTxtValue->GetValue();

    if (m_sValue.IsEmpty())
        strMess = "Invalid data";
    else {
        if (CSCBuCommon::Str2Uint(uiVal, m_sValue)) {
            if (uiVal > 0xFFFF)
                strMess = "Value is not in allowable range";
        } else {
            uiVal = ~0U;
            dVal = strtod(m_sValue.c_str(), &endptr);

            if (*endptr)
                strMess = "Invalid data";
        }
    }

    if (!strMess) {
        CSCBiPageSaver BiPageSaver(*m_pDoc->DocInstDpin96());

        if (uiVal != ~0U)
            dVal =
                m_pDoc->GetPE()->convertVHexToValue((CSCDpin96PinElectronics::EDac) m_pBlock->
                                           CircuitId(), uiVal);

        if (m_iVoltageRange == iSel) {
            if ((!m_pDoc->SetDacLvl(m_pBlock, dVal, m_iVoltageRange)))
                strMess = "Value is not in allowable range";
        } else {

			CSCBiPageSaver BiPageSaver(*m_pDoc->DocInstDpin96());

			m_iVoltageRange = iSel;
			m_pDoc->SetDacGroupRange(m_pBlock, m_iVoltageRange);
			m_pDoc->ShowDataByRadix();
        }
    }

    if (strMess)
        wxMessageBox(strMess, "DAC level", wxOK, this);
    else
	{
#ifndef BU_WXWIN_2_8
		wxDialog::OnOK(event);
#else
        EndModal(wxID_OK);
#endif
	}
}

void
CSCPateDacDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}
