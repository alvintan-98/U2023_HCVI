// MemChnlRawView.cpp: implementation of the CSCMemRawView class.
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


//#include <wx/colour.h>

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "MemChnlRawView.h"
#include "MemChnlRawDoc.h"
#include "ChannelMemory.h"
#include "RegisterMap.h"

#include "MenubarManager.h"

#define ID_INC_BUTTON 30000
#define ID_TEXTCTRL_VAL 30001
#define ID_DEC_BUTTON 30002


using namespace ngrid;

IMPLEMENT_DYNAMIC_CLASS(CSCMemChnlRawView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCMemChnlRawView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCMemChnlRawView::OnCellValueChanged )
  EVT_SIZE(CSCMemChnlRawView::OnSize)

  EVT_BUTTON    (ID_INC_BUTTON,       CSCMemChnlRawView::OnIncCellValue)
  EVT_BUTTON    (ID_DEC_BUTTON,       CSCMemChnlRawView::OnDecCellValue)

  EVT_UPDATE_UI(ID_INC_BUTTON, CSCMemChnlRawView::OnUpdateIncBut)
  EVT_UPDATE_UI(ID_DEC_BUTTON, CSCMemChnlRawView::OnUpdateDecBut)

END_EVENT_TABLE()
 /* *INDENT-ON* */

int CSCMemChnlRawView::m_iMemChnlRawViews = 0;
bool CSCMemChnlRawView::m_bIncMenu = false;

CSCMemChnlRawView::CSCMemChnlRawView():CSCInteractView()
{
  m_pGrid = NULL;
}

CSCMemChnlRawView::~CSCMemChnlRawView()
{
  if(HasIncDec())
  --m_iMemChnlRawViews;
}

void
CSCMemChnlRawView::CreateView()
{
    m_pGrid =
        new CSCMemChnlRawGrid(m_pChildFrame, -1, wxDefaultPosition,
                              wxDefaultSize, +wxWANTS_CHARS | wxVSCROLL);
    m_pGrid->SetRowLabelSize(200);
    m_pGrid->SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);      //??
    m_pGrid->SetDefaultCellBackgroundColour(CSCBuCommon::m_clrData[CSCChannelMemory::DATA_INIT][1]);    //wxColour("WHEAT");
    m_pGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);

    m_pGrid->SetGridLineColour(wxColour(0xA0, 0xAD, 0xB9));

    wxString strRegName;
    int iRegAddrBeg, iRegAddrEnd;
    CSCMemChnlRawDoc *pDoc = ((CSCMemChnlRawDoc *) GetDocument());

    pDoc->GetRegAttr(strRegName, iRegAddrBeg, iRegAddrEnd);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    ((CSCMemChnlRawGrid *) m_pGrid)->SetCornerLabel(strRegName);
    int iRegInd = CSCRegisterMap::FindDpin96RegInd(strRegName.c_str());
    unsigned int uiCellMaxValue =
        CSCRegisterMap::RegMask(iRegInd) >> CSCRegisterMap::RegLsb(iRegInd);
    CSCMemChnlRawGridTable *table =
        new CSCMemChnlRawGridTable(iRegAddrBeg, iRegAddrEnd, eAddrRadix,
                                   m_pMainFrame->GetReadDataRadix(),
                                   strRegName,
                                   ((CSCMemChnlRawDoc *) GetDocument())->
                                   GetChanRangeList(), uiCellMaxValue);

    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCGridCellFrmtNumberRenderer(table),
                              new CSCRawGridCellEditor(table));

    // table->SetAttrProvider(new wxGridCellAttrProvider);

    m_pGrid->SetTable(table, TRUE);

    m_pGrid->SetMargins(0, 0);    
    m_bPanel =  RightReg(strRegName);

    if(m_bPanel)
    {
      CreatePanel();
      ++m_iMemChnlRawViews;
    }
}


void
CSCMemChnlRawView::AddrRadixChange(wxString strAddrRadix)
{
    CSCUintGridTable *pTable = (CSCUintGridTable *) (GetGrid()->GetTable());    //CSCMemChnlRawGridTable

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}

void
CSCMemChnlRawView::OnSize(wxSizeEvent & event)
{
#ifdef __WXMSW__
  if(m_pGrid == NULL)
    return;
#endif

  if(m_bPanel)
    OnSizeWithPanel(event);
  else
	event.Skip();
}

