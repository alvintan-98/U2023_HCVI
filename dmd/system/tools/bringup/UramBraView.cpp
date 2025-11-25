// UramBraView.cpp: implementation of the CSCUramBraView class.
//
//////////////////////////////////////////////////////////////////////

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "UramBra_wdr.h"
#include <wx/spinbutt.h>
#include <wx/listctrl.h>
#include <wx/image.h>
#include <wx/statline.h>
#include <wx/treectrl.h>
#include <wx/wx.h>
#include <wx/grid.h>
#include <wx/spinctrl.h>
#include <wx/notebook.h>
#include <wx/splitter.h>
#include "UramBraView.h"
#include "BringupFrame.h"       //getparent
#include "UramBraDoc.h"
using namespace std;


CSCUramBraView::SRegCtrl CSCUramBraView::m_arrRegCtrl[REG_CTRLS] = {
    {
    ID_BRA_CG_S0, &RegInd::m_UR_BRA_CG_S0}, {
    ID_BRA_CG_S1, &RegInd::m_UR_BRA_CG_S1}, {
    ID_BRA_ADD, &RegInd::m_UR_BRA_ADD}, {
    ID_BRA_FLAG, &RegInd::m_UR_BRA_FLG}, {
    ID_PG_FLG0, &RegInd::m_PG_FLG0}, {
    ID_PG_FLG_EN, &RegInd::m_PG_FLG_EN0},
// do not change the sequence
    {
    ID_BRA_LC0, &RegInd::m_UR_BRA_LC0}, {
    ID_BRA_LC1, &RegInd::m_UR_BRA_LC1}, {
    ID_BRA_LC2, &RegInd::m_UR_BRA_LC2}, {
    ID_BRA_LC3, &RegInd::m_UR_BRA_LC3}, {
    ID_PG_LC0, &RegInd::m_PG_LC0}, {
    ID_PG_LC1, &RegInd::m_PG_LC1}, {
    ID_PG_LC2, &RegInd::m_PG_LC2}, {
    ID_PG_LC3, &RegInd::m_PG_LC3},
//////////////////////////////////////////////////////////////
    {
    ID_BRA_NO_LC0, &RegInd::m_UR_BRA_NO_LC0}, {
    ID_BRA_NO_LC1, &RegInd::m_UR_BRA_NO_LC1}, {
    ID_BRA_NO_LC2, &RegInd::m_UR_BRA_NO_LC2}, {
    ID_BRA_NO_LC3, &RegInd::m_UR_BRA_NO_LC3}, {
    ID_BRA_MAT, &RegInd::m_UR_BRA_MAT}, {
    ID_BRA_NO_MAT, &RegInd::m_UR_BRA_NO_MAT}, {
    ID_STOP_BRA, &RegInd::m_UR_STOP_BRA}, {
    ID_STOP_NO_BRA, &RegInd::m_UR_STOP_NO_BRA}, {
    ID_BRA_SF, &RegInd::m_UR_BRA_SF}, {
    ID_BRA_NO_SF, &RegInd::m_UR_BRA_NO_SF}, {
    ID_BRA_ANC_BZ, &RegInd::m_UR_BRA_ANC_BZ}, {
    ID_BRA_NO_ANC_BZ, &RegInd::m_UR_BRA_NO_ANC_BZ}, {
    ID_BRA_DRAM_BZ, &RegInd::m_UR_BRA_DRAM_BZ}, {
    ID_BRA_NO_DRAM_BZ, &RegInd::m_UR_BRA_NO_DRAM_BZ}, {
    ID_BRA_EM0_ECR, &RegInd::m_UR_BRA_EM0_ECR}, {
    ID_BRA_NO_EM0_ECR, &RegInd::m_UR_BRA_NO_EM0_ECR}, {
    ID_BRA_EM1_ECR, &RegInd::m_UR_BRA_EM1_ECR}, {
    ID_BRA_NO_EM1_ECR, &RegInd::m_UR_BRA_NO_EM1_ECR}, {
    ID_BRA_BLK0, &RegInd::m_UR_BRA_BLK0}, {
    ID_BRA_NO_BLK0, &RegInd::m_UR_BRA_NO_BLK0}, {
    ID_BRA_BLK1, &RegInd::m_UR_BRA_BLK1}, {
    ID_BRA_NO_BLK1, &RegInd::m_UR_BRA_NO_BLK1}, {
    ID_BRA_MDF, &RegInd::m_UR_BRA_MDF}, {
    ID_BRA_NO_MDF, &RegInd::m_UR_BRA_NO_MDF}, {
    ID_HLD, &RegInd::m_UR_BRA_HLD}, {
    ID_BRA_NO_FLG, &RegInd::m_UR_BRA_NO_FLG}, {
    ID_REF_BRA_EN, &RegInd::m_UR_REF_BRA_EN}, {
    ID_BRA_LVM, &RegInd::m_UR_BRA_LVM}, {
    ID_BRA_INV, &RegInd::m_UR_BRA_INV}, {
    ID_BRA_CG, &RegInd::m_UR_BRA_CG}
};

