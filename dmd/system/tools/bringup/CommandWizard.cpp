
#include <wx/sizer.h>

#include <wx/app.h>
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"

#include "CommandWizard.h"
#include "CommandWizard_wdr.h"
#include "wx/dcclient.h"
#include "wx/filedlg.h"
#include "wx/button.h"
#include "wx/dirdlg.h"
#include "wx/bmpbuttn.h"
#include "wx/palette.h"
#include "wx/frame.h"
#include "wx/dynarray.h"
#include <wx/treectrl.h>
#include "wx/arrstr.h"
#include "wx/combobox.h"
#include "wx/choice.h"
#include "wx/stream.h"
#include <wx/splitter.h>
#include "wx/msgdlg.h"
#include "memory.h"
#include "wx/valtext.h"
#include "wx/brush.h"
#include <wx/image.h>
#include "wx/textdlg.h"
#include "wx/dcmemory.h"
#include "wx/listbox.h"
#include "wx/intl.h"
#include "wx/statbmp.h"
#include "wx/gdicmn.h"
#include "wx/colour.h"
#include <wx/spinctrl.h>
#include "wx/icon.h"
#include "wx/validate.h"
#include <wx/spinbutt.h>
#include "wx/textctrl.h"
#include "wx/menuitem.h"
#include "wx/region.h"
#include "wx/toplevel.h"
#include "math.h"
#include "wx/utils.h"
#include "wx/choicdlg.h"
#include "wx/dc.h"
#include "wx/scrolbar.h"
#include "wx/object.h"
#include "wx/app.h"
#include "wx/toolbar.h"
#include <wx/notebook.h>
#include "wx/list.h"
#include "wx/cursor.h"
#include "wx/slider.h"
#include "wx/ctrlsub.h"
#include "wx/pen.h"
#include <wx/listctrl.h>
#include "wx/checklst.h"
#include "wx/stopwatch.h"
#include "wx/settings.h"
#include "wx/event.h"
#include "wx/scrolwin.h"
#include "wx/defs.h"
#include <wx/grid.h>
#include "wx/dataobj.h"
#include "wx/hash.h"
#include "wx/stattext.h"
#include "wx/radiobox.h"
#include "wx/gdiobj.h"
#include "wx/bitmap.h"
#include "wx/dialog.h"
#include "wx/dcscreen.h"
#include "wx/module.h"
#include "wx/statbox.h"
#include "wx/statusbr.h"
#include <wx/toolbar.h>
#include "wx/log.h"
#include "wx/containr.h"
#include "wx/radiobut.h"
#include "wx/sizer.h"
#include "wx/image.h"
#include "wx/layout.h"
#include "wx/font.h"
#include "wx/control.h"
#include <wx/tglbtn.h>
#include "wx/hashmap.h"
#include "string.h"
#include "wx/cmndata.h"
#include <wx/statline.h>
#include "wx/dcprint.h"
#include "wx/checkbox.h"
#include "wx/gauge.h"
#include "RegisterMap.h"

#define max(a,b)    (((a) > (b)) ? (a) : (b))

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCCommandWizard, wxDialog)
  EVT_BUTTON( ID_BUTTON_OK, CSCCommandWizard::OnOK)
  EVT_BUTTON( ID_BUTTON_CANCEL, CSCCommandWizard::OnCancel)
  EVT_BUTTON( ID_BUTTON_APPLY, CSCCommandWizard::OnApply)
  EVT_BUTTON( ID_BUTTON_APPEND, CSCCommandWizard::OnAppend)
  EVT_BUTTON( ID_BUTTON_DEFAULT, CSCCommandWizard::OnSetDefaults)

  EVT_UPDATE_UI(ID_BUTTON_APPLY, CSCCommandWizard::OnUpdateApply)
  EVT_UPDATE_UI(ID_BUTTON_APPEND, CSCCommandWizard::OnUpdateApply)    
  //EVT_UPDATE_UI(ID_BUTTON_OK, CSCCommandWizard::OnUpdateApply)    

  EVT_COMBOBOX(ID_COMBO_COMMAND, CSCCommandWizard::OnCommandCombo)
  EVT_COMBOBOX(ID_COMBO_SECTION, CSCCommandWizard::OnSectionCombo)
  EVT_LISTBOX (ID_LISTBOX_REGNAME, CSCCommandWizard::OnRegNameLst) 

  EVT_RADIOBOX(ID_RADIOBOX_TESTCOND, CSCCommandWizard::OnTestConditions)
  EVT_RADIOBOX(ID_RADIOBOX_RADIX, CSCCommandWizard::OnRadix)

  EVT_CHECKBOX(ID_CHECKBOX_ADDRESS, CSCCommandWizard::OnFuncAddrDefault )
  EVT_CHECKBOX(ID_CHECKBOX_DATA, CSCCommandWizard::OnFuncDataDefault )  
  EVT_TEXT(ID_TEXTCTRL_REGNAME, CSCCommandWizard::OnRegNameText)
  
  EVT_COMBOBOX( ID_COMBO_ADDRESS, CSCCommandWizard::OnComboAddrOper)
  EVT_COMBOBOX( ID_COMBO_DATA, CSCCommandWizard::OnComboDataOper)

  EVT_SPINCTRL( ID_SPINCTRL_OFFSET, CSCCommandWizard::OnOffsetChanged)
  EVT_SPINCTRL( ID_SPINCTRL_CHANNEL, CSCCommandWizard::OnChannelChanged)

END_EVENT_TABLE()
 /* *INDENT-ON* */


bool
    CSCCommandWizard::m_bCommand = 1;   //command = read
int
    CSCCommandWizard::m_iSectionSel = 0;        //section = omni0
int
    CSCCommandWizard::m_iOffset;

wxString
    CSCCommandWizard::m_sOmni[2];
wxString
    CSCCommandWizard::m_sMcfpga[2];
wxString
    CSCCommandWizard::m_sIc[2];
wxString
    CSCCommandWizard::m_sBi[2];
wxString
    CSCCommandWizard::m_sAsics[2];


CSCCommandWizard::CSCCommandWizard(wxWindow * pParent,
                                   CSCDpin96RegCmd * pDpin96RegCmd,
                                   const wxString sTitle)
    :
wxDialog(pParent, -1, sTitle)
{
    m_pFrame = (CSCBringupFrame *) pParent;

    m_pDpin96RegCmd = pDpin96RegCmd;
    m_pGeneralSizer = 0;
    m_pRightSizer = 0;
    m_pRemovedSizer = 0;
    m_pExpect = 0;
    m_pChannelSizer = 0;
    m_pValueSizer = 0;
    m_pFunction = 0;
    m_pDefaults = 0;

    m_pDpin96Read = m_pDpin96RegCmd->m_pDpin96Rd;
    m_pDpin96Write = m_pDpin96RegCmd->m_pDpin96Wr;

    SetTitle(sTitle);
    m_bRegNameSelected = false;

    panelWrite = NULL;
    panelRead = NULL;

#ifndef BU_WXWIN_2_8  
    bFirstWrite = true;
    bFirstRead = true;
#endif

    LoadState();                //7.10.04 aAA

    if (m_bReadMode) {
        SetPreviousRead();
        SetPreviousWriteToTemp();
    } else {
        SetPreviousReadToTemp();
        SetPreviousWrite();
    }
}


CSCCommandWizard::~CSCCommandWizard()
{

}

void
CSCCommandWizard::SetInitialSettings()
{
    m_pCmbCommand = (wxComboBox *) FindWindow(ID_COMBO_COMMAND);
    wxASSERT(m_pCmbCommand);

    m_pCmbSections = (wxComboBox *) FindWindow(ID_COMBO_SECTION);
    wxASSERT(m_pCmbSections);
    
    m_pLstRegName = (wxListBox *) FindWindow(ID_LISTBOX_REGNAME);
    wxASSERT(m_pLstRegName);
    wxPoint pt = m_pLstRegName->GetPosition();
    FillAllSectionRegs(pt);

    m_pTxtRegName = (wxTextCtrl *) FindWindow(ID_TEXTCTRL_REGNAME);
    wxASSERT(m_pTxtRegName);

    m_pSpOffset = (wxSpinCtrl *) FindWindow(ID_SPINCTRL_OFFSET);
    wxASSERT(m_pSpOffset);

    m_pTxtAddress = (wxStaticText *) FindWindow(ID_TEXT_ADDRESS);
    wxASSERT(m_pTxtAddress);

    m_pTxtMask = (wxStaticText *) FindWindow(ID_TEXT_MASK);
    wxASSERT(m_pTxtMask);

    m_pTxtBitfield = (wxStaticText *) FindWindow(ID_TEXT_BITFIELD);
    wxASSERT(m_pTxtBitfield);

    if (m_bReadMode) {
        FindReadControls(panelRead);

        m_eRadix = CSCBuCommon::DATA_AUTO;
        m_eTestCond = CSCDpin96Read::DELTA;
    } else {
        FindWriteControls(panelWrite);
    }

}

