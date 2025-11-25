// DramView.h: interface for the CSCDramView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef DRAM_VIEW
#define DRAM_VIEW

#include "MemRawView.h"

class CSCBringupFrame;
class wxMDIChildFrame;
class CSCDram;

//#define READ_DYNAMIC

//-------------------------------------------------------------------------------
//              CSCDramView 
//-------------------------------------------------------------------------------

class CSCDramView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCDramView)
  public:

    CSCDramView();
    virtual ~ CSCDramView();

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);

    static wxColor m_TextInitClr;
    static wxColor m_TextChngClr;
    static wxColor m_BackClr;

    static wxColor m_DiffTextClr;
    static wxColor m_DiffBackClr;

    virtual void AddrRadixChange(wxString strAddrRadix);
  private:
      virtual void CreateView();

      DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDramGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCDramGrid:public CSCGrid
{

  public:

    CSCDramGrid(wxWindow * parent,
                wxWindowID id,
                const wxPoint & pos = wxDefaultPosition,
                const wxSize & size = wxDefaultSize,
                long style = wxWANTS_CHARS,
                const wxString & name = wxPanelNameStr);

    void SetGroupsCount(int iGroups)
    {
        m_iChnlGroups = iGroups;
    }

    virtual void SetColWidths();

	virtual int GetStartColumn(int dragRowOrCol);

  protected:
    int m_iChnlGroups;

};

//-------------------------------------------------------------------------------
//              CSCDramGridTable 
//-------------------------------------------------------------------------------
/*
class CSCDramGridTable : public CSCUintGridTable
{
public:
   CSCDramGridTable(CSCDramGrid* pGrid, int iFrom, int iTo, CSCBuCommon::EDataRadix eAddrRadix, int iIntWidth, int iBitWidth, int iCols);//left for sram
   CSCDramGridTable(CSCDramGrid* pGrid, int iFrom, int iTo, CSCBuCommon::EDataRadix eAddrRadix, int iIntWidth, int iBitWidth, int iCols, const wxArrayString& arColLabels);

   virtual ~CSCDramGridTable();

   virtual wxString GetRowLabelValue( int row );
   virtual wxString GetColLabelValue( int col );
   virtual wxString GetColLabelValueInCol( int iCol, int subCol );

    virtual wxString GetValue( int row, int col );
    virtual void SetValue( int row, int col, const wxString& value );

    virtual long GetValueAsLong( int row, int col );
    virtual void SetValueAsLong( int row, int col, long value );
   
   void SetDramI( CSCDram* pDram) {m_pDram = pDram; };
   unsigned int* TableRowData(int row) {return m_grdata + row * m_iIntWidth;};

protected:
   long GetAddrValue( int row, int col );

public:
   static void SetAddrValue( unsigned int* pAddrData, int col, long value );

private:
   int m_iBitWidth;
   int m_iIntWidth;
   int m_iFrom;
   int m_iTo;

protected:
    static wxString gridColLabelAll[] ;//=    { "Chnl", " O", " N", " M"};        
    static wxString gridColLabel[];// =    { " O", " N", " M"};

    static wxString gridColLabelSec[];// { "STIL tag", "Fc_start", "Fc_end", "ICS ", "repeat", "TSET", "FSET"};

  
private:
   int m_nColsInOneCol;
   CSCDramGrid* m_pGrid;
   wxArrayString m_colLabels;
   int m_iChnlGroups;


   CSCDram* m_pDram;
#ifdef READ_DYNAMIC
   unsigned int* m_pReadFlgs; 
   unsigned int m_uiReadFlgSize;
#endif //READ_DYNAMIC
};
*/

class CSCDramGridTable:public CSCRBitGridTable
{
  public:
    CSCDramGridTable(CSCDramGrid * pGrid, int iFrom, int iTo,
                     CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                     const wxArrayString & arColLabels,
                     unsigned int *pColWidths);

