// VIS16MeasView.cpp: implementation of the CSCVIS16MeasView class.
//
//////////////////////////////////////////////////////////////////////

#include "BringupApp.h"//for _MessageBox
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "VIS16Meas_wdr.h"
#include <wx/spinbutt.h>
#include <wx/listctrl.h>
#include <wx/image.h>
#include <wx/statline.h>
#include <wx/treectrl.h>
#include <wx/toolbar.h>
#include <wx/grid.h>
#include <wx/spinctrl.h>
    #include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/splitter.h>
#include "VIS16MeasView.h"
#include "BringupFrame.h"
#include "InstVIS16.h"
//using namespace std;


IMPLEMENT_DYNAMIC_CLASS(CSCVIS16MeasView, CSCInteractView)
/* *INDENT-OFF* */
BEGIN_EVENT_TABLE(CSCVIS16MeasView,   CSCInteractView)
   EVT_COMBOBOX(ID_COMBO_MEASMODE,        CSCVIS16MeasView::OnMeasModeChanged)
   EVT_COMBOBOX(ID_COMBO_DIFFVMRANGE,CSCVIS16MeasView::OnDiffVMRangeChanged)
   EVT_COMBOBOX(ID_COMBO_MEASFILTER,      CSCVIS16MeasView::OnMeasFilterChanged)

   EVT_SPINCTRL( ID_SPINCTRL_MULTIPLE, CSCVIS16MeasView::OnMultipleChanged)
   EVT_SPINCTRL( ID_SPINCTRL_PERIODS, CSCVIS16MeasView::OnPeriodsChanged)
   EVT_TEXT_ENTER(ID_TEXTCTRL_MEASDELAY,CSCVIS16MeasView::OnMeasDelayChanged)
   EVT_TEXT_ENTER(ID_TEXTCTRL_SAMPLEFREQ,CSCVIS16MeasView::OnSampleFrequencyChanged)

   EVT_BUTTON( ID_BUTTON_TRIGMEAS, CSCVIS16MeasView::OnTriggerAndMeasure)

END_EVENT_TABLE()
 /* *INDENT-ON* */



//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCVIS16MeasView::CSCVIS16MeasView()
{
}

CSCVIS16MeasView::~CSCVIS16MeasView()
{
}

void
CSCVIS16MeasView::CreateView()
{
    m_pSrclWin = new wxScrolledWindow(m_pChildFrame);

    m_pPanel =
        new wxPanel(m_pSrclWin, -1, wxPoint(0, 0), wxSize(1500, 1500),
                    wxRAISED_BORDER | wxTAB_TRAVERSAL);

    CreatePanel(m_pPanel);

    m_pSrclWin->SetScrollbars(10, 10, 48, 22);
}

void
CSCVIS16MeasView::CreatePanel(wxWindow * parent)
{
    int iPin = ((CSCVIS16MeasDoc *) GetDocument())->GetPin();

    SetItems(parent);
    SetInitialSettings();

    if((iPin & 1) != 0)//odd number
    {
      m_pCmbMeasMode->Delete(2);//"DiffVM"
      m_pCmbDiffVMRange->Enable(FALSE);
    }

}


void
CSCVIS16MeasView::SetInitialSettings()
{
    m_pCmbMeasMode = (wxComboBox *) m_pPanel->FindWindow(ID_COMBO_MEASMODE);
    wxASSERT(m_pCmbMeasMode);

    m_pCmbDiffVMRange = (wxComboBox *) m_pPanel->FindWindow(ID_COMBO_DIFFVMRANGE);
    wxASSERT(m_pCmbDiffVMRange);

    m_pCmbMeasFilter = (wxComboBox *) m_pPanel->FindWindow(ID_COMBO_MEASFILTER);
    wxASSERT(m_pCmbMeasFilter);

    m_pSpnMultiple = (CSCMeasSpinCtrl *) m_pPanel->FindWindow(ID_SPINCTRL_MULTIPLE);
    wxASSERT(m_pSpnMultiple);
    //m_pSpnMultiple->SetEnteredValue(m_pSpnMultiple->GetValue());///??

    m_pSpnPeriods = (CSCMeasSpinCtrl *) m_pPanel->FindWindow(ID_SPINCTRL_PERIODS);
    wxASSERT(m_pSpnPeriods);
    //m_pSpnPeriods->SetEnteredValue(m_pSpnPeriods->GetValue());///??

    m_pTxtMeasDelay = (CSCMeasTextCtrl *) m_pPanel->FindWindow(ID_TEXTCTRL_MEASDELAY);
    wxASSERT(m_pTxtMeasDelay);
    //m_pTxtMeasDelay->SetEnteredValue(m_pTxtMeasDelay->GetValue());

    m_pTxtSampleFreq = (CSCMeasTextCtrl *) m_pPanel->FindWindow(ID_TEXTCTRL_SAMPLEFREQ);
    wxASSERT(m_pTxtSampleFreq);
    //m_pTxtSampleFreq->SetEnteredValue("");

    m_pTxtReturn = (wxTextCtrl *) m_pPanel->FindWindow(ID_TEXTCTRL_RETURN);
    wxASSERT(m_pTxtReturn);

    m_pCmbMeasMode->SetSelection(0);
    m_pCmbDiffVMRange->SetSelection(0);
    m_pCmbMeasFilter->SetSelection(0);

    m_bValueChangedInPr = false;
}

