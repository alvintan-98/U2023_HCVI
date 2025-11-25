// HistoryRamView.h: interface for the CSCHistoryRamView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef HISTORYRAM_VIEW
#define HISTORYRAM_VIEW

#include "InteractView.h"

//#define GRID_COLUMNS 40

class CSCHistoryRamView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCHistoryRamView)

  public:
    CSCHistoryRamView();
    virtual ~ CSCHistoryRamView();
    void CreateView();
    void AddrRadixChange(wxString strAddrRadix);

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);
    //static wxColor m_BackClr;
    //static wxColor m_DisBackClr;
    //static wxColour m_clrDisable;
  protected:
    void SetAttributes();

  private:
      DECLARE_EVENT_TABLE()

};

////////////////////////////////////////////////////////////////////////////////////////////
//          CSCHistoryRamGrid
////////////////////////////////////////////////////////////////////////////////////////////

class WXDLLEXPORT CSCHistoryRamGrid:public CSCGrid
{

  public:

    CSCHistoryRamGrid(wxWindow * parent,
                      wxWindowID id,
                      const wxPoint & pos = wxDefaultPosition,
                      const wxSize & size = wxDefaultSize,
                      long style = wxWANTS_CHARS,
                      const wxString & name = wxPanelNameStr);

    void SetChannelCount(int iChnlCount)
    {
        m_iChnlCount = iChnlCount;
    }
    void SetColWidths();

    virtual void DrawRowLabel(wxDC & dc, int row);

    //virtual void DrawColLabel( wxDC& dc, int col );   

  public:

    wxString GetGridColLabel(int i)
    {
        return gridColLabel[i];
    }

    unsigned int GetPgHstAdd()
    {
        return m_uiPgHstAdd;
    };
    void SetPgHstAdd(unsigned int uiPgHstAdd)
    {
        m_uiPgHstAdd = uiPgHstAdd;
    };


  protected:
    static wxString gridColLabel[];

  private:
    int m_iChnlCount;
    unsigned int m_uiPgHstAdd;
};


////////////////////////////////////////////////////////////////////////////////
//      CSCHistoryRamGridTable          
//
enum EColumns
{
    uRAM = 0, A, T, C_Cycle, L_0, L_1, L_2, L_3,
    Repeat, Match, C_Refresh, Fail_Reg, DDUT_Reg, Addr, LVM_Cycle, x_1, y_1,
        z_1, x_2, y_2, z_2,
    D_1, D_2, Stack_Addr
};

class CSCHistoryRamGridTable:public CSCBitGridTable     //CSCRBitGridTable
{
  public:
    CSCHistoryRamGridTable(CSCHistoryRamGrid * pGrid,
                           int iFrom, int iTo,
                           CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                           const wxArrayString & arChannLabels,
                           unsigned int *pColWidths);
     ~CSCHistoryRamGridTable()
    {
        Deletes();
    };

    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

    ULLONG GetValueAsULLong(int row, int col);
    void SetValueAsULLong(int row, int col, ULLONG value);

    virtual wxString GetValue(int row, int col);
    virtual void SetValue(int row, int col, const wxString & value);

  protected:
    void Init(unsigned int uiRows, unsigned int uiCols,
              unsigned int *pColWidths, int iLongSize = 64);
    void Deletes();

  protected:
    unsigned int m_uiRowIntWidth;

    unsigned int *m_puiBefColInts;
    unsigned int *m_puiColOffsets;

    ULLONG(*m_puiColMasks)[2];
    int *m_puiColShs;


    int m_iLongSize;

  private:
    int m_iFrom;
    int m_iTo;

    wxArrayString m_arChannLabels;

    CSCHistoryRamGrid *m_pGrid;
};

//-------------------------------------------------------------------------------
//              CSCHistoryRamGridCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCHistoryRamGridCellEditor:public
    ngrid::wxGridCellNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCHistoryRamGridCellEditor(CSCBitGridTable * pGridTable, int min = -1, int max = -1):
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
    CSCBitGridTable * m_pGridTable;
    wxString
        m_strOldValue;
    ULLONG
        m_valueOld;
};


//-------------------------------------------------------------------------------
//              CSCHistoryRamGridCellRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCHistoryRamGridCellRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCHistoryRamGridCellRenderer(CSCBitGridTable * pGridTable):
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
    CSCBitGridTable * m_pGridTable;
};






#endif // HISTORYRAM_VIEW
