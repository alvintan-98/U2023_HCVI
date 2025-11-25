// EsetView.cpp: implementation of the CSCMemRawView class.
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

//#include <wx/spinctrl.h>
#include "SpinCtrl.h"
#include <wx/tglbtn.h>

#include "BringupApp.h"         //wxGetApp
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"       //getparent
#include "EsetView.h"
#include "EsetDoc.h"
#include "EsetMem.h"
//#include "GridHorizontalHeader.h"

using namespace ngrid;

#define ID_BUTT_CALIBRATED 10000
#define ID_TEXT 10001
#define ID_SPINCTRL_TF_URAM_ADDR 10002
#define ID_SPINCTRL_TSET 10003
#define ID_SPINCTRL_FSET 10004
#define ID_TEXTCTRL 10005

#ifndef BU_WXWIN_2_8
#define Contains Inside
#endif

IMPLEMENT_DYNAMIC_CLASS(CSCEsetView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCEsetView, CSCInteractView)    
  EVT_SIZE(CSCEsetView::OnSize)
  EVT_GRID_EDITOR_SHOWN(CSCEsetView::OnGridEditorShown )
  EVT_GRID_CELL_CHANGE( CSCEsetView::OnCellValueChanged )

  EVT_SPINCTRL(ID_SPINCTRL_TF_URAM_ADDR, CSCEsetView::OnUramAddrChanged)
#ifndef BU_WXWIN_2_8
  EVT_TEXT_ENTER(ID_SPINCTRL_TF_URAM_ADDR, CSCEsetView::OnUramAddrChanged) 
#endif

  EVT_SPINCTRL(ID_SPINCTRL_TSET, CSCEsetView::OnTsetChanged)
#ifndef BU_WXWIN_2_8
  EVT_TEXT_ENTER(ID_SPINCTRL_TSET, CSCEsetView::OnTsetChanged) 
#endif

  EVT_SPINCTRL(ID_SPINCTRL_FSET, CSCEsetView::OnFsetChanged)
#ifndef BU_WXWIN_2_8
  EVT_TEXT_ENTER(ID_SPINCTRL_FSET, CSCEsetView::OnFsetChanged) 
#endif

  EVT_TEXT_ENTER(ID_TEXTCTRL, CSCEsetView::OnPeriodChanged) 

  EVT_UPDATE_UI(ID_SPINCTRL_TF_URAM_ADDR, CSCEsetView::OnUpdateUramAddrChanged)
  EVT_UPDATE_UI(ID_SPINCTRL_TSET, CSCEsetView::OnUpdateTsetChanged)
  EVT_UPDATE_UI(ID_SPINCTRL_FSET, CSCEsetView::OnUpdateFsetChanged)
  EVT_UPDATE_UI(ID_TEXTCTRL, CSCEsetView::OnUpdatePeriodChanged)

  EVT_TOGGLEBUTTON(ID_BUTT_CALIBRATED, CSCEsetView::OnCalibrated)

END_EVENT_TABLE()
 /* *INDENT-ON* */


    CSCEsetView::~CSCEsetView()
{
}

void
CSCEsetView::CreateView()
{
    m_iPanelHeight = 40;
    m_pPanel =
        new wxPanel(m_pChildFrame, -1, wxPoint(0, 300), wxSize(1500, 1500),
                    +wxRAISED_BORDER | wxTAB_TRAVERSAL);
    SetPanelItems(m_pPanel);

    m_pGrid = CreateGrid();

    ((CSCESetGrid *) m_pGrid)->SetColWidths();

    m_pGrid->SetMargins(0, 0);

    //  m_pGrid->ForceRefresh();

#if 0
/*
/////////////////

	m_pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();
	
	int i;
	for(i=0; i < 4; i++)
	{
		m_pEdgeLabel[i] = m_pHorizHeader->AppendItem("E" + wxString((char)('1'+i)));

		m_pEdgeLabel[i]->SetChildsHeightFactor(1./2);

		m_pTsetLabel[i] = m_pEdgeLabel[i]->AppendItem("TSet");
		m_pFsetLabel[i] = m_pEdgeLabel[i]->AppendItem("FSet");
	}

	m_pHorizHeader->Init();
//	m_pHorizHeader->dump();
*/
#endif
}

#define GRID_GROW_X 25
#define GRID_GROW_Y 25

