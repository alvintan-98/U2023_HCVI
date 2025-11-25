
#include "RelayLoadBoard.h"
#include "SpinCtrl.h"

#include "InstDpin96.h"
#include "InstDIBU.h"

#if defined(DEVICE_DRIVER)
#include "DPIN96CardImp.h"
#include <set>
#include <vector>
#include <map>
#endif

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif

#include <wx/tglbtn.h>

// Declare window functions
#define ID_TOGGLEBUTTON_ON 10000
#define ID_TOGGLEBUTTON_OFF 10001
#define ID_TEXT 10002
#define ID_SPINCTRL_CHANNEL 10003
#define ID_BUTTON_OK 10004
#define ID_BUTTON_CANCEL 10005


/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCRelayLoadBoardDlg, wxDialog)
	EVT_TOGGLEBUTTON( ID_TOGGLEBUTTON_ON, CSCRelayLoadBoardDlg::OnPowerOn)
	EVT_TOGGLEBUTTON( ID_TOGGLEBUTTON_OFF, CSCRelayLoadBoardDlg::OnPowerOff)
	EVT_BUTTON( ID_BUTTON_OK, CSCRelayLoadBoardDlg::OnOK)
	EVT_BUTTON( ID_BUTTON_CANCEL, CSCRelayLoadBoardDlg::OnCancel)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCRelayLoadBoardDlg::CSCRelayLoadBoardDlg(wxWindow * pParent, CSCInstDIBU * pInstDibu, 
										   CSCInstDpin96 * pInstDpin96, const wxString sTitle):
wxDialog(pParent, -1, sTitle),
m_pInstDpin96(pInstDpin96)
{
#if defined(DEVICE_DRIVER)
	int iModule = m_pInstDpin96->getModule();
	m_pDibu = pInstDibu->getDibuCardImp(iModule);
		
	m_pInstDpin96->Dpin96CardImpPtr()->disableMultiSite(); 
	m_pDibu->init();
	m_pDibu->enableCbits();
#endif
	
	
    SetDialogItems(this, 1, 1);

    SetInitialSettings();

    SetTitle(sTitle);
}


CSCRelayLoadBoardDlg::~CSCRelayLoadBoardDlg()
{
}

void
CSCRelayLoadBoardDlg::SetInitialSettings()
{
    m_pSpinChannel = (CSCSpinCtrl *) FindWindow(ID_SPINCTRL_CHANNEL);
	m_pButOn = (wxToggleButton *) FindWindow(ID_TOGGLEBUTTON_ON);
	m_pButOff = (wxToggleButton *) FindWindow(ID_TOGGLEBUTTON_OFF);

    m_pSpinChannel->SetValue(0);
	m_pButOn->SetValue(false);
	m_pButOff->SetValue(false);    
}

void
CSCRelayLoadBoardDlg::OnOK(wxCommandEvent & event)
{
#if defined(DEVICE_DRIVER)
    int iChannel = m_pSpinChannel->GetValue();
	bool bOn = m_pButOn->GetValue();
	bool bOff = m_pButOff->GetValue();

	setRelayToChan(iChannel + m_pInstDpin96->Dpin96OrdinalIndex()*96);
	if(bOn)
	{
		CSC::Services::Dibu::DibuPowerSupplyVector PsVec ;
		PsVec.push_back ( CSC::Services::Dibu::DibuPowerSupplyP12V );
		m_pDibu->turnOnSupply(PsVec, CSC::DMD::KEEP_ON );		
	}

	if(bOff)
	{
		CSC::Services::Dibu::DibuPowerSupplyVector PsVec ;
		PsVec.push_back ( CSC::Services::Dibu::DibuPowerSupplyP12V );
		m_pDibu->turnOffSupply(PsVec);
	}
#endif	

#ifndef BU_WXWIN_2_8
    wxDialog::OnOK(event);
#else
    EndModal(wxID_OK);
#endif
}

void
CSCRelayLoadBoardDlg::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
    wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

void
CSCRelayLoadBoardDlg::OnPowerOn(wxCommandEvent & event)
{
	bool bOn = m_pButOn->GetValue();

	if(bOn)
		m_pButOff->SetValue(!bOn);
	

	event.Skip();
}

void
CSCRelayLoadBoardDlg::OnPowerOff(wxCommandEvent & event)
{
	bool bOff = m_pButOff->GetValue();

	if(bOff)
		m_pButOn->SetValue(!bOff);
	

	event.Skip();
}

#if defined(DEVICE_DRIVER)
void
CSCRelayLoadBoardDlg::setRelayToChan(int chan)
{
	int iSlot = m_pInstDpin96->getSlot();
	int n_board_chnl = 96;//	n_board_chnl = N_BOARD_CHNL;// "kspec.h"

	unsigned long long  mask = 0x7f << (iSlot*7) ;
	unsigned long long  chn = chan % n_board_chnl ;
	chn <<= (iSlot*7) ;
	chn = ~chn ;
	chn &= mask ;

	m_pDibu->setCBits ( mask, chn); 
}

#endif //#if defined(DEVICE_DRIVER)

wxSizer *CSCRelayLoadBoardDlg::SetDialogItems( wxWindow *parent, bool call_fit, bool set_sizer )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxHORIZONTAL );

    wxToggleButton *item2 = new wxToggleButton( parent, ID_TOGGLEBUTTON_ON, wxT("Power On"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxToggleButton *item3 = new wxToggleButton( parent, ID_TOGGLEBUTTON_OFF, wxT("Power Off"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item3, 0, +wxALIGN_CENTER|wxALL, 5 );

    item0->Add( item1, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxBoxSizer *item4 = new wxBoxSizer( wxHORIZONTAL );

    wxStaticText *item5 = new wxStaticText( parent, ID_TEXT, wxT("Channel"), wxDefaultPosition, wxDefaultSize, 0 );
    item4->Add( item5, 0, +wxALIGN_CENTER|wxALL, 5 );

    CSCSpinCtrl *item6 = new CSCSpinCtrl( parent, ID_SPINCTRL_CHANNEL, wxT("0"), wxDefaultPosition, wxSize(100,-1), 0, 0, 95, 0 );
    item4->Add( item6, 0, +wxALIGN_CENTER|wxALL, 5 );

    item0->Add( item4, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxBoxSizer *item7 = new wxBoxSizer( wxHORIZONTAL );

    wxButton *item8 = new wxButton( parent, ID_BUTTON_OK, wxT("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item7->Add( item8, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxButton *item9 = new wxButton( parent, ID_BUTTON_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item7->Add( item9, 0, +wxALIGN_CENTER|wxALL, 5 );

    item0->Add( item7, 0, +wxALIGN_CENTER|wxALL, 5 );

    if (set_sizer)
    {
        parent->SetSizer( item0 );
        if (call_fit)
            item0->SetSizeHints( parent );
    }
    
    return item0;
}

