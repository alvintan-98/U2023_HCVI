
#ifndef INCLUDED_DEBUGSETTINGS
#define INCLUDED_DEBUGSETTINGS

#include <wx/dialog.h>
class wxSizer;
class CSCSpinCtrl;
class wxCheckBox;
class wxRadioBox;

class CSCDebugSettings:public wxDialog
{
  public:                      //constructor/destructor

    CSCDebugSettings(wxWindow * pParent,
                     int iRep,
                     bool bDPin,
                     bool bDpin96BurstRW,
                     bool bCheckRunFromCursor,
                     bool bStopOnFail,
                     bool bDpin96RawAddrValid,
                     bool bCheckBreakpoints,
                     const wxString sTitle = "Debug Settings");

      virtual ~ CSCDebugSettings();

    int GetRepCount()
    {
        return m_iRep;
    }

    bool GetDPin128()
    {
        return m_bDPin128;
    }
    bool GetDpin96BurstRW()
    {
        return m_bDpin96BurstRW;
    }
    bool GetRunFromCursor()
    {
        return m_bCheckRunFromCursor;
    }
    bool GetStopOnFail()
    {
        return m_bStopOnFail;
    }
    bool GetDpin96RawAddrValid()
    {
        return m_bDpin96RawAddrValid;
    }
    bool GetEnableBreakpoints()
    {
        return m_bCheckBreakpoints;
    }

  private:                     //private member functions
    void SetInitialSettings();
    wxSizer *SetDialogItems(wxWindow * pParent, bool bCallFit =
                            TRUE, bool bSetSizer = TRUE);
    wxSizer *SetRepeatItems(wxWindow * parent, bool call_fit =
                            TRUE, bool set_sizer = TRUE);
    wxSizer *SetMiscItems(wxWindow * parent, bool call_fit =
                          TRUE, bool set_sizer = TRUE);


    //event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

  private:                     //private data
    CSCSpinCtrl * m_pSpinRep;
    wxCheckBox *m_pCheckDPin;
    wxCheckBox *m_pCheckDpin96Brw;
    wxCheckBox *m_pCheckRunFromCursor;
    wxCheckBox *m_pCheckStopOnFail;
    wxCheckBox *m_pCheckDpin96RawAddrValid;
    wxCheckBox *m_pCheckBreakpoints;

     /**/ int m_iRange;
    bool m_bFlag;

   /**/ private:
    int m_iRep;

    bool m_bDPin128;

    bool m_bDpin96BurstRW;
    bool m_bCheckRunFromCursor;
    bool m_bStopOnFail;
    bool m_bDpin96RawAddrValid;
    bool m_bCheckBreakpoints;

    DECLARE_EVENT_TABLE()
};

#endif //INCLUDED_DEBUGSETTINGS