void
CSCEsetView::OnSize(wxSizeEvent & event)
{
#ifdef __WXMSW__
  if(m_pGrid == NULL)
    return;
#endif

    wxSize size = m_pGrid->GetBestSize();
    wxSize clSize = m_pChildFrame->GetClientSize();

    m_pPanel->SetSize(0, clSize.y - m_iPanelHeight, clSize.x, m_iPanelHeight);

    clSize.y -= m_iPanelHeight;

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

#ifndef BU_WXWIN_2_8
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
CSCEsetView::OnGridEditorShown(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    m_strSelectCellData = m_pGrid->GetCellValue(iRow, iCol);
}

void
CSCEsetView::OnCellValueChanged(wxGridEvent & event)
{
/* event.Skip();*/

    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    if (iCol % 4 == 3) {
        ((CSCEsetDoc *) GetDocument())->GetEsetMem()->WriteGrpFormat(iRow,
                                                                     iCol);
    } else {
        ((CSCEsetDoc *) GetDocument())->GetEsetMem()->WriteGrpTime(iRow,
                                                                   iCol);
        m_pGrid->ForceRefresh();
    }
    m_pMainFrame->EnableDebug(true);
}

void
CSCEsetView::AutoSizeColumns()
{  
  ((CSCESetGrid*)m_pGrid)->SaveColsAutoSize();
  ((CSCESetGrid*)m_pGrid)->SetCalibr(IsCalibrated());
}

wxGrid *
CSCEsetView::CreateGrid()
{
    bool bCalibrated = IsCalibrated();
    CSCESetGrid *grid =
        new CSCESetGrid(bCalibrated, m_pChildFrame, -1, wxPoint(0, 0),
                        wxSize(50, 50));

#ifdef BU_WXWIN_2_8
    grid->SetColMinimalAcceptableWidth(0);
#endif

    wxArrayString arColLabels;
    int iColNum = 4;

    arColLabels.Alloc(iColNum);
    arColLabels.Add("E1");
    arColLabels.Add("E2");
    arColLabels.Add("E3");
    arColLabels.Add("E4");

    CSCChanSelCombo *pChanSel = m_pMainFrame->GetChannelSelCombo();
    int iSel = pChanSel->GetSelection();

    CSCESetGridTable *table =
        new CSCESetGridTable(grid,
                             (ChanRangeList *) pChanSel->GetClientData(iSel));
    table->SetColsInOne(grid->GetColsInOne());


    grid->SetTable(table, TRUE);
    //grid->SetCalibr(bCalibrated);    
    //grid->Fit();


    wxGridCellAttr *attrBlankRow = new wxGridCellAttr;

    attrBlankRow->SetReadOnly();
    grid->SetRowAttr(table->GetNumberRows(), attrBlankRow);

    wxGridCellAttr *attrCalibCol = new wxGridCellAttr;

    attrCalibCol->SetReadOnly();

    for (int iEdge = 0; iEdge < 4; iEdge++) {
        for (int iDrv = 1; iDrv < 3; iDrv++) {
            grid->SetColAttr((iEdge << 2) + iDrv, attrCalibCol);
            attrCalibCol->IncRef();
        }
    }
    attrCalibCol->DecRef();

    grid->RegisterDataType(wxGRID_VALUE_NUMBER,
                           new CSCESetGridTSetRenderer(table),
                           new CSCESetGridTSetEditor(table));

    grid->RegisterDataType(wxGRID_VALUE_CHOICE,
                           new CSCESetGridFSetRenderer(table),
                           new CSCESetGridFSetEditor(table));
    return grid;
}

wxSizer *
CSCEsetView::SetPanelItems(wxWindow * parent, bool call_fit, bool set_sizer)
{
    wxBoxSizer *item0 = new wxBoxSizer(wxHORIZONTAL);

    wxBoxSizer *item1 = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText *item2 =
        new wxStaticText(parent, ID_TEXT,
                         wxT("URAM address"),
                         wxDefaultPosition, wxDefaultSize, 0);
    item1->Add(item2, 0, +wxALIGN_CENTER | wxALL, 5);

    wxSpinCtrl *item3 =
        new wxSpinCtrl(parent, ID_SPINCTRL_TF_URAM_ADDR, wxT("0"),
                       wxDefaultPosition, wxSize(50, -1), 0, 0, 100, 0);
    item1->Add(item3, 0, +wxALIGN_CENTER | wxALL, 5);
    m_pUramTsetFset = item3;

    item0->Add(item1, 0, +wxALIGN_CENTER | wxALL, 5);

    wxBoxSizer *item4 = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText *item5 =
        new wxStaticText(parent, ID_TEXT, wxT("Tset"), wxDefaultPosition,
                         wxDefaultSize, 0);
    item4->Add(item5, 0, +wxALIGN_CENTER | wxALL, 5);

    wxSpinCtrl *item6 =
        new wxSpinCtrl(parent, ID_SPINCTRL_TSET, wxT("0"), wxDefaultPosition,
                       wxSize(60, -1), 0, 0, 255, 0);
    item4->Add(item6, 0, +wxALIGN_CENTER | wxALL, 5);
    m_pTset = item6;

    item0->Add(item4, 0, +wxALIGN_CENTER | wxALL, 5);

    wxBoxSizer *item7 = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText *item8 =
        new wxStaticText(parent, ID_TEXT, wxT("Fset"), wxDefaultPosition,
                         wxDefaultSize, 0);
    item7->Add(item8, 0, +wxALIGN_CENTER | wxALL, 5);

    wxSpinCtrl *item9 =
        new wxSpinCtrl(parent, ID_SPINCTRL_FSET, wxT("0"), wxDefaultPosition,
                       wxSize(60, -1), 0, 0, 255, 0);
    item7->Add(item9, 0, +wxALIGN_CENTER | wxALL, 5);
    m_pFset = item9;

    item0->Add(item7, 0, +wxALIGN_CENTER | wxALL, 5);

    wxBoxSizer *item10 = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText *item11 =
        new wxStaticText(parent, ID_TEXT, wxT("Period"), wxDefaultPosition,
                         wxDefaultSize, 0);
    item10->Add(item11, 0, +wxALIGN_CENTER | wxALL, 5);

    wxTextCtrl *item12 =
        new wxTextCtrl(parent, ID_TEXTCTRL, wxT(""), wxDefaultPosition,
                       wxSize(80, -1), wxTE_PROCESS_ENTER);
    item10->Add(item12, 0, +wxALIGN_CENTER | wxALL, 5);
    m_pPeriod = item12;

    item0->Add(item10, 0, +wxALIGN_CENTER | wxALL, 5);
    
    wxToggleButton *item13 =
        new wxToggleButton(parent, ID_BUTT_CALIBRATED, wxT("Calibrated"),
                           wxDefaultPosition, wxDefaultSize, 0);
    item0->Add(item13, 0, +wxALIGN_CENTER | wxALL, 5);
    m_pCalibrated = item13;
    //m_pCalibrated->SetValue(TRUE);


    if (set_sizer) {
        parent->SetAutoLayout(TRUE);
        parent->SetSizer(item0);
        if (call_fit) {
            item0->Fit(parent);
            item0->SetSizeHints(parent);
        }
    }

    return item0;
}


void
#ifndef BU_WXWIN_2_8
CSCEsetView::OnUramAddrChanged(wxCommandEvent & event)
#else
CSCEsetView::OnUramAddrChanged(wxSpinEvent & event)
#endif
{
    unsigned long iData = event.GetInt();
    int iTset=0;
    int iFset=0;

    wxString strData = event.GetString();
    CSCEsetDoc *pDoc = (CSCEsetDoc *) GetDocument();

    if (!strData.IsEmpty()
        && (!strData.ToULong(&iData) || iData < 0 || iData > 2047)) {
        m_pUramTsetFset->SetValue(pDoc->GetUramAddr());
        _MessageBox(wxString::
                    Format(wxT("'%s' : invalid value"), strData.c_str()));
        return;
    }
    CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

    m_pMainFrame->EnableDebug(false);
    pDoc->SetUramAddr(iData);

    pDoc->GetEsetMem()->UramAddrChanged(iData, iTset, iFset);
    pDoc->InitDfltPeriod(iTset);
    pDoc->SetTset(iTset);
    pDoc->SetFset(iFset);
    m_pTset->SetValue(iTset);
    m_pFset->SetValue(iFset);

    GetGrid()->ForceRefresh();
    m_pMainFrame->EnableDebug(true);
}

void
CSCEsetView::OnUpdateUramAddrChanged(wxUpdateUIEvent & event)
{
    event.Enable(m_pMainFrame->GetEnableDebug()
                 && m_pMainFrame->GetDebugState() ==
                 CSCBringupFrame::DEBUG_STOPPED);
}

void
#ifndef BU_WXWIN_2_8
CSCEsetView::OnTsetChanged(wxCommandEvent & event)
#else
CSCEsetView::OnTsetChanged(wxSpinEvent & event)
#endif
{
    unsigned long iTset = event.GetInt();
    wxString strTset = event.GetString();
    CSCEsetDoc *pDoc = (CSCEsetDoc *) GetDocument();

    if (!strTset.IsEmpty()
        && (!strTset.ToULong(&iTset) || iTset < 0 || iTset > 255)) {
        m_pTset->SetValue(pDoc->GetTset());
        _MessageBox(wxString::
                    Format(wxT("'%s' : invalid value"), strTset.c_str()));
        return;
    }

    CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

    m_pMainFrame->EnableDebug(false);
    pDoc->SetTset(iTset);
    pDoc->GetEsetMem()->TsetChanged(iTset);
    GetGrid()->ForceRefresh();
    pDoc->InitDfltPeriod(iTset);
    m_pMainFrame->EnableDebug(true);
}

void
CSCEsetView::OnUpdateTsetChanged(wxUpdateUIEvent & event)
{
    event.Enable(m_pMainFrame->GetEnableDebug()
                 && m_pMainFrame->GetDebugState() ==
                 CSCBringupFrame::DEBUG_STOPPED);
}

void
#ifndef BU_WXWIN_2_8
CSCEsetView::OnFsetChanged(wxCommandEvent & event)
#else
CSCEsetView::OnFsetChanged(wxSpinEvent & event)
#endif
{
    unsigned long iFset = event.GetInt();
    wxString strFset = event.GetString();
    CSCEsetDoc *pDoc = (CSCEsetDoc *) GetDocument();

    if (!strFset.IsEmpty()
        && (!strFset.ToULong(&iFset) || iFset < 0 || iFset > 255)) {
        m_pFset->SetValue(pDoc->GetFset());
        _MessageBox(wxString::
                    Format(wxT("'%s' : invalid value"), strFset.c_str()));
        return;
    }
    CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

    m_pMainFrame->EnableDebug(false);
    pDoc->SetFset(iFset);
    pDoc->GetEsetMem()->FsetChanged(iFset);
    GetGrid()->ForceRefresh();
    m_pMainFrame->EnableDebug(true);
}

void
CSCEsetView::OnUpdateFsetChanged(wxUpdateUIEvent & event)
{
    event.Enable(m_pMainFrame->GetEnableDebug()
                 && m_pMainFrame->GetDebugState() ==
                 CSCBringupFrame::DEBUG_STOPPED);
}

void
CSCEsetView::OnPeriodChanged(wxCommandEvent & event)
{
    wxString strData = event.GetString();    
    WritePeriod(strData );
}

void
CSCEsetView::WritePeriod(wxString strData )
{
   CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    bool bRet = ((CSCEsetDoc *) GetDocument())->TgPerRamChanged(strData);
    m_pMainFrame->EnableDebug(true);

    if (!bRet) {
        _MessageBox(wxString::
                    Format(wxT("Period '%s' : invalid value"), strData.c_str()));
        m_pPeriod->SetValue(GetDfltPeroid());
        return;
    }
    SetDfltPeroid(strData);
    m_pPeriod->SetValue(strData);
}

void
CSCEsetView::OnUpdatePeriodChanged(wxUpdateUIEvent & event)
{
    event.Enable(m_pMainFrame->GetEnableDebug()
                 && m_pMainFrame->GetDebugState() ==
                 CSCBringupFrame::DEBUG_STOPPED);
}

wxString
CSCEsetView::GetDfltPeroid()
{
    return ((CSCEsetDoc *) GetDocument())->m_strPeriod;
}

void
CSCEsetView::SetDfltPeroid(wxString strPeriod)
{
    ((CSCEsetDoc *) GetDocument())->m_strPeriod = strPeriod;
}

void
CSCEsetView::OnCalibrated(wxCommandEvent & event)
{
    ((CSCESetGrid *) m_pGrid)->SetCalibr(m_pCalibrated->GetValue());
    m_pCalibrated->SetLabel(m_pCalibrated->GetValue()? "Raw" : "Calibrated");
    wxSizeEvent ev1;

#if 0
/*
/////////////////

	int i;
	for(i=0; i < 4; i++)
	{
		if(m_pCalibrated->GetValue())
		{
			m_pEdgeLabel[i]->SetChildsHeightFactor(1./2);

			m_pEdgeLabel[i]->RemoveItem(m_pTsetLabel[i]);
			m_pTsetLabel[i] = m_pEdgeLabel[i]->InsertBefore(m_pFsetLabel[i],"TSet");
		}
		else
		{
			m_pEdgeLabel[i]->SetChildsHeightFactor(2./3);

			m_pEdgeLabel[i]->RemoveItem(m_pTsetLabel[i]);

			m_pTsetLabel[i] = m_pEdgeLabel[i]->InsertBefore(m_pFsetLabel[i],"TSet Calibrated");
			
			m_pTsetLabel[i]->SetChildsHeightFactor(1./2);
			m_pTsetLabel[i]->AppendItem("Drive_0");
			m_pTsetLabel[i]->AppendItem("Drive_1");
		}
	}

	m_pHorizHeader->Init();
*/
#endif

    OnSize(ev1);
}

bool
CSCEsetView::IsCalibrated()
{
    return m_pCalibrated->GetValue();
}

/////////////////////////////////////////////////////////////////////////////////////

CSCESetGrid::CSCESetGrid(bool bCalibrated, wxWindow * parent, wxWindowID id, const wxPoint & pos, const wxSize & size, long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name), m_bCalibrated(bCalibrated)
{
    m_nColsInOne = 4;
    SetColLabelSize(60);
    SetRowLabelSize(60);

    m_defaultColWidth = 120;
    SetDefaultCellBackgroundColour(wxColour(0xFF, 0xFF, 0xE7));
    SetCornerLabel("Chn");
};
CSCESetGrid::~CSCESetGrid()
{
  delete[] m_colsSize;
}

void
CSCESetGrid::SetColWidths()
{
  for (int i = 0; i < 4; ++i) {
   int iCur = i * m_nColsInOne;

   SetColumnWidth(iCur, 104);
   SetColumnWidth(iCur + 1, 104);
   SetColumnWidth(iCur + 2, 104);
   SetColumnWidth(iCur + 3, 73);
  }
  
}

void
CSCESetGrid::SaveColsAutoSize()
{
  m_colsSize = new int[4*m_nColsInOne];
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < m_nColsInOne; ++j) {
      int iCur = i* m_nColsInOne + j ;

      //AutoSizeColOrRow(iCur, FALSE, TRUE);
      int width = GetColumnWidth(iCur);
      
      m_colsSize[iCur] = width;
    }
  }
      
}