void
CSCCommandWizard::FindReadControls(wxWindow* parent)
{
    m_pTestCond = (wxRadioBox *) parent->FindWindow(ID_RADIOBOX_TESTCOND);
    wxASSERT(m_pTestCond);

    m_pMin = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_MIN);
    wxASSERT(m_pMin);

    m_pMax = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_MAX);
    wxASSERT(m_pMax);

    m_pLast = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_LAST);
    wxASSERT(m_pLast);

    m_pRadix = (wxRadioBox *) parent->FindWindow(ID_RADIOBOX_RADIX);
    wxASSERT(m_pRadix);

    m_pChannel = (wxSpinCtrl *) parent->FindWindow(ID_SPINCTRL_CHANNEL);
    wxASSERT(m_pChannel);

    /*m_pMask = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_MASK_RD);
    wxASSERT(m_pMask);

    m_pCmbAddress = (wxComboBox *) parent->FindWindow(ID_COMBO_ADDRESS_RD);
    wxASSERT(m_pCmbAddress);
    m_pCmbAddress->SetSelection(0);

    m_pTCtrFuncAddress = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_FUNCADDRESS_RD);
    wxASSERT(m_pTCtrFuncAddress);

    m_pSpRepeat = (wxSpinCtrl *) parent->FindWindow(ID_SPINCTRL_REPEAT_RD);
    wxASSERT(m_pSpRepeat);

    m_pAddrDef = (wxCheckBox *) parent->FindWindow(ID_CHECKBOX_ADDRESS_RD);
    wxASSERT(m_pAddrDef);*/

    FindReadWriteControls(parent);
}

void
CSCCommandWizard::FindWriteControls(wxWindow* parent)
{
    /*m_pCmbAddress = (wxComboBox *) parent->FindWindow(ID_COMBO_ADDRESS_WR);
    wxASSERT(m_pCmbAddress);
    m_pCmbAddress->SetSelection(0);*/

    m_pCmbData = (wxComboBox *) parent->FindWindow(ID_COMBO_DATA);
    wxASSERT(m_pCmbData);
    m_pCmbData->SetSelection(0);

    m_pChannelFrom = (wxSpinCtrl *) parent->FindWindow(ID_SPINCTRL_FROM);
    wxASSERT(m_pChannelFrom);

    m_pChannelTo = (wxSpinCtrl *) parent->FindWindow(ID_SPINCTRL_TO);
    wxASSERT(m_pChannelTo);

    /*m_pTCtrFuncAddress = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_FUNCADDRESS_WR);
    wxASSERT(m_pTCtrFuncAddress);*/

    m_pTCtrFuncData = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_FUNCDATA);
    wxASSERT(m_pTCtrFuncData);

    /*m_pSpRepeat = (wxSpinCtrl *) parent->FindWindow(ID_SPINCTRL_REPEAT_WR);
    wxASSERT(m_pSpRepeat);*/

    m_pTCtrWriteData = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_WRITEDATA);
    wxASSERT(m_pTCtrWriteData);

    /*m_pMask = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_MASK_WR);
    wxASSERT(m_pMask);

    m_pAddrDef = (wxCheckBox *) parent->FindWindow(ID_CHECKBOX_ADDRESS_WR);
    wxASSERT(m_pAddrDef);*/

    m_pDataDef = (wxCheckBox *) parent->FindWindow(ID_CHECKBOX_DATA);
    wxASSERT(m_pDataDef);

    FindReadWriteControls(parent);
}

void
CSCCommandWizard::FindReadWriteControls(wxWindow* parent)
{
    m_pMask = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_MASK);
    wxASSERT(m_pMask);

    m_pCmbAddress = (wxComboBox *) parent->FindWindow(ID_COMBO_ADDRESS);

    wxASSERT(m_pCmbAddress);
    m_pCmbAddress->SetSelection(0);

    m_pTCtrFuncAddress = (wxTextCtrl *) parent->FindWindow(ID_TEXTCTRL_FUNCADDRESS);
    wxASSERT(m_pTCtrFuncAddress);

    m_pSpRepeat = (wxSpinCtrl *) parent->FindWindow(ID_SPINCTRL_REPEAT);
    wxASSERT(m_pSpRepeat);

    m_pAddrDef = (wxCheckBox *) parent->FindWindow(ID_CHECKBOX_ADDRESS);
    wxASSERT(m_pAddrDef);
}

void
CSCCommandWizard::OnOK(wxCommandEvent & event)
{
    bool bValid;

    if (m_bReadMode) {
        FillWriteInfoFromTemp();        //call first only for mask
        bValid = FillReadInfo();
    } else {
        FillReadInfoFromTemp();
        bValid = FillWriteInfo();
    }

    if (bValid) {
        SaveState();
#ifndef BU_WXWIN_2_8
		wxDialog::OnOK(event);
#else
        EndModal(wxID_OK);
#endif
    }
}
void
CSCCommandWizard::OnCancel(wxCommandEvent & event)
{
#ifndef BU_WXWIN_2_8
	wxDialog::OnCancel(event);
#else
    EndModal(wxID_CANCEL);
#endif
}

void
CSCCommandWizard::OnUpdateApply(wxUpdateUIEvent & event)
{
    event.Enable(m_iRegInd != -1);
}

void
CSCCommandWizard::OnApply(wxCommandEvent & event)
{
    bool bValid;

    if (m_bReadMode)
        bValid = FillReadInfo();
    else
        bValid = FillWriteInfo();

    if (bValid) {
        int iValidRepCount;

        m_pFrame->ApplyWizardCmd(iValidRepCount);
        if (iValidRepCount != 0) {
            wxString strMess =
                wxString::Format("For %d read command offset is negative.",
                                 iValidRepCount);
            _MessageBox(strMess);
        }
        //SaveState();
    }

}

void
CSCCommandWizard::OnAppend(wxCommandEvent & event)
{
    bool bValid;

    if (m_bReadMode)
        bValid = FillReadInfo();
    else
        bValid = FillWriteInfo();

    if (bValid) {
        int iValidRepCount;

        m_pFrame->AppendWizardCmd(iValidRepCount);
        if (iValidRepCount != 0) {
            wxString strMess =
                wxString::Format("For %d read command offset is negative.",
                                 iValidRepCount);
            _MessageBox(strMess);
        }
        //SaveState();
    }
}
void
CSCCommandWizard::OnSetDefaults(wxCommandEvent & event)
{
    if (m_bReadMode) {
        SetDefaultsRead();
    } else {
        SetDefaultsWrite();
    }
}

void
CSCCommandWizard::SetDefaultsRead()
{
    m_pRadix->SetStringSelection("Def");
    m_eRadix = CSCBuCommon::DATA_AUTO;
    m_pTestCond->SetStringSelection("Delta");
    m_eTestCond = CSCDpin96Read::DELTA;
    m_pMask->SetValue("0xFFFFFFFF");
    m_pMax->SetValue("0");
    m_pMax->Enable(false);
    m_pMin->SetValue("0");
    m_pMin->Enable(false);
    m_pChannel->SetValue(0);
    SetLast();

    m_pSpRepeat->SetValue(0);
    wxCommandEvent ev;

    m_pAddrDef->SetValue(true);
    m_pCmbAddress->SetSelection(1);
    m_pTCtrFuncAddress->SetValue("1");
    OnFuncAddrDefault(ev);
}

void
CSCCommandWizard::SetDefaultsWrite()
{
    m_pTCtrWriteData->SetValue("0");
    m_pMask->SetValue("0xFFFFFFFF");
    m_pSpRepeat->SetValue(0);
    m_pChannelFrom->SetValue(0);
    m_pChannelTo->SetValue(0);

    wxCommandEvent ev;

    m_pAddrDef->SetValue(true);
    m_pCmbAddress->SetSelection(1);
    m_pTCtrFuncAddress->SetValue("1");
    OnFuncAddrDefault(ev);

    m_pDataDef->SetValue(true);
    m_pCmbData->SetSelection(0);
    m_pTCtrFuncData->SetValue("0");
    OnFuncDataDefault(ev);
}