void
CSCMemChnlRawView::OnCellValueChanged(wxGridEvent & event)
{
    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCMemChnlRawDoc *) GetDocument())->GetChannelMemory()->
        WriteChnlsGrp(event.GetRow(), event.GetCol());
    m_pMainFrame->EnableDebug(true);
}

void
CSCMemChnlRawView::CreatePanel()
{
    m_iPanelHeight = 40;
    m_pPanel =
        new wxPanel(m_pChildFrame, -1, wxPoint(0, 300), wxSize(1500, 1500),
                    +wxRAISED_BORDER | wxTAB_TRAVERSAL);
    SetPanelItems(m_pPanel);
    
    m_pTxtValue = (wxTextCtrl *) m_pPanel->FindWindow(ID_TEXTCTRL_VAL);
    m_pTxtValue->SetToolTip(wxT("Cal Value Inc/Dec Step"));
    m_pPanel->FindWindow(ID_INC_BUTTON)->SetToolTip(wxT("Increment Cal Value (Ctrl+P)"));
    m_pPanel->FindWindow(ID_DEC_BUTTON)->SetToolTip(wxT("Decrement Cal Value (Ctrl+M)"));
}

void
CSCMemChnlRawView::OnSizeWithPanel(wxSizeEvent & event)
{
    wxSize size = m_pGrid->GetBestSize();
    wxSize clSize = m_pChildFrame->GetClientSize();

    m_pPanel->SetSize(0, clSize.y - m_iPanelHeight, clSize.x, m_iPanelHeight);

    clSize.y -= m_iPanelHeight;
/*
  const int GRID_GROW_X = 25;

#ifndef BU_WXWIN_2_8
    if (size.x > clSize.x)
        size.x = clSize.x;
    else if (size.x < clSize.x)
        size.x +=
            (clSize.x - size.x) <
            GRID_GROW_X ? clSize.x - size.x : GRID_GROW_X;
#else
    size.x = clSize.x;
#endif
*/
      size.x = clSize.x;
      
#ifndef BU_WXWIN_2_8
  const int GRID_GROW_Y = 25;

    if (size.y > clSize.y)
        size.y = clSize.y;
    else if (size.y < clSize.y)
        size.y +=
            (clSize.y - size.y) <
            GRID_GROW_Y ? clSize.y - size.y : GRID_GROW_Y;
#else
        size.y = clSize.y;
#endif

    m_pGrid->SetSize(0, 0, size.x, size.y);

    m_pGrid->ForceRefresh();

    event.Skip();
}

void
CSCMemChnlRawView::GetSelectedCells(unsigned int uiChangeData, bool bInc)
{
  wxGridCellCoordsArray arrayCells = m_pGrid->GetSelectedCells();
  wxArrayInt  arrayCols = m_pGrid->GetSelectedCols();
  wxArrayInt  arrayRows = m_pGrid->GetSelectedRows();
  wxGridCellCoordsArray arrayTL= m_pGrid->GetSelectionBlockTopLeft();
  wxGridCellCoordsArray arrayBR= m_pGrid->GetSelectionBlockBottomRight();

  unsigned int i;
  int row;
  int col;
  for( i = 0; i< arrayCells.Count(); i++)
  {
    row = arrayCells[i].GetRow();
    col = arrayCells[i].GetCol();
    //row, col
    ChangeCellValue( row, col, uiChangeData, bInc);
  }

  for( i = 0; i< arrayCols.Count(); i++)
  {
    for( row = 0; row< m_pGrid->GetNumberRows(); row++)
    {
      col = arrayCols[i];
      //row, col
      ChangeCellValue( row, col, uiChangeData, bInc);
    }
  }

  for( i = 0; i< arrayRows.Count(); i++)
  {
    for( col = 0; col< m_pGrid->GetNumberCols(); col++)
    {
      row = arrayRows[i];
      //row, col
      ChangeCellValue( row, col, uiChangeData, bInc);
    }
  }


  for( i = 0; i< arrayTL.Count(); i++)
  //wxLogError("[%d, %d] -> [%d, %d]\n",arrayTL[i].GetRow(),arrayTL[i].GetCol(), arrayBR[i].GetRow(),arrayBR[i].GetCol());
  {
    for(row = arrayTL[i].GetRow(); row <= arrayBR[i].GetRow(); ++row)
      for(col = arrayTL[i].GetCol(); col <= arrayBR[i].GetCol(); ++col)
      {
        //row, col
        ChangeCellValue( row, col, uiChangeData, bInc);
      }
  }

  
}