void
CSCESetGrid:: AutoSizeColumn( int col, bool setAsMin)
{
  int of = col%4;
  if(of == 3)
  {
    AutoSizeColOrRow(col, setAsMin, TRUE);
    return;
  }
  
  if(m_bCalibrated)
  {
    if( of==1 || of == 2)
      AutoSizeColOrRow(col, setAsMin, TRUE);
  }
  else
  {
    if( of==0 )
      AutoSizeColOrRow(col, setAsMin, TRUE);
  }

}
void
CSCESetGrid::DrawColLabel_0(wxDC & dc, int col)
{
    //int w = GetColumnWidth(1);

    //int iColOrig = col;
    //int iColNew = iColOrig/m_nColsInOne;
    col = (col / m_nColsInOne) * m_nColsInOne;  //begining of the structure  of columns

    if (GetColWidth(col) <= 0)
        return;

    int colLeft = GetColLeft(col), colRight = GetColRight(col + m_nColsInOne - 1) - 1;  //grouping by m_nColsInOne 

    int iColLabelWidth1 = GetColWidth(col);
    int iColLabelWidth2 = iColLabelWidth1 + GetColWidth(col + 1);
    int iColLabelWidth3 = iColLabelWidth2 + GetColWidth(col + 2);
    int iColLabelWidth4 = iColLabelWidth3 + GetColWidth(col + 3);

    dc.SetPen(*wxWHITE_PEN);
    dc.DrawLine(colLeft, 0, colLeft, m_colLabelHeight - 1);
    dc.DrawLine(colLeft, 0, colRight, 0);
    dc.DrawLine(colLeft, m_colLabelHeight / 2, colRight, m_colLabelHeight / 2); //AA.  
    dc.DrawLine(colLeft + iColLabelWidth1, m_colLabelHeight / 2, colLeft + iColLabelWidth1, m_colLabelHeight - 1);      //AA.

    dc.SetPen(*wxBLACK_PEN);
    dc.DrawLine(colRight, 0, colRight, m_colLabelHeight - 1);
    dc.DrawLine(colLeft, m_colLabelHeight - 1, colRight,
                m_colLabelHeight - 1);
    dc.DrawLine(colLeft, m_colLabelHeight / 2 - 1, colRight, m_colLabelHeight / 2 - 1); //AA.
    dc.DrawLine(colLeft + iColLabelWidth1 - 1, m_colLabelHeight / 2, colLeft + iColLabelWidth1 - 1, m_colLabelHeight - 1);      //AA.

    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(GetLabelTextColour());
    dc.SetFont(GetLabelFont());

    int hAlign, vAlign;

    GetColLabelAlignment(&hAlign, &vAlign);
    vAlign = wxALIGN_CENTRE;    //wxALIGN_CENTRE;

    wxRect rect;

    rect.SetX(colLeft + 2);
    rect.SetY(2);
    rect.SetWidth(iColLabelWidth4 - 4);
    rect.SetHeight(m_colLabelHeight / 2 - 4);
    DrawTextRectangle(dc,
                      "E" + wxString::Format("%d", col / m_nColsInOne + 1),
                      rect, hAlign, vAlign);

    rect.SetY(m_colLabelHeight / 2 + 1);
    rect.SetWidth(iColLabelWidth1 - 2);
    DrawTextRectangle(dc, "TSet", rect, hAlign, vAlign);

    rect.SetX(colLeft + iColLabelWidth3 + 1);
    rect.SetWidth(iColLabelWidth4 - iColLabelWidth3 - 2);
    DrawTextRectangle(dc, "FSet", rect, hAlign, vAlign);

}

