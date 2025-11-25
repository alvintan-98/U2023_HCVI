#pragma once
// InteractView.h: interface for the CSCInteractView class.
//
//////////////////////////////////////////////////////////////////////

//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000

#ifdef _MSC_VER
#pragma warning ( disable : 4786)
#endif

#include "Grid.h"
#include "wx/defs.h"


//-------------------------------------------------------------------------------
//      CSCBitGridTableBase          
//-------------------------------------------------------------------------------

class
    CSCBitGridTableBase:
    public
    ngrid::wxGridTableBase
{
  public:	

    CSCBitGridTableBase()
    {
        m_puiBefColBits = 0;
        InitAttrSett();
    }
#ifdef UNUSED_WX_CODE
    CSCBitGridTableBase(unsigned int uiRows, unsigned int uiCols,
                    unsigned int *pColWidths);
#endif // UNUSED_WX_CODE
    virtual ~ CSCBitGridTableBase();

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

    virtual signed int
    GetValueAsLong(int row, int col);
    virtual void
    SetValueAsLong(int row, int col, signed int value);

    virtual wxString
    GetTypeName(int row, int col);

    virtual bool
    CanGetValueAs(int row, int col, const wxString & typeName);
    virtual bool
    CanSetValueAs(int row, int col, const wxString & typeName);

    virtual bool
    CanHaveAttributes();


    // pColIndices - indices of attribute needed columns
    //bBitTable = false 
    //each attribute is represented by wxGridCellAttr*, 
    //attribute provider ( CSCGridCellAttrProvider ) contains arranged array of all needed attributes
    // bBitTable = true 
    // attributes are represented by bit table
    // attribute provider - CSCGridCellAttrProviderT 
    //SetAttrCols should be called after the table connected to the grid by wxGrid::SetTable.
    //i.e. table must have not null grid
    virtual void
    SetAttrCols(unsigned int *pColIndices, int size, bool bBitTable = false);

    unsigned int *
    GetColIndices()
    {
        return m_puiColIndices;
    }
    int
    GetColCount()
    {
        return m_iCols;
    }

  protected:

    void
    InitAttrSett()
    {
        m_puiColIndices = 0;
        m_iCols = 0;
    }

  protected:
    unsigned int *
        m_grdata;

    unsigned int *
        m_puiColWidths;
    unsigned int *
        m_puiBefColBits;

    unsigned int
        m_uiRows;
    unsigned int
        m_uiCols;

    unsigned int
        m_uiRowBitWidth;

  protected:
    unsigned int *
        m_puiColIndices;
    int
        m_iCols;
    bool
        m_bBitTable;
};


//////////////////////////////////////////////////////////////////////////

int
GridMessageBox(ngrid::wxGrid * pGrid, const wxString & message,
               const wxString & caption = "Message", int style =
               wxOK, wxWindow * parent = NULL, int x = -1, int y = -1);



