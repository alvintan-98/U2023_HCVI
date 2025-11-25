#ifndef _OIC_DLG_DATALOG_SETUP_
#define _OIC_DLG_DATALOG_SETUP_

#include "wx/textctrl.h"
#include "wx/dialog.h"
#include "wx/choice.h"
#include <wx/grid.h>
#include "evxa/EVX_Streams.hxx"

class wxButton;

enum teDlogDisplayMode
{
	ke_dlogModeExpression = 0,
	ke_dlogModeValue
};


enum teDlogRows
{
	ke_RowDlogIndex = -1,
	ke_RowDlogMethod,
	ke_RowDlogMode,
	ke_RowEnableExp,
	ke_RowSampleFreq,
	ke_RowTestID,
	ke_RowFileFreq,
	ke_RowDestinationStart,
	ke_RowPrimaryFile,
	ke_RowPrinterDest,
	ke_RowDataviewerDest,
	ke_RowSocketDest,
	ke_RowMax
};


enum teDlogOptions
{
	ke_Multisite = 0,
	ke_Extended,
	ke_AllSegments,
	ke_Summary,
	ke_OutpDevInfo,
	ke_AllTestDescInfo,
	ke_ApplyScaling,
	ke_dlogOptTotal
};


struct DlogEvxioClient  			 // used to keep track of clients
{
	wxString		  m_strName;	 // original name of the client
	EV_IO_TYPE  	  m_ioType; 	 // type of client
	EV_IO_FLUSH 	  m_flushType;   // flush type
	unsigned int m_maskStreams; // (bit mask) which sources are hooked up
	wxString		  m_strOther;    // socketpath, etc.
	int status; 					 // information about when it was aquired.

	EV_IO_FLUSH 	  m_savedFlushType; 	// saved (in evxa) flush type
	wxString		  m_strSavedsctPath;	// saved (in evxa) socketpath.


	DlogEvxioClient(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
					unsigned int maskStreams, const char* szOther)
			:  m_strName(szName),  m_ioType(type),  m_flushType(flush)
			,  m_maskStreams(maskStreams)
			,  m_savedFlushType(EV_IO_FLUSH_BEGIN)
		{   if(szOther) m_strOther = szOther; }

	const char* GetCleanName() const;

	void SetAsSaved()  {  m_savedFlushType = m_flushType;   m_strSavedsctPath = m_strOther; }

	void ResetStreams() {  m_maskStreams = 0; }
};

WX_DEFINE_ARRAY_PTR(DlogEvxioClient*, ArrayOfEvxioClients);


#define TOTAL_DLOGS  10

class DlogDataContainer;

class DlogColumn
{
public:
	DlogColumn(DlogDataContainer* pDataCon, int ndx) : m_ndx(ndx), m_pDataContainer(pDataCon)  {}
	virtual ~DlogColumn() {}

	bool Init(wxString& strError);
	bool IsChanged() const;
	bool IsEmpty() const;
	const char* GetValue(const int ndxValue, teDlogDisplayMode mode) const;
	bool SetValue(const int ndxValue, const char* szValue, wxString& strError);

	bool SaveData(wxString& strError);

	const int  GetNdx() const {   return m_ndx; }
	const unsigned int GetMaskBit() {  return (DLUSER0 >> m_ndx);  }
	void Empty() {  wxString strError; SetValue(ke_RowDlogMethod, "", strError);  }

	EV_IO_FLUSH GetPrinterFlush() const;
	void SetPrinterFlush(const EV_IO_FLUSH flush);

	wxString GetSocketPath()  {  return m_strSockPath; }
	void SetSocketPath(const char* szSocketPath)  {  m_strSockPath = szSocketPath; }

protected:
	int 				 m_ndx;

	wxArrayString   	 m_sarrVal;
	wxArrayString   	 m_sarrExpr;

	wxArrayString   	 m_sarrOrigVals;
	wxArrayString   	 m_sarrOrigExpr;

	wxString			 m_strSockPath;
	wxString			 m_strOrigSockPath;

//  bool				 m_bChanged;
	DlogDataContainer*   m_pDataContainer;
};

WX_DEFINE_ARRAY_PTR(DlogColumn*, ArrayOfDlogColumns);


class DlogDataContainer
{
public:
	DlogDataContainer();
	virtual ~DlogDataContainer() { Clear(); }

	void Clear();

	bool InitData(wxString& strError);
	bool InitDlogs(wxString& strError);
	int  InitStreams(wxString& strError);
	bool InitOptions(wxString& strError);

	bool SaveData(wxString& strError);
	bool SaveClients(wxString& strError);
	bool SaveOptions(wxString& strError);
	bool UpdateData(wxString& strError)  {  Clear();  return InitData(strError);  }
	bool IsChanged() const;

//  int FindFirstDlogNdx(unsigned int int mask) const;
	static int FindNextDlogNdx(unsigned int mask, unsigned int dlogFirst = DLUSER0);

	size_t GetClientsCount() const {  return m_arrpClients.GetCount(); }
	DlogEvxioClient* GetClient(const int ndx) {  return m_arrpClients[ndx]; }
	DlogEvxioClient* GetClient(const char* szName, EV_IO_TYPE ioType);