void
CSCMemChnlRawView::ChangeSelCellsValue(bool bInc)
{   
  wxString strVal = m_pTxtValue->GetValue();
  unsigned int uiChangeData = (unsigned int) -1;
  
  if (!CSCBuCommon::Str2Uint(uiChangeData, strVal.c_str()) ||
    (int)uiChangeData < 0) {
    GridMessageBox(m_pGrid,
      wxString::Format(wxT("'%s' : invalid value"),
      strVal.c_str()));
    m_pTxtValue->SetFocus();
    return;
  }
   
  GetSelectedCells(uiChangeData, bInc);    

  m_pGrid->ForceRefresh();
}

void
CSCMemChnlRawView::ChangeCellValue(int row, int col, unsigned int uiChangeData, bool bInc)
{
  CSCMemChnlRawGridTable *pGridTable = ((CSCMemChnlRawGridTable *)m_pGrid->GetTable());

  unsigned int uiCurValue = 
    pGridTable->GetValueAsLong(row, col);
    
  unsigned int uiNewValue = bInc? uiCurValue + uiChangeData : uiCurValue - uiChangeData;
  
  if( bInc && (uiNewValue > pGridTable->GetCellMaxValue()) )
  {
    uiNewValue = pGridTable->GetCellMaxValue();
    m_pTxtValue->SetFocus();
  }
  else
    if( !bInc && ((int)uiNewValue < 0) )
    {
      uiNewValue = 0;
      m_pTxtValue->SetFocus();
    }

  pGridTable->SetValueAsLong(row, col, uiNewValue);
  
  wxGridEvent gridEvt( m_pGrid->GetId(),
    wxEVT_GRID_CELL_CHANGE,
    m_pGrid,
    row, col );
  OnCellValueChanged(gridEvt);
      
}


void
CSCMemChnlRawView::OnIncCellValue(wxCommandEvent &event)
{
  ChangeSelCellsValue(true);
}

void
CSCMemChnlRawView::OnDecCellValue(wxCommandEvent &event)
{
  ChangeSelCellsValue(false);
}

bool
CSCMemChnlRawView::IsThereSelectedCell()
{
  wxGridCellCoordsArray arrayCells = m_pGrid->GetSelectedCells();
  wxArrayInt  arrayCols = m_pGrid->GetSelectedCols();
  wxArrayInt  arrayRows = m_pGrid->GetSelectedRows();
  wxGridCellCoordsArray arrayTL= m_pGrid->GetSelectionBlockTopLeft();

  return (arrayCells.Count()!=0 || arrayCols.Count()!=0 || 
    arrayRows.Count()!=0 || arrayTL.Count()!=0);
}

void
CSCMemChnlRawView::OnUpdateIncBut(wxUpdateUIEvent & event)
{  
  event.Enable( IsThereSelectedCell() );  
}

void
CSCMemChnlRawView::OnUpdateDecBut(wxUpdateUIEvent & event)
{
  event.Enable( IsThereSelectedCell() );  
}

void
CSCMemChnlRawView::AddDPINMenus(bool bDpinInc)
{
  if(bDpinInc)
   GetMainFrame()->GetMenubarManager()->
	AddMenu(CSCMenubarManager::MN_DPIN96_INCDEC);
  else
    GetMainFrame()->GetMenubarManager()->
	AddMenu(CSCMenubarManager::MN_DPIN96);
}

void
CSCMemChnlRawView::RemoveDPINMenus(bool bDpinInc)
{
  if(bDpinInc)
   GetMainFrame()->GetMenubarManager()->
	Remove(CSCMenubarManager::MN_DPIN96_INCDEC);
  else
    GetMainFrame()->GetMenubarManager()->
	Remove(CSCMenubarManager::MN_DPIN96);

}

void
CSCMemChnlRawView::IncremMenu(bool b)//if true - activate DPIN96 menu with increment, else - without
{
  RemoveDPINMenus(!b);
  AddDPINMenus(b);
  m_bIncMenu = b;
}

