// BPMLogicEventConfigView.cpp: implementation of the CSCBPMLogicEventConfigView class.
//
//////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif


#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif


#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"       //getparent
#include "BPMLogicEventConfigView.h"
#include "BPMLogicEventConfigDoc.h"


using namespace ngrid;

#define S_NUM 10 // there are 10 columns that start with 'S'

//===============================================================================
//      CSCBPMLogicEventConfigView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCBPMLogicEventConfigView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBPMLogicEventConfigView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCBPMLogicEventConfigView::OnCellValueChanged )
  EVT_GRID_LABEL_LEFT_CLICK(CSCBPMLogicEventConfigView::OnGridLabelLeftClick)
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCBPMLogicEventConfigView::CSCBPMLogicEventConfigView():
CSCInteractView()
{
}

CSCBPMLogicEventConfigView::~CSCBPMLogicEventConfigView()
{

}
void
CSCBPMLogicEventConfigView::CreateView()
{
  CSCInstDIBU *pInstDIBU = (CSCInstDIBU*)((CSCBPMLogicEventConfigDoc *) GetDocument())->DocInstrument();
  bool bTHMB = pInstDIBU->GetStateTHMB();

  m_pGrid =
    new CSCBPMLogicEventConfigGrid(m_pChildFrame, -1);
  
  CSCBuCommon::EDataRadix eDataRadix = m_pMainFrame->GetReadDataRadix();
  CSCBPMLogicEventConfigGridTable *table = new CSCBPMLogicEventConfigGridTable( eDataRadix, bTHMB?0:-1);       
  
  m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
    new CSCGridCellFrmtNumberRenderer(table),
    new CSCBPMLogicConfigGridCellEditor(table, (1 << pInstDIBU->NumTHMBEvents())-1 ));
  
  m_pGrid->SetTable(table, TRUE);  
  m_pGrid->SetMargins(0, 0);
  
}

void
CSCBPMLogicEventConfigView::OnCellValueChanged(wxGridEvent & event)
{
  int iRow = event.GetRow();
  int iCol = event.GetCol();

  CSCBPMLogicEventConfigGridTable* pTable = (CSCBPMLogicEventConfigGridTable* )(GetGrid()->GetTable());

  m_pMainFrame->EnableDebug(false);

  unsigned int uiValue = pTable->GetValueAsLong(iRow, iCol);  
  ((CSCBPMLogicEventConfigDoc*)GetDocument())->setValue(iRow, iCol, uiValue);
  m_pMainFrame->EnableDebug(true);
}

void CSCBPMLogicEventConfigView::OnGridLabelLeftClick(ngrid::wxGridEvent & event)
{
   if(event.GetCol()!=-1) return;

   wxCommandEvent event1;
   wxGetApp().CreateBPMLogicEventAndOrView((CSCBPMLogicEventConfigDoc*)GetDocument(), !(event.GetRow() & 1) , (event.GetRow() >> 1));
}


//===============================================================================
//      CSCBPMLogicEventConfigGrid          
//===============================================================================
CSCBPMLogicEventConfigGrid::CSCBPMLogicEventConfigGrid(wxWindow * parent, wxWindowID id, 
                                                       const wxPoint & pos, const wxSize & size, 
                                                       long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{   
    //SetDefaultCellTextColour(CSCBPMLogicEventConfigView::m_TextInitClr);
  SetDefaultCellBackgroundColour(CSCBPMLogicEventConfigDoc::m_clrData[0][1]);//wxColour(0xFF, 0xFF, 0xE7));

    SetRowLabelAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    SetColLabelSize(70);
    SetRowLabelSize(70);
    SetCornerLabel("");
};


//===============================================================================
//      CSCBPMLogicEventConfigGridTable          
//===============================================================================
wxString
    CSCBPMLogicEventConfigGridTable::gridRowLabel[] = {
    "OR-0", "AND-0", "OR-1", "AND-1", "OR-2", "AND-2", "OR-3", "AND-3",
    "OR-4", "AND-4", "OR-5", "AND-5", "OR-6", "AND-6", "OR-7", "AND-7",
    "OR-8", "AND-8", "OR-9", "AND-9", "OR-10", "AND-10", "OR-11", "AND-11", 
    "OR-12","AND-12","OR-13","AND-13","OR-14", "AND-14", "OR-15", "AND-15"
       
};
wxString
CSCBPMLogicEventConfigGridTable::gridColLabel[] = {
  "S0", "S1", "S2", "S3", "S4", "S5", "S6", "S7", "S8", "S9", "THMB"
};

CSCBPMLogicEventConfigGridTable::CSCBPMLogicEventConfigGridTable( CSCBuCommon::EDataRadix eDataRadix,
                                                                 int iColNumAdj):
CSCRawMemGridTable(sizeof(gridRowLabel) / sizeof(wxString), 
                   sizeof(gridColLabel) / sizeof(wxString) + iColNumAdj, 0xFFFF, eDataRadix) 
{

};


CSCBPMLogicEventConfigGridTable::~CSCBPMLogicEventConfigGridTable()
{
}

wxString
CSCBPMLogicEventConfigGridTable::GetColLabelValue(int col)
{
    return gridColLabel[col];
}

wxString
CSCBPMLogicEventConfigGridTable::GetRowLabelValue(int row)
{
    return gridRowLabel[row];
}


//===============================================================================
//      CSCBPMLogicConfigGridCellEditor          
//===============================================================================

bool
CSCBPMLogicConfigGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
{
  bool changed = false;
  long value = 0;
  wxString text;
  
  
  if(m_bBegEdit) {
    m_bBegEdit = false;
    text = Text()->GetValue();
    
    bool bValid = false;
    unsigned int uiData = ~0U;
    
    if (!CSCBuCommon::Str2Uint(uiData, text.c_str()) /*||
      !((CSCRawMemGridTable *) grid->GetTable())->
      CompareCellMax(uiData)*/) {
      GridMessageBox(grid,
        wxString::Format(wxT("'%s' : invalid value"),
        text.c_str()));
      return false;
    }
    wxString mess;
    if( col < S_NUM)
    {
      bValid = uiData >= 0 && uiData <= 0x3FF;
      mess = "Value must be in range (0,0x3FF)";
    }
    else
    {
      bValid = uiData >= 0 && uiData <= (unsigned int)m_iThmbEvents;
      mess=wxString::Format("Value must be in range (0, 0x%X)", m_iThmbEvents);
    }
    
    if (!bValid) {
      GridMessageBox(grid,
        wxString::Format(wxT("'%s' : invalid value\n%s"),
        text.c_str(), mess.c_str()));
      return false;
    }
    
    value = uiData;
    changed = value != m_valueOld;
  }
  
  if (changed) {
    if (grid->GetTable()->CanSetValueAs(row, col, wxGRID_VALUE_NUMBER))
      grid->GetTable()->SetValueAsLong(row, col, value);
    else
      grid->GetTable()->SetValue(row, col, text);
  }
  
  return changed;
}
