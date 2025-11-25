
#ifndef INCLUDED_RELAYLOADBOARD
#define INCLUDED_RELAYLOADBOARD

#include <wx/dialog.h>
class wxSizer;
class wxToggleButton;
class CSCSpinCtrl;
class CSCInstDpin96;
class CSCInstDIBU;

#if !defined(_MSC_VER) && !defined(EMULATOR) && !defined(PCI_API_DRIVER)
#define DEVICE_DRIVER
#endif

#if defined(DEVICE_DRIVER)
#include "DIBUCardImp.h"//AA.
#include <vector>
#include <map>
#endif

class CSCRelayLoadBoardDlg:public wxDialog
{
  public:                      //constructor/destructor
	 
	 CSCRelayLoadBoardDlg(wxWindow * pParent, 
						 CSCInstDIBU * pInstDibu,
						 CSCInstDpin96 * pInstDpin96,
						 const wxString sTitle = "Relay Load Board");

    virtual ~ CSCRelayLoadBoardDlg();


  private:                     //private member functions
    void SetInitialSettings();
    wxSizer *SetDialogItems(wxWindow * pParent, bool bCallFit =
                            TRUE, bool bSetSizer = TRUE);
#if defined(DEVICE_DRIVER)
	void setRelayToChan(int chan);	
#endif

    //event handlers
	void OnPowerOn(wxCommandEvent & event);
	void OnPowerOff(wxCommandEvent & event);
    void OnOK(wxCommandEvent & event);
    void OnCancel(wxCommandEvent & event);

  private:                     //private data
#if defined(DEVICE_DRIVER)
	CSC::Services::Dibu::DIBUCardImp* m_pDibu;
#endif
	CSCInstDpin96 * m_pInstDpin96;

    CSCSpinCtrl * m_pSpinChannel;
	wxToggleButton *m_pButOn; 
	wxToggleButton *m_pButOff; 

    DECLARE_EVENT_TABLE()
};

#endif //INCLUDED_RELAYLOADBOARD
