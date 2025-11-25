//===============================================================================
//      CSCTgHistoryRamView          
//===============================================================================

#include <wx/spinctrl.h>
#include <wx/textctrl.h>
#include <wx/valtext.h>
#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "TgHistoryRam.h"

using namespace std;
using namespace ngrid;

#include "TgHistoryRamView.h"
#include "TgHistoryRamDoc.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "GridHorizontalHeader.h"
#include <wx/string.h>


IMPLEMENT_DYNAMIC_CLASS(CSCTgHistoryRamView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCTgHistoryRamView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCTgHistoryRamView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCTgHistoryRamView::CSCTgHistoryRamView():
CSCInteractView()
{
}

CSCTgHistoryRamView::~CSCTgHistoryRamView()
{

}

void
CSCTgHistoryRamView::CreateView()
{
    m_pGrid =
        new CSCTgHistoryRamGrid(m_pChildFrame, -1, wxPoint(0, 0),
                                wxSize(50, 50));

    int iAddrBeg, iAddrEnd;
    CSCTgHistoryRamDoc *pDoc = ((CSCTgHistoryRamDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    unsigned int widths[] = { 1, 1, 2, 1, 1, 2, 1, 1,
        1, 1, 2, 1, 1, 2, 1, 1,
        1, 1, 2, 1, 1, 2, 1, 1,
        1, 1, 2, 1, 1, 2, 1, 1
    };
    int iCols = sizeof(widths) / sizeof(unsigned int);  //8*4;  

    CSCTgHistoryRamGridTable *table =
        new CSCTgHistoryRamGridTable((CSCTgHistoryRamGrid *) m_pGrid,
                                     iAddrBeg, iAddrEnd, eAddrRadix, iCols,
                                     widths);


    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCTgHistoryRamGridCellRenderer(table),
                              new CSCTgHistoryRamGridCellEditor(table));

    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

    SetAttributes();

    ((CSCTgHistoryRamGrid *) m_pGrid)->SetColWidths();

/////////////////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();
	
	int i;
	for(i=0; i < 4; i++)
	{
		CSCGridColumnLabelItem *pItem1 = pHorizHeader->AppendItem("TG " + wxString((char)('A'+i)));

			pItem1->SetChildsHeightFactor(3./4);

			CSCGridColumnLabelItem *pItem2;

			pItem2 = pItem1->AppendItem("Data");
	
				pItem2->SetChildsHeightFactor(2./3);

				CSCGridColumnLabelItem *pItem3;

				pItem3 = pItem2->AppendItem("Expect");

				pItem3->SetChildsHeightFactor(1./2);

					pItem3->AppendItem("Hi");
					pItem3->AppendItem("Lo");
					pItem3->AppendItem("Comb");


				pItem3 = pItem2->AppendItem("Observed");
				
				pItem3->SetChildsHeightFactor(1./2);

					pItem3->AppendItem("Hi");
					pItem3->AppendItem("Lo");
					pItem3->AppendItem("Comb");


			pItem1->AppendItem("Fail");
			pItem1->AppendItem("Strobe");
	}

	pHorizHeader->Init();
}

void
CSCTgHistoryRamView::SetAttributes()
{
    wxGridCellAttr *attrY = new wxGridCellAttr;

    attrY->SetBackgroundColour(wxColour(0xFF, 0xFF, 0x99));
    attrY->SetAlignment(wxALIGN_CENTER, wxALIGN_CENTER);

    wxGridCellAttr *attrG = new wxGridCellAttr;

    attrG->SetBackgroundColour(wxColour(0x99, 0xff, 0x99));
    attrG->SetAlignment(wxALIGN_CENTER, wxALIGN_CENTER);


    for (int i = 0; i < 4; i++) {
        int j = i * 8;

        m_pGrid->SetColAttr(j++, attrY);
        attrY->IncRef();
        m_pGrid->SetColAttr(j++, attrY);
        attrY->IncRef();
        j++;

        m_pGrid->SetColAttr(j++, attrG);
        attrG->IncRef();
        m_pGrid->SetColAttr(j++, attrG);
        attrG->IncRef();
    }

    attrY->DecRef();
    attrG->DecRef();

    wxGridCellAttr *attrCombY = attrY->Clone();

    attrCombY->SetReadOnly();
    wxGridCellAttr *attrCombG = attrG->Clone();

    attrCombG->SetReadOnly();


    for (int iEdge = 0; iEdge < 4; iEdge++) {
        m_pGrid->SetColAttr((iEdge << 3) + 2, attrCombY);
        attrCombY->IncRef();
        m_pGrid->SetColAttr((iEdge << 3) + 5, attrCombG);
        attrCombG->IncRef();
    }
    attrCombY->DecRef();
    attrCombG->DecRef();
}

void
CSCTgHistoryRamView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

#if 1
    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCTgHistoryRam *) ((CSCTgHistoryRamDoc *) GetDocument())->
     GetMemory())->WriteMem(iRow, iCol);
    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