void
CSCVIS16MeasView::OnMeasModeChanged(wxCommandEvent & event)
{
    m_pMainFrame->EnableDebug(false);
	((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->setMeasMode((CSCVisChnl::EMeasMode)event.GetInt());
    m_pMainFrame->EnableDebug(true);
}

void
CSCVIS16MeasView::OnDiffVMRangeChanged(wxCommandEvent & event)
{
    m_pMainFrame->EnableDebug(false);
	((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->setDiffVMRange((CSCVisChnl::EDiffVRange)event.GetInt());
    m_pMainFrame->EnableDebug(true);

  //IsDiffVMRangeValid();
}

void
CSCVIS16MeasView::OnMeasFilterChanged(wxCommandEvent & event)
{
    m_pMainFrame->EnableDebug(false);
	((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->setMeasFilter((CSCVisChnl::EMeasFilter)event.GetInt());
    m_pMainFrame->EnableDebug(true);
}

void
#ifndef BU_WXWIN_2_8
CSCVIS16MeasView::OnMultipleChanged(wxCommandEvent & event)
#else
CSCVIS16MeasView::OnMultipleChanged(wxSpinEvent & event)
#endif
{
	if(m_bValueChangedInPr)
	{
		m_bValueChangedInPr = false;
		return;
	}

	if( m_pSpnMultiple->IsFocusKilled())
	{
		m_pSpnMultiple->SetValue(m_pSpnMultiple->GetEnteredValue());
		m_bValueChangedInPr = true;
		m_pSpnMultiple->SetFocusKilled(false);
		return;
	}

	m_pSpnMultiple->SetEnteredValue(event.GetInt());

	m_pMainFrame->EnableDebug(false);
	((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->setMultiple(event.GetInt());
	unsigned int uiValue = ((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->getPeriods();
	m_pSpnPeriods->SetValue(uiValue);
	m_pSpnPeriods->SetEnteredValue(uiValue);
	m_pMainFrame->EnableDebug(true);
}

void
#ifndef BU_WXWIN_2_8
CSCVIS16MeasView::OnPeriodsChanged(wxCommandEvent & event)
#else
CSCVIS16MeasView::OnPeriodsChanged(wxSpinEvent & event)
#endif
{
	if(m_bValueChangedInPr)
	{
		m_bValueChangedInPr = false;
		return;
	}

	if( m_pSpnPeriods->IsFocusKilled())
	{
		m_pSpnPeriods->SetValue(m_pSpnPeriods->GetEnteredValue());
		m_bValueChangedInPr = true;
		m_pSpnPeriods->SetFocusKilled(false);
		return;
	}

	m_pSpnPeriods->SetEnteredValue(event.GetInt());

    m_pMainFrame->EnableDebug(false);
	((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->setPeriods(event.GetInt());
	unsigned int uiValue = ((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->getMultiple();
	m_pSpnMultiple->SetValue(uiValue);
	m_pSpnMultiple->SetEnteredValue(uiValue);
    m_pMainFrame->EnableDebug(true);
}

void
CSCVIS16MeasView::OnMeasDelayChanged(wxCommandEvent & event)
{
	double dMeasDelay = 0.0;

	if(IsMeasDelayValid(dMeasDelay))
	{
		m_pMainFrame->EnableDebug(false);
		((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->setDelay(dMeasDelay);
		m_pMainFrame->EnableDebug(true);
	}
}

void
CSCVIS16MeasView::OnSampleFrequencyChanged(wxCommandEvent & event)
{
	double dFreqHz = 0.0;

	if(IsSampleFrequencyValid(dFreqHz))
	{
		m_pMainFrame->EnableDebug(false);
		((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->setSampleFrequency(dFreqHz);
		m_pMainFrame->EnableDebug(true);
	}
}


void
CSCVIS16MeasView::OnTriggerAndMeasure(wxCommandEvent & event)
{
	m_pMainFrame->EnableDebug(false);
	double dMeasure = ((CSCVIS16MeasDoc *) GetDocument())->VisChnlPtr()->Measure();
    m_pMainFrame->EnableDebug(true);

	m_pTxtReturn->SetValue(CSCBuCommon::DoubleToStr(dMeasure) +
		((CSCVisChnl::EMeasMode)m_pCmbMeasMode->GetSelection() == CSCVisChnl::Current ? "A" : "V"));

}


bool
CSCVIS16MeasView::IsMeasDelayValid(double& dMeasDelay)
{

  wxString strMeasDelay = m_pTxtMeasDelay->GetValue();

  double dTime, dUnit;

  if (!StrToTime(strMeasDelay.c_str(), dTime, dUnit))
  {
    m_pTxtMeasDelay->SetValue(m_pTxtMeasDelay->GetEnteredValue());//m_strMeasDelay);
    _MessageBox(wxString::
      Format(wxT("Meas Delay '%s' : invalid value"), strMeasDelay.c_str()));

    return false;
  }

  dMeasDelay = dTime*dUnit;
  double dMin = 0.0 - 1e-12;
  double dMax = 5.0 + 1e-12;
  if(dMeasDelay < dMin || dMeasDelay > dMax)
  {
    m_pTxtMeasDelay->SetValue(m_pTxtMeasDelay->GetEnteredValue());//m_strMeasDelay);
    _MessageBox(wxString::
      Format(wxT("Meas Delay '%s' : out of range"), strMeasDelay.c_str()));

    return false;
  }

  //m_strMeasDelay = strMeasDelay;
  m_pTxtMeasDelay->SetEnteredValue(strMeasDelay);

  return true;
}

bool
CSCVIS16MeasView::IsSampleFrequencyValid(double& dFreqHz)
{
  wxString strFrequency = m_pTxtSampleFreq->GetValue();

  double dFreq, dUnit;

  if (!StrToFrequency(strFrequency.c_str(), dFreq, dUnit))
  {
    m_pTxtSampleFreq->SetValue(m_pTxtSampleFreq->GetEnteredValue());//m_strSampleFreq);
    _MessageBox(wxString::
      Format(wxT("Sample Frequency '%s' : invalid value"), strFrequency.c_str()));

    return false;
  }


  dFreqHz = dFreq*dUnit;
  double dMin = 0.999999999;//Hz
  double dMax = 250000.00001;//Hz
  if(dFreqHz < dMin || dFreqHz > dMax)

  {
    m_pTxtSampleFreq->SetValue(m_pTxtSampleFreq->GetEnteredValue());
    _MessageBox(wxString::
      Format(wxT("Sample Frequency '%s' : out of range"), strFrequency.c_str()));

    return false;
  }

  m_pTxtSampleFreq->SetEnteredValue(strFrequency);

  return true;
}


bool
CSCVIS16MeasView::StrToTime(const char *pchTime, double &dTime, double &dUnit)
{
  return CSCBuCommon::StrToDouble(pchTime,dTime,dUnit, const_cast<char *> ("s"));

}


bool
CSCVIS16MeasView::StrToFrequency(const char *pchFreq, double &dFreq, double &dUnit)
{
  return CSCBuCommon::StrToDouble(pchFreq,dFreq,dUnit,  const_cast<char *> ("hz"));

}

//////////////////////////////////////////////////////////////////////
// CSCMeasTextCtrl
//////////////////////////////////////////////////////////////////////

/* *INDENT-OFF* */
BEGIN_EVENT_TABLE(CSCMeasTextCtrl, wxTextCtrl)
    EVT_KILL_FOCUS(CSCMeasTextCtrl::OnKillFocus)
END_EVENT_TABLE()
 /* *INDENT-ON* */

void
CSCMeasTextCtrl::OnKillFocus(wxFocusEvent & event)
{
    wxString sValue = GetValue();
    if(sValue != m_strEnteredValue )
    {
      SetValue(m_strEnteredValue);
    }
    event.Skip();
}

void
CSCMeasTextCtrl::SetEnteredValue(wxString strValue)
{
  m_strEnteredValue = strValue;
}

wxString
CSCMeasTextCtrl::GetEnteredValue()
{
  return m_strEnteredValue;
}

//////////////////////////////////////////////////////////////////////
// CSCMeasSpinCtrl
//////////////////////////////////////////////////////////////////////


/* *INDENT-OFF* */
BEGIN_EVENT_TABLE(CSCMeasSpinCtrl, wxSpinCtrl)
    EVT_CHAR(CSCMeasSpinCtrl::OnChar)
    EVT_KILL_FOCUS(CSCMeasSpinCtrl::OnKillFocus)
    EVT_SET_FOCUS(CSCMeasSpinCtrl::OnSetFocus)
END_EVENT_TABLE()
 /* *INDENT-ON* */

void
CSCMeasSpinCtrl::OnChar(wxKeyEvent & event)
{
    int iCode = event.GetKeyCode();

    if (!isdigit(iCode) && !iscntrl(iCode) && iCode < WXK_START) {
        return;
    }
    event.Skip();
}


void
CSCMeasSpinCtrl::OnKillFocus(wxFocusEvent & event)
{
    m_bKillFocus = true;
    event.Skip();
}

void
CSCMeasSpinCtrl::OnSetFocus(wxFocusEvent & event)
{
    m_bKillFocus = false;
    event.Skip();
}
