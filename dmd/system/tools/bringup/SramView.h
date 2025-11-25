// SramView.h: interface for the CSCSramView class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SRAMVIEW_H__4BA4C941_BEAF_48F4_A835_A213CE3920DC__INCLUDED_)
#define AFX_SRAMVIEW_H__4BA4C941_BEAF_48F4_A835_A213CE3920DC__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DramView.h"

//-------------------------------------------------------------------------------
//              CSCSramView 
//-------------------------------------------------------------------------------

class CSCSramView:public CSCDramView
{
    DECLARE_DYNAMIC_CLASS(CSCSramView)
  public:

    CSCSramView();
    virtual ~ CSCSramView();

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);

  private:
      virtual void CreateView();

      DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCSramGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCSramGrid:public CSCDramGrid
{
  public:

    CSCSramGrid(wxWindow * parent,
                wxWindowID id,
                const wxPoint & pos = wxDefaultPosition,
                const wxSize & size = wxDefaultSize,
                long style = wxWANTS_CHARS,
                const wxString & name = wxPanelNameStr);
};

//-------------------------------------------------------------------------------
//              CSCSramGridTable 
//-------------------------------------------------------------------------------

class CSCSramGridTable:public CSCDramGridTable
{
  public:
    CSCSramGridTable(CSCDramGrid * pGrid, int iFrom, int iTo,
                     CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                     const wxArrayString & arColLabels,
                     unsigned int *pColWidths);

      virtual ~ CSCSramGridTable();

    //  virtual long GetValueAsLong( int row, int col );
};

//-------------------------------------------------------------------------------
//              CSCSramRawView 
//-------------------------------------------------------------------------------

class CSCSramRawView:public CSCDramRawView
{
    DECLARE_DYNAMIC_CLASS(CSCSramRawView)
  public:

    CSCSramRawView();
    virtual ~ CSCSramRawView();

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);

  private:
      virtual void CreateView();

      DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCSramRawGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT CSCSramRawGrid:public CSCDramRawGrid
{
  public:

  CSCSramRawGrid(wxWindow * parent, wxWindowID id, const wxPoint & pos = wxDefaultPosition, const wxSize & size = wxDefaultSize, long style = wxWANTS_CHARS, const wxString & name = wxPanelNameStr):CSCDramRawGrid(parent, id, pos, size, style,
                   name)
    {
    };
};

//-------------------------------------------------------------------------------
//              CSCSramRawGridTable 
//-------------------------------------------------------------------------------

class CSCSramRawGridTable:public CSCDramRawGridTable
{
  public:
    CSCSramRawGridTable(CSCSramRawGrid * pGrid, int iFrom, int iTo,
                        CSCBuCommon::EDataRadix eAddrRadix,
                        CSCBuCommon::EDataRadix eDataRadix =
                        CSCBuCommon::DATA_HEX);
      virtual ~ CSCSramRawGridTable()
    {
    };
};


#endif // !defined(AFX_SRAMVIEW_H__4BA4C941_BEAF_48F4_A835_A213CE3920DC__INCLUDED_)
