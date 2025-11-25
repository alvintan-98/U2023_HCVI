
#ifndef INCLUDED_SENDWIZARD
#define INCLUDED_SENDWIZARD

#include <wx/dialog.h>
#include "wx/string.h"
#include "RegCommand.h"

#define CHIP_TYPES      5

class wxSizer;
class wxListBox;
class wxSpinCtrl;
class wxStaticText;
class wxRadioBox;
class wxTextCtrl;
class wxCheckBox;
class wxSpinEvent;
class wxComboBox;
class wxPanel;
class CSCDpin96Read;
class CSCDpin96Write;
class CSCDpin96RegCmd;
class CSCBringupFrame;

class CSCCommandWizard:public wxDialog
{
  public:                      //constructor/destructor

    CSCCommandWizard(wxWindow * pParent, CSCDpin96RegCmd * pDpin96RegCmd,
                     const wxString sTitle = "Command Wizard");

      virtual ~ CSCCommandWizard();

  private:                     //private member functions
    void SetInitialSettings();

    void FindReadControls(wxWindow* parent);
    void FindWriteControls(wxWindow* parent);
    void FindReadWriteControls(wxWindow* parent);
#ifndef BU_WXWIN_2_8 
    wxSize GetMinWindowSize( wxSizer* sizer, wxWindow *window );
#endif

    wxSizer *SetDialogItems28(wxWindow * pParent, bool bCallFit =
                            TRUE, bool bSetSizer = TRUE);

    void CreateReadWritePanels();
    void ShowWriteMode();
    void ShowReadMode();
    void HideReadContr();
    void HideWriteContr();

//event handlers
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);
    void OnApply(wxCommandEvent & event);
    void OnAppend(wxCommandEvent & event);
    void OnSetDefaults(wxCommandEvent & event);

    void OnUpdateApply(wxUpdateUIEvent & event);

    void OnTestConditions(wxCommandEvent & event);
    void OnRadix(wxCommandEvent & event);
    void OnCommandCombo(wxCommandEvent & WXUNUSED(event));
    void OnSectionCombo(wxCommandEvent & WXUNUSED(event));
    void OnRegNameLst(wxCommandEvent & event);
    void OnRegNameText(wxCommandEvent & event);
    void OnFuncAddrDefault(wxCommandEvent & event);
    void OnFuncDataDefault(wxCommandEvent & event);

    void OnComboAddrOper(wxCommandEvent & event);
    void OnComboDataOper(wxCommandEvent & event);

#ifndef BU_WXWIN_2_8
    void OnOffsetChanged(wxCommandEvent & event);
    void OnChannelChanged(wxCommandEvent & event);
#else
    void OnOffsetChanged(wxSpinEvent & event);
    void OnChannelChanged(wxSpinEvent & event);
#endif

  private:                     //private data

    void EnableWritePart(bool bEnable = false);
    void EnableReadPart(bool bEnable = false);


    wxSizer *ReadPart(wxWindow * parent, bool call_fit =
                      TRUE, bool set_sizer = TRUE);
    wxSizer *WritePart(wxWindow * parent, bool call_fit =
                       TRUE, bool set_sizer = TRUE);

    enum ECommand
    {
        Cmd_Read,
        Cmd_Write,
    };
    void SectionRegs2(int iSection, ECommand eCmd);
    int GetSectionInd(int iSection);

    void FillAllSectionRegs(wxPoint pt);    
    void CreateListBoxes(wxPoint pt);
    void Sections(ECommand eCmd);

  private:
    void FillSection();
    void FillRegName();
    void SetLast();
    unsigned int SetOffset();
    void OffsetChanged();
    void EnableChannelForReg();

    void SetDefaultsRead();
    void SetDefaultsWrite();
    void SetPreviousRead();
    void SetPreviousWrite();
    void SetPreviousReadToTemp();
    void SetPreviousWriteToTemp();


    bool FillReadInfo();
    bool FillWriteInfo();

    void FillReadInfoFromTemp();
    void FillWriteInfoFromTemp();
    void EnableTestConditions();
    void EnableWriteDefaults();
    void EnableReadDefaults();


    wxString GetTestConditionString();
    wxString GetRadixString();

    void SaveReadToTemp();
    void LoadReadFromTemp();

    void SaveWriteToTemp();
    void LoadWriteFromTemp();

    int Weight(const char *pStr1, const char *pStr2);

    void UdpateRegInfo(int iSel);

  private:
    void SaveState();
    void SaveReg();
    void LoadState();
    void SetRegsSel(int iSectionSel);

//  void SetWizCommand(bool bCommand){m_bCommand = bCommand;}
//  bool GetWizCommand(){return m_bCommand;}