void
CSCCommandWizard::SetPreviousRead()
{
    //common?????????
    /*
     * m_iRegInd = m_pDpin96Read->GetRegIndex();
     * if(m_iRegInd != -1)
     * m_pLstRegName->SetSelection(m_iRegInd); */

    //channel
    unsigned int iField = m_pDpin96Read->GetChannel();
    wxString sField;

    sField = wxString::Format("%u", iField);
    m_pChannel->SetValue(sField);

    bool bIsChanReg = CSCRegisterMap::RegChannel(m_iRegInd);

    m_pChannel->Enable(bIsChanReg);

    //Radix
    m_eRadix = m_pDpin96Read->GetRadix();
    m_pRadix->SetStringSelection(GetRadixString());

    //Last
    SetLast();

    //TestConditions

    m_eTestCond = m_pDpin96Read->GetTestCmd();
    EnableTestConditions();
    m_pTestCond->SetStringSelection(GetTestConditionString());

    //Mask
    iField = m_pDpin96RegCmd->GetMask();
    sField = CSCBuCommon::Uint2Str(iField, CSCBuCommon::DATA_HEX);
    m_pMask->SetValue(sField);
    m_pMask->Enable(!m_bBitfield);

    //Min & Max
    m_pMin->SetValue(m_pDpin96Read->GetExpectMinStr());
    m_pMax->SetValue(m_pDpin96Read->GetExpectMaxStr());
//  m_pMin->SetValue( CSCBuCommon::Uint2Str(m_pDpin96Read->GetExpectMin(), m_eRadix));
//  m_pMax->SetValue( CSCBuCommon::Uint2Str(m_pDpin96Read->GetExpectMax(), m_eRadix));

    //Function  
    CSCDpin96RegCmd::EFunction eFunc = m_pDpin96RegCmd->GetAddrFunc();
    m_pCmbAddress->SetSelection(eFunc + 1);     //?! 

    iField = m_pDpin96RegCmd->GetAddrFuncArg();
    sField = wxString::Format("%u", iField);
    m_pTCtrFuncAddress->SetValue(sField);

    m_bAddrDef = (eFunc == CSCDpin96RegCmd::INCREMENT && iField == 1);
    m_pAddrDef->SetValue(m_bAddrDef);

    EnableReadDefaults();

    //Repeat
    iField = m_pDpin96RegCmd->GetRepeat();
    m_pSpRepeat->SetValue(iField);

}

void
CSCCommandWizard::SetPreviousWrite()
{
    /* //common
     * m_iRegInd = m_pDpin96Read->GetRegIndex();
     * if(m_iRegInd != -1)
     * m_pLstRegName->SetSelection(m_iRegInd); */


    //channel from & to
    unsigned int iField = m_pDpin96Write->GetChannelFrom();
    wxString sField;

    sField = wxString::Format("%u", iField);
    m_pChannelFrom->SetValue(sField);

    iField = m_pDpin96Write->GetChannelTo();
    sField = wxString::Format("%u", iField);
    m_pChannelTo->SetValue(sField);

    bool bIsChanReg = CSCRegisterMap::RegChannel(m_iRegInd);

    m_pChannelFrom->Enable(bIsChanReg);
    m_pChannelTo->Enable(bIsChanReg);

    //Function  
    CSCDpin96RegCmd::EFunction eFunc = m_pDpin96RegCmd->GetAddrFunc();
    m_pCmbAddress->SetSelection(eFunc + 1);     //?! 

    iField = m_pDpin96RegCmd->GetAddrFuncArg();
    sField = wxString::Format("%u", iField);
    m_pTCtrFuncAddress->SetValue(sField);

    m_bAddrDef = (eFunc == CSCDpin96RegCmd::INCREMENT && iField == 1);
    m_pAddrDef->SetValue(m_bAddrDef);

    eFunc = m_pDpin96Write->GetDataFunc();
    m_pCmbData->SetSelection(eFunc + 1);        //?! 

    iField = m_pDpin96Write->GetDataFuncArg();
    sField = wxString::Format("%u", iField);
    m_pTCtrFuncData->SetValue(sField);

    m_bDataDef = (eFunc == CSCDpin96RegCmd::UNCHANGED);
    m_pDataDef->SetValue(m_bDataDef);

    EnableWriteDefaults();

    //Mask
//  iField = m_pDpin96Write->GetMask();
    iField = m_pDpin96RegCmd->GetMask();
    sField = CSCBuCommon::Uint2Str(iField, CSCBuCommon::DATA_HEX);
    m_pMask->SetValue(sField);
    m_pMask->Enable(!m_bBitfield);

    //Repeat

    iField = m_pDpin96RegCmd->GetRepeat();
    m_pSpRepeat->SetValue(iField);

    //Data
    m_pTCtrWriteData->SetValue(m_pDpin96Write->GetStrData());
}

void
CSCCommandWizard::SetPreviousReadToTemp()
{
    //channel
    m_iChannel = m_pDpin96Read->GetChannel();

    //Radix
    m_eRadix = m_pDpin96Read->GetRadix();
    m_sRadix = GetRadixString();

    //TestConditions
    m_eTestCond = m_pDpin96Read->GetTestCmd();
    m_sTestConditions = GetTestConditionString();

    //Mask  
    m_sMask =
        CSCBuCommon::Uint2Str(m_pDpin96RegCmd->GetMask(),
                              CSCBuCommon::DATA_HEX);

    //Min & Max  
    m_sMin = m_pDpin96Read->GetExpectMinStr();
    m_sMax = m_pDpin96Read->GetExpectMaxStr();

    //m_sMin = CSCBuCommon::Uint2Str(m_pDpin96Read->GetExpectMin(), m_eRadix);
    //m_sMax = CSCBuCommon::Uint2Str(m_pDpin96Read->GetExpectMax(), m_eRadix);

    //Function  
    CSCDpin96RegCmd::EFunction eFunc = m_pDpin96RegCmd->GetAddrFunc();
    m_iAddressOp = eFunc + 1;   //?! 

    int iField = m_pDpin96RegCmd->GetAddrFuncArg();

    m_sFuncAddress = wxString::Format("%u", iField);

    m_bAddrDef = (eFunc == CSCDpin96RegCmd::INCREMENT && iField == 1);
}

void
CSCCommandWizard::SetPreviousWriteToTemp()
{
    //channel from & to
    m_iChannelFrom = m_pDpin96Write->GetChannelFrom();
    m_iChannelTo = m_pDpin96Write->GetChannelTo();

    //Function  
    CSCDpin96RegCmd::EFunction eFunc = m_pDpin96RegCmd->GetAddrFunc();
    m_iAddressOp = eFunc + 1;   //?! 

    int iField = m_pDpin96RegCmd->GetAddrFuncArg();

    m_sFuncAddress = wxString::Format("%u", iField);

    m_bAddrDef = (eFunc == CSCDpin96RegCmd::INCREMENT && iField == 1);

    eFunc = m_pDpin96Write->GetDataFunc();
    m_iDataOp = eFunc + 1;      //?! 

    iField = m_pDpin96Write->GetDataFuncArg();
    m_sFuncData = wxString::Format("%u", iField);

    m_bDataDef = (eFunc == CSCDpin96RegCmd::UNCHANGED);

    //Mask
    iField = m_pDpin96RegCmd->GetMask();
    m_sMask = CSCBuCommon::Uint2Str(iField, CSCBuCommon::DATA_HEX);

    //Repeat
    m_iRepeat = m_pDpin96RegCmd->GetRepeat();

    //Data
    m_sWriteData = m_pDpin96Write->GetStrData();
}

void
CSCCommandWizard::SaveReadToTemp()
{
    m_iChannel = m_pChannel->GetValue();
    m_sRadix = m_pRadix->GetStringSelection();
    m_sTestConditions = m_pTestCond->GetStringSelection();
    m_sMask = m_pMask->GetValue();
    m_sMin = m_pMin->GetValue();
    m_sMax = m_pMax->GetValue();

    m_iRepeat = m_pSpRepeat->GetValue();
    m_iAddressOp = m_pCmbAddress->GetSelection();
    m_sFuncAddress = m_pTCtrFuncAddress->GetValue();
    m_bAddrDef = m_pAddrDef->GetValue();
}