      virtual ~ CSCDramGridTable();

    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);
    virtual wxString GetColLabelValueInCol(int iCol, int subCol);

    virtual wxString GetValue(int row, int col);
    virtual void SetValue(int row, int col, const wxString & value);

    virtual long GetValueAsLong(int row, int col);
    virtual void SetValueAsLong(int row, int col, long value);

    void SetDramI(CSCDram * pDram)
    {
        m_pDram = pDram;
    };
    unsigned int *TableRowData(int row)
    {
        return m_grdata + row * m_uiRowIntWidth;
    };


    static wxString gridColLabelAll[];  //=    { "Chnl", " O", " N", " M"};        
    static wxString gridColLabel[];     // =    { " O", " N", " M"};

  public:                      //? for editor
    static wxString gridContrlColLabel[];

  private:
    int m_iFrom;
    int m_iTo;

  protected:
    CSCDramGrid * m_pGrid;

    int m_nColsInOneCol;
    wxArrayString m_colLabels;
    int m_iChnlGroups;

    CSCDram *m_pDram;
};

//-------------------------------------------------------------------------------
//              CSCDramGridCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCDramGridCellEditor:public
    ngrid::wxGridCellNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCDramGridCellEditor(int min = -1, int max = -1):
    wxGridCellNumberEditor(min, max) {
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
    wxString m_strOldValue;
};

//-------------------------------------------------------------------------------
//              CSCDramGridCellRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCDramGridCellRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCDramGridCellRenderer():
    wxGridCellNumberRenderer()
    {
    };

  protected:
#ifndef BU_WXWIN_2_8
    virtual wxString GetString(ngrid::wxGrid & grid, int row, int col);
#else    
    virtual wxString GetString(const ngrid::wxGrid & grid, int row, int col);
#endif

};

//-------------------------------------------------------------------------------
//              CSCDramRawView 
//-------------------------------------------------------------------------------

class
    CSCDramRawView:
    public
    CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCDramRawView)
  public:

    CSCDramRawView();
    virtual ~
    CSCDramRawView();

    //event handlers
    void
    OnCellValueChanged(ngrid::wxGridEvent & event);

// static wxColor m_TextInitClr;
// static wxColor m_TextChngClr;
// static wxColor m_BackClr;

// static wxColor m_DiffTextClr;
// static wxColor m_DiffBackClr;
    virtual void
    AddrRadixChange(wxString strAddrRadix);

  private:
    virtual void
    CreateView();

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDramRawGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCDramRawGrid:
    public
    CSCGrid
{
  public:

    CSCDramRawGrid(wxWindow * parent,
                   wxWindowID id,
                   const wxPoint & pos = wxDefaultPosition,
                   const wxSize & size = wxDefaultSize,
                   long style = wxWANTS_CHARS,
                   const wxString & name = wxPanelNameStr);

};

//-------------------------------------------------------------------------------
//              CSCDramRawGridTable 
//-------------------------------------------------------------------------------

class
    CSCDramRawGridTable:
    public
    CSCMemRawGridTable
{
  public:
    CSCDramRawGridTable(CSCDramRawGrid * pGrid, int iFrom, int iTo,
                        CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                        CSCBuCommon::EDataRadix eDataRadix =
                        CSCBuCommon::DATA_HEX);

    virtual ~
    CSCDramRawGridTable();

    virtual wxString
    GetRowLabelValue(int row);
    virtual wxString
    GetColLabelValue(int col);

    virtual long
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, long value);

    //void SetDramI( CSCDram* pDram) {m_pDram = pDram; };
    unsigned int *
    TableRowData(int row)
    {
        return m_grdata + row * m_pGrid->GetNumberCols();
    };

  private:
    CSCDramRawGrid * m_pGrid;
};

//-------------------------------------------------------------------------------
//              CSCDramFailCapView 
//-------------------------------------------------------------------------------

class
    CSCDramFailCapView:
    public
    CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCDramFailCapView)
  public:

    CSCDramFailCapView();
    virtual ~
    CSCDramFailCapView();

    //event handlers
    void
    OnCellValueChanged(ngrid::wxGridEvent & event);

    static wxColor
        m_TextInitClr;
    static wxColor
        m_TextChngClr;
    static wxColor
        m_BackClr;

    static wxColor
        m_DiffTextClr;
    static wxColor
        m_DiffBackClr;

    virtual void
    AddrRadixChange(wxString strAddrRadix);
  private:
    virtual void
    CreateView();

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDramFailCapGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCDramFailCapGrid:
    public
    CSCGrid
{

  public:

    CSCDramFailCapGrid(int iColInFirst, wxWindow * parent,
                       wxWindowID id,
                       const wxPoint & pos = wxDefaultPosition,
                       const wxSize & size = wxDefaultSize,
                       long style = wxWANTS_CHARS,
                       const wxString & name = wxPanelNameStr);

    void
    SetChnlCount(int iGroups)
    {
        m_iChnlCount = iGroups;
    }
    void
    SetColWidths();

	virtual int GetStartColumn(int dragRowOrCol);

  protected:
    int
        m_iColInFirst;
    int
        m_iChnlCount;

};

