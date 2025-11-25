#ifndef _OIC_DLG_OPERATION_VARIABLES_SETUP_
#define _OIC_DLG_OPERATION_VARIABLES_SETUP_

#include "wx/dialog.h"
#include "wx/choice.h"
#include "wx/textctrl.h"
#include <wx/grid.h>
#include "evxa/EVX_Types.hxx"

class wxButton;

enum teDisplayMode
{
	ke_ExpressionMode = 0,
	ke_ValueNode,
	ke_Multivalue,
	ke_Multirange
};


enum teColumn
{
	ke_Parameter = 0,
	ke_Content,
	ke_Direction,
	ke_UserMode,
	ke_Comment,
	ke_TotalCols
};


class OvRow
{
public:
	OvRow();
	OvRow(OpVarStruct* pOpVal);
	virtual ~OvRow()  { Clear(); }

	void Clear();
	bool IsChanged() const;

	const char* GetContent(teDisplayMode mode)  const;
	const char* GetName()   	   const { return m_strName.c_str();	}
	const char* GetComment()	   const { return m_strComment.c_str(); }
	const char* GetDirectionTxt()  const;
	const char* GetUserModeTxt()   const;
	const int   GetUserMode()      const {  return m_usrMode; }

	void SetName(const char* szName)		{  m_strName = szName; }
	void SetContent(const char* szContent)  {  m_strValueExpression = szContent; }
	void SetComment(const char* szComment)  {  m_strComment = szComment; }
	void SetDirection(const int direction)  {  m_ioDirection = direction; }
	void SetUserMode(const int userMode)	{  m_usrMode = userMode; }

	static void ClearOpVarElement(OpVarStruct* pOpVal, bool bResetToNull);
	static void ClearOpVarTextField(char* szField)
				{ if(szField   &&   szField != ms_szEMPTY) delete[] szField; }

	void Save(OpVarStruct* pOpVal) const;


	//  Data members
	//---------------
	static const char* ms_szEMPTY;

protected:
	wxString		   m_strName;   		   // name of opvar
	wxString		   m_strValueExpression;   // expression string
	wxString		   m_strComment;		   // comment string
	int 			   m_ioDirection;   	   // input or output
	int 			   m_usrMode;   		   // engeniering or production
	int 			   m_internal;  		   // for internal use only

	OpVarStruct*	   m_pOrgRow;   		   // original data loaded from evxa
};



WX_DEFINE_ARRAY_PTR(OvRow*, ArrayOfOvRows);

class OvDataContainer
{
public:
	OvDataContainer() : m_pbufOrignalValues(NULL) {}
	virtual ~OvDataContainer() { Clear(); }

	void Clear();
	bool InitData(wxString& strError);
	bool SaveData(wxString& strError);
	bool IsChanged();
	OvRow* FindRow(const char* szName);
	OvRow* InsertRow(const int beforeRow, const char* szParamName);
	void DeleteRow(const int row);

	size_t GetRowsNmb() const
		   {  return m_arrpOvRows.GetCount(); }
	OvRow* GetRow(const unsigned int ndx) const
		   { return (ndx < GetRowsNmb() ? m_arrpOvRows[ndx] : NULL); }

	bool SetNewValue(const int row, const int col, const char* szValue, wxString& strError);


protected:
	ArrayOfOvRows    m_arrpOvRows;
	OpVarStruct*	 m_pbufOrignalValues;
};


//////////////////////////////////////////////////////////////////////////////////////////
//  	GUI  objects
//

class DlgOpVarSetup;

class OpVarSetupGridCtrl : public wxGrid
{
public:
	OpVarSetupGridCtrl(DlgOpVarSetup* pParentDlg);
	virtual ~OpVarSetupGridCtrl();

	void Update();
	const char* GetOvCellText(const int row, const int col, bool bExpressionMode = false) const;
	void UpdateCellValue(const int row, const int col, bool bUpdateEdtLine = true);
	void CheckIfNewRowHasToBeAdded();
	void InitAttributes();

protected:
	void SetOvRowAttr(int row, bool bEnabled);
	void SetOvColAttr(int col, bool bEnabled);