IMPLEMENT_DYNAMIC_CLASS(CSCUramBraView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCUramBraView,   CSCInteractView)    
   EVT_COMBOBOX(ID_BRA_CG_S0,       CSCUramBraView::OnComboChanged)
   EVT_COMBOBOX(ID_BRA_CG_S1,       CSCUramBraView::OnComboChanged)

   EVT_TEXT_ENTER(ID_BRA_ADD,       CSCUramBraView::OnBraAddChanged) 

   EVT_TEXT_ENTER(ID_PG_FLG0,       CSCUramBraView::OnPgFlgChanged) 
   EVT_TEXT_ENTER(ID_PG_FLG_EN,     CSCUramBraView::OnPgFlgChanged) 

   EVT_TEXT_ENTER(ID_PG_LC0,        CSCUramBraView::OnPgLcChanged) 
   EVT_TEXT_ENTER(ID_PG_LC1,        CSCUramBraView::OnPgLcChanged) 
   EVT_TEXT_ENTER(ID_PG_LC2,        CSCUramBraView::OnPgLcChanged) 
   EVT_TEXT_ENTER(ID_PG_LC3,        CSCUramBraView::OnPgLcChanged) 

   EVT_CHECKBOX(ID_BRA_FLAG,        CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_LC0,         CSCUramBraView::OnBraLcChanged)
   EVT_CHECKBOX(ID_BRA_LC1,         CSCUramBraView::OnBraLcChanged)
   EVT_CHECKBOX(ID_BRA_LC2,         CSCUramBraView::OnBraLcChanged)
   EVT_CHECKBOX(ID_BRA_LC3,         CSCUramBraView::OnBraLcChanged)
   EVT_CHECKBOX(ID_BRA_NO_LC0,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_LC1,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_LC2,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_LC3,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_MAT,         CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_MAT,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_STOP_BRA,        CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_STOP_NO_BRA,     CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_SF,          CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_SF,       CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_ANC_BZ,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_ANC_BZ,   CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_DRAM_BZ,     CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_DRAM_BZ,  CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_EM0_ECR,     CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_EM0_ECR,  CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_EM1_ECR,     CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_EM1_ECR,  CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_BLK0,        CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_BLK0,     CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_BLK1,        CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_BLK1,     CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_MDF,         CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_MDF,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_HLD,             CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_NO_FLG,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_REF_BRA_EN,      CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_LVM,         CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_INV,         CSCUramBraView::OnFlgRegChanged)
   EVT_CHECKBOX(ID_BRA_CG,          CSCUramBraView::OnFlgRegChanged)


END_EVENT_TABLE()
 /* *INDENT-ON* */


     int
         CSCUramBraView::m_iUramBraViews = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCUramBraView::CSCUramBraView()
{
    ++m_iUramBraViews;
}

CSCUramBraView::~CSCUramBraView()
{
    --m_iUramBraViews;
}

void
CSCUramBraView::CreateView()
{
    m_pSrclWin = new wxScrolledWindow(m_pChildFrame);

    m_pPanel =
        new wxPanel(m_pSrclWin, -1, wxPoint(0, 0), wxSize(1500, 1500),
                    wxRAISED_BORDER | wxTAB_TRAVERSAL);
    CreateCtrls(m_pPanel);

    m_pSrclWin->SetScrollbars(10, 10, 50, 50);
}


