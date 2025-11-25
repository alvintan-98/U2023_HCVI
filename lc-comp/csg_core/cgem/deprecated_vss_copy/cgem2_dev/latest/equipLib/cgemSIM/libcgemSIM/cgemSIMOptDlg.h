#ifndef cgemSIMOptDlg_h_included
#define cgemSIMOptDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemSIMOptDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemSIM options dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

const int ID_TEXT_START_EXEC_DUR    = 10020;
const int ID_TEXT_STOP_EXEC_DUR     = 10021;
const int ID_TEXT_PP_SELECT_DUR     = 10022;
const int ID_TEXT_START_DUR         = 10023;
const int ID_TEXT_ABORT_DUR         = 10024;
const int ID_TEXT_STOP_DUR          = 10025;
const int ID_TEXT_PAUSE_DUR         = 10026;
const int ID_TEXT_RESUME_DUR        = 10027;
const int ID_CHECKBOX_START_EXEC    = 10028;
const int ID_CHECKBOX_STOP_EXEC     = 10029;
const int ID_CHECKBOX_PP_SELECT     = 10030;
const int ID_CHECKBOX_START         = 10031;
const int ID_CHECKBOX_ABORT         = 10032;
const int ID_CHECKBOX_STOP          = 10033;
const int ID_CHECKBOX_PAUSE         = 10034;
const int ID_CHECKBOX_RESUME        = 10035;
const int ID_RADIOBOX_MODE          = 10036;
const int ID_RADIOBOX_RESULTS       = 10037;
const int ID_TEXT_SITES_NUM         = 10038;
const int ID_TEXT_DUTS_PER_WAFER    = 10039;
const int ID_TEXT_WAFER_PER_LOT     = 10040;
const int ID_TEXT_DUT_TEST_TIME     = 10041;

class cgemSIMFrm;
class cgemSIMCfg;

class cgemSIMOptDlg : public wxDialog
{
public:
    cgemSIMOptDlg(cgemSIMFrm* parent, cgemSIMCfg* pCFG);
    virtual ~cgemSIMOptDlg();

private:

    typedef struct 
    {
        int m_iSTART_EXEC_TIMEOUT;
        int m_iSTOP_EXEC_TIMEOUT;
        int m_iPP_SELECT_TIMEOUT;
        int m_iSTART_TIMEOUT;
        int m_iABORT_TIMEOUT;
        int m_iSTOP_TIMEOUT;
        int m_iPAUSE_TIMEOUT;
        int m_iRESUME_TIMEOUT;

        bool m_bSTART_EXEC_SUCCESS;
        bool m_bSTOP_EXEC_SUCCESS;
        bool m_bPP_SELECT_SUCCESS;
        bool m_bSTART_SUCCESS;
        bool m_bABORT_SUCCESS;
        bool m_bSTOP_SUCCESS;
        bool m_bPAUSE_SUCCESS;
        bool m_bRESUME_SUCCESS;

        int m_iTEST_MODE;
        int m_iTEST_RESULT;
        int m_iSITES_NUMBER;
        int m_iDUTS_PER_WAFER;
        int m_iWAFERS_PER_LOT;
        int m_iDUT_TEST_TIME;
    } PageData;

    DECLARE_CLASS(cgemSIMOptDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()

    void onOK(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void initOpDurations();
    void initOpCompletions();
    void initTestOptions();
    void setFieldsLen();

    void getData(cgemSIMCfg* pCFG);
    void setData(cgemSIMCfg* pCFG);

    wxTextCtrl* m_txtStartExecDur;
    wxTextCtrl* m_txtStopExecDur;
    wxTextCtrl* m_txtPPSelectDur;
    wxTextCtrl* m_txtStartDur;
    wxTextCtrl* m_txtAbortDur;
    wxTextCtrl* m_txtStopDur;
    wxTextCtrl* m_txtPauseDur;
    wxTextCtrl* m_txtResumeDur;

    wxCheckBox* m_chkStartExec;
    wxCheckBox* m_chkStopExec;
    wxCheckBox* m_chkPPSelect;
    wxCheckBox* m_chkStart;
    wxCheckBox* m_chkAbort;
    wxCheckBox* m_chkStop;
    wxCheckBox* m_chkPause;
    wxCheckBox* m_chkResume;

    wxRadioBox* m_rboxMode;
    wxRadioBox* m_rboxResults;
    wxTextCtrl* m_txtSitesNum;
    wxTextCtrl* m_txtDUTsPerWafer;
    wxTextCtrl* m_txtWaferPerLot;
    wxTextCtrl* m_txtDUTTestTime;

    cgemSIMFrm* m_pParent;
    cgemSIMCfg* m_pCFG;

    PageData m_OriginalData;
};

#endif // #ifndef cgemSIMOptDlg_h_included
