// InteractView.h: interface for the CSCInteractView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_INTERACTVIEW_H__EABAD455_7B6C_452C_9990_E59DA76E29BE__INCLUDED_)
#define AFX_INTERACTVIEW_H__EABAD455_7B6C_452C_9990_E59DA76E29BE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#include "wx/docview.h"
#include "BringupView.h"        //for CSCView

#include "wx/string.h"
#include <list>
#include "wx/defs.h"
#include "GridTables.h"

class wxMDIChildFrame;
class CSCBringupFrame;

//-------------------------------------------------------------------------------
//      CSCInteractView          
//-------------------------------------------------------------------------------

class CSCInteractView:public CSCView
{
    DECLARE_DYNAMIC_CLASS(CSCInteractView)

  public:
    static int InteractViewCount()
    {
        return m_iInteractViews;
    }
  private:
    static int m_iInteractViews;

  public:
    CSCInteractView();
    virtual ~ CSCInteractView();

  public:
    bool OnCreate(wxDocument * pDoc, long lFlags);
    bool OnClose(bool pDeleteWindow = TRUE);
    void OnActivateView(bool bActivate, wxView * pActiveView,
                        wxView * pDeactiveView);
    virtual void OnDeactiveView(wxView * activeView);

	virtual void DoOnActivate();

  public:
    ngrid::wxGrid * GetGrid()const
    {
        return m_pGrid;
    };
    void GetChannels(wxArrayString & arChannels);

    CSCBuCommon::EDataRadix AddrRadix(wxString strAddrRadix);
    virtual void AddrRadixChange(wxString strAddrRadix);

    void AddMenus();
    void RemoveMenus();

  private:
    virtual void CreateView();

  protected:
    CSCBringupFrame * m_pMainFrame;
    ngrid::wxGrid * m_pGrid;
};

//-------------------------------------------------------------------------------
//      CSCUintGridTable          
//-------------------------------------------------------------------------------

class CSCUintGridTable:public
    ngrid::wxGridTableBase
{
  public:
    CSCUintGridTable(unsigned int uiRows, unsigned int uiCols,
                     CSCBuCommon::EDataRadix eDataRadix =
                     CSCBuCommon::DATA_HEX,
                     CSCBuCommon::EDataRadix eAddrRadix =
                     CSCBuCommon::DATA_HEX);
    CSCUintGridTable(unsigned int uiDataWidth, unsigned int uiRows,
                     unsigned int uiCols);
    virtual ~
    CSCUintGridTable();

    virtual int
    GetNumberRows();
    virtual int
    GetNumberCols();
    virtual bool
    IsEmptyCell(int row, int col);

    virtual wxString
    GetValue(int row, int col);
    virtual void
    SetValue(int row, int col, const wxString & value);

    virtual long
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, long value);

    virtual wxString
    GetTypeName(int row, int col);

    virtual bool
    CanGetValueAs(int row, int col, const wxString & typeName);
    virtual bool
    CanSetValueAs(int row, int col, const wxString & typeName);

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
    void
    SetAddrRadix(CSCBuCommon::EDataRadix eAddrRadix)
    {
        m_eAddrRadix = eAddrRadix;
    };

    unsigned int *
    GetTableData()
    {
        return m_grdata;
    };
    void
    SetTableData(unsigned int *pTblData)
    {
        m_grdata = pTblData;
    };

  protected:
    unsigned int *
        m_grdata;

    unsigned int
        m_uiRows;
    unsigned int
        m_uiCols;

  protected:
    CSCBuCommon::EDataRadix m_eDataRadix;
    CSCBuCommon::EDataRadix m_eAddrRadix;

};


//-------------------------------------------------------------------------------
//      CSCRawMemGridTable          
//-------------------------------------------------------------------------------

class
    CSCRawMemGridTable:
    public
    CSCUintGridTable
{
  public:
  CSCRawMemGridTable(unsigned int uiRows, unsigned int uiCols, unsigned int uiCellMaxValue, CSCBuCommon::EDataRadix eDataRadix = CSCBuCommon::DATA_HEX, CSCBuCommon::EDataRadix eAddrRadix = CSCBuCommon::DATA_HEX):
    CSCUintGridTable(uiRows, uiCols, eDataRadix, eAddrRadix),
        m_uiCellMaxValue(uiCellMaxValue) {
    };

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

  protected:
    unsigned int
        m_uiCellMaxValue;
};
//-------------------------------------------------------------------------------
//      CSCBitGridTable          
//-------------------------------------------------------------------------------

