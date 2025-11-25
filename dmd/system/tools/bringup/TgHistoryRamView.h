// TgHistoryRamView.h: interface for the CSCTgHistoryRamView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef TGHISTORYRAM_VIEW
#define TGHISTORYRAM_VIEW

#include "InteractView.h"

class CSCTgHistoryRamView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCTgHistoryRamView)

  public:
    CSCTgHistoryRamView();
    virtual ~ CSCTgHistoryRamView();
    void CreateView();
    void AddrRadixChange(wxString strAddrRadix);

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);

  protected:
    void SetAttributes();

  private:
      DECLARE_EVENT_TABLE()

};

////////////////////////////////////////////////////////////////////////////////////////////
//          CSCTgHistoryRamGrid
////////////////////////////////////////////////////////////////////////////////////////////

class WXDLLEXPORT CSCTgHistoryRamGrid:public CSCComboGrid
{

  public:

    CSCTgHistoryRamGrid(wxWindow * parent,
                        wxWindowID id,
                        const wxPoint & pos = wxDefaultPosition,
                        const wxSize & size = wxDefaultSize,
                        long style = wxWANTS_CHARS,
                        const wxString & name = wxPanelNameStr);

    void SetColWidths();

    virtual void OnTgChannelChange(wxCommandEvent & event);

    wxString GetGridColLabel(int i)
    {
        return gridColLabel[i % 8];
    }
	
  protected:
    static wxString gridColLabel[];

};


////////////////////////////////////////////////////////////////////////////////
//      CSCTgHistoryRamGridTable          
//

class CSCTgHistoryRamGridTable:public CSCRBitGridTable
{
  public:
    CSCTgHistoryRamGridTable(CSCTgHistoryRamGrid * pGrid, int iFrom, int iTo,
                             CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                             unsigned int *pColWidths);

    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

    virtual wxString GetValue(int row, int col);
    virtual void SetValue(int row, int col, const wxString & value)
    {
        return;
    }

    static int m_iEdgeCols;
    static int m_iFailColOffset;
    static int m_iStrobColOffset;

  private:
    int m_iFrom;
    int m_iTo;


    CSCTgHistoryRamGrid *m_pGrid;
};

//-------------------------------------------------------------------------------
//              CSCTgHistoryRamGridCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCTgHistoryRamGridCellEditor:public
    ngrid::wxGridCellNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCTgHistoryRamGridCellEditor(CSCTgHistoryRamGridTable * pGridTable, int min = -1, int max = -1):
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
    CSCTgHistoryRamGridTable * m_pGridTable;
    wxString
        m_strOldValue;
    long
        m_valueOld;
};


//-------------------------------------------------------------------------------
//              CSCTgHistoryRamGridCellRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCTgHistoryRamGridCellRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCTgHistoryRamGridCellRenderer(CSCTgHistoryRamGridTable * pGridTable):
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
    CSCTgHistoryRamGridTable * m_pGridTable;
};






#endif // TGHISTORYRAM_VIEW