void
CSCMemChnlRawView::OnActivateView(bool activate, wxView * activeView,
                               wxView * deactiveView)
{    
#ifdef __WXDEBUG__
// wxLogDebug(wxString::Format("CSCMemChnlRawView::OnActivateView -  this 0x%x, act 0x%x, activeView 0x%x, deactiveView 0x%x \n", this, activate, activeView, deactiveView ));
#endif  

  CSCInteractView::OnActivateView(activate, activeView, deactiveView);

    if (activate && !m_bIncMenu && HasIncDec()) {
      IncremMenu(true);
 }
}


void
CSCMemChnlRawView::OnDeactiveView(wxView * activeView)
{ 
  bool bNonMChV = !activeView->IsKindOf(CLASSINFO(CSCMemChnlRawView));
  bool bNonRightMChV = activeView->IsKindOf(CLASSINFO(CSCMemChnlRawView)) && 
    !((CSCMemChnlRawView *)activeView)->HasIncDec();

  if ( (bNonMChV || bNonRightMChV) && m_bIncMenu )
  {          
    IncremMenu(false);
  }
  
   CSCInteractView::OnDeactiveView(activeView);
}

bool
CSCMemChnlRawView::OnClose(bool bDeleteWindow)
{
  if ( m_bIncMenu )
  {          
    IncremMenu(false);
  }

    return CSCInteractView::OnClose(bDeleteWindow);
}

bool
CSCMemChnlRawView::HasIncDec()
{
  wxString strRegName;
  int iRegAddrBeg, iRegAddrEnd;
  CSCMemChnlRawDoc *pDoc = ((CSCMemChnlRawDoc *) GetDocument());
  pDoc->GetRegAttr(strRegName, iRegAddrBeg, iRegAddrEnd);
  return RightReg(strRegName);
}

bool
CSCMemChnlRawView::RightReg(wxString strRegName)
{
  return
    (strRegName == "TG_CAL_RAM0" ||
                strRegName == "TG_CAL_RAM1" ||
                strRegName == "TG_CAL_RAM2" ||
                strRegName == "TG_CAL_RAM3" ||

                strRegName == "TG_A_DRV_VRN_CAL_RAM" ||
                strRegName == "TG_B_DRV_VRN_CAL_RAM" ||
                strRegName == "TG_C_DRV_VRN_CAL_RAM" ||
                strRegName == "TG_D_DRV_VRN_CAL_RAM" ||

                strRegName == "TG_A_EXP_VRN_CAL_RAM" ||
                strRegName == "TG_B_EXP_VRN_CAL_RAM" ||
                strRegName == "TG_C_EXP_VRN_CAL_RAM" ||
                strRegName == "TG_D_EXP_VRN_CAL_RAM"   );
}