//  void SetWizSection(int iSectionSel){m_iSectionSel = iSectionSel;}
//  int GetWizSection(){return m_iSectionSel;}

    wxString *GetSectionReg(int iSection);

  private:
    static bool m_bCommand;
    static int m_iSectionSel;
    static int m_iOffset;

    static wxString m_sOmni[2];
    static wxString m_sMcfpga[2];
    static wxString m_sIc[2];
    static wxString m_sBi[2];
    static wxString m_sAsics[2];

  private:
      CSCBringupFrame * m_pFrame;

    CSCDpin96RegCmd *m_pDpin96RegCmd;

    int m_iCurrSect;
    bool m_bReadMode;
    int m_iRegInd;
    bool m_bBitfield;
    bool m_bRegNameSelected;
    // bool m_bOffsetSet;

    //int m_iSecChnlCount;//29.06.04
    int m_iFrom;
    int m_iTo;


    //common
    wxComboBox *m_pCmbCommand;
    wxComboBox *m_pCmbSections;
    wxListBox *m_pLstRegName;
    wxTextCtrl *m_pTxtRegName;
    wxSpinCtrl *m_pSpOffset;
    wxStaticText *m_pTxtAddress;
    wxStaticText *m_pTxtMask;
    wxStaticText *m_pTxtBitfield;

    
    wxListBox *m_pArLstRegName[CHIP_TYPES][2];

    //read part
    CSCDpin96Read *m_pDpin96Read;
      CSCBuCommon::EDataRadix m_eRadix;
      CSCDpin96Read::ETestCondition m_eTestCond;

    wxRadioBox *m_pTestCond;
    wxRadioBox *m_pRadix;
    wxTextCtrl *m_pMin;
    wxTextCtrl *m_pMax;
    wxTextCtrl *m_pMask;
    wxTextCtrl *m_pLast;
    wxSpinCtrl *m_pChannel;

    int m_iChannel;
    wxString m_sRadix;
    wxString m_sTestConditions;
    wxString m_sLast;
    wxString m_sMask;
    wxString m_sMin;
    wxString m_sMax;

    int m_iAddressOp;
    wxString m_sFuncAddress;
    int m_iRepeat;
    bool m_bAddrDef;

    //write part
    CSCDpin96Write *m_pDpin96Write;

    wxComboBox *m_pCmbAddress;
    wxComboBox *m_pCmbData;

//  wxTextCtrl* m_pChannelFrom;
//  wxTextCtrl* m_pChannelTo;
    wxSpinCtrl *m_pChannelFrom;
    wxSpinCtrl *m_pChannelTo;
    wxTextCtrl *m_pTCtrFuncAddress;
    wxTextCtrl *m_pTCtrFuncData;
    wxSpinCtrl *m_pSpRepeat;
    wxTextCtrl *m_pTCtrWriteData;
    wxCheckBox *m_pAddrDef;
    wxCheckBox *m_pDataDef;


    int m_iChannelFrom;
    int m_iChannelTo;

//  int      m_iAddressOpWr;
    int m_iDataOp;
//  wxString m_sFuncAddressWr;
    wxString m_sFuncData;
    //wxString m_sMaskWrite;
//  int      m_iRepeatWr;
    wxString m_sWriteData;
//  bool m_bAddrDefWr;
    bool m_bDataDef;

  private:

      wxSizer * m_pGeneralSizer;
    wxSizer *m_pRightSizer;
    wxSizer *m_pLeftSizer;
    wxSizer *m_pRegNameSizer;
    wxSizer *m_pRemovedSizer;
    wxSizer *m_pExpect;
    wxSizer *m_pChannelSizer;
    wxSizer *m_pValueSizer;
    wxSizer *m_pFunction;
    wxSizer *m_pDefaults;

    wxPanel* panelWrite;
    wxPanel* panelRead;

#ifndef BU_WXWIN_2_8  
    bool bFirstWrite;
    bool bFirstRead;
#endif

    wxSize max_size;

      DECLARE_EVENT_TABLE()

};

#include <wx/textctrl.h>

class CSCComWizTextCtrl:public wxTextCtrl
{
  public:
    CSCComWizTextCtrl(wxWindow * parent, wxWindowID id,
                      const wxString & value = "", const wxPoint & pos =
                      wxDefaultPosition, const wxSize & size =
                      wxDefaultSize, int style =
                      0, const wxValidator & validator = wxDefaultValidator)
  :    wxTextCtrl(parent, id, value, pos, size, style, validator) {
    }

    //void OnSetFocus(wxFocusEvent& event);
  private:
    DECLARE_EVENT_TABLE()
};



#endif //INCLUDED_DEBUGSETTINGS