void
CSCCommandWizard::LoadReadFromTemp()
{
    m_pChannel->SetValue(m_iChannel);
    m_pRadix->SetStringSelection(m_sRadix);
    m_pTestCond->SetStringSelection(m_sTestConditions);

    m_pMask->SetValue(m_sMask);
    m_pMin->SetValue(m_sMin);
    m_pMax->SetValue(m_sMax);
    EnableTestConditions();

    if (m_iRegInd != -1) {
        SetLast();
        bool bIsChanReg = CSCRegisterMap::RegChannel(m_iRegInd);

        m_pChannel->Enable(bIsChanReg);
    }

    m_pMask->Enable(!m_bBitfield);

    m_pSpRepeat->SetValue(m_iRepeat);
    m_pCmbAddress->SetSelection(m_iAddressOp);
    m_pTCtrFuncAddress->SetValue(m_sFuncAddress);
    m_pAddrDef->SetValue(m_bAddrDef);
    EnableReadDefaults();
}

void
CSCCommandWizard::SaveWriteToTemp()
{
    m_iChannelFrom = m_pChannelFrom->GetValue();
    m_iChannelTo = m_pChannelTo->GetValue();
    m_iAddressOp = m_pCmbAddress->GetSelection();
    m_iDataOp = m_pCmbData->GetSelection();
    m_sFuncAddress = m_pTCtrFuncAddress->GetValue();
    m_sFuncData = m_pTCtrFuncData->GetValue();
    m_sMask = m_pMask->GetValue();
    m_iRepeat = m_pSpRepeat->GetValue();
    m_sWriteData = m_pTCtrWriteData->GetValue();
    m_bAddrDef = m_pAddrDef->GetValue();
    m_bDataDef = m_pDataDef->GetValue();
}

void
CSCCommandWizard::LoadWriteFromTemp()
{
    m_pChannelFrom->SetValue(m_iChannelFrom);
    m_pChannelTo->SetValue(m_iChannelTo);
    m_pCmbAddress->SetSelection(m_iAddressOp);
    m_pCmbData->SetSelection(m_iDataOp);
    m_pTCtrFuncAddress->SetValue(m_sFuncAddress);
    m_pTCtrFuncData->SetValue(m_sFuncData);
    m_pMask->SetValue(m_sMask);
    m_pSpRepeat->SetValue(m_iRepeat);
    m_pTCtrWriteData->SetValue(m_sWriteData);
    m_pAddrDef->SetValue(m_bAddrDef);
    m_pDataDef->SetValue(m_bDataDef);
    EnableWriteDefaults();

    if (m_iRegInd != -1) {
        bool bIsChanReg = CSCRegisterMap::RegChannel(m_iRegInd);

        m_pChannelFrom->Enable(bIsChanReg);
        m_pChannelTo->Enable(bIsChanReg);
    }

    m_pMask->Enable(!m_bBitfield);
}

void
CSCCommandWizard::OnCommandCombo(wxCommandEvent & event)
{
    SaveReg();

    wxString sSel = m_pCmbCommand->GetString(m_pCmbCommand->GetSelection());

    if (sSel == "write")
        EnableWritePart();
    else if (sSel == "read")
        EnableReadPart();

    FillRegName();

    event.Skip();

}

void
CSCCommandWizard::EnableWritePart(bool bEnable)
{
    if (!m_bReadMode)
        return;


    //wxASSERT(m_pRemovedSizer);

///////////////////remove read part///////////////////
    SaveReadToTemp();
    HideReadContr();
    

///////////////////add write part///////////////////

    ShowWriteMode();

    m_bReadMode = false;
    //FindReadWriteControls(panelWrite);//FindWriteControls(panelWrite);

    if (m_pDpin96Write == 0) {
        //never enter into this block
        m_pDpin96Write = m_pDpin96RegCmd->m_pDpin96Wr;
        SetPreviousWrite();
    } else {
        LoadWriteFromTemp();
    }

}

void
CSCCommandWizard::HideReadContr()
{
  wxASSERT(panelRead);
  panelRead->Hide();
  m_pRightSizer->Detach(panelRead);
}


void
CSCCommandWizard::CreateReadWritePanels()
{
  panelRead = new wxPanel(this, -1, wxPoint(230, 55), wxSize(264, 420),wxTAB_TRAVERSAL);  
  m_pRemovedSizer = ReadPart(panelRead, 0, 0);
  panelRead->SetSizer( m_pRemovedSizer );    
  
#ifndef BU_WXWIN_2_8  
  wxSize size_rd = GetMinWindowSize( m_pRemovedSizer, panelRead );
#else
  wxSize size_rd = m_pRemovedSizer->Fit( panelRead );
#endif
  
  
  ///////////////////////////////////////////
  panelWrite = new wxPanel(this, -1, wxPoint(230, 55), wxSize(264, 420), wxTAB_TRAVERSAL);  
  m_pRemovedSizer = WritePart(panelWrite, 0, 0);   
  panelWrite->SetSizer( m_pRemovedSizer );
#ifndef BU_WXWIN_2_8      
  wxSize size_wr = GetMinWindowSize( m_pRemovedSizer, panelWrite );
#else
  wxSize size_wr = m_pRemovedSizer->Fit( panelWrite );
#endif
  
  
  max_size.x = max(size_rd.x, size_wr.x);
  max_size.y = max(size_rd.y, size_wr.y);
  
  panelRead->SetSizeHints( max_size.x,
    max_size.y,
    panelWrite->GetMaxWidth(),
    panelWrite->GetMaxHeight() );
  
  panelWrite->SetSizeHints( max_size.x,
    max_size.y,
    panelWrite->GetMaxWidth(),
    panelWrite->GetMaxHeight() );
  
#ifdef BU_WXWIN_2_8  
  panelWrite->SetSize( max_size );
  panelRead->SetSize( max_size );
#endif
  
  panelRead->Hide();
  panelWrite->Hide();
  
  FindReadControls(panelRead);
  FindWriteControls(panelWrite);
       
}

#ifndef BU_WXWIN_2_8 
wxSize 
CSCCommandWizard::GetMinWindowSize( wxSizer* sizer, wxWindow *window )
{
    wxSize minSize( sizer->GetMinSize() );
    wxSize size( window->GetSize() );
    wxSize client_size( window->GetClientSize() );
    return wxSize( minSize.x+size.x-client_size.x,
                   minSize.y+size.y-client_size.y );
}
#endif

void
CSCCommandWizard::ShowWriteMode()
{
#ifndef BU_WXWIN_2_8  

  if(bFirstWrite)
  {
    bFirstWrite = false;        
   
    panelWrite->SetSize( max_size );//m_pRemovedSizerWr->SetSizeHints(panelWrite);          
  }
  else
  {  
    FindReadWriteControls(panelWrite);
  }
  panelWrite->Show();

#else
  panelWrite->Show();  
  FindReadWriteControls(panelWrite);
#endif
  
  m_pRightSizer->Prepend( panelWrite, 0,+wxEXPAND | wxALIGN_CENTER_VERTICAL, 0);
  
  
  m_pRightSizer->Layout();
  
}
void
CSCCommandWizard::ShowReadMode()
{
#ifndef BU_WXWIN_2_8  

  if(bFirstRead)
  {
    bFirstRead = false;
       
    panelRead->SetSize( max_size );//m_pRemovedSizerRd->SetSizeHints(panelRead);       
  }
  else
  {    
    FindReadWriteControls(panelRead);
  }
  panelRead->Show();

#else
  panelRead->Show();
  FindReadWriteControls(panelRead);
#endif
  
  m_pRightSizer->Prepend( panelRead, 0, +wxGROW | wxALIGN_CENTER_VERTICAL, 0);
   
  m_pRightSizer->Layout(); 
    
}


void
CSCCommandWizard::EnableReadPart(bool bEnable)
{
    if (m_bReadMode)            //thereis no write part yet
        return;

    ///////////////////remove write part///////////////////
    SaveWriteToTemp();
    HideWriteContr();

///////////////////add read part///////////////////

    ShowReadMode();    

    m_bReadMode = true;

    if (m_pDpin96Read == 0) {
        m_pDpin96Read = m_pDpin96RegCmd->m_pDpin96Rd;
        SetPreviousRead();
    } else {
        LoadReadFromTemp();
    }
}

