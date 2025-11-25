#ifndef SheetARAMSDlg_h_included
#define SheetARAMSDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SheetARAMSDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS property sheet.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;
class wxListCtrl;
class wxNotebook;

#define MAX_EQUIP_NAME_STR 80

class SheetARAMSDlg : public wxDialog
{
public:
    SheetARAMSDlg(cgemGUIFrm* parent);
    virtual ~SheetARAMSDlg();

private:

    typedef struct 
    {
        //PropARAMSData
        char m_szEquipName[MAX_EQUIP_NAME_STR + 1];

        //PropARAMSAccum
        unsigned int m_uiProductiveTime;
        unsigned int m_uiStandbyTime;
        unsigned int m_uiEngineeringTime;
        unsigned int m_uiScheduledDowntime;
        unsigned int m_uiUnscheduledDowntime;
        unsigned int m_uiNonScheduledTime;
        unsigned int m_uiDTx100Time;
        unsigned int m_uiDTx200Time;
        unsigned int m_uiDTx600Time;
        unsigned int m_ui5300Time;
        unsigned int m_ui5400Time;
        unsigned int m_uiInterruptionPrd;
        unsigned int m_uiDTEvents;
        unsigned int m_uiEqInterruptions;
        unsigned int m_uiTotalFailures;
        unsigned int m_uiEqFailures;

        //PropARAMSConf
        bool m_bEngInterrupt;	
        bool m_bEngRecovery;
        bool m_bPrdRecovery;
        bool m_bSBRecovery;	
        char m_chPowerupState;	
        bool m_bSubstateSelect;	
    } PageData;

    DECLARE_CLASS(SheetARAMSDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onOK(wxCommandEvent& event);
    
	void onResetAccum(wxCommandEvent& event);
    void onUpdateAccum(wxCommandEvent& event);
    
	void onUpdateRAMMeas(wxCommandEvent& event);

	void onButtonENGIntDis(wxCommandEvent& event);
	void onButtonENGIntEna(wxCommandEvent& event);

	void onButtonENGRecDis(wxCommandEvent& event);
	void onButtonENGRecEna(wxCommandEvent& event);

	void onButtonPRDRecDis(wxCommandEvent& event);
	void onButtonPRDRecEna(wxCommandEvent& event);

	void onButtonSBYRecDis(wxCommandEvent& event);
	void onButtonSBYRecEna(wxCommandEvent& event);

	void onButtonPowerupSBY(wxCommandEvent& event);
	void onButtonPowerupUDT(wxCommandEvent& event);

	void onButtonSubstSelDis(wxCommandEvent& event);
	void onButtonSubstSelEna(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);
   
    wxSizer* PropARAMSData(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxSizer* PropARAMSAccum(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxSizer* PropARAMSMeas(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    wxSizer* PropARAMSConf(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void initPropARAMSData();
    void initPropARAMSAccum();
    void initPropARAMSMeas();
    void initPropARAMSConf();
    
    void performMeas();
    void insertMeasValue(int iIndex, const char* pszMetric, const char* pszValue);

    static int m_iCurPage;
    
    wxNotebook* m_NoteBook;
    wxColour m_colBK;

    //PropARAMSData
    wxTextCtrl* m_txtARAMSState;
    wxTextCtrl* m_txtARAMSText;
    wxTextCtrl* m_txtARAMSPrevState;
    wxTextCtrl* m_txtARAMSInfo;
    wxTextCtrl* m_txtSymptomID;
    wxTextCtrl* m_txtSymptomText;
    wxTextCtrl* m_txtDTAlarm;
    wxTextCtrl* m_txtDTAlarmText;
    wxTextCtrl* m_txtDTData;
    wxTextCtrl* m_txtLastPD;
    wxTextCtrl* m_txtPDTime;
    wxTextCtrl* m_txtCycleCnt;
    wxTextCtrl* m_txtPrdState;
    wxTextCtrl* m_txtEqpModel;
    wxTextCtrl* m_txtEqpSerNum;
    wxTextCtrl* m_txtEqpName;

    //PropARAMSAccum
    wxTextCtrl* m_txtAccumReset;
    wxTextCtrl* m_txtARAMSLastStCh;
    wxTextCtrl* m_txtPRDTime;
    wxTextCtrl* m_txtSBYTime;
    wxTextCtrl* m_txtENGTime;
    wxTextCtrl* m_txtSDTTime;
    wxTextCtrl* m_txtUDTTime;
    wxTextCtrl* m_txtNSTTime;
    wxTextCtrl* m_txtDTx100Time;
    wxTextCtrl* m_txtDTx200Time;
    wxTextCtrl* m_txtDTx600Time;
    wxTextCtrl* m_txtUDT5300Time;
    wxTextCtrl* m_txtUDT5400Time;
    wxTextCtrl* m_txtIntPRD;
    wxTextCtrl* m_txtDTEvents;
    wxTextCtrl* m_txtEqpInt;
    wxTextCtrl* m_txtTotalFailures;
    wxTextCtrl* m_txtEqpFailures;
    wxButton* m_btnResetAccum;
    wxButton* m_btnUpdateAccum;

    //PropARAMSMeas
    wxListCtrl* m_lstRAM;
    wxButton* m_btnUpdateRAM;

    //PropARAMSConf
    wxRadioButton* m_rbENGIntDis;
    wxRadioButton* m_rbENGIntEna;
    std::vector<wxRadioButton*> m_rbENGInt;

    wxRadioButton* m_rbENGRecDis;
    wxRadioButton* m_rbENGRecEna;
    std::vector<wxRadioButton*> m_rbENGRec;

    wxRadioButton* m_rbPRDRecDis;
    wxRadioButton* m_rbPRDRecEna;
    std::vector<wxRadioButton*> m_rbPRDRec;

    wxRadioButton* m_rbSBYRecDis;
    wxRadioButton* m_rbSBYRecEna;
    std::vector<wxRadioButton*> m_rbSBYRec;

    wxRadioButton* m_rbPowerupSBY;
    wxRadioButton* m_rbPowerupUDT;
    std::vector<wxRadioButton*> m_rbPowerup;

    wxRadioButton* m_rbSubstSelDis;
    wxRadioButton* m_rbSubstSelEna;
    std::vector<wxRadioButton*> m_rbSubstSel;

    PageData m_OriginalData;
    PageData m_UserData;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef SheetARAMSDlg_h_included
