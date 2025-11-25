// BPMSlotEventRoutingView.h: interface for the CSCBPMSlotEventRoutingView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef BPMSLOTEVENTROUTING_VIEW
#define BPMSLOTEVENTROUTING_VIEW

#include "InteractView.h"
class CSCSpinCtrl;
class CSCInstDIBU; 

class wxRadioBox;
class wxRadioButton;

#define OUTPUT_EVENTS_NUM            10
#define SLOTS_NUM            10


  enum Selection
  {
    Slot,
    Logic,
    THMB,
    GND
  };

class CSCBPMSlotEventRoutingView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCBPMSlotEventRoutingView)
    
  public:
    //constructor/destructor
    CSCBPMSlotEventRoutingView();
    virtual ~ CSCBPMSlotEventRoutingView();

    //events
	
	void OnModuleChanged(wxCommandEvent & WXUNUSED(event));
	void OnSynchChanged(wxCommandEvent & event);
#ifndef BU_WXWIN_2_8
    void OnDelayEnter(wxCommandEvent & event);
#else//BU_WXWIN_2_8
    void OnDelayEnter(wxSpinEvent & event);
#endif//BU_WXWIN_2_8

    void OnInputEventSelector(wxCommandEvent & event);
#ifndef BU_WXWIN_2_8
    void OnSlotChanged(wxCommandEvent & event);
#else
    void OnSlotChanged(wxSpinEvent & event);
#endif

    void ShowState(int iTargEvnt, int iSrcInst, int iSrcEvnt);

	void ViewDelay(unsigned int uiEvnt);
	void ViewSynch(unsigned int uiEvnt);

  private:
    
    wxSizer *CreateCtrls(wxWindow * parent, bool call_fit =
                         TRUE, bool set_sizer = TRUE);

    virtual void CreateView();


  private:

    wxScrolledWindow * m_pSrclWin;
    wxPanel *m_pPanel;
    CSCSpinCtrl *m_pSpSlot;
    wxTextCtrl *m_pEventTextCtrl[OUTPUT_EVENTS_NUM];

    wxButton *m_pEventButton[OUTPUT_EVENTS_NUM];

	wxSpinCtrl *m_pDelaySpinCtrl[OUTPUT_EVENTS_NUM];
	wxRadioBox *m_pSynchRadioBox[OUTPUT_EVENTS_NUM];
	wxComboBox *m_pModuleComboBox;

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCInputEventSelDlg 
//-------------------------------------------------------------------------------

class CSCInputEventSelDlg:public wxDialog
{    
  public:                      //constructor/destructor

    CSCInputEventSelDlg(wxWindow * pParent,
                     int iSlot, int iEvent, 
                     int iLogic, int iTHMB, int iThmbEvents, Selection last_sel, bool bShowTHMB,
                     const wxString sTitle = "Input Event Selector");


    virtual ~ CSCInputEventSelDlg();

    int GetSlot()
    {
        return m_iSlot;
    }
    int GetEvent()
    {
        return m_iEvent;
    }

    int GetLogic()
    {
        return m_iLogic;
    }


    int GetTHMB()
    {
        return m_iTHMB;
    }
    Selection GetSelection()
    {
        return m_savedSel;
    }

  private:                     //private member functions
    wxSizer * SetDialogItems(wxWindow * pParent, bool bCallFit =
                             TRUE, bool bSetSizer = TRUE);

    void EnableChoice(Selection rad);
    void ShowTHMB(bool bEnable);

  protected:
    void SetInitialSettings();


//event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);
    void OnRadio( wxCommandEvent &event );

  private:                     //private data

    wxRadioButton* m_pRadSlot; 
    CSCSpinCtrl * m_pSpSlot;
    CSCSpinCtrl * m_pSpEvent;

    wxRadioButton* m_pRadLogic; 
    CSCSpinCtrl * m_pSpLogic;

    wxRadioButton* m_pRadGND; 

    wxRadioButton* m_pRadTHMB; 
    CSCSpinCtrl * m_pSpTHMB;        

  protected:
    int m_iSlot;
    int m_iEvent;
    int m_iLogic;
    int m_iTHMB;
    int m_iThmbEvents;

  private:                     
  Selection m_savedSel;
  bool m_bShowTHMB;


    DECLARE_EVENT_TABLE()
};

//---------------------------------------------------------------
//       CSCBPMModuleChooseDlg
//---------------------------------------------------------------

#include <vector>

class CSCBPMModuleChooseDlg:public wxDialog
{
  public:
    CSCBPMModuleChooseDlg(wxWindow * pParent, std::vector<unsigned int>& modules, const wxString sTitle = "Module Selection");
    virtual ~ CSCBPMModuleChooseDlg();

    unsigned int GetModule() { return m_uiModule; }

  private:
    wxComboBox * m_pModuleCombo;
    unsigned int m_uiModule;

    wxSizer *SetDialogItems(wxWindow * parent, bool call_fit =
                            TRUE, bool set_sizer = TRUE);
//event handlers
    void OnSelectModuleOk(wxCommandEvent & event);
    void OnSelectModuleCancel(wxCommandEvent & event);

    DECLARE_EVENT_TABLE()
};

#endif // BPMSLOTEVENTROUTING_VIEW