	size_t GetDlogCount() const {  return m_arrpColumns.GetCount(); }
	DlogColumn* GetDlog(const int ndx) const {  return m_arrpColumns[ndx]; }

	static size_t GetMethodsNmb() {   return m_sarrMethods.GetCount();  }
	static const char* GetMethod(int ndx) {   return m_sarrMethods[ndx].c_str();  }
	wxArrayString& GetSarrMethods() {   return m_sarrMethods; }

	static const char* GetDefaultDataViewer();

	size_t GetEvxIOClients(EV_IO_TYPE filterType , ArrayOfEvxioClients& arrClients);

	bool CheckForDlogDestinationsConsistency(ArrayOfDlogColumns& arrFailedDlogs);

	void UpdateDlogClients();

//  const DlogColumn* GetDlog(const int ndx) const {  return m_arrpColumns[ndx]; }


//  OvRow* FindRow(const char* szName);
//  OvRow* InsertRow(const int beforeRow, const char* szParamName);
//  void DeleteRow(const int row);

//  size_t GetRowsNmb() const
//  	   {  return m_arrpOvRows.GetCount(); }
//  OvRow* GetRow(const unsigned int ndx) const
//  	   { return (ndx < GetRowsNmb() ? m_arrpOvRows[ndx] : NULL); }

	bool SetNewValue(const int row, const int col, const char* szValue, wxString& strError);

	bool GetOptionBool(teDlogOptions opt) const {  unsigned int mask = 0x1 << opt;  return ((mask & m_optMask) != 0); }
	void SetOptionBool(teDlogOptions opt, bool bValue) {  unsigned int mask = 0x1 << opt;
														  if(bValue) m_optMask |= mask; else m_optMask &= ~mask; }

/*  bool GetMultisite() 	  const { return m_bMultisite; }
	bool GetExtended()  	  const { return m_bExtended; }
	bool GetAllSegments()     const { return m_bAllSegments; }
	bool GetSummary()   	  const { return m_bSummary; }
	bool GetOutpDevInfo()     const { return m_bOutpDevInfo; }
	bool GetAllTestDescInfo() const { return m_bAllTestDescInfo; }
	bool GetApplyScaling()    const { return m_bApplyScaling; }
*/
	const char* GetFailCount() const { return m_strFailCount.c_str(); }
	const char* GetScanCount() const { return m_strScanCount.c_str(); }
/*
	void SetMultisite(bool bMultisite)  	   { m_bMultisite = bMultisite; }
	void SetExtended(bool bExtended)		   { m_bExtended = bExtended; }
	void SetAllSegments(bool bAllSegments)     { m_bAllSegments = bAllSegments; }
	void SetSummary(bool bSummary)  		   { m_bSummary = bSummary; }
	void SetOutpDevInfo(bool bOutpDevInfo)     { m_bOutpDevInfo = bOutpDevInfo; }
	void SetAllTestDescInfo(bool bAllTestDescInfo) { m_bAllTestDescInfo = bAllTestDescInfo; }
	void SetApplyScaling(bool bApplyScaling)   { m_bApplyScaling = bApplyScaling; }
*/
	void SetFailCount(const char* szFailCount) { m_strFailCount = szFailCount; }
	void SetScanCount(const char* szScanCount) { m_strScanCount = szScanCount; }


protected:
	void UpdateDlogClients(DlogColumn* pDlog);

//  ArrayOfOvRows    m_arrpOvRows;
//  OpVarStruct*	 m_pbufOrignalValues;
	ArrayOfEvxioClients   m_arrpClients;
	ArrayOfDlogColumns    m_arrpColumns;

	unsigned int		  m_optMask;
	wxString			  m_strFailCount;
	wxString			  m_strScanCount;

	unsigned int		  m_optMaskOriginal;
	wxString			  m_strOrgFailCount;
	wxString			  m_strOrgScanCount;

/*  bool				  m_bMultisite;
	bool				  m_bExtended;
	bool				  m_bAllSegments;
	bool				  m_bSummary;
	bool				  m_bOutpDevInfo;
	bool				  m_bAllTestDescInfo;
	bool				  m_bApplyScaling;

	bool				  m_bOrgMultisite;
	bool				  m_bOrgExtended;
	bool				  m_bOrgAllSegments;
	bool				  m_bOrgSummary;
	bool				  m_bOrgOutpDevInfo;
	bool				  m_bOrgAllTestDescInfo;
	bool				  m_bOrgApplyScaling;
*/
	static wxArrayString  m_sarrMethods;

};


//////////////////////////////////////////////////////////////////////////////////////////
//  	GUI  objects
//

class DlgDatalogSetup;

class DatalogSetupGridCtrl : public wxGrid
{
public:
	DatalogSetupGridCtrl(DlgDatalogSetup* pParentDlg);
	virtual ~DatalogSetupGridCtrl();

