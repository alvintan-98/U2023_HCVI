// BPMLogicEventConfigView.h: interface for the CSCBPMLogicEventConfigView class.
//
//////////////////////////////////////////////////////////////////////

#ifndef BPMLOGICEVENTCONFIG_VIEW
#define BPMLOGICEVENTCONFIG_VIEW

#include "InteractView.h"

class CSCBringupFrame;
class wxMDIChildFrame;



//-------------------------------------------------------------------------------
//              CSCBPMLogicEventConfigView 
//-------------------------------------------------------------------------------

class
    CSCBPMLogicEventConfigView:
    public
    CSCInteractView
{
    DECLARE_DYNAMIC_CLASS(CSCBPMLogicEventConfigView)
  public:

    CSCBPMLogicEventConfigView();
    virtual ~
    CSCBPMLogicEventConfigView();

    //event handlers
    void OnCellValueChanged(ngrid::wxGridEvent & event);

    void OnGridLabelLeftClick(ngrid::wxGridEvent & event);

  private:
    virtual void
    CreateView();

    DECLARE_EVENT_TABLE()
};

//-------------------------------------------------------------------------------
//              CSCBPMLogicEventConfigGrid 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCBPMLogicEventConfigGrid:
    public
    CSCGrid
{
  public:

    CSCBPMLogicEventConfigGrid(wxWindow * parent,
                   wxWindowID id,
                   const wxPoint & pos = wxDefaultPosition,
                   const wxSize & size = wxDefaultSize,
                   long style = wxWANTS_CHARS,
                   const wxString & name = wxPanelNameStr);
  void
    SetColWidths();
};

//-------------------------------------------------------------------------------
//              CSCBPMLogicEventConfigGridTable 
//-------------------------------------------------------------------------------

class 
    CSCBPMLogicEventConfigGridTable:
    public
    CSCRawMemGridTable
{
public:
  
    public:
      CSCBPMLogicEventConfigGridTable(CSCBuCommon::EDataRadix eDataRadix = CSCBuCommon::DATA_HEX,
                                      int iColNumAdj = 0);

    virtual ~
    CSCBPMLogicEventConfigGridTable();

    virtual wxString
    GetRowLabelValue(int row);
    virtual wxString
    GetColLabelValue(int col);      

    protected:
    static wxString gridRowLabel[];
    static wxString gridColLabel[];   
};

//-------------------------------------------------------------------------------
//              CSCBPMLogicConfigGridCellEditor 
//-------------------------------------------------------------------------------

class WXDLLEXPORT
    CSCBPMLogicConfigGridCellEditor:
    public
    CSCGridCellFrmtNumberEditor
{
  public:
    // allows to specify the range - if min == max == -1, no range checking is
    // done
  CSCBPMLogicConfigGridCellEditor(CSCUintGridTable * pGridTable, unsigned int iThmbEvents, int min = -1, int max = -1):
    CSCGridCellFrmtNumberEditor(pGridTable, min, max), m_iThmbEvents(iThmbEvents){
    };

    virtual bool
    EndEdit(int row, int col, ngrid::wxGrid * grid);

private:
    unsigned int m_iThmbEvents;

};    

#endif // BPMLOGICEVENTCONFIG_VIEW