wxSizer *CSCMemChnlRawView::SetPanelItems( wxWindow *parent, bool call_fit, bool set_sizer )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxHORIZONTAL );

    wxBitmapButton *item1 = new wxBitmapButton( parent, ID_DEC_BUTTON, CSCMemChnlRawView::GetBitmap( 0 ), wxDefaultPosition, wxDefaultSize );
    item0->Add( item1, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxTextCtrl *item2 = new wxTextCtrl( parent, ID_TEXTCTRL_VAL, wxT(""), wxDefaultPosition, wxSize(180,-1), +wxTE_PROCESS_TAB|wxTE_PROCESS_ENTER );
    item2->SetFont( wxFont( 11, wxROMAN, wxNORMAL, wxNORMAL ) );
    item0->Add( item2, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxBitmapButton *item3 = new wxBitmapButton( parent, ID_INC_BUTTON, CSCMemChnlRawView::GetBitmap( 1 ), wxDefaultPosition, wxDefaultSize );
    item0->Add( item3, 0, +wxALIGN_CENTER|wxALL, 5 );

    if (set_sizer)
    {
        parent->SetSizer( item0 );
        if (call_fit)
            item0->SetSizeHints( parent );
    }
    
    return item0;
}

wxBitmap CSCMemChnlRawView::GetBitmap( size_t index )
{
    if (index == 0)
    {
        /* XPM */
        static const char *xpm_data[] = {
        /* columns rows colors chars-per-pixel */
        "16 15 6 1",
        "  c None",
        "a c #FFFFFE",
        "b c #FFFFFF",
        "c c #FBFFFF",
        "d c #4F68A1",
        "e c #D4D0C7",
        /* pixels */
        "                ",
        "      dddd      ",
        "    dddbbddd    ",
        "   ddbbbbbbdd   ",
        "   dbbbbbbbbd   ",
        "  ddbbbbbbbbdd  ",
        "  dbbddddddbbd  ",
        "  dbbddddddbbd  ",
        "  ddbbbbbbbbdd  ",
        "   dbbbbbbbbd   ",
        "   ddbbbbbadd   ",
        "    dddbcddd    ",
        "      dddd   e  ",
        "                ",
        "                "
        };
        wxBitmap bitmap( xpm_data );
        return bitmap;
    }
    if (index == 1)
    {
        /* XPM */
        static const char *xpm_data[] = {
        /* columns rows colors chars-per-pixel */
        "16 15 6 1",
        "  c None",
        "a c #FFFFFE",
        "b c #FFFFFF",
        "c c #FBFFFF",
        "d c #4F68A1",
        "e c #D4D0C7",
        /* pixels */
        "                ",
        "      dddd      ",
        "    dddbbddd    ",
        "   ddbbbbbbdd   ",
        "   dbbbddbbbd   ",
        "  ddbbbddbbbdd  ",
        "  dbbddddddbbd  ",
        "  dbbddddddbbd  ",
        "  ddbbbddbbbdd  ",
        "   dbbbddbbbd   ",
        "   ddbbbbbadd   ",
        "    dddbcddd    ",
        "      dddd   e  ",
        "                ",
        "                "
        };
        wxBitmap bitmap( xpm_data );
        return bitmap;
    }
    return wxNullBitmap;
}



//////////////////////////////////////////////////////////////////////////////////////
//             CSCMemChnlRawGrid
//////////////////////////////////////////////////////////////////////////////////////

CSCMemChnlRawGrid::CSCMemChnlRawGrid(wxWindow * parent, wxWindowID id,
                                     const wxPoint & pos, const wxSize & size,
                                     long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
}

////////////////////////////////////////////////////////////////////////////////
//      CSCMemChnlRawGridTable          
////////////////////////////////////////////////////////////////////////////////

CSCMemChnlRawGridTable::CSCMemChnlRawGridTable(int iFrom, int iTo,
                                               CSCBuCommon::
                                               EDataRadix eAddrRadix,
                                               CSCBuCommon::
                                               EDataRadix eDataRadix,
                                               const wxString & sLabel,
                                               const ChanRangeList *
                                               pChanRangeList,
                                               unsigned int uiCellMaxValue):
CSCRawMemGridTable(iTo - iFrom + 1, pChanRangeList->size(), uiCellMaxValue,
                   eDataRadix, eAddrRadix)
{
    m_colLabel = "";
    m_rowLabel = sLabel;

    m_iFrom = iFrom;
    m_iTo = iTo;

    m_ChnlGrps = pChanRangeList->size();
    m_arrChnlGrps = new unsigned int[m_ChnlGrps][2];

    ChanRangeList::const_iterator i;
    int k = 0;

    for (i = pChanRangeList->begin(); i != pChanRangeList->end(); ++i) {
        m_arrChnlGrps[k][0] = i->m_iFrom;
        m_arrChnlGrps[k++][1] = i->m_iTo;
    }
}

CSCMemChnlRawGridTable::~CSCMemChnlRawGridTable()
{
    delete[]m_arrChnlGrps;
}

wxString
CSCMemChnlRawGridTable::GetColLabelValue(int col)
{
    int iFrom = m_arrChnlGrps[col][0];
    int iTo = m_arrChnlGrps[col][1];

    if (iFrom == iTo) {
        return wxString::Format("%d", iFrom);
    }

    return wxString::Format("(%d..%d)", iFrom, iTo);
}

wxString
CSCMemChnlRawGridTable::GetRowLabelValue(int row)
{
    return CSCBuCommon::Uint2Str(row + m_iFrom, m_eAddrRadix);
    //return m_rowLabel+wxString::Format("[%d]", row+m_iFrom);  
}


//////////////////////////////////////////////////////////////////////////////////////
//             CSCRegChnlRawView

IMPLEMENT_DYNAMIC_CLASS(CSCRegChnlRawView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCRegChnlRawView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCRegChnlRawView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


    CSCRegChnlRawView::~CSCRegChnlRawView()
{
}

void
CSCRegChnlRawView::CreateView()
{
	CSCRegChnlRawDoc *pDoc = (CSCRegChnlRawDoc *) GetDocument();
    m_pGrid =
        new CSCRegChnlRawGrid(m_pChildFrame, -1, wxDefaultPosition,
                              wxDefaultSize, +wxWANTS_CHARS | wxVSCROLL);
    //m_pGrid->SetRowLabelSize(200);
    m_pGrid->SetDefaultCellBackgroundColour(CSCBuCommon::m_clrData[CSCChannelMemory::DATA_INIT][1]);    //wxColour("WHEAT");
    m_pGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);

    m_pGrid->SetGridLineColour(wxColour(0xA0, 0xAD, 0xB9));

    wxString strRegName;

    pDoc->GetRegAttr(strRegName);

    int iRegInd = pDoc->DocInstrument()->RegIndex(strRegName.c_str());

    unsigned int uiCellMaxValue = pDoc->DocInstrument()->GetRegMaxValue(iRegInd);

    CSCRegChnlRawGridTable *table =
        new CSCRegChnlRawGridTable(m_pMainFrame->GetReadDataRadix(),
                                   strRegName,
                                   pDoc->GetChanRangeList(), 
								   uiCellMaxValue);

    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCGridCellFrmtNumberRenderer(table),
                              new CSCRawGridCellEditor(table));

    // table->SetAttrProvider(new wxGridCellAttrProvider);

    m_pGrid->SetTable(table, TRUE);

    m_pGrid->SetMargins(0, 0);
}