void
CSCCommandWizard::HideWriteContr()
{
  wxASSERT(panelWrite);
  panelWrite->Hide();
  m_pRightSizer->Detach(panelWrite);
}


void
CSCCommandWizard::FillSection()
{
    m_pCmbSections->Clear();

    ECommand eCmd = m_bReadMode ? Cmd_Read : Cmd_Write;

    Sections(eCmd);

    if (m_pCmbSections->GetCount() > 0)
        m_pCmbSections->SetSelection(0);
}

void
CSCCommandWizard::FillRegName()
{
    int iSelSec = m_iCurrSect;  //m_pCmbSections->GetSelection();
    int chipIndex = CSCRegisterMap::SectionChipIndex(iSelSec);

    CSCInstDpin96::ChipIdChnlRange(iSelSec, m_iFrom, m_iTo);
    if (m_bReadMode) {
        m_pChannel->SetRange(m_iFrom, m_iTo);
    } else {
        m_pChannelFrom->SetRange(m_iFrom, m_iTo);
        m_pChannelTo->SetRange(m_iFrom, m_iTo);
    }                           //29.06.04


    ECommand eCmd = m_bReadMode ? Cmd_Read : Cmd_Write;

    SectionRegs2(chipIndex, eCmd);

    wxASSERT(m_pLstRegName->GetCount() > 0);
    SetRegsSel(iSelSec);                          
}

int 
CSCCommandWizard::GetSectionInd(int iSection)
{
  int iSecTp = -1;
  switch( iSection ){
  case CSCInstDpin96::OMNI: iSecTp = 0; break;
  case CSCInstDpin96::MCFPGA: iSecTp = 1;break;
  case CSCInstDpin96::IC:iSecTp = 2;break;
  case CSCInstDpin96::BI:iSecTp = 3;break;
  case CSCInstDpin96::ASICS: iSecTp = 4;break;
  default:assert(iSecTp!=-1);
  }
  return iSecTp;
}


void
CSCCommandWizard::SectionRegs2(int iSection, ECommand eCmd)
{    
  int iSecTp = GetSectionInd(iSection);
  if(m_pLstRegName == m_pArLstRegName[iSecTp][eCmd])
    return;

//  wxPoint pt = m_pLstRegName->GetPosition();
        
#ifndef BU_WXWIN_2_8
		wxWindow* pListB = ((wxSizerItem*)m_pRegNameSizer->GetChildren()[0])->GetWindow();
#else
  wxWindow* pListB = m_pRegNameSizer->GetItem((size_t)0)->GetWindow();
#endif

  pListB->Hide();
  m_pRegNameSizer->Remove(0);

  m_pLstRegName = m_pArLstRegName[iSecTp][eCmd];
//  m_pLstRegName->Move(pt);
  m_pRegNameSizer->Add(m_pLstRegName, 1, +wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );
  
  m_pLstRegName->Show();
  m_pRegNameSizer->Layout();
}


void
CSCCommandWizard::OnSectionCombo(wxCommandEvent & event)
{
    SaveReg();
    m_iCurrSect = m_pCmbSections->GetSelection();
    FillRegName();
}

void
CSCCommandWizard::OnRegNameLst(wxCommandEvent & event)
{
    int iSel = m_pLstRegName->GetSelection();

    if (iSel < 0)               //if no reg is present
    {
        m_pSpOffset->SetValue(0);
        m_pTxtAddress->SetLabel("");
        m_pTxtMask->SetLabel("");
        m_pTxtBitfield->SetLabel("");
        m_pTxtRegName->SetValue("");
        m_iRegInd = -1;

        return;
    }

    UdpateRegInfo(iSel);
    m_bRegNameSelected = true;

    m_pTxtRegName->SetValue(m_pLstRegName->GetString(iSel));


    m_bRegNameSelected = false;

}

void
CSCCommandWizard::UdpateRegInfo(int iSel)
{
    //32_to_64_porting
    m_iRegInd = reinterpret_cast<intptr_t>(m_pLstRegName->GetClientData(iSel));

    //set register information

    unsigned int rulAddr;
    unsigned int mask;
    unsigned char lsb;
    unsigned char msb = CSCRegisterMap::RegMsb(m_iRegInd);
    unsigned char bitfield;

    CSCRegisterMap::Dpin96RegAddrMask(m_iRegInd, rulAddr, mask, lsb,
                                      bitfield);

    wxString s = "0x";

    s += wxString::Format("%X", rulAddr);

    m_pTxtAddress->SetLabel(s);

    s = "0x";
    s += wxString::Format("%X", mask);  //  s += wxString::Format("%8X", mask);
    s += "(";
    s += wxString::Format("%d", msb);
    s += ":";
    s += wxString::Format("%d", lsb);
    s += ")";

    m_pTxtMask->SetLabel(s);

    m_bBitfield = bitfield == 1;
    if (m_bBitfield) {
        s = "YES";
    } else {
        s = "NO";
    }

    m_pMask->Enable(!m_bBitfield);
    m_pTxtBitfield->SetLabel(s);

    EnableChannelForReg();
    if (m_bReadMode) {
        SetLast();
    } else
        SetOffset();

    //set offset    
    //int uSize = CSCRegisterMap::DPIN96RegSize(m_iRegInd);
    //m_pSpOffset->SetRange(0,uSize-1);

}

void
CSCCommandWizard::EnableChannelForReg()
{
    bool bIsChanReg = CSCRegisterMap::RegChannel(m_iRegInd);

    if (m_bReadMode) {
        m_pChannel->Enable(bIsChanReg);
    } else {
        m_pChannelFrom->Enable(bIsChanReg);
        m_pChannelTo->Enable(bIsChanReg);
    }
}

void
CSCCommandWizard::OnTestConditions(wxCommandEvent & event)
{
    wxString sSel = m_pTestCond->GetStringSelection();

    if (sSel == "Delta")
        m_eTestCond = CSCDpin96Read::DELTA;
    else if (sSel == "None")
        m_eTestCond = CSCDpin96Read::NONE;
    else if (sSel == "Inside")
        m_eTestCond = CSCDpin96Read::INSIDE;
    else if (sSel == "Outside")
        m_eTestCond = CSCDpin96Read::OUTSIDE;
    else if (sSel == "Match")
        m_eTestCond = CSCDpin96Read::MATCH;
    else if (sSel == "Not match")
        m_eTestCond = CSCDpin96Read::NO_MATCH;
#if defined(COLOR_PREVIOUS_MODE)
    else if (sSel == "Previous")
        m_eTestCond = CSCDpin96Read::PREVIOUS;
#endif //COLOR_PREVIOUS_MODE

    EnableTestConditions();
}

void
CSCCommandWizard::EnableTestConditions()
{
    switch (m_eTestCond) {
     case CSCDpin96Read::DELTA:
     case CSCDpin96Read::NONE:
#if defined(COLOR_PREVIOUS_MODE)
     case CSCDpin96Read::PREVIOUS:
#endif
         m_pMin->Disable();
         m_pMax->Disable();
         break;
     case CSCDpin96Read::INSIDE:
     case CSCDpin96Read::OUTSIDE:
         m_pMin->Enable();
         m_pMax->Enable();
         break;
     case CSCDpin96Read::MATCH:
     case CSCDpin96Read::NO_MATCH:
         m_pMin->Enable();
         m_pMax->Disable();
         break;
     default:

         break;
    }
}

wxString
CSCCommandWizard::GetTestConditionString()
{
    switch (m_eTestCond) {
     case CSCDpin96Read::DELTA:
         return "Delta";
     case CSCDpin96Read::NONE:
         return "None";
     case CSCDpin96Read::INSIDE:
         return "Inside";
     case CSCDpin96Read::OUTSIDE:
         return "Outside";
     case CSCDpin96Read::MATCH:
         return "Match";
     case CSCDpin96Read::NO_MATCH:
         return "Not match";
#if defined(COLOR_PREVIOUS_MODE)
     case CSCDpin96Read::PREVIOUS:
         return "Previous";
#endif
     default:
         return "";
    }
}

void
CSCCommandWizard::OnRadix(wxCommandEvent & event)
{
    wxString sSel = m_pRadix->GetStringSelection();

    if (sSel == "Def") {
        m_eRadix = CSCBuCommon::DATA_AUTO;
    } else if (sSel == "Bin") {
        m_eRadix = CSCBuCommon::DATA_BIN;
    } else if (sSel == "Oct") {
        m_eRadix = CSCBuCommon::DATA_OCT;
    } else if (sSel == "Dec") {
        m_eRadix = CSCBuCommon::DATA_DEC;
    } else if (sSel == "Hex") {
        m_eRadix = CSCBuCommon::DATA_HEX;
    };
    SetLast();
}

