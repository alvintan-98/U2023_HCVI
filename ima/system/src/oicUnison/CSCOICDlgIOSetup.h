#ifndef _OIC_DLG_IO_STREAMS_SETUP_
#define _OIC_DLG_IO_STREAMS_SETUP_

#include <wx/grid.h>
#include <wx/colour.h>
#include "wx/dialog.h"
//#include "evxa/testhead.hxx"
#include "evxa/TestheadConnection.hxx"

class wxButton;

// Classes EvxioClient, client_column and data_columns are inherrited from
// the enVision code (/vobs/ltx_ui/optool/ss_streams.hxx) almost 'as is'

#define SS_ROWS 	    19
#define MAX_DATALOG_NUMBER  10

typedef enum {
	ke_TOGGLE_BLANK,
	ke_TOGGLE_OFF,
	ke_TOGGLE_ON
} te_ToggleState;


class EvxioClient
{
public:
	enum te_StreamType
	{
		ke_NoStream = -1,

		ke_Stdout,
		ke_BootupMsg,
		ke_Stderr,
		ke_Sum,
		ke_Wmap,
		ke_Chrtz,
		ke_Trace,
		ke_Hwt,
		ke_Stdhdr,
		ke_Ocsout,
		ke_Stdin,
		ke_Dluser0,
		ke_Dluser1,
		ke_Dluser2,
		ke_Dluser3,
		ke_Dluser4,
		ke_Dluser5,
		ke_Dluser6,
		ke_Dluser7,
		ke_Dluser8,
		ke_Dluser9
	};

	EvxioClient() { Clear(); }
	virtual ~EvxioClient() { };

	EvxioClient& operator=(const EvxioClient& in)
	{
		if (&in != this)
		{
			m_strName = in.m_strName;
			m_Type = in.m_Type;
			m_Flush = in.m_Flush;
			m_StreamsMask = in.m_StreamsMask;
			m_strSocketCmd = in.m_strSocketCmd;
		}
		return *this;
	}

	void Clear() { m_strName.Empty(); }
	bool IsEmpty() const { return m_strName.IsEmpty(); }
	const char* GetFlushName() const;
	EV_IO_FLUSH GetFlush() const { return m_Flush; }
	const char* GetName() const { return m_strName.c_str(); }
	const char* GetSocketCmd() const { return m_strSocketCmd.c_str(); }
	unsigned int GetStreamsMask() const { return m_StreamsMask; }
	te_ToggleState GetStreamsMaskState(const te_StreamType streamType) const;
	EV_IO_TYPE GetType() const { return  m_Type; }

	bool IsNameMatched(const char* szName, const EV_IO_TYPE type) const
	{
		if(IsEmpty())
			return false;

		return ((type == m_Type) && (0 == m_strName.Cmp(szName)));
	}

	void SetFlush(const EV_IO_FLUSH flush) { m_Flush = flush; }
	void SetName(const char* szName)
	{
		if(szName)
			m_strName = szName;
		else
			Clear();
	}

	void SetStreamsMask(const unsigned int mask) { m_StreamsMask = mask; }
	void SetStreamsMaskState(const te_StreamType streamType, const te_ToggleState state);
	static const char* GetStreamName(const te_StreamType streamType)
		{ return m_StreamsList[streamType].name; }
	static unsigned int GeStreamMask(const te_StreamType streamType)
		{ return m_StreamsList[streamType].mask; }
	void SetSocketCmd(const char* cmd)
	{
		if(cmd)
			m_strSocketCmd = cmd;
		else
			m_strSocketCmd.Empty();
	}

	void SetType(const EV_IO_TYPE type) { m_Type = type; };

	void Initialize(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
					const unsigned int mask, const char* szSocketCmd)
	{
		SetName(szName);
		SetType(type);
		SetFlush(flush);
		SetStreamsMask(mask);
		SetSocketCmd(szSocketCmd);
	}

private:
	wxString		  m_strName;
	EV_IO_TYPE  	  m_Type;
	EV_IO_FLUSH 	  m_Flush;
	unsigned int     m_StreamsMask;
	wxString		  m_strSocketCmd;

	static const struct FlushList
	{
		EV_IO_FLUSH flush;
		const char* name;
	} m_FlushList[4];

	static const struct StreamsList
	{
		unsigned int mask;
		const char* name;
	} m_StreamsList[SS_ROWS];
};


class ClientColumn // a column in the spreadsheet
{
public:
	EvxioClient   m_clientCurrent;
	EvxioClient   m_clientEvxioTable;
	EvxioClient   m_clientRemoved;

	ClientColumn() { Clear(); }
	virtual ~ClientColumn() {};