#endif
}

void
CSCTgHistoryRamView::AddrRadixChange(wxString strAddrRadix)
{
    CSCBitGridTable *pTable = (CSCBitGridTable *) (GetGrid()->GetTable());      // CSCTgHistoryRamGridTable

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}

//===============================================================================
//      CSCTgHistoryRamGrid          
//===============================================================================
wxString
CSCTgHistoryRamGrid::gridColLabel[] =
    { "Hi", "Lo", "Comb", "Hi", "Lo", "Comb", "Fail", "Strobe" };

CSCTgHistoryRamGrid::CSCTgHistoryRamGrid(wxWindow * parent, wxWindowID id,
                                         const wxPoint & pos,
                                         const wxSize & size, long style,
                                         const wxString & name):
CSCComboGrid(parent, id, pos, size, style, name)
{
    SetDefaultCellBackgroundColour(wxColour(0x99, 0xFF, 0xFF));
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetDefaultCellAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    SetRowLabelSize(100);
    SetColLabelSize(80);

    EnableDragRowSize(false);
    m_nColsInOne = 8;

};

void
CSCTgHistoryRamGrid::SetColWidths()
{
    wxClientDC dc((wxWindow *) m_colLabelWin);
    long length;
    long height;
    long descent;
    wxString str;
    long l;                     //, sum=0;

    unsigned int pWidths[] = {
        1, 1, 7, 1, 1, 7, 1, 1,
        1, 1, 7, 1, 1, 7, 1, 1,
        1, 1, 7, 1, 1, 7, 1, 1,
        1, 1, 7, 1, 1, 7, 1, 1
    };
    for (int i = 0; i < 4 * 8; ++i) {
        str = GetColLabelValue(i);
        dc.GetTextExtent(str, &length, &height, &descent);
        l = pWidths[i] * 7;

        SetColumnWidth(i, (length > l ? length : l) + 10);
    }
}

void
CSCTgHistoryRamGrid::OnTgChannelChange(wxCommandEvent & event)
{
    if (GetCurrChnl() != event.GetInt()) {
        SetCurrChnl(event.GetInt());
        CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();

        CSCInteractDoc *pDoc =
            (CSCInteractDoc *) ((CSCDocMDIChildFrame *) GetParent())->
            GetDocument();
        CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

        pMainFrame->EnableDebug(false);
        ((CSCTgHistoryRam *) pDoc->GetMemory())->HwToTable();
        pMainFrame->EnableDebug(true);
        ForceRefresh();
    }
}

////////////////////////////////////////////////////////////////////////////////
//      CSCTgHistoryRamGridTable          
//        
int
    CSCTgHistoryRamGridTable::m_iEdgeCols = 8;  //Edge columns 
int
    CSCTgHistoryRamGridTable::m_iFailColOffset = 6;
int
    CSCTgHistoryRamGridTable::m_iStrobColOffset = 7;