unsigned int

CSCCommandWizard::SetOffset()
{
    if (m_iRegInd == -1)
        return 0;

    unsigned int uiOffset = m_pSpOffset->GetValue();
    unsigned int uiSize = CSCRegisterMap::DPIN96RegSize(m_iRegInd);

    m_pSpOffset->Enable(uiSize != 1);

    if (uiOffset >= uiSize) {
        uiOffset = uiSize - 1;
        m_pSpOffset->SetValue(uiOffset);
    }

    return uiOffset;
}

void
CSCCommandWizard::SetLast()
{
    if (m_iRegInd == -1)
        return;

    unsigned int uiOffset = SetOffset();

    unsigned int uiChannel = ~0U;
    bool bIsChanReg = CSCRegisterMap::RegChannel(m_iRegInd);


    uiChannel = m_pChannel->GetValue();
    //if(uiChannel>=m_iSecChnlCount)
    //  uiChannel=m_iSecChnlCount-1;

    if ((int) uiChannel > m_iTo)        //bs
        uiChannel = m_iTo;
    if ((int) uiChannel < m_iFrom)      //bs
        uiChannel = m_iFrom;

    uiChannel = bIsChanReg ? uiChannel : ~0U;

    m_sLast =
        m_pDpin96RegCmd->GetRegLastData(m_pCmbSections->GetSelection(),

                                        m_iRegInd, uiOffset, uiChannel,
                                        m_eRadix);
    m_pLast->SetValue(m_sLast);
}

wxString
CSCCommandWizard::GetRadixString()
{
    switch (m_eRadix) {
     case CSCBuCommon::DATA_AUTO:
         return "Def";
     case CSCBuCommon::DATA_BIN:
         return "Bin";
     case CSCBuCommon::DATA_OCT:
         return "Oct";
     case CSCBuCommon::DATA_DEC:
         return "Dec";
     case CSCBuCommon::DATA_HEX:
         return "Hex";
     default:
         return "";
    }
}

bool
CSCCommandWizard::FillReadInfo()
{
    CSCDpin96RegCmd::ECommand eComm = CSCDpin96RegCmd::READ_CMD;
    m_pDpin96RegCmd->SetCommand(eComm);

    m_pDpin96RegCmd->SetSectionIndex(m_pCmbSections->GetSelection());
    m_pDpin96RegCmd->SetRegIndex(m_iRegInd);

    //offset
    if (m_iRegInd != -1) {
        unsigned int uiSize = CSCRegisterMap::DPIN96RegSize(m_iRegInd);
        unsigned int uiOffset = m_pSpOffset->GetValue();

        if (uiOffset >= uiSize) {
            uiOffset = uiSize - 1;
            m_pSpOffset->SetValue(uiOffset);
        }
        m_pDpin96RegCmd->SetOffset(uiOffset);
    }
    //channel
    unsigned int iChannel;

    iChannel = m_pChannel->GetValue();
    //if( iChannel >= m_iSecChnlCount)
    // iChannel = m_iSecChnlCount-1;
    if ((int) iChannel > m_iTo) //bs
        iChannel = m_iTo;
    if ((int) iChannel < m_iFrom)       //bs
        iChannel = m_iFrom;

    m_pChannel->SetValue(iChannel);
    m_pDpin96Read->SetChannel(iChannel);

#ifdef __WXMSW__
//Last
    SetLast();                  //in linux OnChannelChanged event generated from previous 2 lines
#endif //__WXMSW__

    //radix
    m_pDpin96Read->SetRadix(m_eRadix);

    //test conditions
    m_pDpin96Read->SetTestCmd(m_eTestCond);

    //mask
    unsigned int uiField = 0;
    wxString sField = m_pMask->GetValue();
    bool bValid = CSCBuCommon::Str2Uint(uiField, sField.c_str());

    if (bValid && CSCBuCommon::CheckMask(uiField)) {
        m_pDpin96RegCmd->SetMask(uiField);
    } else {
        _MessageBox("Mask field is incorrect"); //::
        m_pMask->SetFocus();
        return false;
    }

    //max
    sField = m_pMax->GetValue();
    bValid = CSCBuCommon::Str2Uint(uiField, sField.c_str());
    if (bValid) {
        //m_pDpin96Read->SetExpectMax(uiField);      
        m_pDpin96Read->SetExpectMaxStr(sField);
    } else {
        _MessageBox("Max field is incorrect");  //::
        m_pMax->SetFocus();
        return false;
    }


    //min
    sField = m_pMin->GetValue();
    bValid = CSCBuCommon::Str2Uint(uiField, sField.c_str());
    if (bValid) {
        //m_pDpin96Read->SetExpectMin(uiField);      
        m_pDpin96Read->SetExpectMinStr(sField);
    } else {
        _MessageBox("Min field is incorrect");  //wx
        m_pMin->SetFocus();
        return false;
    }

    //function
    CSCDpin96RegCmd::EFunction eFunc;
    unsigned int iArg;

    if (m_pAddrDef->IsChecked()) {
        eFunc = CSCDpin96RegCmd::INCREMENT;
        iArg = 1;
    } else {
        eFunc =
            (CSCDpin96RegCmd::EFunction) (m_pCmbAddress->GetSelection() - 1);
        wxString sArg = m_pTCtrFuncAddress->GetValue();

        sscanf(sArg.c_str(), "%u", &iArg);
    }

    m_pDpin96RegCmd->SetAddrFunc(eFunc);
    m_pDpin96RegCmd->SetAddrFuncArg(iArg);

    //repeat
    iArg = m_pSpRepeat->GetValue();
    m_pDpin96RegCmd->SetRepeat(iArg);


    return true;
}

bool
CSCCommandWizard::FillWriteInfo()
{
    CSCDpin96RegCmd::ECommand eComm = CSCDpin96RegCmd::WRITE_CMD;
    m_pDpin96RegCmd->SetCommand(eComm);

    m_pDpin96RegCmd->SetSectionIndex(m_pCmbSections->GetSelection());
    m_pDpin96RegCmd->SetRegIndex(m_iRegInd);

    //offset
    if (m_iRegInd != -1) {
        unsigned int uiOffset = m_pSpOffset->GetValue();
        unsigned int uiSize = CSCRegisterMap::DPIN96RegSize(m_iRegInd);

        if (uiOffset >= uiSize) {
            uiOffset = uiSize - 1;
            m_pSpOffset->SetValue(uiOffset);
        }
        m_pDpin96RegCmd->SetOffset(uiOffset);
    }
//channel from
    unsigned int iChannel;

    iChannel = m_pChannelFrom->GetValue();
    //if( iChannel >= m_iSecChnlCount)
    //iChannel = m_iSecChnlCount-1;
    if ((int) iChannel > m_iTo) //bs
        iChannel = m_iTo;
    if ((int) iChannel < m_iFrom)       //bs
        iChannel = m_iFrom;

    m_pChannelFrom->SetValue(iChannel);
    m_pDpin96Write->SetChannelFrom(iChannel);

//channel to
    iChannel = m_pChannelTo->GetValue();
    //if( iChannel >= m_iSecChnlCount)
//    iChannel = m_iSecChnlCount-1;
    if ((int) iChannel > m_iTo) //bs
        iChannel = m_iTo;
    if ((int) iChannel < m_iFrom)       //bs
        iChannel = m_iFrom;

    m_pChannelTo->SetValue(iChannel);
    m_pDpin96Write->SetChannelTo(iChannel);

//function


    CSCDpin96RegCmd::EFunction eFunc;
    unsigned int iArg;

    if (m_pAddrDef->IsChecked()) {
        eFunc = CSCDpin96RegCmd::INCREMENT;
        iArg = 1;
    } else {
        eFunc =
            (CSCDpin96RegCmd::EFunction) (m_pCmbAddress->GetSelection() - 1);
        wxString sArg = m_pTCtrFuncAddress->GetValue();

        sscanf(sArg.c_str(), "%u", &iArg);
    }

    m_pDpin96RegCmd->SetAddrFunc(eFunc);
    m_pDpin96RegCmd->SetAddrFuncArg(iArg);

    if (m_pDataDef->IsChecked()) {
        eFunc = CSCDpin96RegCmd::UNCHANGED;
        iArg = 0;
    } else {
        eFunc = (CSCDpin96RegCmd::EFunction) (m_pCmbData->GetSelection() - 1);
        wxString sArg = m_pTCtrFuncData->GetValue();

        sscanf(sArg.c_str(), "%u", &iArg);
    }

    m_pDpin96Write->SetDataFunc(eFunc);
    m_pDpin96Write->SetDataFuncArg(iArg);

//repeat
    iArg = m_pSpRepeat->GetValue();
    m_pDpin96RegCmd->SetRepeat(iArg);

//data
    unsigned int uiField = 0;
    wxString sField = m_pTCtrWriteData->GetValue();
    bool bValid = CSCBuCommon::Str2Uint(uiField, sField.c_str());

    if (bValid) {
        m_pDpin96Write->SetStrData(sField);
    } else {
        _MessageBox("Data field is incorrect"); //wx
        m_pTCtrWriteData->SetFocus();
        return false;
    }

//mask
    sField = m_pMask->GetValue();
    bValid = CSCBuCommon::Str2Uint(uiField, sField.c_str());
    if (bValid && CSCBuCommon::CheckMask(uiField)) {
        m_pDpin96RegCmd->SetMask(uiField);
    } else {
        _MessageBox("Mask field is incorrect"); //wx
        m_pMask->SetFocus();
        return false;
    }

    return true;
}