class
    CSCBitGridTable:
    public
    CSCBitGridTableBase
{
  public:
	  CSCBitGridTable():CSCBitGridTableBase(){};
	  CSCBitGridTable(unsigned int uiRows, unsigned int uiCols, unsigned int *pColWidths):
		CSCBitGridTableBase(uiRows, uiCols, pColWidths){};

    
    void
    SetAddrRadix(CSCBuCommon::EDataRadix eAddrRadix)
    {
        m_eAddrRadix = eAddrRadix;
    }
      
  protected:
    CSCBuCommon::EDataRadix m_eAddrRadix;
};

//-------------------------------------------------------------------------------
//      CSCRBitGridTable
//-------------------------------------------------------------------------------

class
    CSCRBitGridTable:
    public
    CSCBitGridTable
{
  public:

    CSCRBitGridTable(unsigned int uiRows, unsigned int uiCols,
                     unsigned int *pColWidths);
    virtual ~
    CSCRBitGridTable();

    virtual long
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, long value);

  protected:
    unsigned int
        m_uiRowIntWidth;

    unsigned int *
        m_puiBefColInts;
    unsigned int *
        m_puiColOffsets;
    unsigned int (*m_puiColMasks)[2];
};

//-------------------------------------------------------------------------------
//      CSCRBitLLGridTable          
//-------------------------------------------------------------------------------

class
    CSCRBitLLGridTable:
    public
    CSCRBitGridTable
{
  public:

    CSCRBitLLGridTable(unsigned int uiRows, unsigned int uiCols,
                       unsigned int *pColWidths);
    virtual ~
    CSCRBitLLGridTable();

    virtual wxString
    GetTypeName(int row, int col);

    virtual bool
    CanGetValueAs(int row, int col, const wxString & typeName);
    virtual bool
    CanSetValueAs(int row, int col, const wxString & typeName);

    virtual ULLONG
    GetValueAsLongLong(int row, int col);
    virtual void
    SetValueAsLongLong(int row, int col, ULLONG value);
};


//-------------------------------------------------------------------------------
//              CSCGridCellFrmtNumberEditor 
//-------------------------------------------------------------------------------

// the editor for numeric (long) data
class WXDLLEXPORT
    CSCGridCellFrmtNumberEditor:
    public
    ngrid::wxGridCellNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCGridCellFrmtNumberEditor(CSCUintGridTable * pGridTable, int min = -1, int max = -1):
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
    CSCUintGridTable * m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCGridCellFrmtNumberRenderer 
//-------------------------------------------------------------------------------

// the default renderer for the cells containing numeric (long) data
class WXDLLEXPORT
    CSCGridCellFrmtNumberRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCGridCellFrmtNumberRenderer(CSCUintGridTable * pGridTable):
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
    CSCUintGridTable * m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCRawGridCellEditor 
//-------------------------------------------------------------------------------

// the editor for raw memory data
class WXDLLEXPORT
    CSCRawGridCellEditor:
    public
    CSCGridCellFrmtNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCRawGridCellEditor(CSCUintGridTable * pGridTable, int min = -1, int max = -1):
    CSCGridCellFrmtNumberEditor(pGridTable, min, max) {
    };

    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);
};

//-------------------------------------------------------------------------------
//              CSCGridCellLongLongEditor 
//-------------------------------------------------------------------------------

// the editor for long long data
class WXDLLEXPORT
    CSCGridCellLongLongEditor:
    public
    ngrid::wxGridCellNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
    CSCGridCellLongLongEditor();

    virtual void
    Create(wxWindow * parent, wxWindowID id, wxEvtHandler * evtHandler);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);
    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

    virtual void
    Reset();

  protected:
    // string representation of m_llValueOld
    virtual
        wxString
    GetString() const;

  protected:

    ULLONG
        m_llValueOld;
};
//-------------------------------------------------------------------------------
//              CSCRBitGridCellChoiceEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCRBitGridCellChoiceEditor:
    public
    ngrid::wxGridCellChoiceEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
    CSCRBitGridCellChoiceEditor(CSCRBitGridTable * pGridTable, size_t count =
                                0, const wxString choices[] = NULL);

    virtual void
    BeginEdit(int row, int col, ngrid::wxGrid * grid);
    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

  protected:
    CSCRBitGridTable *
        m_pGridTable;
};

//-------------------------------------------------------------------------------
//              CSCRBitGridCellRenderer 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCRBitGridCellRenderer:
    public
    ngrid::wxGridCellNumberRenderer
{
  public:
    CSCRBitGridCellRenderer()
    {
    };

  protected:
#ifndef BU_WXWIN_2_8
    virtual wxString GetString(ngrid::wxGrid & grid, int row, int col);
#else    
    virtual wxString GetString(const ngrid::wxGrid & grid, int row, int col);
#endif

};




#endif // !defined(AFX_INTERACTVIEW_H__EABAD455_7B6C_452C_9990_E59DA76E29BE__INCLUDED_)

