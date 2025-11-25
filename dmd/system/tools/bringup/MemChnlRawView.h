// MemChnlRawView.h: interface for the CSCMemRawView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef MEMCHNLRAW_VIEW
#define MEMCHNLRAW_VIEW

#include <list>

#include "InteractView.h"
#include "system/tools/bringup/ChanSelCombo.h"

class CSCBringupFrame;
class wxMDIChildFrame;
class CSCMemRawGrid;

//////////////////////////////////////////////////////////////////////////////////////
//             CSCMemChnlRawView

class CSCMemChnlRawView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCMemChnlRawView)
  public:

    CSCMemChnlRawView();
    
     ~CSCMemChnlRawView();

    //event handlers
    void OnSize(wxSizeEvent & event);
    void OnCellValueChanged(ngrid::wxGridEvent & event);
    virtual void AddrRadixChange(wxString strAddrRadix);

  private:
    virtual void CreateView();

  public:
    static int MemChnlRawViewCount()
    {
        return m_iMemChnlRawViews;
    }
  private:
    static int m_iMemChnlRawViews;

  public: //events
    void OnIncCellValue(wxCommandEvent &event);
    void OnDecCellValue(wxCommandEvent &event);
    void OnUpdateIncBut(wxUpdateUIEvent & event);
    void OnUpdateDecBut(wxUpdateUIEvent & event);

    void AddDPINMenus(bool bDpinInc=true);
    void RemoveDPINMenus(bool bDpinInc=true);

    bool OnClose(bool pDeleteWindow = TRUE);
    void OnActivateView(bool bActivate, wxView * pActiveView,
                        wxView * pDeactiveView);

    void OnDeactiveView(wxView * activeView);

    bool RightReg(wxString strRegName);
    bool HasIncDec();
    bool IsThereSelectedCell();
    void IncremMenu(bool b);

    
  private:    
    void ChangeSelCellsValue(bool bInc);
    void ChangeCellValue(int row, int col, unsigned int uiChangeData, bool bInc);
    void GetSelectedCells(unsigned int uiChangeData, bool bInc);


    void CreatePanel();
    wxSizer* SetPanelItems( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
    wxBitmap GetBitmap( size_t index );

    void OnSizeWithPanel(wxSizeEvent & event);


  private:
    wxPanel * m_pPanel;
    int m_iPanelHeight;
    bool m_bPanel;
    wxTextCtrl *m_pTxtValue;   
    static bool m_bIncMenu;

    DECLARE_EVENT_TABLE()
};


//////////////////////////////////////////////////////////////////////////////////////
//             CSCMemChnlRawGrid

class WXDLLEXPORT CSCMemChnlRawGrid:public CSCGrid
{
  public:

    CSCMemChnlRawGrid(wxWindow * parent,
                      wxWindowID id,
                      const wxPoint & pos = wxDefaultPosition,
                      const wxSize & size = wxDefaultSize,
                      long style = wxWANTS_CHARS,
                      const wxString & name = wxPanelNameStr);
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCMemChnlRawGridTable

class CSCMemChnlRawGridTable:public CSCRawMemGridTable
{
  public:
    CSCMemChnlRawGridTable(int iFrom, int iTo,
                           CSCBuCommon::EDataRadix eAddrRadix,
                           CSCBuCommon::EDataRadix eDataRadix,
                           const wxString & sLabel,
                           const ChanRangeList * pChanRangeList,
                           unsigned int uiCellMaxValue);
      virtual ~ CSCMemChnlRawGridTable();
    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

  private:
      wxString m_colLabel;
    wxString m_rowLabel;

    int m_iFrom;
    int m_iTo;
    unsigned int (*m_arrChnlGrps)[2];
    unsigned int m_ChnlGrps;
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCRegChnlRawView

class CSCRegChnlRawView:public CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCRegChnlRawView)
  public:

    CSCRegChnlRawView():CSCInteractView()
    {
        m_pGrid = NULL;
    }
     ~CSCRegChnlRawView();

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);

  private:
    virtual void CreateView();

    DECLARE_EVENT_TABLE()
};

//////////////////////////////////////////////////////////////////////////////////////
//             CSCRegChnlRawGrid

class WXDLLEXPORT CSCRegChnlRawGrid:public CSCGrid
{
  public:

    CSCRegChnlRawGrid(wxWindow * parent,
                      wxWindowID id,
                      const wxPoint & pos = wxDefaultPosition,
                      const wxSize & size = wxDefaultSize,
                      long style = wxWANTS_CHARS,
                      const wxString & name = wxPanelNameStr);
};


//////////////////////////////////////////////////////////////////////////////////////
//             CSCRegChnlRawGridTable

class CSCRegChnlRawGridTable:public CSCRawMemGridTable
{
  public:
    CSCRegChnlRawGridTable(CSCBuCommon::EDataRadix eDataRadix,
                           const wxString & sLabel,
                           const ChanRangeList * pChanRangeList,
                           unsigned int uiCellMaxValue);
      virtual ~ CSCRegChnlRawGridTable();
    virtual wxString GetRowLabelValue(int row);
    virtual wxString GetColLabelValue(int col);

  private:
      wxString m_colLabel;

    unsigned int (*m_arrChnlGrps)[2];
};

#endif // MEMCHNLRAW_VIEW