void
CSCCommandWizard::FillReadInfoFromTemp()
{
    m_pDpin96Read->SetChannel(m_iChannel);

    m_pDpin96Read->SetRadix(m_eRadix);

    m_pDpin96Read->SetTestCmd(m_eTestCond);

    unsigned int uiField = 0;
    wxString sField = m_sMask;

    if (CSCBuCommon::Str2Uint(uiField, sField.c_str())) {
        m_pDpin96RegCmd->SetMask(uiField);
    }
    //min  

    if (CSCBuCommon::Str2Uint(uiField, m_sMin.c_str())) {
        m_pDpin96Read->SetExpectMin(uiField);
    }
    //max  
    if (CSCBuCommon::Str2Uint(uiField, m_sMax.c_str())) {
        m_pDpin96Read->SetExpectMax(uiField);
    }
    //function
    CSCDpin96RegCmd::EFunction eFunc;
    unsigned int iArg;

    if (m_bAddrDef) {
        eFunc = CSCDpin96RegCmd::INCREMENT;
        iArg = 1;
    } else {
        eFunc = (CSCDpin96RegCmd::EFunction) (m_iAddressOp - 1);
        wxString sArg = m_sFuncAddress;

        sscanf(sArg.c_str(), "%u", &iArg);
    }

    m_pDpin96RegCmd->SetAddrFunc(eFunc);
    m_pDpin96RegCmd->SetAddrFuncArg(iArg);


}

void
CSCCommandWizard::FillWriteInfoFromTemp()
{
//channel from  
    m_pDpin96Write->SetChannelFrom(m_iChannelFrom);

//channel to  
    m_pDpin96Write->SetChannelTo(m_iChannelTo);

//function
    CSCDpin96RegCmd::EFunction eFunc;
    unsigned int iArg;

    if (m_bAddrDef) {
        eFunc = CSCDpin96RegCmd::INCREMENT;
        iArg = 1;
    } else {
        eFunc = (CSCDpin96RegCmd::EFunction) (m_iAddressOp - 1);
        wxString sArg = m_sFuncAddress;

        sscanf(sArg.c_str(), "%u", &iArg);
    }

    m_pDpin96RegCmd->SetAddrFunc(eFunc);
    m_pDpin96RegCmd->SetAddrFuncArg(iArg);

    if (m_bDataDef) {
        eFunc = CSCDpin96RegCmd::UNCHANGED;
        iArg = 0;
    } else {
        eFunc = (CSCDpin96RegCmd::EFunction) (m_iDataOp - 1);
        wxString sArg = m_sFuncData;

        sscanf(sArg.c_str(), "%u", &iArg);
    }

    m_pDpin96Write->SetDataFunc(eFunc);
    m_pDpin96Write->SetDataFuncArg(iArg);

//data
    unsigned int uiField = 0;
    wxString sField = m_sWriteData;

    if (CSCBuCommon::Str2Uint(uiField, sField.c_str())) {
        m_pDpin96Write->SetStrData(sField);
    }
//mask
    unsigned int uiMask = 0;
    wxString sMask = m_sMask;

    if (CSCBuCommon::Str2Uint(uiMask, sMask.c_str()) &&
        CSCBuCommon::CheckMask(uiField)) {
        m_pDpin96RegCmd->SetMask(uiMask);
    }

//repeat  
    m_pDpin96RegCmd->SetRepeat(m_iRepeat);

}

void
CSCCommandWizard::OnFuncAddrDefault(wxCommandEvent & event)
{
    bool bIsNotChecked = !m_pAddrDef->IsChecked();

    m_pCmbAddress->Enable(bIsNotChecked);

    int iSel = m_pCmbAddress->GetSelection();

    m_pTCtrFuncAddress->Enable(bIsNotChecked && iSel != 0);
}

void
CSCCommandWizard::OnFuncDataDefault(wxCommandEvent & event)
{
    bool bIsNotChecked = !m_pDataDef->IsChecked();

    m_pCmbData->Enable(bIsNotChecked);

    int iSel = m_pCmbData->GetSelection();

    m_pTCtrFuncData->Enable(bIsNotChecked && iSel != 0);
}


void
CSCCommandWizard::EnableWriteDefaults()
{
    /* //bool bIsNotChecked = !m_bAddrDef;
     * bool bIsNotChecked = !m_pAddrDef->GetValue();
     * 
     * m_pCmbAddress->Enable(bIsNotChecked);
     * int iSel = m_pCmbAddress->GetSelection();
     * m_pTCtrFuncAddress->Enable(bIsNotChecked && iSel!=0 );
     * 
     * //bIsNotChecked = !m_bDataDef;
     * bIsNotChecked = !m_pDataDef->GetValue();
     * 
     * iSel = m_pCmbData->GetSelection();
     * m_pCmbData->Enable(bIsNotChecked);
     * m_pTCtrFuncData->Enable(bIsNotChecked && iSel!=0 ); */
    wxCommandEvent event;

    OnFuncAddrDefault(event);
    OnFuncDataDefault(event);
}

void
CSCCommandWizard::EnableReadDefaults()
{
/*//  bool bIsNotChecked = !m_bAddrDef;
  bool bIsNotChecked = !m_pAddrDef->GetValue();

  m_pCmbAddress->Enable(bIsNotChecked);
  int iSel = m_pCmbAddress->GetSelection();
  m_pTCtrFuncAddress->Enable(bIsNotChecked && iSel!=0 );  
  */
    wxCommandEvent event;

    OnFuncAddrDefault(event);
}

void
CSCCommandWizard::OnRegNameText(wxCommandEvent & event)
{
    if (m_bRegNameSelected) {
        return;
    }

    int iCount = m_pLstRegName->GetCount();

    if (iCount == 0)
        return;

    wxString sFindName = m_pTxtRegName->GetValue();

    if (sFindName.IsEmpty()) {
        m_pLstRegName->SetSelection(0);
        m_pLstRegName->SetFirstItem(0);

        m_pTxtRegName->SetFocus();
        m_pTxtRegName->SetSelection(0, 0);

        UdpateRegInfo(0);
        return;
    }

    sFindName = sFindName.MakeUpper();

    wxString sApproxName;
    wxString sCurrName;

    //int iWeight = 0;
    int iIndex = -1;

    for (int i = 0; i < iCount; i++) {
        sCurrName = m_pLstRegName->GetString(i);
        int iComp = strcmp(sCurrName.c_str(), sFindName.c_str());

        if (iComp < 0) {
            iIndex = i;
            sApproxName = sCurrName;
        } else if (iComp == 0) {
            iIndex = i;
            break;
        } else {
            if (Weight(sApproxName.c_str(), sFindName.c_str()) <=
                Weight(sCurrName.c_str(), sFindName.c_str()))
                iIndex = i;
            break;
        }
    }

    if (iIndex == -1)
        return;

    m_pLstRegName->SetSelection(iIndex);
    m_pLstRegName->SetFirstItem(iIndex);

    UdpateRegInfo(iIndex);

    long pos = m_pTxtRegName->GetInsertionPoint();

    m_pTxtRegName->SetFocus();
    m_pTxtRegName->SetSelection(pos, pos);

    event.Skip();
}