void
CSCESetGrid::DrawColLabel(wxDC & dc, int col)
{
    if (!m_bCalibrated) {
        DrawColLabel_0(dc, col);
        return;
    }
    //int iColOrig = col;
    //int iColNew = iColOrig/m_nColsInOne;
    col = (col / m_nColsInOne) * m_nColsInOne;  //begining of the structure  of columns

    //if ( GetColWidth(col) <= 0 )  return;

    int colLeft = GetColLeft(col), colRight = GetColRight(col + m_nColsInOne - 1) - 1;  //grouping by m_nColsInOne 

    int iColLabelWidth1 = GetColWidth(col);
    int iColLabelWidth2 = iColLabelWidth1 + GetColWidth(col + 1);
    int iColLabelWidth3 = iColLabelWidth2 + GetColWidth(col + 2);
    int iColLabelWidth4 = iColLabelWidth3 + GetColWidth(col + 3);

    int colLabelHeightD = m_colLabelHeight / 3;

    dc.SetPen(*wxWHITE_PEN);
    dc.DrawLine(colLeft, 0, colLeft, m_colLabelHeight - 1);
    dc.DrawLine(colLeft, 0, colRight, 0);
    //horiz
    dc.DrawLine(colLeft, colLabelHeightD, colRight, colLabelHeightD);   //AA.  
    dc.DrawLine(colLeft, 2 * colLabelHeightD, colLeft + iColLabelWidth3, 2 * colLabelHeightD);  //AA.  
    //dc.DrawLine( colLeft+iColLabelWidth1, 3*colLabelHeightD, colLeft + iColLabelWidth3, 3*colLabelHeightD );//AA.  

    //vert
    dc.DrawLine(colLeft + iColLabelWidth1, 0, colLeft + iColLabelWidth1, m_colLabelHeight - 1); //AA.
    dc.DrawLine(colLeft + iColLabelWidth2, 2 * colLabelHeightD, colLeft + iColLabelWidth2, m_colLabelHeight - 1);       //AA.
    dc.DrawLine(colLeft + iColLabelWidth3, colLabelHeightD, colLeft + iColLabelWidth3, m_colLabelHeight - 1);   //AA.

    dc.SetPen(*wxBLACK_PEN);
    dc.DrawLine(colRight, 0, colRight, m_colLabelHeight - 1);
    dc.DrawLine(colLeft, m_colLabelHeight - 1, colRight,
                m_colLabelHeight - 1);

    dc.DrawLine(colLeft, colLabelHeightD - 1, colRight, colLabelHeightD - 1);   //AA.  
    dc.DrawLine(colLeft, 2 * colLabelHeightD - 1, colLeft + iColLabelWidth3, 2 * colLabelHeightD - 1);  //AA.  
    //dc.DrawLine( colLeft+iColLabelWidth1, 3*colLabelHeightD-1, colLeft + iColLabelWidth3, 3*colLabelHeightD-1 );//AA.  

    //vert
    dc.DrawLine(colLeft + iColLabelWidth1 - 1, 0, colLeft + iColLabelWidth1 - 1, m_colLabelHeight - 1); //AA.
    dc.DrawLine(colLeft + iColLabelWidth2 - 1, 2 * colLabelHeightD, colLeft + iColLabelWidth2 - 1, m_colLabelHeight - 1);       //AA.
    dc.DrawLine(colLeft + iColLabelWidth3 - 1, colLabelHeightD, colLeft + iColLabelWidth3 - 1, m_colLabelHeight - 1);   //AA.

    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(GetLabelTextColour());
    dc.SetFont(GetLabelFont());

    int hAlign, vAlign;

    GetColLabelAlignment(&hAlign, &vAlign);
    vAlign = wxALIGN_CENTRE;    //wxALIGN_CENTRE;

    wxRect rect;

    rect.SetX(colLeft + iColLabelWidth1 + 2);
    rect.SetY(2);
    rect.SetWidth(iColLabelWidth4 - iColLabelWidth1 - 4);
    rect.SetHeight(colLabelHeightD - 4);
    DrawTextRectangle_0(dc,
                        "E" + wxString::Format("%d", col / m_nColsInOne + 1),
                        rect, hAlign, vAlign);


    rect.SetY(colLabelHeightD + 1);
    rect.SetWidth(iColLabelWidth3 - iColLabelWidth1 - 2);
    DrawTextRectangle_0(dc, "TSet Calibrated", rect, hAlign, vAlign);

    rect.SetX(colLeft + iColLabelWidth3 + 1);
    rect.SetWidth(iColLabelWidth4 - iColLabelWidth3 - 2);
    rect.SetHeight(2 * colLabelHeightD - 4);
    DrawTextRectangle_0(dc, "FSet", rect, hAlign, vAlign);

    rect.SetX(colLeft + iColLabelWidth1 + 1);
    rect.SetY(2 * colLabelHeightD + 1);
    rect.SetWidth(iColLabelWidth2 - iColLabelWidth1 - 2);
    rect.SetHeight(colLabelHeightD - 4);
    DrawTextRectangle_0(dc, "Drive_0", rect, hAlign, vAlign);

    rect.SetX(colLeft + iColLabelWidth2 + 1);
    rect.SetWidth(iColLabelWidth3 - iColLabelWidth2 - 2);
    DrawTextRectangle_0(dc, "Drive_1", rect, hAlign, vAlign);
}

