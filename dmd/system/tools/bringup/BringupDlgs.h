// BringupDlgs.h: interface for the Bringup Dialogs classes.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BRINGUPDLGS_H__2FA4CA7C_4353_45EC_B421_9D412ACF85EB__INCLUDED_)
#define AFX_BRINGUPDLGS_H__2FA4CA7C_4353_45EC_B421_9D412ACF85EB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <wx/dialog.h>

class CSCInstDpin96;

class wxComboBox;
class CSCSpinCtrl;
class wxRadioButton;
class wxStaticText;
class wxCheckBox;
class wxTextCtrl;

enum EOmniStatus
{
    ST_OMNI0 = 1,
    ST_OMNI1,
    ST_OMNIALL
};

//---------------------------------------------------------------
//       CSCBiPageDlg
//---------------------------------------------------------------

class CSCBiPageDlg:public wxDialog
{
  public:
    CSCBiPageDlg(wxWindow * pParent, const wxString sTitle = "Bi Page Value");

      virtual ~ CSCBiPageDlg();

    void SetInitialSettings();


  private:

      wxStaticText * m_pTxtCurrent;
    wxStaticText *m_pTxtSaved;
    CSCInstDpin96 *m_pInstDpin96;


    void BiUpdate();
    wxSizer *BiPageDlg(wxWindow * parent, bool call_fit =
                       TRUE, bool set_sizer = TRUE);
//event handlers
    void OnBiSave(wxCommandEvent & event);
    void OnBiRestore(wxCommandEvent & event);

      DECLARE_EVENT_TABLE()
};

//---------------------------------------------------------------
//       CSCPGBurstDlg
//---------------------------------------------------------------

class CSCPGBurstDlg:public wxDialog
{
  public:
    CSCPGBurstDlg(wxWindow * pParent,
                  EOmniStatus m_eOmniStatus,
                  int iBeforeAll, 
				  bool bInfLoop, 
				  unsigned int uiBurstStartAddr,
				  const wxString sTitle = "PG Burst");

      virtual ~ CSCPGBurstDlg();

    void SetInitialSettings();
    EOmniStatus GetOmniStatus()
    {
        return m_eOmniStat;
    }
    int GetBeforeAll()
    {
        return m_iBeforeAll;
    }

    bool GetInfLoop()
    {
        return m_bInfLoop;
    }

	unsigned int GetBurstStartAddr()
	{
		return m_uiBurstStartAddr;
	}

  private:

    wxRadioButton * m_pChkOmni0;
    wxRadioButton *m_pChkOmni1;
    wxCheckBox *m_pChkAll;
    wxCheckBox *m_pChkInfLoop;
	wxTextCtrl *m_pBurstStartAddr;

    int m_iBeforeAll;
    bool m_bInfLoop;
    EOmniStatus m_eOmniStat;
	unsigned int m_uiBurstStartAddr;

    wxSizer *PGBurstDlg(wxWindow * parent, bool call_fit =
                        TRUE, bool set_sizer = TRUE);
//event handlers
    void OnPGOk(wxCommandEvent & event);
    void OnPGCancel(wxCommandEvent & event);

	void OnStopPG(wxCommandEvent & event);

    void OnFlgAllChanged(wxCommandEvent & event);
    void OnInfLoopChanged(wxCommandEvent & event);

    DECLARE_EVENT_TABLE()
};

//---------------------------------------------------------------
//       CSCChanSel
//---------------------------------------------------------------

class CSCChanSelDlg:public wxDialog
{
  public:
    CSCChanSelDlg(wxWindow * pParent,
                  int iChannel, const wxString sTitle = "Channel Selection", int max = 95);

      virtual ~ CSCChanSelDlg();

    void SetInitialSettings(int max);
    int GetChannel()
    {
        return m_iChannel;
    };

  private:

    CSCSpinCtrl * m_pSpinChannel;
    int m_iChannel;

    wxSizer *SetDialogItems(wxWindow * parent, bool call_fit =
                            TRUE, bool set_sizer = TRUE);
//event handlers
    void OnDiagramOk(wxCommandEvent & event);
    void OnDiagramCancel(wxCommandEvent & event);

    DECLARE_EVENT_TABLE()
};

//---------------------------------------------------------------
//       CSCClonePateDlg
//---------------------------------------------------------------

class CSCClonePateDlg:public wxDialog
{
  public:
    CSCClonePateDlg(wxWindow * pParent, int iMaxChan = 95, const wxString sTitle =
                    "Clone Channel");

      virtual ~ CSCClonePateDlg();

    void SetInitialSettings();
    int GetSourceChannel()
    {
        return m_iSourceChannel;
    };
    int GetDestinationChannel()
    {
        return m_iDestinationChannel;
    };

  private:
    CSCSpinCtrl * m_pSpinSourceChannel;
    CSCSpinCtrl *m_pSpinDestinationChannel;
    int m_iSourceChannel;
    int m_iDestinationChannel;
	int m_iMaxChan;

    wxSizer *SetDialogItems(wxWindow * parent, bool call_fit =
                            TRUE, bool set_sizer = TRUE);
//event handlers
    void OnCloneOk(wxCommandEvent & event);
    void OnCloneCancel(wxCommandEvent & event);

    DECLARE_EVENT_TABLE()
};

//---------------------------------------------------------------
//       CSCTestPointDlg
//---------------------------------------------------------------

class CSCTestPointDlg:public wxDialog
{
public:
	CSCTestPointDlg(wxWindow * pParent, const wxString sTitle = "Test Point");	
	virtual ~ CSCTestPointDlg();
	
	void SetInitialSettings();

private:	
	wxComboBox* m_pComboA;
	wxComboBox* m_pComboB;
	
	CSCInstDpin96 *m_pInstDpin96;
	int m_iSectInd;
	
	wxSizer *SetDialogItems(wxWindow * parent, bool call_fit =
		TRUE, bool set_sizer = TRUE);

	void GetData();
	void SetData();

	//event handlers
	void OnTestPointOk(wxCommandEvent & event);
	void OnTestPointApply(wxCommandEvent & event);
	void OnTestPointCancel(wxCommandEvent & event);
	
	DECLARE_EVENT_TABLE()
};


#endif // !defined(AFX_BRINGUPDLGS_H__2FA4CA7C_4353_45EC_B421_9D412ACF85EB__INCLUDED_)