void
CSCUramBraView::OnComboChanged(wxCommandEvent & event)
{
    int iSel = event.GetInt();
    int iCtrlId = event.GetId();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    SetRegVal(iCtrlId, iSel);
    m_pMainFrame->EnableDebug(true);
}

void
CSCUramBraView::OnFlgRegChanged(wxCommandEvent & event)
{
    int iChecked = event.GetInt();
    int iCtrlId = event.GetId();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    SetRegVal(iCtrlId, iChecked);
    m_pMainFrame->EnableDebug(true);
}

void
CSCUramBraView::OnBraAddChanged(wxCommandEvent & event)
{
    int iCtrlId = event.GetId();
    wxString strData = event.GetString();
    unsigned int val = 0;

    if (!StrToHex
        (val, strData, m_strBraAdd, (wxTextCtrl *) CtrlPrt(iCtrlId), 0x7FF,
         strData))
        return;

    m_strBraAdd = strData;
    int iRegind = FindRegIndByCtrlId(iCtrlId);

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCUramBraDoc *) GetDocument())->SetRegVal(iRegind, val);
    m_pMainFrame->EnableDebug(true);
}

void
CSCUramBraView::OnPgFlgChanged(wxCommandEvent & event)
{
    int iCtrlId = event.GetId();
    wxString strData = event.GetString();

    unsigned int val0 = 0;
    unsigned int val1 = 0;

    wxString str0 = strData.Right(8);

    if (!StrToHex
        (val0, str0, iCtrlId == ID_PG_FLG0 ? m_strPgFlg : m_strPgFlgEn,
         (wxTextCtrl *) CtrlPrt(iCtrlId), 0xFFFFFFFF, strData))
        return;

    if (strData.Length() > 8) {
        wxString str1 = strData.Left(strData.Length() - 8);

        if (!StrToHex
            (val1, str1, iCtrlId == ID_PG_FLG0 ? m_strPgFlg : m_strPgFlgEn,
             (wxTextCtrl *) CtrlPrt(iCtrlId), 0xFF, strData))
            return;
    }
    int iRegind = FindRegIndByCtrlId(iCtrlId);

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCUramBraDoc *) GetDocument())->SetRegVal(iRegind, val0);
    ((CSCUramBraDoc *) GetDocument())->SetRegVal(iRegind + 1, val1);
    m_pMainFrame->EnableDebug(true);

    if (iCtrlId == ID_PG_FLG0) {
        m_uiFlg0 = val0;
        m_uiFlg1 = val1;
        m_strPgFlg = strData;
    } else {
        m_uiFlgEn0 = val0;
        m_uiFlgEn1 = val1;
        m_strPgFlgEn = strData;
    }

    SetPendingFlg();
}

void
CSCUramBraView::SetPendingFlg()
{
    unsigned int uiPndFlg0 = m_uiFlg0 & m_uiFlgEn0;
    unsigned int uiPndFlg1 = m_uiFlg1 & m_uiFlgEn1;

    ((wxTextCtrl *) CtrlPrt(ID_PendingFlags))->
        SetValue(wxString::
                 Format(uiPndFlg1 ? "0x%X%08X" : "0x%X",
                        uiPndFlg1 ? uiPndFlg1 : uiPndFlg0, uiPndFlg0));
}

bool
CSCUramBraView::StrToHex(unsigned int &uiVal, wxString & strVal,
                         wxString & strPrev, wxTextCtrl * pTxtCtrl,
                         unsigned int uiMax, wxString & strUser)
{
    unsigned long tmp;
    if (!strVal.IsEmpty()
        && (!strVal.ToULong(&tmp, 16) || uiVal < 0 || uiVal > uiMax)) {
        pTxtCtrl->SetValue(strPrev);
        _MessageBox(wxString::
                    Format(wxT("'%s' : invalid value"), strUser.c_str()));
        return false;
    }
    uiVal = tmp;
    return true;
}