//-------------------------------------------------------------------------------
//              CSCDramFailCapGridTable 
//-------------------------------------------------------------------------------
class
    CSCDramFailCap;
class
    CSCDramFailCapGridTable:
    public
    CSCRBitGridTable
{
  public:
    CSCDramFailCapGridTable(CSCDramFailCapGrid * pGrid, int iFrom, int iTo,
                            CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                            const wxArrayString & arColLabels,
                            unsigned int *pColWidths);

    virtual ~
    CSCDramFailCapGridTable();

    virtual wxString
    GetRowLabelValue(int row);
    virtual wxString
    GetColLabelValue(int col);
    // virtual wxString GetColLabelValueInCol( int iCol, int subCol );

    virtual wxString
    GetValue(int row, int col);
    virtual void
    SetValue(int row, int col, const wxString & value);

    virtual long
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, long value);

    unsigned int *
    TableRowData(int row)
    {
        return m_grdata + row * m_uiRowIntWidth;
    };

  private:
    int
        m_iFrom;
    int
        m_iTo;

  protected:
    int
        m_nColsInOneCol;
    CSCDramFailCapGrid *
        m_pGrid;
    wxArrayString
        m_colLabels;
    int
        m_iChnl;
};

//-------------------------------------------------------------------------------
//              CSCDramFailCapGridCellEditor 
//-------------------------------------------------------------------------------
/*
class WXDLLEXPORT CSCDramFailCapGridCellEditor : public ngrid::wxGridCellNumberEditor
{
public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
    CSCDramFailCapGridCellEditor( //CSCRBitGridTable* pGridTable,
            int min = -1, int max = -1):
//   m_pGridTable(pGridTable),
     wxGridCellNumberEditor(min, max){};

    virtual void Create(wxWindow* parent,
                        wxWindowID id,
                        wxEvtHandler* evtHandler);

    virtual void BeginEdit(int row, int col, ngrid::wxGrid* grid);
    virtual bool EndEdit(int row, int col, ngrid::wxGrid* grid);

protected:
    // string representation of m_valueOld
    virtual wxString GetString() const;

protected:
// CSCRBitGridTable* m_pGridTable;//???
  wxString m_strOldValue;
};
*/
class WXDLLEXPORT
    CSCDramFailCapGridCellEditor:
    public
    CSCDramGridCellEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCDramFailCapGridCellEditor(int min = -1, int max = -1):CSCDramGridCellEditor(min,
                          max)
    {
    };

    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);
};


//-------------------------------------------------------------------------------
//              CSCDramCView 
//-------------------------------------------------------------------------------

class
    CSCDramCView:
    public
    CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCDramCView)
  public:

    CSCDramCView();
    virtual ~
    CSCDramCView();

    //event handlers
    void
    OnCellValueChanged(ngrid::wxGridEvent & event);

    virtual void
    AddrRadixChange(wxString strAddrRadix);
  private:
    virtual void
    CreateView();

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDramCGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCDramCGrid:
    public
    CSCDramGrid
{

  public:

    CSCDramCGrid(wxWindow * parent,
                 wxWindowID id,
                 const wxPoint & pos = wxDefaultPosition,
                 const wxSize & size = wxDefaultSize,
                 long style = wxWANTS_CHARS,
                 const wxString & name = wxPanelNameStr);

    void
    SetColWidths(int firmwareLevel);

};

//-------------------------------------------------------------------------------
//              CSCDramCGridTable 
//-------------------------------------------------------------------------------