CSCTgHistoryRamGridTable::CSCTgHistoryRamGridTable(CSCTgHistoryRamGrid *
                                                   pGrid, int iFrom, int iTo,
                                                   CSCBuCommon::
                                                   EDataRadix eAddrRadix,
                                                   int iCols,
                                                   unsigned int *pColWidths):
CSCRBitGridTable(iTo - iFrom + 1, iCols, pColWidths),
m_iFrom(iFrom),
m_iTo(iTo),
m_pGrid(pGrid)
{
    SetAddrRadix(eAddrRadix);
};

wxString
CSCTgHistoryRamGridTable::GetRowLabelValue(int row)
{
    //wxAssert(row<iTo);
    //return wxString::Format("0x%X", m_iFrom+row);  
    return CSCBuCommon::Uint2Str(row + m_iFrom, m_eAddrRadix);
}

wxString
CSCTgHistoryRamGridTable::GetColLabelValue(int col)
{
    return m_pGrid->GetGridColLabel(col);       //gridColLabel[col];           
}

wxString
CSCTgHistoryRamGridTable::GetValue(int row, int col)
{
    static const char *arrComb[4] = { "Low", "Midband", "Valid", "Hi" };

    int iEdgeCol = col % 8;

    if (iEdgeCol == 2 || iEdgeCol == 5) {
        long iValue =
            (GetValueAsLong(row, col - 2) << 1) | GetValueAsLong(row,
                                                                 col - 1);
        return arrComb[iValue];
    } else
        return GetValueAsLong(row, col) ? "*" : "";
}

//===============================================================================
//      CSCTgHistoryRamGridCellEditor          
//===============================================================================

void
CSCTgHistoryRamGridCellEditor::Create(wxWindow * parent,
                                      wxWindowID id,
                                      wxEvtHandler * evtHandler)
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
        //     Text()->SetValidator(wxTextValidator(wxFILTER_ALPHANUMERIC));
#endif // wxUSE_VALIDATORS
    }
}

void
CSCTgHistoryRamGridCellEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    CSCTgHistoryRamGridTable *table =
        (CSCTgHistoryRamGridTable *) grid->GetTable();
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

    DoBeginEdit(GetString());
}


bool
CSCTgHistoryRamGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
{
    bool changed;
    long value = 0;
    wxString text;

    text = Text()->GetValue();
    //long uiData = ~0L;


    if (text == "*")
        value = 1;
    else if (text == "")
        value = 0;
    else {
        GridMessageBox(grid,
                       wxString::Format(wxT("'%s' : invalid value"),
                                        text.c_str()));
        return false;
    }

    changed = value != m_valueOld;      //bs

    if (changed) {
        if (grid->GetTable()->CanSetValueAs(row, col, wxGRID_VALUE_NUMBER))
            ((CSCTgHistoryRamGridTable *) grid->GetTable())->
                SetValueAsLong(row, col, value);
        else
            grid->GetTable()->SetValue(row, col, text);
    }

    return changed;
}

wxString
CSCTgHistoryRamGridCellEditor::GetString() const
{
    return m_strOldValue;
}

//===============================================================================
//      CSCTgHistoryRamGridCellRenderer          
//===============================================================================

void
CSCTgHistoryRamGridCellRenderer::Draw(wxGrid & grid,
                                      wxGridCellAttr & attr,
                                      wxDC & dc,
                                      const wxRect & rectCell,
                                      int row, int col, bool isSelected)
{
    wxGridCellRenderer::Draw(grid, attr, dc, rectCell, row, col, isSelected);

    SetTextColoursAndFont(grid, attr, dc, isSelected);

    // draw the text right aligned by default
    int hAlign, vAlign;

    attr.GetAlignment(&hAlign, &vAlign);
    // hAlign = wxALIGN_RIGHT; //cAA.1.10.04

    wxRect rect = rectCell;

    rect.Inflate(-1);

    grid.DrawTextRectangle(dc, GetString(grid, row, col), rect, hAlign,
                           vAlign);
}

wxString
#ifndef BU_WXWIN_2_8
    CSCTgHistoryRamGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
    CSCTgHistoryRamGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}