void
CSCESetGrid::XYToCols_0(int col, int x, int y, wxArrayInt & cols)
{
    col = (col / m_nColsInOne) * m_nColsInOne;  //begining of the structure  of columns
    int colLeft = GetColLeft(col);

    int iColLabelWidth1 = GetColWidth(col);
    int iColLabelWidth2 = iColLabelWidth1 + GetColWidth(col + 1);
    int iColLabelWidth3 = iColLabelWidth2 + GetColWidth(col + 2);
    int iColLabelWidth4 = iColLabelWidth3 + GetColWidth(col + 3);

    int xx, yy;

    CalcScrolledPosition(x, y, &xx, &yy);

    wxRect rect;

    rect.SetX(colLeft + 1);
    rect.SetY(0);
    rect.SetWidth(iColLabelWidth4 - 2);
    rect.SetHeight(m_colLabelHeight / 2 - 1);
    if (rect.Contains(x, yy)) {
        cols.Add(col);
        cols.Add(col + 3);
        return;
    }

    rect.SetY(m_colLabelHeight / 2 + 1);
    rect.SetWidth(iColLabelWidth1 - 2);
    if (rect.Contains(x, yy)) {
        cols.Add(col);
        return;
    }

    rect.SetX(colLeft + iColLabelWidth3 + 1);
    rect.SetWidth(iColLabelWidth4 - iColLabelWidth3 - 2);
    if (rect.Contains(x, yy)) {
        cols.Add(col + 3);
        return;
    }
}

void
CSCESetGrid::XYToCols(int col, int x, int y, wxArrayInt & cols)
{
    if (!m_bCalibrated) {
        XYToCols_0(col, x, y, cols);
        return;
    }
    //int clickedCol = col;
    col = (col / m_nColsInOne) * m_nColsInOne;  //begining of the structure  of columns
    int colLeft = GetColLeft(col);

    int iColLabelWidth1 = GetColWidth(col);
    int iColLabelWidth2 = iColLabelWidth1 + GetColWidth(col + 1);
    int iColLabelWidth3 = iColLabelWidth2 + GetColWidth(col + 2);
    int iColLabelWidth4 = iColLabelWidth3 + GetColWidth(col + 3);

    int xx, yy;

    CalcScrolledPosition(x, y, &xx, &yy);
    int colLabelHeightD = m_colLabelHeight / 3;

    wxRect rect;

    rect.SetX(colLeft + 2);
    rect.SetY(0);
    rect.SetWidth(iColLabelWidth4 - 4);
    rect.SetHeight(colLabelHeightD);
    if (rect.Contains(x, yy)) {
        cols.Add(col);
        cols.Add(col + 1);
        cols.Add(col + 2);
        cols.Add(col + 3);
        return;
    }

    rect.SetY(colLabelHeightD + 1);
    rect.SetWidth(iColLabelWidth3 - 2);
    if (rect.Contains(x, yy)) {
        cols.Add(col);
        cols.Add(col + 1);
        cols.Add(col + 2);
        return;
    }

    rect.SetX(colLeft + iColLabelWidth3 + 1);
    rect.SetWidth(iColLabelWidth4 - iColLabelWidth3 - 2);
    rect.SetHeight(2 * colLabelHeightD - 2);//3->2
    if (rect.Contains(x, yy)) {
        cols.Add(col + 3);
        return;
    }

   /* rect.SetX(colLeft + 1);
    rect.SetY(m_colLabelHeight / 2 + 1);
    rect.SetWidth(iColLabelWidth1 - 2);
    rect.SetHeight(m_colLabelHeight / 2 - 4);
    if (rect.Contains(x, yy)) {
        cols.Add(col);
        return;
    }

    rect.SetX(colLeft + iColLabelWidth1 + 1);
    rect.SetWidth(iColLabelWidth3 - iColLabelWidth1 - 2);
    rect.SetHeight(colLabelHeightD - 4);
    if (rect.Contains(x, yy)) {
        cols.Add(col + 1);
        cols.Add(col + 2);
        return;
    }*/

    rect.SetX(colLeft + iColLabelWidth1 + 1);
    rect.SetY(2 * colLabelHeightD + 1);//3->2
    rect.SetWidth(iColLabelWidth2 - iColLabelWidth1 - 2);
    if (rect.Contains(x, yy)) {
        cols.Add(col + 1);
        return;
    }

    rect.SetX(colLeft + iColLabelWidth2 + 1);
    rect.SetWidth(iColLabelWidth3 - iColLabelWidth2 - 2);
    if (rect.Contains(x, yy)) {
        cols.Add(col + 2);
        return;
    }
}

