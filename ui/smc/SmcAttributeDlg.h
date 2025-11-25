#pragma once
/////////////////////////////////////////////////////////////////////////////
// Name:        SmcAttributeDlg.h
/////////////////////////////////////////////////////////////////////////////

#include <wx/dialog.h>
#include <wx/button.h>
#include "wx/grid.h"
#include "SmcGuiIDs.h"

class SmcAttrFilter
{
public:
#ifdef UNUSED_SMC_CODE
    SmcAttrFilter();
#endif // UNUSED_SMC_CODE
    ~SmcAttrFilter();

#ifdef UNUSED_SMC_CODE
    void Clear();
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    void AddRecord(SmcAttrFilterRecord* record);
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    void InsertRecord(SmcAttrFilterRecord* record, int pos);
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    void RemoveRecord(SmcAttrFilterRecord* record);
#endif // UNUSED_SMC_CODE

//    bool ApplyFilter(SmcTask?? ));

#ifdef UNUSED_SMC_CODE
    size_t GetRecordsCount();
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    SmcAttrFilterRecord* GetRecord(int ndx);
#endif // UNUSED_SMC_CODE
#ifdef UNUSED_SMC_CODE
    SmcArrayAttrRecordsPtrs& GetRecords();
#endif // UNUSED_SMC_CODE

#ifdef UNUSED_SMC_CODE
    teAttrCommand GetRecordOperation(int recNdx);
#endif // UNUSED_SMC_CODE
//    wxString GetRecordAttributeNdx(int recNdx);

protected:
    SmcArrayAttrRecordsPtrs m_arrRecords;
};

#define ID_SELECTBYATTRIBUTE 10000
#define ID_GRID_ATTR         10001
#define ID_BUTTON_OK         10002
#define ID_BUTTON_CANCEL     10003
#define ID_BUTTON_INSROW     10004
#define ID_BUTTON_DELROW     10005
#define ID_BUTTON_LOAD       10006
#define ID_BUTTON_SAVE       10007
#define ID_BUTTON_CLEAR      10008
#define ID_BUTTON_ROLE_DEF   10009
#define ID_BUTTON_FINDFIRST  10011
#define ID_BUTTON_MAKEBOLD   10012
#define ID_BUTTON_SELECT     10013

#define SMC_ATTR_FIRST_OPER  10090
#define SMC_ATTR_SECOND_OPER 10091


#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

class SelectbyAttribute: public wxDialog
{    
public:
    SelectbyAttribute( wxWindow* parent, SmcArrayAttrRecordsPtrs* pAttrRecords = NULL,
                       const SmcArrayAttrNamePtrs* parrAttrNames = NULL, wxWindowID id = ID_SELECTBYATTRIBUTE, 
//                       const wxString& caption = "Select by Attribute", 
                       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
                       bool bIsGlobalFilterDialog = true);

    ~SelectbyAttribute();

    void Init();

    void CreateControls();

    void OnClose( wxCloseEvent& event );
    void OnCellLeftClick( wxGridEvent& event );
    void OnCellLeftDClick( wxGridEvent& event );
    void OnButtonInsertRowClick( wxCommandEvent& event );
    void OnButtonDelRowClick( wxCommandEvent& event );
    void OnGridEditorShown( wxGridEvent& event );
    void OnButtonOkClick( wxCommandEvent& event );
    void OnButtonOkUpdateUi( wxUpdateUIEvent& event );
    void OnButtonCancelClick( wxCommandEvent& event );
    void OnCellRightClick( wxGridEvent& event );
    void OnLabelRightClick( wxGridEvent& event );
    void OnLabelLeftClick( wxGridEvent& event );
    void OnButtonLoadClick( wxCommandEvent& event );
    void OnButtonRoleDefClick( wxCommandEvent& event );
    void OnButtonSaveClick( wxCommandEvent& event );
    void OnButtonClearClick( wxCommandEvent& event );
    void OnGridEditorHidden( wxGridEvent& event );
    void OnButtonSaveUpdateUi( wxUpdateUIEvent& event );
    void OnButtonClearUpdateUi( wxUpdateUIEvent& event );

    void OnButtonFindFirst( wxCommandEvent& event );
    void OnButtonMakeBold( wxCommandEvent& event );
    void OnButtonSelectInTree( wxCommandEvent& event );

    void OnCheckFirstOperation( wxCommandEvent& event );
    void OnCorrectSecondOperation( wxCommandEvent& event );

    void OnGridCellChange( wxGridEvent& event );

    void ClearAttributes();
    void LoadPerRoleAttributes(wxWindow* parent = NULL);
    void CopyAttrRecToClient();
private:
    void AddGridRow();
    void FillOperationsColChoices(int row, int col);
    void FillAttributesColChoices(int row, int col);
    void SaveResults();
    int  CheckEmptyCells();
    int  CheckNotOperation();
    bool ParseAttributes(wxString& strAttr, SmcArrayAttrRecordsPtrs* pAttrRec, wxWindow* parent, bool bClear);
    void FillGrid();
    bool AddRecord(wxString& strAttr, wxString strOperation, int iNdx, SmcArrayAttrRecordsPtrs* pAttrRec, wxWindow* parent);
    void SaveToConfigFile();
    void CreateContextMenu();
    void CreateAttrRecArr(SmcArrayAttrRecordsPtrs* pAttrRec, bool bUseGivenPointers = false);
    void SaveEditedCell();
    bool ValidateData();
    wxString GetAttributeNameFromNdx(int iNdx);
    int GetIndexFromAttrName(const char* szAttrName);
    void SetEnableLoadPerRoleAttrBtn();
    void SetEnableLoadDefAttrBtn();
    bool IsGridEmpty();
    void ClearDefaultAttr();
    bool ValidateAttribute(wxString& strAttribute);
    bool ValidateOperation(wxString& strOperation);
    void ShowMessage(wxWindow* parent, wxString str, bool bClear);
    void InvokeComboBox(int iRow, int iCol);
    public:
    enum teUserChoice
    {
        FindFirst = 0x000100,
        MakeBold,
        SelectInTree
    };

protected:
    wxGrid* m_gridAttr;

    SmcAttrFilter* m_attrFilter;
    SmcArrayAttrRecordsPtrs* m_pAttrRecords;
    SmcArrayAttrRecordsPtrs* m_pAttrRecordsCallerSide;
    const SmcArrayAttrNamePtrs* m_parrAttrNames;

    bool m_bFactoryMode;
    wxButton* m_ButtonRoleDef;
    wxButton* m_ButtonLoad;
    wxButton* m_ButtonSave;
    wxButton* m_ButtonClear;
    wxButton* m_ButtonOK;

    wxButton* m_ButtonFindFirst;
    wxButton* m_ButtonMakeBold;
    wxButton* m_ButtonSelectInTree;

    bool m_bIsGlobalFilterDialog;

    bool m_bCellEditorShown;
    wxString m_CurrEditedCellVal;
    wxPoint m_EditedCell;

    bool m_bModifiedFlag;

    static const char* m_arrOperNames[keCmd_OR_NOT + 1];

    DECLARE_CLASS( SelectbyAttribute )
    DECLARE_EVENT_TABLE()
};