void
CSCUramBraView::OnPgLcChanged(wxCommandEvent & event)
{
    int iCtrlId = event.GetId();
    wxString strData = event.GetString();
    unsigned int val = 0;

    if (!StrToHex
        (val, strData, m_strBraLc[(iCtrlId - ID_PG_LC0) / 2],
         (wxTextCtrl *) CtrlPrt(iCtrlId), 0xFFFFFFFF, strData))
        return;

    int iRegind = FindRegIndByCtrlId(iCtrlId);

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCUramBraDoc *) GetDocument())->SetRegVal(iRegind, val);
    m_pMainFrame->EnableDebug(true);
    m_strBraLc[(iCtrlId - ID_PG_LC0) / 2] = strData;
}

void
CSCUramBraView::OnBraLcChanged(wxCommandEvent & event)
{
    int iChecked = event.GetInt();
    int iCtrlId = event.GetId();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    SetRegVal(iCtrlId, iChecked);
    m_pMainFrame->EnableDebug(true);

    ((wxTextCtrl *) CtrlPrt(iCtrlId + 1))->Enable(!!iChecked);
}

unsigned int
CSCUramBraView::GetRegVal(int iCtrlId)
{
    int iRegind = FindRegIndByCtrlId(iCtrlId);

    return ((CSCUramBraDoc *) GetDocument())->GetRegVal(iRegind);
}

void
CSCUramBraView::SetRegVal(int iCtrlId, unsigned int uiVal)
{
    int iRegind = FindRegIndByCtrlId(iCtrlId);

    ((CSCUramBraDoc *) GetDocument())->SetRegVal(iRegind, uiVal);
}


void
CSCUramBraView::SetCtrlsVal(unsigned int uiMemOff)
{
    ((CSCUramBraDoc *) GetDocument())->SetAddrOff(uiMemOff);

    m_pMainFrame->EnableDebug(false);
////////////////////////////////

    ((wxComboBox *) CtrlPrt(ID_BRA_CG_S0))->
        SetSelection(GetRegVal(ID_BRA_CG_S0));
    ((wxComboBox *) CtrlPrt(ID_BRA_CG_S1))->
        SetSelection(GetRegVal(ID_BRA_CG_S1));

    m_strBraAdd = wxString::Format("0x%X", GetRegVal(ID_BRA_ADD));
    ((wxTextCtrl *) CtrlPrt(ID_BRA_ADD))->SetValue(m_strBraAdd);

    bool bCheck = !!GetRegVal(ID_BRA_FLAG);

    ((wxCheckBox *) CtrlPrt(ID_BRA_FLAG))->SetValue(bCheck);

    int iRegind = FindRegIndByCtrlId(ID_PG_FLG0);

    m_uiFlg0 = ((CSCUramBraDoc *) GetDocument())->GetRegVal(iRegind);
    m_uiFlg1 = ((CSCUramBraDoc *) GetDocument())->GetRegVal(iRegind + 1);

    m_strPgFlg =
        wxString::Format(m_uiFlg1 ? "0x%X%X" : "0x%X",
                         m_uiFlg1 ? m_uiFlg1 : m_uiFlg0, m_uiFlg0);
    ((wxTextCtrl *) CtrlPrt(ID_PG_FLG0))->SetValue(m_strPgFlg);

    iRegind = FindRegIndByCtrlId(ID_PG_FLG_EN);
    m_uiFlgEn0 = ((CSCUramBraDoc *) GetDocument())->GetRegVal(iRegind);
    m_uiFlgEn1 = ((CSCUramBraDoc *) GetDocument())->GetRegVal(iRegind + 1);

    m_strPgFlgEn =
        wxString::Format(m_uiFlgEn1 ? "0x%X%X" : "0x%X",
                         m_uiFlgEn1 ? m_uiFlgEn1 : m_uiFlgEn0, m_uiFlgEn0);
    ((wxTextCtrl *) CtrlPrt(ID_PG_FLG_EN))->SetValue(m_strPgFlgEn);

    SetPendingFlg();

    int i;

    for (i = 0; i < REG_CTRLS && ID_BRA_LC0 != m_arrRegCtrl[i].iId; i++);
    int iLcs = i + 4;

    int k = 0;

    for (; i < iLcs; i++, k++) {
        bCheck =
            !!((CSCUramBraDoc *) GetDocument())->
            GetRegVal(*(m_arrRegCtrl[i].piRegInd));
        ((wxCheckBox *) CtrlPrt(m_arrRegCtrl[i].iId))->SetValue(bCheck);

        wxTextCtrl *pLC = (wxTextCtrl *) CtrlPrt(m_arrRegCtrl[i + 4].iId);

        m_strBraLc[k] =
            wxString::Format("0x%X", GetRegVal(m_arrRegCtrl[i + 4].iId));
        pLC->SetValue(m_strBraLc[k]);
        pLC->Enable(bCheck);
    }

    for (i += 4; i < REG_CTRLS; i++) {
        ((wxCheckBox *) CtrlPrt(m_arrRegCtrl[i].iId))->
            SetValue(!!GetRegVal(m_arrRegCtrl[i].iId));
    }

////////////////////////////////
    m_pMainFrame->EnableDebug(true);
}