class
    CSCDramCGridTable:
    public
    CSCDramGridTable
{
  public:
    CSCDramCGridTable(CSCDramCGrid * pGrid, int iFrom, int iTo,
                      CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                      const wxArrayString & arColLabels,
                      unsigned int *pColWidths,
                      int firmwareLevel);

    virtual ~
    CSCDramCGridTable();

    virtual wxString 
    GetTypeName(int row, int col);

    bool
    CanGetValueAs(int WXUNUSED(row), int col,const wxString & typeName);

    bool
    CanSetValueAs(int row, int col, const wxString & typeName);

    static int GetFormatIndex(int iValue);
    static int GetFormatIndex(wxString strName);


    virtual wxString
    GetColLabelValue(int col);
    virtual wxString
    GetColLabelValueInCol(int iCol, int subCol);

    virtual long
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, long value);

    virtual wxString
    GetValue(int row, int col);
    virtual void
    SetValue(int row, int col, const wxString & value);

    int GetCtrlsCount();

    int GetFirmwareLevel() {return m_firmwareLevel;}

  public:                      //? for editor
    static wxString
        gridContrlColLabel_[];

   static wxString
        gridContrlColLabel_v[];


    static wxString 
      m_arrFormats[];
    static int
      m_arrFormatsValue[];

  private:
   int m_firmwareLevel;  // CSCInstDpin96::teFirmwareLevel


};

//-------------------------------------------------------------------------------
//              CSCDramCGridCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCDramCGridCellEditor:
    public
    CSCDramGridCellEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCDramCGridCellEditor(CSCDramCGridTable * pGridTable,int min = -1, int max = -1):CSCDramGridCellEditor(min,
                          max)
    {
      m_pGridTable = pGridTable;
    };

    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

  protected:
    CSCDramCGridTable *
        m_pGridTable;

};

//-------------------------------------------------------------------------------
//              CSCDramCGridCellChoiceEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCDramCGridCellChoiceEditor:
    public
    CSCRBitGridCellChoiceEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
    CSCDramCGridCellChoiceEditor(CSCRBitGridTable * pGridTable, size_t count =
                                0, const wxString choices[] = NULL);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);
    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

};

//-------------------------------------------------------------------------------
//              CSCDramCFailCapView 
//-------------------------------------------------------------------------------

class
    CSCDramCFailCapView:
    public
    CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCDramCFailCapView)
  public:

    CSCDramCFailCapView();
    virtual ~
    CSCDramCFailCapView();

    //event handlers
    void
    OnCellValueChanged(ngrid::wxGridEvent & event);

    virtual void
    AddrRadixChange(wxString strAddrRadix);
    static int CtrlsColsNum(int context_mode);
    void SetCtrlColWidths( int mode);

  private:
    virtual void
    CreateView();

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCDramCFailCapGridTable 
//-------------------------------------------------------------------------------
class CSCDramFailCapC;

class
    CSCDramCFailCapGridTable:
    public
    CSCDramFailCapGridTable
{
  public:

    CSCDramCFailCapGridTable(CSCDramFailCapGrid * pGrid, int iFrom, int iTo,
                             CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                             const wxArrayString & arColLabels,
                             unsigned int *pColWidths
                            , CSCDramFailCapC* pMem
                             );

    virtual ~
    CSCDramCFailCapGridTable();

    virtual long
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, long value);

    virtual wxString
    GetColLabelValue(int col);

    virtual wxString
    GetValue(int row, int col);
    //virtual void SetValue( int row, int col, const wxString& value );

    bool ShowHex(int col);

	wxString* GetContrlColLabels() {return pgridContrlColLabel;};

  private:
    int
        m_iColInFirst;

    static wxString
        gridContrlColLabel_0[];
    static wxString
        gridContrlColLabel_1[];
    static wxString
        gridContrlColLabel_2[];
    static wxString
        gridContrlColLabel_3[];
    
	wxString *pgridContrlColLabel;

    int m_contextMode;
    CSCDramFailCapC* m_pMemory;
};

//-------------------------------------------------------------------------------
//              CSCDramCFailCapGridCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCDramCFailCapGridCellEditor:
    public
    CSCDramGridCellEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCDramCFailCapGridCellEditor(
    int mode,
              int min = -1, int max = -1):CSCDramGridCellEditor(min,max)
    {
      m_ContextMode = mode;
    };

    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);
  private:
    bool Valid(int col, unsigned int uiData);
    int m_ContextMode;

};


#endif // DRAM_VIEW
