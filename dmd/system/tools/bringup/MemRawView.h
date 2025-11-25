// MemRawView.h: interface for the CSCMemRawView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef MEMRAW_VIEW
#define MEMRAW_VIEW

#include "InteractView.h"

class CSCBringupFrame;

class CSCMemRawView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCMemRawView)
  public:

    CSCMemRawView():CSCInteractView()
    {
        m_pGrid = NULL;
    }
     ~CSCMemRawView();

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);
    virtual void AddrRadixChange(wxString strAddrRadix);

  private:
    virtual void CreateView();

    DECLARE_EVENT_TABLE()
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCMemRawGrid
//////////////////////////////////////////////////////////////////////////////////////

class WXDLLEXPORT CSCMemRawGrid:public CSCGrid
{
  public:

    CSCMemRawGrid(wxWindow * parent,
                  wxWindowID id,
                  const wxPoint & pos = wxDefaultPosition,
                  const wxSize & size = wxDefaultSize,
                  long style = wxWANTS_CHARS,
                  const wxString & name = wxPanelNameStr);
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCMemRawGridTable
//////////////////////////////////////////////////////////////////////////////////////

class CSCMemRawGridTable:public CSCRawMemGridTable
{
  public:
    CSCMemRawGridTable(int iFrom, int iTo, CSCBuCommon::EDataRadix eAddrRadix,
                       CSCBuCommon::EDataRadix eDataRadix,
                       const wxString & sLabel, unsigned int uiCellMaxValue);
      CSCMemRawGridTable(int iFrom, int iTo,
                         CSCBuCommon::EDataRadix eAddrRadix, int iCols,
                         CSCBuCommon::EDataRadix eDataRadix);

    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

  protected:
      wxString m_colLabel;
    wxString m_rowLabel;

    int m_iFrom;
    int m_iTo;
};


#endif // MEMRAW_VIEW
