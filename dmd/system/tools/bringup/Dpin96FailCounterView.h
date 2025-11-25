// Dpin96FailCounterView.h: interface for the CSCDpin96FailCounterView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DPIN96_FAIL_COUNTER_VIEW
#define DPIN96_FAIL_COUNTER_VIEW

#include "InteractView.h"
#include "system/tools/bringup/ChanSelCombo.h"

class CSCDpin96FailCounterView:public CSCInteractView
{
	DECLARE_DYNAMIC_CLASS(CSCDpin96FailCounterView)
		
public:
	CSCDpin96FailCounterView();
	virtual ~ CSCDpin96FailCounterView();
	void CreateView();
	
	//event handlers
	void OnCellValueChanged(ngrid::wxGridEvent & event);
	
protected:
    void SetAttributes();
	
private:
	DECLARE_EVENT_TABLE()
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCDpin96FailCounterGrid

class WXDLLEXPORT CSCDpin96FailCounterGrid:public CSCGrid
{
public:
	
	CSCDpin96FailCounterGrid(wxWindow * parent,
		wxWindowID id,
		const wxPoint & pos = wxDefaultPosition,
		const wxSize & size = wxDefaultSize,
		long style = wxWANTS_CHARS,
		const wxString & name = wxPanelNameStr);
	
	static wxString gridColLabel[];
	
};

enum EDpin96FailCounterGridColumns
{
	A_Over = 0, A_Value, B_Over, B_Value
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCDpin96FailCounterGridTable
//////////////////////////////////////////////////////////////////////////////////////
class CSCDpin96FailCounterGridTable:public CSCUintGridTable
{
public:
	CSCDpin96FailCounterGridTable(CSCBuCommon::EDataRadix eDataRadix,
		const ChanRangeList * pChanRangeList);
	virtual ~ CSCDpin96FailCounterGridTable();
	
	virtual wxString GetRowLabelValue(int row);
	virtual wxString GetColLabelValue(int col);
	
	virtual void
		SetValue(int row, int col, const wxString & value);
	virtual wxString
		GetValue(int row, int col);
	
	unsigned int
		GetCellMaxValue()
    {
        return m_uiCellMaxValue;
    };
	
    bool
		CompareCellMax(unsigned int uiUserData)
    {
        return uiUserData <= m_uiCellMaxValue;
    };
	
private:
	unsigned int (*m_arrChnlGrps)[2];
	unsigned int m_uiCellMaxValue;
};

//-------------------------------------------------------------------------------
//              CSCDpin96FailCounterGridCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCDpin96FailCounterGridCellEditor:public
ngrid::wxGridCellNumberEditor
{
public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
	CSCDpin96FailCounterGridCellEditor(CSCDpin96FailCounterGridTable * pGridTable, int min = -1, int max = -1):
	  wxGridCellNumberEditor(min, max), m_pGridTable(pGridTable) {
	  };
	  
	  virtual void
		  Create(wxWindow * parent, wxWindowID id, wxEvtHandler * evtHandler);
	  
	  virtual void
		  BeginEdit(int row, int col, ngrid::wxGrid * grid);
	  virtual bool
		  EndEdit(int row, int col, ngrid::wxGrid * grid);
	  
protected:
    // string representation of m_valueOld
    virtual wxString GetString()const;
	
protected:
    CSCDpin96FailCounterGridTable * m_pGridTable;
    wxString
        m_strOldValue;
    unsigned int
        m_valueOld;
};


//-------------------------------------------------------------------------------
//              CSCDpin96FailCounterGridCellRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
CSCDpin96FailCounterGridCellRenderer:
public
ngrid::wxGridCellNumberRenderer
{
public:
    CSCDpin96FailCounterGridCellRenderer(CSCDpin96FailCounterGridTable * pGridTable):
	  ngrid::wxGridCellNumberRenderer(),
		  m_pGridTable(pGridTable)
	  {
	  };
	  
	  virtual void
		  Draw(ngrid::wxGrid & grid,
		  ngrid::wxGridCellAttr & attr,
		  wxDC & dc, const wxRect & rect, int row, int col, bool isSelected);
	  
protected:
#ifndef BU_WXWIN_2_8
    virtual wxString GetString(ngrid::wxGrid & grid, int row, int col);
#else    
    virtual wxString GetString(const ngrid::wxGrid & grid, int row, int col);
#endif
	
protected:
    CSCDpin96FailCounterGridTable * m_pGridTable;
};

#endif // DPIN96_FAIL_COUNTER_VIEW
