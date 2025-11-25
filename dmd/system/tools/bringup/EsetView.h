// EsetView.h: interface for the CSCEsetView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef ESET_VIEW
#define ESET_VIEW

#include "InteractView.h"
#include "system/tools/bringup/ChanSelCombo.h"

class CSCBringupFrame;
class wxMDIChildFrame;

class wxSpinCtrl;
class wxTextCtrl;
class wxToggleButton;
//class CSCGridHorizontalHeader;
//class CSCGridColumnLabelItem;

class CSCEsetView:public CSCInteractView
{
    friend class CSCEsetDoc;

      DECLARE_DYNAMIC_CLASS(CSCEsetView)
  public:

      CSCEsetView():CSCInteractView()
    {
        m_pGrid = NULL;
    }
     ~CSCEsetView();

    //event handlers
    void OnSize(wxSizeEvent & event);
    void OnCellValueChanged(ngrid::wxGridEvent & event);
    void OnGridEditorShown(ngrid::wxGridEvent & event);

#ifndef BU_WXWIN_2_8
    void OnUramAddrChanged(wxCommandEvent & event);
    void OnTsetChanged(wxCommandEvent & event);
    void OnFsetChanged(wxCommandEvent & event);
#else
    void OnUramAddrChanged(wxSpinEvent & event);
    void OnTsetChanged(wxSpinEvent & event);
    void OnFsetChanged(wxSpinEvent & event);
#endif

    void OnPeriodChanged(wxCommandEvent & event);

    void OnUpdateUramAddrChanged(wxUpdateUIEvent & event);
    void OnUpdateTsetChanged(wxUpdateUIEvent & event);
    void OnUpdateFsetChanged(wxUpdateUIEvent & event);
    void OnUpdatePeriodChanged(wxUpdateUIEvent & event);

    wxString GetDfltPeroid();
    void SetDfltPeroid(wxString strPeriod);
    void OnCalibrated(wxCommandEvent & event);
    bool IsCalibrated();

    void WritePeriod(wxString strData );
    void AutoSizeColumns();

  private:
    virtual void CreateView();


  private:
    ngrid::wxGrid * CreateGrid();
    wxSizer *SetPanelItems(wxWindow * parent, bool call_fit =
                           TRUE, bool set_sizer = TRUE);

  private:
    wxPanel * m_pPanel;
    int m_iPanelHeight;

  private:                     //controls
    wxToggleButton * m_pCalibrated;
    wxSpinCtrl *m_pUramTsetFset;
    wxSpinCtrl *m_pTset;
    wxSpinCtrl *m_pFset;
    wxTextCtrl *m_pPeriod;
    wxString m_strSelectCellData;
/*
	CSCGridHorizontalHeader* m_pHorizHeader;
	CSCGridColumnLabelItem *m_pEdgeLabel[4];
	CSCGridColumnLabelItem *m_pTsetLabel[4];
	CSCGridColumnLabelItem *m_pFsetLabel[4];
*/
    DECLARE_EVENT_TABLE()
};


////////////////////////////////////////////////////////////////////////////////////////////
//          CSCESetGrid
////////////////////////////////////////////////////////////////////////////////////////////

class WXDLLEXPORT CSCESetGrid:public CSCGrid
{

  public:

    CSCESetGrid(bool bCalibrated, wxWindow * parent,
                wxWindowID id,
                const wxPoint & pos = wxDefaultPosition,
                const wxSize & size = wxDefaultSize,
                long style = wxWANTS_CHARS,
                const wxString & name = wxPanelNameStr);
    ~CSCESetGrid();

    void SetColWidths();   

    void  AutoSizeColumn( int col, bool setAsMin = TRUE );
    void SaveColsAutoSize();

    // virtual void DrawColLabels( wxDC& dc,const wxArrayInt& cols );
    virtual void DrawColLabel(wxDC & dc, int col);
    void DrawColLabel_0(wxDC & dc, int col);

    virtual void XYToCols(int col, int x, int y, wxArrayInt & cols);
    void XYToCols_0(int col, int x, int y, wxArrayInt & cols);
    virtual int XToEdgeOfCols(int x, int y);

//  virtual wxString GetColLabelValueInCol( int col, int subcol );

    void SetCalibr(bool bCalib);

    virtual void FindApprop(int &iCheckCol);
  protected:
      bool m_bCalibrated;

  private:
    int internalXToCol_0(int coord);


    void DrawTextRectangle_0(wxDC & dc, const wxString &, const wxRect &,
                             int horizontalAlignment = wxALIGN_LEFT,
                             int verticalAlignment = wxALIGN_TOP);


  private:
      wxArrayInt m_iRemovedCols;
      int* m_colsSize;

};


//-------------------------------------------------------------------------------
//      CSCESetGridTable          
//-------------------------------------------------------------------------------
#define FORMATS 65

struct ESetTableColData
{
    ESetTableColData():m_sRaw(wxEmptyString), m_sDrive1(wxEmptyString),
        m_sDrive2(wxEmptyString), m_sFSet(wxEmptyString)
    {
    };

    wxString m_sRaw;
    wxString m_sDrive1;
    wxString m_sDrive2;

    wxString m_sFSet;
};


class CSCESetGridTable:public CSCRBitGridTable
{
  public:
    CSCESetGridTable(CSCESetGrid * pGrid, ChanRangeList * pChanRangeList);
    virtual ~ CSCESetGridTable();
    virtual wxString GetTypeName(int row, int col);

    virtual wxString GetValue(int row, int col);
    virtual void SetValue(int row, int col, const wxString & value);

    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

    virtual bool CanGetValueAs(int row, int col, const wxString & typeName);
    virtual bool CanSetValueAs(int row, int col, const wxString & typeName);

    void SetColsInOne(int nColsInOneCol)
    {
        m_nColsInOneCol = nColsInOneCol;
    }

  protected:
    static wxString gridColLabelAll[];  //=    { "E1", "TSET", "FSet"};    

    static wxString gridColLabel[];     // =    { "TSet", "FSet"};  
    static unsigned int gridColWidths[];

  public:
    static wxString m_arrFormats[];

  private:
    int m_nColsInOneCol;
    CSCESetGrid *m_pGrid;

    unsigned int (*m_arrChnlGrps)[2];
};

//-------------------------------------------------------------------------------
//              CSCESetGridTSetEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCESetGridTSetEditor:public
    ngrid::wxGridCellNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCESetGridTSetEditor(CSCESetGridTable * pGridTable, int min = -1, int max = -1):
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
    CSCESetGridTable * m_pGridTable;
    wxString
        m_strOldValue;
};

//-------------------------------------------------------------------------------
//              CSCESetGridTSetRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCESetGridTSetRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCESetGridTSetRenderer(CSCESetGridTable * pGridTable):
    wxGridCellNumberRenderer(),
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
    CSCESetGridTable * m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCESetGridFSetEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCESetGridFSetEditor:
    public
    ngrid::wxGridCellChoiceEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
    CSCESetGridFSetEditor(CSCESetGridTable * pGridTable);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);
    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

  protected:
    // string representation of m_valueOld
    virtual
        wxString
    GetString() const;

  protected:
    CSCESetGridTable *
        m_pGridTable;
    wxString
        m_strOldValue;
    unsigned int
        m_uiOldValue;
    int
        m_iOldPos;
};

//-------------------------------------------------------------------------------
//              CSCESetGridFSetRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCESetGridFSetRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCESetGridFSetRenderer(CSCESetGridTable * pGridTable):
    wxGridCellNumberRenderer(),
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
    CSCESetGridTable * m_pGridTable;
};

#endif // ESET_VIEW