	void Clear(bool bClearEvxioTbl = false);
	void Initialize(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
					const unsigned int mask, const char* szSocketCmd, bool bFromEvxaData = false);
	bool IsChanged();
	bool IsNameMatched(const char* szName, EV_IO_TYPE type)
		{ return (m_clientCurrent.IsNameMatched(szName, type) || m_clientRemoved.IsNameMatched(szName, type)); }
	bool IsNameOrTypeChanged();
	void Remove() { m_clientRemoved = m_clientCurrent; m_clientCurrent.Clear(); }
	void Restore() { m_clientCurrent = m_clientRemoved; m_clientRemoved.Clear(); }
};


WX_DEFINE_ARRAY_PTR(ClientColumn*, ArrayOfClientColumns);

class DataContainer  // container class to hold the column pointers
{
public:
	DataContainer()  {}
	virtual ~DataContainer() { Clear(); }

	void Clear();

	bool InitData(wxString& strError);
	bool SaveData(wxString& strErr);
	ClientColumn* AddNewColumn(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
							   const unsigned int mask, const char* szSocketCmd = "",
							   bool bFromEvxaData = false);

	int GetColumnsNmb() { return m_arrColumns.GetCount(); }
	ClientColumn* GetColumn(int ndx)  {  return (ndx < 0  ||  ndx >= (int)m_arrColumns.GetCount() ? NULL : m_arrColumns[ndx]); }

	ClientColumn* FindColumn(const char* szName, EV_IO_TYPE type);

	bool IsChanged();

	int GetFreePrinters(wxArrayString& sarrPrinters, int* pndxDefaultPrinter = NULL);

private:
	ArrayOfClientColumns	m_arrColumns;
	wxArrayString   		m_sarrPrinters;
	const char* 			m_szDefaultPrinter;
};


//////////////////////////////////////////////////////////////////////////////////////////
//  	GUI  objects
//

class DlgIOStreamsSetup;


class IOSetupGridCtrl : public wxGrid
{
public:
	IOSetupGridCtrl(DlgIOStreamsSetup* pParentDlg);
	virtual ~IOSetupGridCtrl();

	void UpdateColumn(const unsigned int col);
	void UpdateAllColumns();

	ClientColumn* GetColumn(const unsigned int col);
	ClientColumn* AddNewColumn(const char* szName, EV_IO_TYPE type, EV_IO_FLUSH flush,
								const unsigned int mask, const char* szSocketCmd = "");
private:
	void OnCellRightClick(wxGridEvent& event);
	void OnCellDblClick(wxGridEvent& event);

	void OnPostCreate(wxCommandEvent& event);

	void DoNothing(wxGridEvent& event) {}
	void OnRangeSelect(wxGridRangeSelectEvent& event);

	void OnMnuDataviewer(wxCommandEvent& event);
	void OnMnuFile(wxCommandEvent& event);
	void OnMnuPrinter(wxCommandEvent& event);
	void OnMnuSocket(wxCommandEvent& event);
	void OnMnuSocketPath(wxCommandEvent& event);
	void OnMnuRemove(wxCommandEvent& event);
	void OnMnuRestore(wxCommandEvent& event);
	void OnMnuPrnEvtEndOfTest(wxCommandEvent& event);
	void OnMnuPrnEvtNone(wxCommandEvent& event);

	DlgIOStreamsSetup*  	m_pParentDlg;
	wxColor 				m_clrDefBackground;
	wxPoint 				m_mnuItemCoords;


	DECLARE_CLASS(IOSetupGridCtrl)

	DECLARE_EVENT_TABLE()
};

class DlgIOStreamsSetup  :  public wxDialog
{
public:
	DlgIOStreamsSetup(wxWindow* pParent);
	virtual ~DlgIOStreamsSetup()  {}

	bool InitData(wxString& strError);
	bool CheckForValidWritableFile(const wxString& strFile, wxString& strErr);
	void UpdateButtonsState();
	DataContainer* GetDataContainer() {  return &m_dataContainer;  }
protected:
	void SaveLayout();

	// Event handlers
	void OnClose(wxCloseEvent& event);

	void OnBtnOk(wxCommandEvent& event);
	void OnBtnApply(wxCommandEvent& event);
	void OnBtnDismiss(wxCommandEvent& event);

	IOSetupGridCtrl*		m_pIOListCtrl;
	wxButton*   			m_pbtnApply;
	wxButton*   			m_pbtnOk;
	DataContainer   		m_dataContainer;

	static wxPoint  		ms_WndPosition;
	static wxSize   		ms_WndSize;

	bool					m_bHasChanged;

private:
	DECLARE_CLASS(DlgIOStreamsSetup)

	DECLARE_EVENT_TABLE()
};



#endif // _OIC_DLG_IO_STREAMS_SETUP_

