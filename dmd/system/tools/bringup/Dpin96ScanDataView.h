// Dpin96ScanDataView.h: interface for the CSCDpin96ScanDataView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DPIN96_SCAN_DATA_VIEW
#define DPIN96_SCAN_DATA_VIEW

#include "InteractView.h"

#define SCAN_DATA_COL_COUNT 74
#define SCAN_DATA_COL_COUNT_HALF 37

//-------------------------------------------------------------------------------
//              CSCDpin96ScanDataView 
//-------------------------------------------------------------------------------

class
CSCDpin96ScanDataView:
public
CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCDpin96ScanDataView)
public:
	
    CSCDpin96ScanDataView();
    virtual ~
		CSCDpin96ScanDataView();
	
    //event handlers
    void
		OnCellValueChanged(ngrid::wxGridEvent & event);
	
    virtual void
		AddrRadixChange(wxString strAddrRadix);

	 void SetAttributes();
	
private:
    virtual void
		CreateView();
	
    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDpin96ScanDataGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
CSCDpin96ScanDataGrid:
public
CSCGrid
{
public:
	
    CSCDpin96ScanDataGrid(wxWindow * parent,
		wxWindowID id,
		const wxPoint & pos = wxDefaultPosition,
		const wxSize & size = wxDefaultSize,
		long style = wxWANTS_CHARS,
		const wxString & name = wxPanelNameStr);
	
	wxString GetGridColLabel(int i);

	void SetColWidths();
};

//-------------------------------------------------------------------------------
//              CSCDpin96ScanDataGridTable 
//-------------------------------------------------------------------------------

class
CSCDpin96ScanDataGridTable : public CSCRBitGridTable
{
public:
    CSCDpin96ScanDataGridTable(CSCDpin96ScanDataGrid * pGrid, int iFrom, int iTo,
		CSCBuCommon::EDataRadix eAddrRadix, int iCols, unsigned int *pColWidths,
		CSCBuCommon::EDataRadix eDataRadix = CSCBuCommon::DATA_HEX);
	
	virtual wxString
		GetRowLabelValue(int row);
    virtual wxString
		GetColLabelValue(int col);
	
	virtual wxString
		GetValue(int row, int col);
	
	CSCBuCommon::EDataRadix
		GetDataRadix() const
    {
        return
            m_eDataRadix;
    };
    void
		SetDataRadix(CSCBuCommon::EDataRadix eDataRadix)
    {
        m_eDataRadix = eDataRadix;
    };

	virtual long
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, long value);

	bool
		CompareCellMax(unsigned int uiUserData, int col);

	unsigned int *
    TableRowData(int row)
    {
		return m_grdata + row * m_uiRowIntWidth;
	}
	
protected:
    CSCBuCommon::EDataRadix m_eDataRadix;
	
private:
    int m_iFrom;
    int m_iTo;
	
	
    CSCDpin96ScanDataGrid *m_pGrid;
};

//-------------------------------------------------------------------------------
//              CSCDpin96ScanDataGridCellRenderer 
//-------------------------------------------------------------------------------

// the default renderer for the cells containing numeric (long) data
class WXDLLEXPORT
CSCDpin96ScanDataGridCellRenderer:
public
ngrid::wxGridCellNumberRenderer
{
public:
    CSCDpin96ScanDataGridCellRenderer(CSCDpin96ScanDataGridTable * pGridTable):
	  ngrid::wxGridCellNumberRenderer(),
		  m_pGridTable(pGridTable)
	  {
	  };
	  
protected:
	
#ifndef BU_WXWIN_2_8
    virtual wxString GetString(ngrid::wxGrid & grid, int row, int col);
#else    
    virtual wxString GetString(const ngrid::wxGrid & grid, int row, int col);
#endif
	
protected:
    CSCDpin96ScanDataGridTable * m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCDpin96ScanDataGridCellEditor 
//-------------------------------------------------------------------------------
class WXDLLEXPORT
CSCDpin96ScanDataGridCellEditor:
public
ngrid::wxGridCellNumberEditor
{
public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
	CSCDpin96ScanDataGridCellEditor(CSCDpin96ScanDataGridTable * pGridTable, int min = -1, int max = -1):
	  ngrid::wxGridCellNumberEditor(min, max), m_pGridTable(pGridTable) {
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
    CSCDpin96ScanDataGridTable * m_pGridTable;
};

#endif // DPIN96_SCAN_DATA_VIEW