int
CSCESetGrid::XToEdgeOfCols(int x, int y)
{
    int i;

    i = internalXToCol_0(x);
    //i = CoordToRowOrCol(x, m_defaultColWidth, GetColMinimalAcceptableWidth(), m_colRights, m_numCols, TRUE);
    int iCol;
    int colLabelHeightD = m_colLabelHeight / 3;

    if (GetColWidth(i) > WXGRID_LABEL_EDGE_ZONE) {
        // We know that we are in column i,  test whether we are
        // close enough to right or left border, respectively.
        if (abs(GetColRight(i) - x) < WXGRID_LABEL_EDGE_ZONE) {
            iCol = i;
        } else if (i > 0 && x - GetColLeft(i) < WXGRID_LABEL_EDGE_ZONE) {
            iCol = i - 1;
            FindApprop(iCol);
        } else
            iCol = -1;
    } else {
        iCol = -1;
    }

    if (iCol == -1)
        return iCol;

    int xx, yy;

    CalcScrolledPosition(x, y, &xx, &yy);
    int iCol1 = iCol % m_nColsInOne;

    if (m_bCalibrated) {
        if (iCol1 == 0 && yy > 2 * colLabelHeightD || iCol1 == 1
            && yy > 2 * colLabelHeightD || iCol1 == 2 && yy > colLabelHeightD
            || iCol1 == 3)
            return iCol;
    } else {
        if (iCol1 == 0 && yy > m_colLabelHeight / 2 || iCol1 == 3)
            return iCol;
    }

    return -1;
}

int
CSCESetGrid::internalXToCol_0(int coord)
{
#ifndef BU_WXWIN_2_8
    int defaultDist = m_defaultColWidth;
    int minDist = GetColMinimalAcceptableWidth();
    const wxArrayInt & BorderArray = m_colRights;
    int nMax = m_numCols;
    bool clipToMinMax = TRUE;

    if (coord < 0)
        return clipToMinMax && (nMax > 0) ? 0 : -1;


    if (!defaultDist)
        defaultDist = 1;

    size_t i_max = coord / defaultDist, i_min = 0;

    if (BorderArray.IsEmpty()) {
        if ((int) i_max < nMax)
            return i_max;
        return clipToMinMax ? nMax - 1 : -1;
    }

    if (i_max >= BorderArray.GetCount())
        i_max = BorderArray.GetCount() - 1;
    else {
        if (coord >= BorderArray[i_max]) {
            i_min = i_max;
            i_max = coord / minDist;
        }
        if (i_max >= BorderArray.GetCount())
            i_max = BorderArray.GetCount() - 1;
    }
    if (coord >= BorderArray[i_max])
        return clipToMinMax ? (int) i_max : -1;
    if (coord < BorderArray[0])
        return 0;

    while (i_max - i_min > 0) {
        wxCHECK_MSG(BorderArray[i_min] <= coord && coord < BorderArray[i_max],
                    0, _T("wxGrid: internal error in CoordToRowOrCol"));

        int iCheckCol = i_max - 1;

        FindApprop(iCheckCol);

        if (coord >= BorderArray[iCheckCol])
            return i_max;
        else
            i_max--;
        int median = i_min + (i_max - i_min + 1) / 2;

        FindApprop(median);
        if (coord < BorderArray[median])
            i_max = median;
        else
            i_min = median;
    }
    return i_max;

#else

    int x = coord;
    bool clipToMinMax = TRUE;
    int iCheckCol=0;

    if (x < 0)
        return clipToMinMax && (m_numCols > 0) ? GetColAt( 0 ) : -1;

    if (!m_defaultColWidth)
        m_defaultColWidth = 1;

    int maxPos = x / m_defaultColWidth;
    int minPos = 0;

    if (m_colRights.IsEmpty())
    {
        if(maxPos < m_numCols)
            return GetColAt( maxPos );
        return clipToMinMax ? GetColAt( m_numCols - 1 ) : -1;
    }

    if ( maxPos >= m_numCols)
        maxPos = m_numCols - 1;
    else
    {
        if ( x >= m_colRights[GetColAt( maxPos )])
        {
            minPos = maxPos;
            if (m_minAcceptableColWidth)
                maxPos = x / m_minAcceptableColWidth;
            else
                maxPos =  m_numCols - 1;
        }
        if ( maxPos >= m_numCols)
            maxPos = m_numCols - 1;
    }

    //X is beyond the last column
    if ( x >= m_colRights[GetColAt( maxPos )])
        return clipToMinMax ? GetColAt( maxPos ) : -1;

    //X is before the first column
    if ( x < m_colRights[GetColAt( 0 )] )
        return GetColAt( 0 );

    //Perform a binary search
    while ( maxPos - minPos > 0 )
    {
        wxCHECK_MSG(m_colRights[GetColAt( minPos )] <= x && x < m_colRights[GetColAt( maxPos )],
                    0, _T("wxGrid: internal error in XToCol"));


        iCheckCol = GetColAt( maxPos - 1 );
        FindApprop(iCheckCol);

        if (x >=  m_colRights[iCheckCol])
            return GetColAt( maxPos );
        else
            maxPos--;

        int median = minPos + (maxPos - minPos + 1) / 2;

        iCheckCol = GetColAt( median);
        FindApprop(iCheckCol);

        if (x < m_colRights[iCheckCol])
            maxPos = median;
        else
            minPos = median;
    }

    iCheckCol = GetColAt( maxPos);
    FindApprop(iCheckCol);

    return iCheckCol;

#endif
}