int
CSCCommandWizard::Weight(const char *pStr1, const char *pStr2)
{
    int iW = 0;

    while (*pStr1 && *pStr2 && *pStr1++ == *pStr2++)
        iW++;
    return iW;
}

void
CSCCommandWizard::OnComboAddrOper(wxCommandEvent & event)
{
    int iSel = m_pCmbAddress->GetSelection();

    m_pTCtrFuncAddress->Enable(iSel != 0);
}

void
CSCCommandWizard::OnComboDataOper(wxCommandEvent & event)

{
    int iSel = m_pCmbData->GetSelection();

    m_pTCtrFuncData->Enable(iSel != 0);
}

void
CSCCommandWizard::OffsetChanged()
{
    if (m_bReadMode) {
        SetLast();
    } else
        SetOffset();
}

#ifndef BU_WXWIN_2_8
void
CSCCommandWizard::OnOffsetChanged(wxCommandEvent & event)
#else
void
CSCCommandWizard::OnOffsetChanged(wxSpinEvent & event)
#endif
{
    OffsetChanged();

    event.Skip();
}
#ifndef BU_WXWIN_2_8
void
CSCCommandWizard::OnChannelChanged(wxCommandEvent & event)
#else
void
CSCCommandWizard::OnChannelChanged(wxSpinEvent & event)
#endif
{
    /*int iChan = m_pChannel->GetValue();
     * 
     * if( iChan >= m_iSecChnlCount)
     * m_pChannel->SetValue(m_iSecChnlCount-1); */
    SetLast();

    event.Skip();
}

#include <map>
void
CSCCommandWizard::FillAllSectionRegs(wxPoint pt)
{
  CreateListBoxes(pt);
  
  std::map < std::string, int > mpRegNamesRegAddr[CHIP_TYPES][2];
  
  for (unsigned int i = 0; i < CSCRegisterMap::m_uiNUM_RtAddress; i++) {
    SRegisterDesc *pReg = CSCRegisterMap::m_pSRegDscr + i;
    
    if (pReg->size && pReg->nBits)      
    {
      int iSecTp = GetSectionInd( pReg->section );
      
      if(!pReg->w_only)
        mpRegNamesRegAddr[iSecTp][0][pReg->name] = i; 
      if(!pReg->r_only)
        mpRegNamesRegAddr[iSecTp][1][pReg->name] = i;                     
     
    }
  }
  typedef std::map< std::string, int >::const_iterator CI;

  for (int ch_t = 0; ch_t < CHIP_TYPES; ch_t++) {
    for (int rw_m = 0; rw_m < 2; rw_m++) {      
      for (CI it = mpRegNamesRegAddr[ch_t][rw_m].begin(); it!=mpRegNamesRegAddr[ch_t][rw_m].end(); ++it){
        m_pArLstRegName[ch_t][rw_m]->Append(it->first.c_str(), reinterpret_cast<void *>(it->second));
      }
    }
  }
  
  
}

void
CSCCommandWizard::CreateListBoxes(wxPoint pt)
{
#ifdef __WXGTK__
  pt.x = 10;
  pt.y = 181; // position od listbox after showing this modal dialog
#endif

  wxWindow *parent = this;
  wxString *strs = (wxString*) NULL;

  for (int ch_t = 0; ch_t < CHIP_TYPES; ch_t++) {
    for (int rw_m = 0; rw_m < 2; rw_m++) {
      
      m_pArLstRegName[ch_t][rw_m] = new wxListBox( parent, ID_LISTBOX_REGNAME, pt, wxSize(210,340), 0, strs, wxLB_SINGLE );
      //wxSize(210,340) - is size of list box setted in CommandWizard.wdr
      m_pArLstRegName[ch_t][rw_m]->SetFont( wxFont( 9, wxROMAN, wxNORMAL, wxNORMAL ) );
      m_pArLstRegName[ch_t][rw_m]->Hide();
    }
  }
}

void
CSCCommandWizard::Sections(ECommand eCmd)
{
    if (m_pCmbSections == NULL)
        return;

    for (int i = 0; i < CSCRegisterMap::m_nSectionNames; i++) {
        int iInd = CSCRegisterMap::m_pSectionNames[i].iIndex;

        if (eCmd == Cmd_Read
            && CSCRegisterMap::m_pChipTypes[iInd].nRegs !=
            CSCRegisterMap::m_pChipTypes[iInd].wo_regs || eCmd == Cmd_Write
            && CSCRegisterMap::m_pChipTypes[iInd].nRegs !=
            CSCRegisterMap::m_pChipTypes[iInd].ro_regs) {
            m_pCmbSections->Append(CSCRegisterMap::m_pSectionNames[i].
                                   sectionName);
        }
    }
}


void
CSCCommandWizard::SaveState()
{
    //1. m_bReadMode
    m_bCommand = m_bReadMode;
    //2,
    int iSectionSel = m_pCmbSections->GetSelection();

    m_iSectionSel = iSectionSel;
    //3.
    m_iOffset = m_pSpOffset->GetValue();
    //4.  
    SaveReg();
}

void
CSCCommandWizard::SaveReg()
{
    int iSel = m_pLstRegName->GetSelection();
    wxString sRegName = m_pLstRegName->GetString(iSel);
//32_to_64_porting
    intptr_t iRegInd = reinterpret_cast<intptr_t>(m_pLstRegName->GetClientData(iSel));

    bool bReadOnlyReg = CSCRegisterMap::RegRdOnly(iRegInd);
    bool bWriteOnlyReg = CSCRegisterMap::RegWrOnly(iRegInd);
    bool bRW = !bReadOnlyReg && !bWriteOnlyReg;


    wxString *pSectReg = GetSectionReg(m_iCurrSect);

    if (bRW) {
        pSectReg[0] = sRegName;
        pSectReg[1] = sRegName;
    } else if (m_bReadMode) {
        pSectReg[0] = sRegName;
    } else {
        pSectReg[1] = sRegName;
    }
}

void
CSCCommandWizard::LoadState()
{
    m_bReadMode = m_bCommand;

    wxSizer *dlgSizer = SetDialogItems28(this, 0, 0);
        
    CreateReadWritePanels();//panels created in advance to avoid flickering under linux

    if (m_bReadMode)
        ShowReadMode();
    else {
        ShowWriteMode();
    }

     SetSizer( dlgSizer );        
     dlgSizer->SetSizeHints( this);


    SetInitialSettings();
    FillSection();

    m_pCmbCommand->SetSelection(!m_bReadMode);

    //2,
    m_iCurrSect = m_iSectionSel;
    m_pCmbSections->SetSelection(m_iCurrSect);

    //3.
    m_pSpOffset->SetValue(m_iOffset);


    FillRegName();

}

void
CSCCommandWizard::SetRegsSel(int iSectionSel)
{
    wxString *pSectReg = GetSectionReg(iSectionSel);

    wxString sGener = m_bReadMode ? pSectReg[0] : pSectReg[1];

    if (!sGener.IsEmpty()) {
        m_pLstRegName->SetStringSelection(sGener);
        m_pLstRegName->SetFirstItem(sGener);
        m_pTxtRegName->SetValue(sGener);
    } else {
        m_pLstRegName->SetSelection(0);
        m_pTxtRegName->SetValue(m_pLstRegName->GetString(0));
    }
}

wxString *
CSCCommandWizard::GetSectionReg(int iSection)
{
    wxString *pSectReg = 0;

    switch (iSection) {
     case 0:
     case 1:
     case 2:
         pSectReg = m_sOmni;
         break;
     case 3:
     case 4:
     case 5:
         pSectReg = m_sMcfpga;
         break;
     case 6:
     case 7:
         pSectReg = m_sIc;
         break;
     case 8:
     case 9:
         pSectReg = m_sBi;
         break;
     case 10:
         pSectReg = m_sAsics;
         break;
    }
    wxASSERT(pSectReg);
    return pSectReg;
}

//=================================================================
//CSCCommandTextCtrl

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCComWizTextCtrl, wxTextCtrl)    
    //EVT_KILL_FOCUS(CSCComWizTextCtrl::OnKillFocus)
END_EVENT_TABLE()
 /* *INDENT-ON* */