void
CSCUramBraView::GetCtrlsVal(unsigned int uiMemOff)
{
	((CSCUramBraDoc *) GetDocument())->SetAddrOff(uiMemOff);
	
	CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
		DocInstDpin96());
	
   unsigned long val;
	int i;
	
	m_pMainFrame->EnableDebug(false);
	////////////////////////////////
	
	SetRegVal(ID_BRA_CG_S0, ((wxComboBox *) CtrlPrt(ID_BRA_CG_S0))->GetSelection());
	SetRegVal(ID_BRA_CG_S1, ((wxComboBox *) CtrlPrt(ID_BRA_CG_S1))->GetSelection());
	
	m_strBraAdd.ToULong(&val, 16);
	SetRegVal(ID_BRA_ADD, val);
	((wxTextCtrl*)CtrlPrt(ID_BRA_ADD))->SetValue(m_strBraAdd);
	
	SetRegVal(ID_BRA_FLAG, ((wxCheckBox *)CtrlPrt(ID_BRA_FLAG))->IsChecked());
	
	((CSCUramBraDoc *) GetDocument())->SetRegVal(FindRegIndByCtrlId(ID_PG_FLG0), m_uiFlg0);
   ((CSCUramBraDoc *) GetDocument())->SetRegVal(FindRegIndByCtrlId(ID_PG_FLG0) + 1, m_uiFlg1);
	((wxTextCtrl*)CtrlPrt(ID_PG_FLG0))->SetValue(m_strPgFlg);
	
	((CSCUramBraDoc *) GetDocument())->SetRegVal(FindRegIndByCtrlId(ID_PG_FLG_EN), m_uiFlgEn0);
   ((CSCUramBraDoc *) GetDocument())->SetRegVal(FindRegIndByCtrlId(ID_PG_FLG_EN) + 1, m_uiFlgEn1);
	((wxTextCtrl*)CtrlPrt(ID_PG_FLG_EN))->SetValue(m_strPgFlgEn);
	
	for (i = 0; i < REG_CTRLS && ID_BRA_LC0 != m_arrRegCtrl[i].iId; i++);
   int iLcs = i + 4;
	
	int k = 0;
	
	for (; i < iLcs; i++, k++) 
	{
		((CSCUramBraDoc *) GetDocument())->SetRegVal(*(m_arrRegCtrl[i].piRegInd), 
								((wxCheckBox *) CtrlPrt(m_arrRegCtrl[i].iId))->IsChecked());
		
		m_strBraLc[k].ToULong(&val, 16);
		((CSCUramBraDoc *) GetDocument())->SetRegVal(*(m_arrRegCtrl[i+4].piRegInd), val);
		
		wxTextCtrl *pLC = (wxTextCtrl *) CtrlPrt(m_arrRegCtrl[i + 4].iId);
		pLC->SetValue(m_strBraLc[k]);
	}
	
	for (i += 4; i < REG_CTRLS; i++) 
		((CSCUramBraDoc *) GetDocument())->SetRegVal(*(m_arrRegCtrl[i].piRegInd), 
							((wxCheckBox *) CtrlPrt(m_arrRegCtrl[i].iId))->IsChecked());
	
	////////////////////////////////
	m_pMainFrame->EnableDebug(true);
}

int
CSCUramBraView::FindRegIndByCtrlId(int iId)
{
    int i;

    for (i = 0; i < REG_CTRLS && iId != m_arrRegCtrl[i].iId; i++);
    return *(m_arrRegCtrl[i].piRegInd);
}