void
CSCESetGrid::FindApprop(int &iCheckCol)
{
    if (iCheckCol == 0)
        return;

    for (unsigned int i = 0; i < m_iRemovedCols.Count(); ++i)
        if (iCheckCol == m_iRemovedCols[i]) {
            iCheckCol--;
            FindApprop(iCheckCol);
            break;
        }
}

void
CSCESetGrid::SetCalibr(bool bCalib)
{
    DisableCellEditControl();
    m_bCalibrated = bCalib;
    m_iRemovedCols.Clear();

    int iCur = 0;

    if (m_bCalibrated) {
        for (int i = 0; i < 4; ++i) {
            iCur = i * m_nColsInOne;
            SetColumnWidth(iCur + 1, m_colsSize[iCur + 1]);
            SetColumnWidth(iCur + 2, m_colsSize[iCur + 2]);

            SetColMinimalWidth(iCur + 1,WXGRID_MIN_COL_WIDTH);
            SetColMinimalWidth(iCur + 2,WXGRID_MIN_COL_WIDTH);
            m_iRemovedCols.Add(iCur);
            m_colsSize[iCur] = GetColumnWidth(iCur);
            SetColumnWidth(iCur, 0);
        }
    } else {
        for (int i = 0; i < 4; ++i) {
            iCur = i * m_nColsInOne;
            SetColumnWidth(iCur, m_colsSize[iCur]);

            SetColMinimalWidth(iCur,WXGRID_MIN_COL_WIDTH);
            m_iRemovedCols.Add(iCur + 1);
            m_colsSize[iCur+1] = GetColumnWidth(iCur+1);
            SetColumnWidth(iCur + 1, 0);
            
            m_iRemovedCols.Add(iCur + 2);
            m_colsSize[iCur+2] = GetColumnWidth(iCur+2);
            SetColumnWidth(iCur + 2, 0);
        }
    }

    SetColMinimalWidth(iCur + 3,WXGRID_MIN_COL_WIDTH);
    Refresh();
}


void
CSCESetGrid::DrawTextRectangle_0(wxDC & dc,
                                 const wxString & value,
                                 const wxRect & rect,
                                 int horizAlign, int vertAlign)
{
    if (rect.width > 0)
        DrawTextRectangle(dc, value, rect, horizAlign, vertAlign);
}

/////////////////////////////////////////////////////////////////////////////////////
//                            CSCESetGridTable
// 
///////////////////////////////////////////////////////////////////////////////////

#include <wx/arrimpl.cpp>


wxString
CSCESetGridTable::gridColLabelAll[] =
    { "E", "TSet", "FSet", "Raw", "Calibrated", "Drive_0", "Drive_1" };
wxString
CSCESetGridTable::gridColLabel[] = { "Raw", "Drive_0", "Drive_1", "FSet" };
unsigned int
CSCESetGridTable::gridColWidths[] =
    { 24, 12, 12, 8, 24, 12, 12, 8, 24, 12, 12, 8, 24, 12, 12, 8 };

wxString
    CSCESetGridTable::m_arrFormats[FORMATS] = {
    "Disabled",

    // Drive Formats 
    "DL", "DH", "DADDR_M", "DADDR_N", "DDG_M", "DDG_N", "DDG_O",
    "DDG_P", "DLV_M", "DLV_N", "DLV_O", "DLV_P", "DSRC1", "DSRC2",
    "DZ", "DDF", "DVHH", "DLV_N_PRE_Z", "DLV_N__PRE_Z", "DDG_M_",
    "DDG_N_", "DDG_O_", "DDG_P_", "DLV_M_", "DLV_N_", "DLV_O_",
    "DLV_P_", "DSRC1_", "DSRC2_", "LVM_HIZ",

    // Compare Formats 
    "EL", "EH", "EADDR_M", "EADDR_N", "EDG_M", "EDG_N", "EDG_O",
    "EDG_P", "ELV_M", "ELV_N", "ELV_O", "ELV_P", "ESRC1", "ESRC2",
    "OW", "DC", "EM", "EADDR_M_", "EADDR_N_", "EDG_M_", "EDG_N_",
    "EDG_O_", "EDG_P_", "ELV_M_", "ELV_N_", "ELV_O_", "ELV_P_",
    "ESRC1_", "ESRC2_", "ELVN_MLO", "EDMDUT", "MASK_M", "MASK_N",
    "EV"
};


CSCESetGridTable::CSCESetGridTable(CSCESetGrid * pGrid, ChanRangeList * pChanRangeList):
CSCRBitGridTable(pChanRangeList->size(), sizeof(gridColWidths) / sizeof(int),
                 gridColWidths), m_pGrid(pGrid)
{
    m_arrChnlGrps = new unsigned int[m_uiRows][2];

    ChanRangeList::const_iterator i;
    int k = 0;

    for (i = pChanRangeList->begin(); i != pChanRangeList->end(); ++i) {
        m_arrChnlGrps[k][0] = i->m_iFrom;
        m_arrChnlGrps[k++][1] = i->m_iTo;
    }
}

CSCESetGridTable::~CSCESetGridTable()
{
    delete[]m_arrChnlGrps;
}

wxString
CSCESetGridTable::GetValue(int row, int col)
{
// if(row == int( m_uiRows - 1 ))//bs
//    return "";

    unsigned int iValue = GetValueAsLong(row, col);

    switch (col % m_nColsInOneCol) {
     case 0:
         return CSCBuCommon::IntToTime(iValue);
     case 1:
         return CSCBuCommon::IntToTime(iValue + GetValueAsLong(row, col - 1));
     case 2:
         return CSCBuCommon::IntToTime(iValue + GetValueAsLong(row, col - 2));
     case 3:
         return iValue & 0x40 ? m_arrFormats[0] : m_arrFormats[(iValue & 0x3f)
                                                               + 1];
    }
    assert(false);
    return "";
}

void
CSCESetGridTable::SetValue(int row, int col, const wxString & value)
{
    assert(false);
}

bool
CSCESetGridTable::CanGetValueAs(int WXUNUSED(row), int col,
                                const wxString & typeName)
{
    return col % m_nColsInOneCol == 3 ?
        typeName == wxGRID_VALUE_CHOICE : typeName == wxGRID_VALUE_NUMBER;
}

bool
CSCESetGridTable::CanSetValueAs(int row, int col, const wxString & typeName)
{
    return CanGetValueAs(row, col, typeName);
}

wxString
CSCESetGridTable::GetColLabelValue(int col)
{
    return gridColLabel[col % m_nColsInOneCol];
}

