// Dpin96CntrResView.cpp: implementation of the CSCDpin96CntrResView class.
//
//////////////////////////////////////////////////////////////////////

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "Dpin96CntrResView.h"
#include "Dpin96CntrResDoc.h"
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
#include "Block.h"
#include <wx/gdicmn.h>


//===============================================================================
//              CSCDpin96CntrResView 
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDpin96CntrResView, CSCDiagramView)
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CSCDpin96CntrResView::CSCDpin96CntrResView():
m_bBoth(1)
{
    m_pixelsX = 950;
    m_pixelsY = 710;
}

CSCDpin96CntrResView::~CSCDpin96CntrResView()
{

}
void
CSCDpin96CntrResView::OnMouseEvent(wxMouseEvent & event)
{
	if(!event.LeftDClick()) return;

    wxPoint pt = event.GetPosition();
    wxPoint ptOrig = m_pDrawing->CalcUnscrolledPosition(pt);

    //   ptOrig-= m_diagLeftTop;

    ptOrig.x = (int) (ptOrig.x / m_dScale);
    ptOrig.y = (int) (ptOrig.y / m_dScale);


    CSCBlock *pBlock = ((CSCDiagramDoc *) GetDocument())->HitTest(ptOrig);

    if (pBlock == NULL)
        return;


    CSCDpin96CntrResDoc *pDoc = (CSCDpin96CntrResDoc *) GetDocument();
    wxString sLabel;

    switch (pBlock->BlockType()) {

     case CSCBlock::BLK_PARALLEL_RELAY:
         {
             CSCParallelRelay *pParRelay = (CSCParallelRelay *) pBlock;
             int iCircuitId = pParRelay->CircuitId();
             int i;

             for (i = 0; (iCircuitId >> i) != 1; i++);

             sLabel.Printf("PE_GROUP %d", i);

             bool bState =
                 pParRelay->GetState() == CSCSwitchState::SWITCHED_ON;
             CSCSwitchDlg dlgSwitch(GetMainFrame(), "Relay", bState, sLabel);

             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 bool bOn = dlgSwitch.IsOn();

                 pDoc->SetParallelRelayState(pParRelay, bOn);
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_RELAY:
         {
             CSCRelay *pRelay = (CSCRelay *) pBlock;

             //int iCircuitId = pRelay->CircuitId();
             sLabel = pRelay->GetName();
             bool bState = pRelay->GetState() == CSCSwitchState::SWITCHED_ON;
             CSCSwitchDlg dlgSwitch(GetMainFrame(), "Relay", bState, sLabel);

             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 bool bOn = dlgSwitch.IsOn();
                 pDoc->SetAdcRelayState(pRelay, bOn);

				 if(pDoc->GetCardNum() == 2) // only for 671-7419-1x artwork
				 {
					 CSCGroupRelay *pGrpRelay = (CSCGroupRelay *)pDoc->GetBlockPtr()[CSCDpin96CntrResDoc::ADC_IN_RELAY_2];

					 CSCRelay *pRly_CAL_FH		= (CSCRelay *)pGrpRelay->GetRelayBlkPtr(0); // CAL FH
					 CSCRelay *pRly_CAL_SH		= (CSCRelay *)pGrpRelay->GetRelayBlkPtr(1); // CAL SH
					 CSCRelay *pRly_CAL_FL		= (CSCRelay *)pGrpRelay->GetRelayBlkPtr(2); // CAL FL
					 CSCRelay *pRly_CAL_SL		= (CSCRelay *)pGrpRelay->GetRelayBlkPtr(3); // CAL SL
					 CSCRelay *pRly_CAL_MON		= (CSCRelay *)pGrpRelay->GetRelayBlkPtr(4); // MON
					 CSCRelay *pRly_PE_GND		= (CSCRelay *)pGrpRelay->GetRelayBlkPtr(5); // PE_GND
					 CSCRelay *pRly_LOCAL_GND	= (CSCRelay *)pGrpRelay->GetRelayBlkPtr(6); // LOCAL GND
					 
					 if(pBlock == pRly_CAL_FH || pBlock == pRly_CAL_SH || pBlock == pRly_CAL_FL ||
						pBlock == pRly_CAL_SL || pBlock == pRly_CAL_MON)
					 {
						 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

						 if(bOn)
						 {
							 pDoc->SetAdcRelayState(pRly_PE_GND, true);
							 pDoc->SetAdcRelayState(pRly_LOCAL_GND, false);
						 }
					 }
					 else if( 	pRelay->CircuitId() != CSCDpin96CntrRes::OM_DIODE0 && 
								pRelay->CircuitId() != CSCDpin96CntrRes::OM_DIODE1) 
					 {
						 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

						 if(bOn)
						 {
							 pDoc->SetAdcRelayState(pRly_PE_GND, false);
							 pDoc->SetAdcRelayState(pRly_LOCAL_GND, true);
						 }
					 }
				 }
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_CAL_RELAY:
         {
             CSCRelay *pRelay = (CSCRelay *) pBlock;

             //int iCircuitId = pRelay->CircuitId();
             sLabel = pRelay->GetName();
             bool bState = pRelay->GetState() == CSCSwitchState::SWITCHED_ON;
             CSCAdcCalSwitchDlg dlgSwitch(GetMainFrame(), "Relay", sLabel,
                                          bState, m_bBoth);

             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 bool bOn = dlgSwitch.IsOn();

                 m_bBoth = dlgSwitch.IsBoth();
                 pDoc->SetCalRelayState(pRelay, bOn, m_bBoth);
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::CAL_BUS_RELAY:
         {
             CSCParallelRelay *pParRelay = (CSCParallelRelay *) pBlock;

             sLabel.sprintf("ADC Cal Bus");

             bool bState =
                 pParRelay->GetState() == CSCSwitchState::SWITCHED_ON;
             CSCSwitchDlg dlgSwitch(GetMainFrame(), "Relay", bState, sLabel);

             dlgSwitch.CenterOnParent();
             if (dlgSwitch.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());
                 bool bOn = dlgSwitch.IsOn();

                 pDoc->SetBPCalBusRelayState(pParRelay, bOn);
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_CENTRAL_DAC:
         {
             CSCCentralDac *pDac = (CSCCentralDac *) pBlock;

             CSCCentralDacValDlg dlgDac(pDoc, GetMainFrame(), "DAC",
                                   pDac->GetBlockDataStr());
             dlgDac.CenterOnParent();
             if (dlgDac.ShowModal() == wxID_OK) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

                 pDoc->SetDacVal(pDac, dlgDac.GetIntValue());
                 m_pDrawing->Refresh();
             }
             break;
         }
     case CSCBlock::BLK_CENTRAL_ADC:
         {
             CSCCentralADC *pAdc = (CSCCentralADC *) pBlock;

             if (_MessageBox("   Start ADC Conversion?   ", "ADC", wxYES_NO)
                 == wxYES) {
                 CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

                 pDoc->SetAdcVal(pAdc);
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
CSCDpin96CntrResView::SetFont()
{
    m_Font = wxFont(10, wxTELETYPE, wxNORMAL, wxNORMAL, FALSE, "Courier");
}


////////////////////////////////////////////////////////////////////////////////////////////////////////
//            CSCAdcCalSwitchDlg
#include <wx/checkbox.h>


/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCAdcCalSwitchDlg, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCAdcCalSwitchDlg::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCAdcCalSwitchDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCAdcCalSwitchDlg::CSCAdcCalSwitchDlg(wxWindow * pParent,
                                       const wxString sLabel,
                                       const wxString sTitle, bool bOn,
                                       bool bBoth)
    :
wxDialog(pParent, -1, sTitle),
m_bOn(bOn),
m_bBoth(bBoth),
m_sLabel(sLabel)
{
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}

CSCAdcCalSwitchDlg::~CSCAdcCalSwitchDlg()
{

}

void
CSCAdcCalSwitchDlg::SetInitialSettings()
{
    m_pRadioBox = (wxRadioBox *) FindWindow(ID_RADIOBOX);

#ifdef __WXMSW__
    m_pRadioBox->wxWindow::SetLabel(m_sLabel);
#else
    m_pRadioBox->SetLabel(m_sLabel);
#endif

    int iSel = m_bOn ? 0 : 1;

    m_pRadioBox->SetSelection(iSel);

    m_pCheckBox = (wxCheckBox *) FindWindow(ID_CHECKBOX);
    m_pCheckBox->SetValue(m_bBoth);
}

void
CSCAdcCalSwitchDlg::OnOK(wxCommandEvent & event)
{
    int iSel = m_pRadioBox->GetSelection();

    m_bOn = iSel == 0;

    m_bBoth = m_pCheckBox->GetValue();

#ifndef BU_WXWIN_2_8
	wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCAdcCalSwitchDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

//===============================================================================
//              CSCCentralDacValDlg 
//===============================================================================

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCCentralDacValDlg, CSCIntValDlg)
  EVT_BUTTON( ID_BUTTON_OK, CSCCentralDacValDlg::OnOK)
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCCentralDacValDlg::CSCCentralDacValDlg(CSCDpin96CntrResDoc *pDoc, wxWindow * pParent, const wxString sLabel,
                               const wxString sValue, const wxString sTitle,
                               unsigned int uiMaxValue):
CSCIntValDlg(pParent, sLabel, sValue, sTitle, uiMaxValue),
m_pDoc(pDoc)
{
}

CSCCentralDacValDlg::~CSCCentralDacValDlg()
{
}


void
CSCCentralDacValDlg::OnOK(wxCommandEvent & event)
{
    m_sValue = m_pTxtValue->GetValue();

    wxString str = m_sValue;
    unsigned int iVal;
    double dVal;
    wxString strMess = "";

    char *endptr;


    if (m_sValue.IsEmpty())
        strMess = "Invalid data";
    else {
        dVal = strtod(m_sValue.c_str(), &endptr);

        if (CSCBuCommon::Str2Uint(iVal, m_sValue)) {
            if (iVal > m_uiMaxValue)
                strMess = "Value is not in allowable range";
            else
                m_uiValue = iVal;
        } else if (!*endptr) {
            if (dVal < CSCDpin96CntrResDoc::sm_dMinValue
                || dVal > CSCDpin96CntrResDoc::sm_dMaxValue)
                strMess = "Value is not in allowable range";
            else
                m_uiValue = m_pDoc->FloatToInt(dVal);
        } else
            strMess = "Invalid data";
    }

    if (strMess != "")
        wxMessageBox(strMess, GetTitle(), wxOK, this);
    else
	{
#ifndef BU_WXWIN_2_8
		wxDialog::OnOK(event);
#else
        EndModal(wxID_OK);
#endif
	}
}


