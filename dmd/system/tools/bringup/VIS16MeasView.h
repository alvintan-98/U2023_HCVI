// VIS16MeasView.h: interface for the CSCVIS16MeasView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined _INCLUDED_VIS16MEASVIEW
#define _INCLUDED_VIS16MEASVIEW


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CSCSpinCtrl;
class CSCMeasTextCtrl;
class CSCMeasSpinCtrl;

#include "InteractView.h"
#include "VIS16MeasDoc.h"

class CSCVIS16MeasView:public CSCInteractView
{
friend class CSCVIS16MeasDoc;

    DECLARE_DYNAMIC_CLASS(CSCVIS16MeasView)

  public:
    CSCVIS16MeasView();
    virtual ~ CSCVIS16MeasView();

    void OnMeasModeChanged(wxCommandEvent & event);
    void OnDiffVMRangeChanged(wxCommandEvent & event);
    void OnMeasFilterChanged(wxCommandEvent & event);

#ifndef BU_WXWIN_2_8
    void OnMultipleChanged(wxCommandEvent & event);
    void OnPeriodsChanged(wxCommandEvent & event);
#else
    void OnMultipleChanged(wxSpinEvent & event);
    void OnPeriodsChanged(wxSpinEvent & event);
#endif

    void OnMeasDelayChanged(wxCommandEvent & event);
    void OnSampleFrequencyChanged(wxCommandEvent & event);

    void OnTriggerAndMeasure(wxCommandEvent & event);

    wxSizer *SetItems(wxWindow * parent, bool call_fit =
                         TRUE, bool set_sizer = TRUE);



  private:
    virtual void CreateView();
    void SetInitialSettings();
    void CreatePanel(wxWindow * parent);

    bool IsMeasDelayValid(double& dMeasDelay);
    bool IsSampleFrequencyValid(double& dFreqHz);

    bool StrToTime(const char *pchTime, double &dTime, double &dUnit);
    bool StrToFrequency(const char *pchFreq, double &dFreq, double &dUnit);



  private:
    wxScrolledWindow * m_pSrclWin;
    wxPanel *m_pPanel;

    wxComboBox *m_pCmbMeasMode;
    wxComboBox *m_pCmbDiffVMRange;
    wxComboBox *m_pCmbMeasFilter;

    CSCMeasSpinCtrl *m_pSpnMultiple;
    CSCMeasSpinCtrl *m_pSpnPeriods;
    CSCMeasTextCtrl *m_pTxtMeasDelay;
    CSCMeasTextCtrl *m_pTxtSampleFreq;

    wxTextCtrl *m_pTxtReturn;

    bool m_bValueChangedInPr;

    DECLARE_EVENT_TABLE()
};

#include <wx/textctrl.h>

class CSCMeasTextCtrl:public wxTextCtrl
{
  public:
    CSCMeasTextCtrl(wxWindow * parent, wxWindowID id,
                      const wxString & value = "", const wxPoint & pos =
                      wxDefaultPosition, const wxSize & size =
                      wxDefaultSize, int style =
                      0, const wxValidator & validator = wxDefaultValidator)
  :    wxTextCtrl(parent, id, value, pos, size, style, validator) {
    }

    //void OnSetFocus(wxFocusEvent& event);
    void OnKillFocus(wxFocusEvent & event);

    void SetEnteredValue(wxString strValue);//{m_strEnteredValue = strValue;}
    wxString GetEnteredValue();//{return m_strEnteredValue;}

  private:
    wxString m_strEnteredValue;

  private:
    DECLARE_EVENT_TABLE()
};

#include <wx/spinctrl.h>

class CSCMeasSpinCtrl:public wxSpinCtrl
{
  public:

    CSCMeasSpinCtrl(wxWindow * pParent, wxWindowID id = -1,
                const wxString & value = wxEmptyString, const wxPoint & pos =
                wxDefaultPosition, const wxSize & size =
                wxDefaultSize, long style = wxSP_ARROW_KEYS, int min =
                0, int max = 0xffff, int initial = 0, const wxString & name =
                _T("CSCSpinCtrl"))
  :    wxSpinCtrl(pParent, id, value, pos, size, style, min, max, initial,
                   name) {
                        m_bKillFocus = false;
    }

    void OnChar(wxKeyEvent & event);
    void OnKillFocus(wxFocusEvent & event);
    void OnSetFocus(wxFocusEvent & event);

    void SetEnteredValue(int iValue){m_iEnteredValue = iValue;}
    int GetEnteredValue(){return m_iEnteredValue;}

    bool IsFocusKilled(){return m_bKillFocus; }
    void SetFocusKilled(bool bFocus){ m_bKillFocus = bFocus;}

  private:
    int m_iEnteredValue;
    bool m_bKillFocus;

  private:
    DECLARE_EVENT_TABLE()

};

#endif // !defined _INCLUDED_VIS16MEASVIEW