wxString
CSCESetGridTable::GetRowLabelValue(int row)
{
// if (row == int( m_uiRows - 1 ) )//bs
//    return "";

    return m_arrChnlGrps[row][0] == m_arrChnlGrps[row][1] ?
        wxString::Format("%d", m_arrChnlGrps[row][0]) :
        wxString::Format("(%d..%d)", m_arrChnlGrps[row][0],
                         m_arrChnlGrps[row][1]);
}

wxString
CSCESetGridTable::GetTypeName(int row, int col)
{
// if( row == int( m_uiRows - 1 ) )//bs
//    return wxGRID_VALUE_STRING;

    if (col % m_nColsInOneCol < 3)
        return wxGRID_VALUE_NUMBER;
    else
        //return wxString::Format("%s:%s", wxGRID_VALUE_CHOICE, m_sChoices);            
        return wxGRID_VALUE_CHOICE;

    wxFAIL_MSG(_T("unknown column"));

    return wxEmptyString;
}


///===============================================================================
//      CSCESetGridTSetEditor          
//===============================================================================

void
CSCESetGridTSetEditor::Create(wxWindow * parent,
                              wxWindowID id, wxEvtHandler * evtHandler)
{
    if (HasRange()) {
        // create a spin ctrl
        m_control = new wxSpinCtrl(parent, -1, wxEmptyString,
                                   wxDefaultPosition, wxDefaultSize,
                                   wxSP_ARROW_KEYS, m_min, m_max);

        wxGridCellEditor::Create(parent, id, evtHandler);
    } else {
        // just a text control
        wxGridCellTextEditor::Create(parent, id, evtHandler);

#if wxUSE_VALIDATORS
        Text()->SetValidator(wxTextValidator(wxFILTER_ASCII));
#endif // wxUSE_VALIDATORS
    }
}

void
CSCESetGridTSetEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    wxGridTableBase *table = grid->GetTable();

    m_strOldValue = table->GetValue(row, col);

    if (table->CanGetValueAs(row, col, wxGRID_VALUE_NUMBER)) {
        m_valueOld = table->GetValueAsLong(row, col);
    } else {
        //m_valueOld = 0;
        //wxString sValue = table->GetValue(row, col);
        //if (! sValue.ToLong(&m_valueOld) && ! sValue.IsEmpty())
        {
            wxFAIL_MSG(_T("this cell doesn't have numeric value"));
            return;
        }
    }

    if (HasRange()) {
        Spin()->SetValue((int) m_valueOld);
        Spin()->SetFocus();
    } else {
        DoBeginEdit(GetString());
    }
}


bool
CSCESetGridTSetEditor::EndEdit(int row, int col, wxGrid * grid)
{
    bool changed;
    long value = 0;
    wxString text;

    if (HasRange()) {
        value = Spin()->GetValue();
        changed = value != m_valueOld;
        if (changed)
            text = wxString::Format(wxT("%ld"), value);
    } else {
        text = Text()->GetValue();
        //bool bValid=false;
        //unsigned int uiData=(unsigned int) -1;

        char *strUnit;
        double dTime, dUnit;

        if (!CSCBuCommon::StrToTime(text.c_str(), dTime, dUnit, strUnit)) {
            GridMessageBox(grid,
                           wxString::Format(wxT("'%s' : invalid value"),
                                            text.c_str()));
            Text()->SetValue(m_strOldValue);
            return false;
        }

        value = CSCBuCommon::RealToTimeReg(dTime * dUnit);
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

wxString
CSCESetGridTSetEditor::GetString() const
{
    return m_strOldValue;
}

//===============================================================================
//      CSCESetGridTSetRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
    CSCESetGridTSetRenderer::GetString(wxGrid & grid, int row, int col)
#else
    CSCESetGridTSetRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}


///===============================================================================
//      CSCESetGridFSetEditor          
//===============================================================================

CSCESetGridFSetEditor::CSCESetGridFSetEditor(CSCESetGridTable * pGridTable):
wxGridCellChoiceEditor(FORMATS, CSCESetGridTable::m_arrFormats),
m_pGridTable(pGridTable)
{
};


void
CSCESetGridFSetEditor::BeginEdit(int row, int col, wxGrid * grid)
{
#ifndef BU_WXWIN_2_8

    wxASSERT_MSG(m_control,
                 wxT("The wxGridCellEditor must be Created first!"));

    m_uiOldValue = grid->GetTable()->GetValueAsLong(row, col);
    m_iOldPos = m_uiOldValue & 0x40 ? 0 : (m_uiOldValue & 0x3f) + 1;

    Combo()->SetSelection(m_iOldPos);

    Combo()->SetInsertionPointEnd();
    Combo()->SetFocus();

#else

    wxASSERT_MSG(m_control,
                 wxT("The wxGridCellEditor must be created first!"));

    wxGridCellEditorEvtHandler* evtHandler = NULL;
    if (m_control)
        evtHandler = wxDynamicCast(m_control->GetEventHandler(), wxGridCellEditorEvtHandler);

    // Don't immediately end if we get a kill focus event within BeginEdit
    if (evtHandler)
        evtHandler->SetInSetFocus(true);

    m_uiOldValue = grid->GetTable()->GetValueAsLong(row, col);
    m_iOldPos = m_uiOldValue & 0x40 ? 0 : (m_uiOldValue & 0x3f) + 1;

    Combo()->SetSelection(m_iOldPos);
    Combo()->SetInsertionPointEnd();
    Combo()->SetFocus();

    if (evtHandler)
    {
        // When dropping down the menu, a kill focus event
        // happens after this point, so we can't reset the flag yet.
#if !defined(__WXGTK20__)
        evtHandler->SetInSetFocus(false);
#endif
    }

#endif
}


bool
CSCESetGridFSetEditor::EndEdit(int row, int col, wxGrid * grid)
{
    wxString value = Combo()->GetValue();
    int pos = Combo()->GetSelection();

    bool changed = pos != m_iOldPos;

    if (changed) {
        grid->GetTable()->SetValueAsLong(row, col,
                                         pos ? (pos -
                                                1) : (m_uiOldValue | 0x40));
        m_iOldPos = pos;
    }

    return changed;
}

wxString
CSCESetGridFSetEditor::GetString() const
{
    return m_strOldValue;
}

//===============================================================================
//      CSCESetGridFSetRenderer          
//===============================================================================
wxString
#ifndef BU_WXWIN_2_8
    CSCESetGridFSetRenderer::GetString(wxGrid & grid, int row, int col)
#else
    CSCESetGridFSetRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}