void
CSCRegChnlRawView::OnCellValueChanged(wxGridEvent & event)
{
	CSCRegChnlRawDoc *pDoc = (CSCRegChnlRawDoc *) GetDocument();

	if (pDoc->DocInstrument()->IsKindOf(CLASSINFO(CSCInstDpin96)))
	{
		pDoc->DocInstDpin96()->SaveBiPage();
	}

    m_pMainFrame->EnableDebug(false);
    pDoc->GetChannelMemory()->WriteChnlsGrp(event.GetRow());
    m_pMainFrame->EnableDebug(true);

	if (pDoc->DocInstrument()->IsKindOf(CLASSINFO(CSCInstDpin96)))
	{
		pDoc->DocInstDpin96()->RestoreBiPage();
	}
}

//////////////////////////////////////////////////////////////////////////////////////
//             CSCRegChnlRawGrid


CSCRegChnlRawGrid::CSCRegChnlRawGrid(wxWindow * parent, wxWindowID id,
                                     const wxPoint & pos, const wxSize & size,
                                     long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetCornerLabel("Channels");
}

////////////////////////////////////////////////////////////////////////////////
//      CSCRegChnlRawGridTable          
////////////////////////////////////////////////////////////////////////////////

CSCRegChnlRawGridTable::CSCRegChnlRawGridTable(CSCBuCommon::
                                               EDataRadix eDataRadix,
                                               const wxString & sLabel,
                                               const ChanRangeList *
                                               pChanRangeList,
                                               unsigned int uiCellMaxValue):
CSCRawMemGridTable(pChanRangeList->size(), 1, uiCellMaxValue, eDataRadix)
{
    m_colLabel = "Data";

    unsigned int uiChnlGrps = pChanRangeList->size();
    m_arrChnlGrps = new unsigned int[uiChnlGrps][2];

    ChanRangeList::const_iterator i;
    int k = 0;

    for (i = pChanRangeList->begin(); i != pChanRangeList->end(); ++i) {
        m_arrChnlGrps[k][0] = i->m_iFrom;
        m_arrChnlGrps[k++][1] = i->m_iTo;
    }
}

CSCRegChnlRawGridTable::~CSCRegChnlRawGridTable()
{
    delete[]m_arrChnlGrps;
}

wxString
CSCRegChnlRawGridTable::GetRowLabelValue(int row)
{
    int iFrom = m_arrChnlGrps[row][0];
    int iTo = m_arrChnlGrps[row][1];

    if (iFrom == iTo) {
        return wxString::Format("%d", iFrom);
    }

    return wxString::Format("(%d..%d)", iFrom, iTo);
}

wxString
CSCRegChnlRawGridTable::GetColLabelValue(int col)
{
    return m_colLabel;
}
