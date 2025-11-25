#pragma once

#include "SmcTaskSelectionWnd.h"
#include "SmcTreeListCtrls.h"


class SmcUtilitiesChoiceTreeCtrl;

class SmcUtilitySelWnd    : public SmcSpecialDialog
{
public:
    SmcUtilitySelWnd(wxWindow* parent, wxWindowID id, wxConfigBase* pCfg = NULL);
    virtual ~SmcUtilitySelWnd();

    static SmcUtilitySelWnd* GetInstance() {  return ms_pThis; }

    static void SetNewParent(wxWindow* pNewParent);


    SmcUtilitiesChoiceTreeCtrl*  GetUtilitiesChoiceTreeCtrl() const {  return m_plstUtilities;  }

    virtual void Initialize(bool bOn);
    virtual void RestoreScrollPositions();
    virtual void CloseAndDestroy();
    virtual void SaveLayout() const;

    static void ResetScrollPositions()  {   ms_listScrollPos = wxPoint(0,0);   }

protected:
    void CreateGUI(wxConfigBase* pCfg);
//    void CloseCorrectly();

#ifdef UNUSED_SMC_CODE
    void CreateSimulationData();
#endif // UNUSED_SMC_CODE

//    void OnInitDialog(wxInitDialogEvent& event);
    void OnIdle(wxIdleEvent& event);
    void OnClose(wxCloseEvent& event);
    void OnBtnCloseUSW(wxCommandEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnSmcSignal(wxSmcSignalEvent& event);
//    void OnItemRClick(wxTreeEvent& event);
//    void OnBtnClose(wxCommandEvent& event);
//    void OnInit(wxCommandEvent& event);


public:
    static const char*              ms_szLayoutName;
protected:
    static SmcUtilitySelWnd*        ms_pThis;
    static wxPoint                  ms_Position;
    static wxSize                   ms_Size;
    static wxPoint                  ms_listScrollPos;
    SmcUtilitiesChoiceTreeCtrl*     m_plstUtilities;

    DECLARE_CLASS(SmcUtilitySelWnd)

    DECLARE_EVENT_TABLE()
};