	void GetCellValueForCutCopy(const int row, const int col, wxString& strValue);

	void OnPostCreate(wxCommandEvent& event);
	void OnSelectCell     (wxGridEvent& event);
	void OnLabelLeftClick (wxGridEvent& event);
	void OnLabelRightClick(wxGridEvent& event);
	void OnCellRightClick (wxGridEvent& event);
	void OnCellLeftDclick (wxGridEvent& event);

	void OnRangeSelect(wxGridRangeSelectEvent& event);
	void OnCellTextChange (wxGridEvent& event);
//	void OnCellEditorStart(wxGridEvent& event);
//	void OnCellEditorClose(wxGridEvent& event);

	void OnMnuInsRow (wxCommandEvent& event);
	void OnMnuDelRow (wxCommandEvent& event);
	void OnMnuClear  (wxCommandEvent& event);
	void OnMnuCut    (wxCommandEvent& event);
	void OnMnuCopy   (wxCommandEvent& event);
	void OnMnuPaste  (wxCommandEvent& event);
	void OnMnuValDirection(wxCommandEvent& event);
	void OnMnuValUserMode(wxCommandEvent& event);


	//  Data members
	//---------------
	DlgOpVarSetup*  	m_pParentDlg;
	wxColor 			m_clrDefBackground;
	wxPoint 			m_mnuItemCoords;

	wxGridCellAttr* 	m_pattrEnabled;
	wxGridCellAttr* 	m_pattrDisabled;

	wxString			m_strCopyPasteBuf;

private:

	DECLARE_CLASS(OpVarSetupGridCtrl)

	DECLARE_EVENT_TABLE()
};


class DlgOpVarSetup  :  public wxDialog
{
public:
	DlgOpVarSetup(wxWindow* pParent, int userMode = 0); // production mode by default
	virtual ~DlgOpVarSetup()  {}

	bool InitData(wxString& strError);
	void UpdateButtonsState();
	OvDataContainer* GetDataContainer() {  return &m_dataContainer;  }
	bool IsProductionMode() const {  return (m_userMode == 0); }
	void SetEditValue(const int row, const int col, const char* szText,
					  bool bChangeFocus = false);
	bool IsRdOnly(const int row, const int col) const;
	teDisplayMode GetDisplayMode() const
		{  return (teDisplayMode)m_cmbDisplayMode->GetSelection(); }

	bool NeedToSaveChanges();
	bool SaveData();

	void SetFocusToValueEdtCtrl() {   m_edtValue->SetFocus();  m_edtValue->SetSelection(-1,-1); }

protected:
	void SaveLayout();

	// Event handlers
	void OnClose(wxCloseEvent& event);

	void OnBtnOk(wxCommandEvent& event);
	void OnBtnApply(wxCommandEvent& event);
	void OnBtnDismiss(wxCommandEvent& event);

	void OnTextEnter(wxCommandEvent& event);
	void OnDisplayModeChange(wxCommandEvent& event);


	//  Data members
	//---------------
	wxTextCtrl* 			m_edtValue;
	wxChoice*   			m_cmbDisplayMode;
	OpVarSetupGridCtrl* 	m_pOpVarGridCtrl;
	wxButton*   			m_pbtnApply;
	wxButton*   			m_pbtnOk;

	static wxPoint  		ms_WndPosition;
	static wxSize   		ms_WndSize;

	OvDataContainer 		m_dataContainer;
	int 					m_userMode; 		// 0 - Production, other value - Engineering
	wxPoint 				m_editingCell;  	// {row, col} of the cell being edited in m_edtValue

	bool					m_bHasChanged;

private:
	DECLARE_CLASS(DlgOpVarSetup)

	DECLARE_EVENT_TABLE()
};



#endif // _OIC_DLG_OPERATION_VARIABLES_SETUP_


