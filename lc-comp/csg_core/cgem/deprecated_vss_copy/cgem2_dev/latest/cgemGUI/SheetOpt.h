#ifndef SheetOpt_h_included
#define SheetOpt_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SheetOpt.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Application's options dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           30/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;
class wxNotebook;

class SheetOpt : public wxDialog
{
public:
    SheetOpt(cgemGUIFrm* parent);
    virtual ~SheetOpt();

    static int getRBValue(const std::vector<wxRadioButton*>& vecRB);
    static void setRBValue(std::vector<wxRadioButton*>& vecRB, int iValue);

    static bool isValidInt(const wxString& sVal, int iMin, int iMax, int& iVal);
    static bool isValidUInt(const wxString& sVal, unsigned int uiMin, 
        unsigned int uiMax, unsigned int& uiVal);
    static void warnInvalidInt(int iMin, int iMax);
    static void warnInvalidUInt(unsigned int uiMin, unsigned int uiMax);

private:

    typedef struct 
    {
        cgem::eCGCommState	    m_InitCommState;
        cgem::eCGControlState	m_OffLineSubstate;
        cgem::eCGControlState   m_OnlineFailedSubstate;
        cgem::eCGControlState   m_OnlineSubstate;
        int     m_InitControlState;
        int     m_EstabCommTimer;
        int     m_PollDelay;
        int     m_LimitsDelay;

        bool    m_bConfigSpool;	
        bool	m_bOverWriteSpool;
        int	    m_uiMaxSpoolTransmit;
        bool	m_bEvtAnnot;	
        bool    m_bWBitS6;
        bool    m_bWBitS5;
        bool    m_bDateTime12Byte;

        bool    m_bFLEnable;
        bool    m_bSLEnable;
        bool    m_bFLOverwrite;
        long    m_nFLMaxSize;
        long    m_nSLMaxLines;
        bool    m_bLogMsgSendRecv;
    }PageData;


    DECLARE_CLASS(SheetOpt)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onOK(wxCommandEvent& event);

    //PropGEMStartup
    void onButtonCommDis(wxCommandEvent& event);
    void onButtonCommEna(wxCommandEvent& event);
    
    void onButtonCtrlOnl(wxCommandEvent& event);
    void onButtonCtrlOff(wxCommandEvent& event);

    void onButtonCtrlOffSEqpOff(wxCommandEvent& event);
    void onButtonCtrlOffSAttOnl(wxCommandEvent& event);
    void onButtonCtrlOffSHostOff(wxCommandEvent& event);

    void onButtonSOnlRem(wxCommandEvent& event);
    void onButtonSOnlLoc(wxCommandEvent& event);

    void onButtonOnFSEqpOff(wxCommandEvent& event);
    void onButtonOnFSHostOff(wxCommandEvent& event);

    //PropGEMOther
    void onButtonSpoolUse(wxCommandEvent& event);
    void onButtonSpoolDis(wxCommandEvent& event);

    void onButtonOverSpool(wxCommandEvent& event);
    
    void onButtonWBitS6(wxCommandEvent& event);

    void onButtonAnnoRep(wxCommandEvent& event);

    void onButtonWBitS5(wxCommandEvent& event);

    void onButton12Byte(wxCommandEvent& event);
    void onButton16Byte(wxCommandEvent& event);

    //PropGEMLog
    void onButtonFileLogEna(wxCommandEvent& event);
    void onButtonFileLogDis(wxCommandEvent& event);
        
    void onButtonOverFileLog(wxCommandEvent& event);
    
    void onButtonScrLogEna(wxCommandEvent& event);
    void onButtonScrLogDis(wxCommandEvent& event);

    void onButtonLogSendRecv(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxSizer* PropGEMStartup(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxSizer* PropGEMOther(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxSizer* PropGEMLog(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);
   
    
    void initPropGEMStartup();
    void initPropGEMOther();
    void initPropGEMLog();

    static int m_iCurPage;

    wxNotebook* m_NoteBook;

    //PropGEMStartup
    wxRadioButton* m_rbCommDis;
    wxRadioButton* m_rbCommEna;
    std::vector<wxRadioButton*> m_rbComm;

    wxRadioButton* m_rbCtrlOnl;
    wxRadioButton* m_rbCtrlOff;
    std::vector<wxRadioButton*> m_rbCtrl;

    wxRadioButton* m_rbOffSEqpOff;
    wxRadioButton* m_rbOffSAttOnl;
    wxRadioButton* m_rbOffSHostOff;
    std::vector<wxRadioButton*> m_rbOffS;

    wxRadioButton* m_rbOnSOnlRem;
    wxRadioButton* m_rbOnSOnlLoc;
    std::vector<wxRadioButton*> m_rbOnS;

    wxRadioButton* m_rbOnFSEqpOff;
    wxRadioButton* m_rbOnFSHostOff;
    std::vector<wxRadioButton*> m_rbOnFS;

    wxTextCtrl* m_txtEstabComm;
    wxTextCtrl* m_txtLimDelay;
    wxTextCtrl* m_txtPollDelay;

    //PropGEMStartup
    wxRadioButton* m_rbSpoolUse;
    wxRadioButton* m_rbSpoolDis;
    std::vector<wxRadioButton*> m_rbSpool;

    wxTextCtrl* m_txtMaxSpoolTrans;
    wxCheckBox* m_chkOverSpool;
    wxCheckBox* m_chkWBitS6;
    wxCheckBox* m_chkAnnoRep;
    wxCheckBox* m_chkWBitS5;

    wxRadioButton* m_rb12Byte;
    wxRadioButton* m_rb16Byte;
    std::vector<wxRadioButton*> m_rbClock;

    //PropGEMLog
    wxRadioButton* m_rbFileLogEna;
    wxRadioButton* m_rbFileLogDis;
    std::vector<wxRadioButton*> m_rbFileLog;

    wxTextCtrl* m_txtMaxLogFileSize;
    wxCheckBox* m_chkOverFileLog;

    wxRadioButton* m_rbScrLogEna;
    wxRadioButton* m_rbScrLogDis;
    std::vector<wxRadioButton*> m_rbScrLog;

    wxTextCtrl* m_txtMaxLogScrLines;
    wxCheckBox* m_chkLogSendRecv;

    PageData m_OriginalData;
    PageData m_UserData;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef SheetOpt_h_included