	void Update();
	const char* GetDlogCellText(const int row, const int col, bool bExpressionMode = false) const;
	void UpdateCellValue(const int row, const int col, bool bUpdateEdtLine = true);
	void EnableColumn(const int col, bool bEnable);
	bool IsColumnDisabled(const int col);
	void InitAttributes();
	bool SetNewValue(const int row, const int col, const char* szValue);

protected:
	void OnPostCreate(wxCommandEvent& event);
	void OnSelectCell(wxGridEvent& event);
	void OnCellLeftDblClick(wxGridEvent& event);
	void OnCellRightClick(wxGridEvent& event);
	void OnRangeSelect(wxGridRangeSelectEvent& event);

//  void OnCellTextChange (wxGridEvent& event);
//  void OnCellEditorStart(wxGridEvent& event);
//  void OnCellEditorClose(wxGridEvent& event);

	void OnMnuClear(wxCommandEvent& event);
	void OnMnuMethFind(wxCommandEvent& event);
	void OnMnuSetMode(wxCommandEvent& event);
	void OnMnuSetEnableExp(wxCommandEvent& event);
	void OnMnuSetFileFreq(wxCommandEvent& event);
	void OnMnuFileDefault(wxCommandEvent& event);
	void OnMnuFileBrowse(wxCommandEvent& event);
	void OnMnuPrinterFind(wxCommandEvent& event);
	void OnMnuPrintEvtEOT(wxCommandEvent& event);
	void OnMnuPrintEvtNone(wxCommandEvent& event);
	void OnMnuDViewNew(wxCommandEvent& event);
	void OnMnuDViewDefault(wxCommandEvent& event);
	void OnMnuDViewSelect(wxCommandEvent& event);
	void OnMnuSetSocket(wxCommandEvent& event);
	void OnMnuSetSocketPath(wxCommandEvent& event);


	//  Data members
	//---------------
	DlgDatalogSetup*	m_pParentDlg;
	wxColor 			m_clrDefBackground;
	wxColor 			m_clrDisabledBkgr;
	wxColor 			m_clrEnabledBkgr;
	wxPoint 			m_mnuItemCoords;

	wxGridCellAttr* 	m_pattrEnabled;
	wxGridCellAttr* 	m_pattrDisabled;

private:

	DECLARE_CLASS(DatalogSetupGridCtrl)

	DECLARE_EVENT_TABLE()
};


class DlgDatalogSetup  :  public wxDialog
{
public:
	DlgDatalogSetup(wxWindow* pParent, int userMode = 0); // production mode by default
	virtual ~DlgDatalogSetup()  {}

	bool InitData(wxString& strError);
	void UpdateButtonsState();
	void UpdateGuiState(bool bUpdateGrid);
	DlogDataContainer* GetDataContainer() {  return &m_dataContainer;  }
	bool IsProductionMode() const {  return (m_userMode == 0); }
	void SetEditValue(const int row, const int col, const char* szText, bool bChangeFocus = false);
	bool IsRdOnly(const int row, const int col) const;
	teDlogDisplayMode GetDisplayMode() const
		{  return (teDlogDisplayMode)m_cmbDisplayMode->GetSelection(); }

	bool NeedToSaveChanges();
	bool SaveData();
	void SaveFromGuiToDataContainer();

	void SetFocusToValueEdtCtrl() {   m_edtValue->SetFocus();  m_edtValue->SetSelection(-1,-1); }

protected:
	void SaveLayout();
	// Event handlers
	void OnClose(wxCloseEvent& event);

	void OnBtnOk(wxCommandEvent& event);
	void OnBtnApply(wxCommandEvent& event);
	void OnBtnDismiss(wxCommandEvent& event);

	void OnOptionChange(wxCommandEvent& event)  {   if(!m_bChanged) { m_bChanged = true; UpdateButtonsState(); }  }
	void OnTextEnter(wxCommandEvent& event);
	void OnDisplayModeChange(wxCommandEvent& event);


	//  Data members
	//---------------
	wxTextCtrl* 			m_edtValue;
	wxChoice*   			m_cmbDisplayMode;
	DatalogSetupGridCtrl*   m_pDlogGridCtrl;

//  wxCheckBox* 			m_cbMultisite;
//  wxCheckBox* 			m_cbExtended;
//  wxCheckBox* 			m_cbAllSegments;
	wxCheckBox* 			m_cbSummary;
//  wxCheckBox* 			m_cbOutpDevInfo;
//  wxCheckBox* 			m_cbAllTestDescInfo;
//  wxCheckBox* 			m_cbApplyScaling;
	wxTextCtrl* 			m_edtFailCount;
	wxTextCtrl* 			m_edtScanCount;

	wxButton*   			m_pbtnApply;
	wxButton*   			m_pbtnOk;

	static wxPoint  		ms_WndPosition;
	static wxSize   		ms_WndSize;

	DlogDataContainer   	m_dataContainer;
	int 					m_userMode; 		// 0 - Production, other value - Engineering
	wxPoint 				m_editingCell;  	// {row, col} of the cell being edited in m_edtValue

	bool					m_bChanged;
private:
	DECLARE_CLASS(DlgDatalogSetup)

	DECLARE_EVENT_TABLE()
};



#endif // _OIC_DLG_DATALOG_SETUP_



