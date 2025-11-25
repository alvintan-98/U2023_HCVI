//===============================================================================
//      CSCHistoryRamView          
//===============================================================================

#include <wx/spinctrl.h>
#include <wx/textctrl.h>
#include <wx/valtext.h>
#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "HistoryRam.h"

using namespace std;
using namespace ngrid;

#include "HistoryRamView.h"
#include "HistoryRamDoc.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include <wx/log.h>
#include "GridHorizontalHeader.h"
#include <wx/string.h>


IMPLEMENT_DYNAMIC_CLASS(CSCHistoryRamView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCHistoryRamView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCHistoryRamView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCHistoryRamView::CSCHistoryRamView():
CSCInteractView()
{
}

CSCHistoryRamView::~CSCHistoryRamView()
{

}

void
CSCHistoryRamView::CreateView()
{
    m_pGrid =
        new CSCHistoryRamGrid(m_pChildFrame, -1, wxPoint(0, 0),
                              wxSize(50, 50));

    int iAddrBeg, iAddrEnd;
    CSCHistoryRamDoc *pDoc = ((CSCHistoryRamDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    wxString strAddrRadix = pDoc->GetAddrRadix();

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    wxArrayString arChannels;

    GetChannels(arChannels);

    int iChannCount = arChannels.GetCount();


    ((CSCHistoryRamGrid *) m_pGrid)->SetChannelCount(iChannCount);

    unsigned int widths[] =
        { 11, 1, 1, 8 * 4, 8 * 4, 8 * 4, 8 * 4, 8 * 4, 8 * 4, 4 * 4, 4 * 4,
2 * 4, 2 * 4, 8 * 4, 8 * 4, 4 * 4, 4 * 4, 2 * 4, 4 * 4, 4 * 4, 2 * 4, 9 * 4, 9 * 4,
1 * 4 };
    int iCols = Stack_Addr + 1 + iChannCount;
    unsigned int *pColWidths = new unsigned int[iCols];
    int i = 0;

    for (; i <= Stack_Addr; i++)
        pColWidths[i] = widths[i];

    for (; i < iCols;)
        pColWidths[i++] = 1;

    CSCHistoryRamGridTable *table =
        new CSCHistoryRamGridTable((CSCHistoryRamGrid *) m_pGrid,
                                   iAddrBeg, iAddrEnd, eAddrRadix, iCols,
                                   arChannels, pColWidths);

    delete [] pColWidths;

    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCHistoryRamGridCellRenderer(table),
                              new CSCHistoryRamGridCellEditor(table));

    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

    SetAttributes();

    ((CSCHistoryRamGrid *) m_pGrid)->SetColWidths();

/////////////////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();

	pHorizHeader->AppendItem("uRAM");
	pHorizHeader->AppendItem("A");
	pHorizHeader->AppendItem("T");

	CSCGridColumnLabelItem *pItem = pHorizHeader->AppendItem("Counters");
	
		pItem->SetChildsHeightFactor(2./3);
		
		pItem->AppendItem("Cycle");

		CSCGridColumnLabelItem *pItem1 = pItem->AppendItem("Loop");

			pItem1->SetChildsHeightFactor(1./2);
		
			pItem1->AppendItem("0");
			pItem1->AppendItem("1");
			pItem1->AppendItem("2");
			pItem1->AppendItem("3");

		pItem->AppendItem("Repeat");
		pItem->AppendItem("Match");
		pItem->AppendItem("Refresh");

	
	pItem = pHorizHeader->AppendItem("Multi-DUT");
		
		pItem->SetChildsHeightFactor(1./2);

		pItem->AppendItem("Fail\nReg");
		pItem->AppendItem("DDUT\nReg");

	pItem = pHorizHeader->AppendItem("LVM");
		
		pItem->SetChildsHeightFactor(1./2);

		pItem->AppendItem("Addr");
		pItem->AppendItem("Cycle");

	pItem = pHorizHeader->AppendItem("Address");
		
		pItem->SetChildsHeightFactor(2./3);

		pItem1 = pItem->AppendItem("One");
			
			pItem1->SetChildsHeightFactor(1./2);
		
			pItem1->AppendItem("x");
			pItem1->AppendItem("y");
			pItem1->AppendItem("z");

		pItem1 = pItem->AppendItem("Two");

			pItem1->SetChildsHeightFactor(1./2);
		
			pItem1->AppendItem("x");
			pItem1->AppendItem("y");
			pItem1->AppendItem("z");

	pItem = pHorizHeader->AppendItem("DATA");

		pItem->SetChildsHeightFactor(0.5);

		pItem->AppendItem("1");
			
		pItem->AppendItem("2");

	pHorizHeader->AppendItem("Stack\nAddr");

    pItem = pHorizHeader->AppendItem("Per Channel Fail Status");

		pItem->SetChildsHeightFactor(1./2);
	
		for(i=0; i < iChannCount; i++)
		{
			pItem->AppendItem(arChannels[i]);
		}

	pHorizHeader->Init();
	
//	pHorizHeader->dump();
}

void
CSCHistoryRamView::AddrRadixChange(wxString strAddrRadix)
{
    CSCBitGridTable *pTable = (CSCBitGridTable *) (GetGrid()->GetTable());      // CSCHistoryRamGridTable

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}

void
CSCHistoryRamView::SetAttributes()
{
    wxGridCellAttr *attr1 = new wxGridCellAttr;

    attr1->SetBackgroundColour(wxColour(0xFF, 0xFF, 0x99));
    attr1->SetAlignment(wxALIGN_RIGHT, wxALIGN_CENTER);
    m_pGrid->SetColAttr(uRAM, attr1);
    m_pGrid->SetColAttr(C_Cycle, attr1);
    attr1->IncRef();
    m_pGrid->SetColAttr(Match, attr1);
    attr1->IncRef();
    m_pGrid->SetColAttr(C_Refresh, attr1);
    attr1->IncRef();
    m_pGrid->SetColAttr(x_1, attr1);
    attr1->IncRef();
    m_pGrid->SetColAttr(y_1, attr1);
    attr1->IncRef();
    m_pGrid->SetColAttr(z_1, attr1);
    attr1->IncRef();
    m_pGrid->SetColAttr(Stack_Addr, attr1);
    attr1->IncRef();


    wxGridCellAttr *attr2;

    attr2 = new wxGridCellAttr;
    attr2->SetBackgroundColour(wxColour(0x99, 0xff, 0x99));
    attr2->SetAlignment(wxALIGN_RIGHT, wxALIGN_CENTER);
    // m_pGrid->SetColAttr(A,attr2);
    m_pGrid->SetColAttr(L_0, attr2);
    // attr2->IncRef();
    m_pGrid->SetColAttr(L_1, attr2);
    attr2->IncRef();
    m_pGrid->SetColAttr(L_2, attr2);
    attr2->IncRef();
    m_pGrid->SetColAttr(L_3, attr2);
    attr2->IncRef();
    m_pGrid->SetColAttr(Fail_Reg, attr2);
    attr2->IncRef();
    m_pGrid->SetColAttr(DDUT_Reg, attr2);
    attr2->IncRef();
    m_pGrid->SetColAttr(x_2, attr2);
    attr2->IncRef();
    m_pGrid->SetColAttr(y_2, attr2);
    attr2->IncRef();
    m_pGrid->SetColAttr(z_2, attr2);
    attr2->IncRef();

    wxGridCellAttr *attrRight;

    attrRight = new wxGridCellAttr;
    attrRight->SetAlignment(wxALIGN_RIGHT, wxALIGN_CENTER);
    m_pGrid->SetColAttr(Repeat, attrRight);
    m_pGrid->SetColAttr(Addr, attrRight);
    attrRight->IncRef();
    m_pGrid->SetColAttr(LVM_Cycle, attrRight);
    attrRight->IncRef();
    m_pGrid->SetColAttr(D_1, attrRight);
    attrRight->IncRef();
    m_pGrid->SetColAttr(D_2, attrRight);
    attrRight->IncRef();


    wxGridCellAttr *attrA;

    attrA = new wxGridCellAttr;
    attrA->SetBackgroundColour(wxColour(0x99, 0xff, 0x99));
    m_pGrid->SetColAttr(A, attrA);
}

void
CSCHistoryRamView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

#if 1
    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCHistoryRam *) ((CSCHistoryRamDoc *) GetDocument())->GetMemory())->
        WriteMem(iRow, iCol);
    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
#endif
}

//===============================================================================
//      CSCHistoryRamGrid          
//===============================================================================

CSCHistoryRamGrid::CSCHistoryRamGrid(wxWindow * parent, wxWindowID id,
                                     const wxPoint & pos, const wxSize & size,
                                     long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    SetDefaultCellBackgroundColour(wxColour(0x99, 0xFF, 0xFF));
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetDefaultCellAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    SetRowLabelSize(100);
    SetColLabelSize(70);
    EnableDragRowSize(false);

    SetCornerLabel("History\nRAM\nAddress");

    wxFont font = GetLabelFont();

    font.SetWeight(wxNORMAL);
    //SetLabelFont(font);
};

void
CSCHistoryRamGrid::SetColWidths()
{

    wxClientDC dc((wxWindow *) m_colLabelWin);
    long length;
    long height;
    long descent;
    wxString str;
    long l, l1, sum = 0;

    unsigned int pWidths[] =
        { 4, 1, 1, 10, 10, 10, 10, 10, 10, 6, 6, 4, 4, 10, 10, 6, 6, 4, 6, 6,
4, 11, 11, 3 };
    int i;

    for (i = 0; i <= Stack_Addr; ++i) {
        str = GetColLabelValue(i);
        dc.GetTextExtent(str, &length, &height, &descent);
        l = pWidths[i] * 7;

        SetColumnWidth(i, (length > l ? length : l) + 10);
    }

    int size = Stack_Addr + 1 + m_iChnlCount;

    l = 5;
    for (; i < size; ++i) {
        str = GetColLabelValue(i);
        dc.GetTextExtent(str, &length, &height, &descent);
        l1 = (length > l ? length : l) + 10;
        sum += l1;
        SetColumnWidth(i, l1);
    }

    dc.GetTextExtent("Per Channel Fail Status", &length, &height, &descent);
    length += 10;
    if (sum < length) {
        l = (length - sum) / m_iChnlCount + 1;
        for (i = Stack_Addr + 1; i < size; ++i) {
            SetColumnWidth(i, l + GetColumnWidth(i));
        }
    }

}

void
CSCHistoryRamGrid::DrawRowLabel(wxDC & dc, int row)
{
    if (GetRowHeight(row) <= 0)
        return;

    int rowTop = GetRowTop(row), rowBottom = GetRowBottom(row) - 1;

    dc.SetPen(*wxBLACK_PEN);
    dc.DrawLine(m_rowLabelWidth - 1, rowTop, m_rowLabelWidth - 1, rowBottom);

    dc.DrawLine(0, rowBottom, m_rowLabelWidth - 1, rowBottom);

    dc.SetPen(*wxWHITE_PEN);
    dc.DrawLine(0, rowTop, 0, rowBottom);
    dc.DrawLine(0, rowTop, m_rowLabelWidth - 1, rowTop);

    dc.SetBackgroundMode(wxTRANSPARENT);
    dc.SetTextForeground(GetLabelTextColour());
    dc.SetFont(GetLabelFont());

    int hAlign, vAlign;

    GetRowLabelAlignment(&hAlign, &vAlign);

    wxRect rect;

    rect.SetX(2);
    rect.SetY(GetRowTop(row) + 2);
    rect.SetWidth(m_rowLabelWidth - 4);
    rect.SetHeight(GetRowHeight(row) - 4);

    if (row == (int) m_uiPgHstAdd)      //bs
    {
        wxColour green(223, 85, 88);
        wxBrush oldBrush = dc.GetBackground();
        wxPen oldPen = dc.GetPen();

        dc.SetPen(wxPen(green, 1, wxSOLID));
        dc.SetBrush(wxBrush(green, wxSOLID));
        dc.DrawRectangle(rect);
        dc.SetPen(oldPen);
        dc.SetBrush(oldBrush);

        wxColour oldCol = dc.GetTextForeground();

        dc.SetTextForeground(*wxWHITE);
        DrawTextRectangle(dc, GetRowLabelValue(row), rect, hAlign, vAlign);
        dc.SetTextForeground(oldCol);
    } else {
        DrawTextRectangle(dc, GetRowLabelValue(row), rect, hAlign, vAlign);
    }

}


////////////////////////////////////////////////////////////////////////////////
//      CSCHistoryRamGridTable          
//
wxString
    CSCHistoryRamGrid::gridColLabel[] =
    { "uRAM", "A", "T", "Cycle", "0", "1", "2", "3",
    "Repeat", "Match", "Refresh", "Fail\nReg", "DDUT\nReg", "Addr", "Cycle",
        "x", "y", "z", "x", "y", "z", "1", "2",
    "Stack\nAddr"
};


CSCHistoryRamGridTable::CSCHistoryRamGridTable(CSCHistoryRamGrid * pGrid, int iFrom, int iTo, CSCBuCommon::EDataRadix eAddrRadix, int iCols, const wxArrayString & arChannLabels, unsigned int *pColWidths):
m_iFrom(iFrom), m_iTo(iTo), m_pGrid(pGrid)
{
    SetAddrRadix(eAddrRadix);
    Init(iTo - iFrom + 1, iCols, pColWidths);   //  int n=sizeof(ULLONG)*8;
    m_arChannLabels = arChannLabels;
};

wxString
CSCHistoryRamGridTable::GetRowLabelValue(int row)
{
    return CSCBuCommon::Uint2Str(m_iFrom + row, m_eAddrRadix);
}

wxString
CSCHistoryRamGridTable::GetColLabelValue(int col)
{
    int iColInFirst = Stack_Addr;

    if (col <= iColInFirst)
        return m_pGrid->GetGridColLabel(col);   //gridColLabel[col];           
    else
        return m_arChannLabels[col - Stack_Addr - 1];
}


wxString
CSCHistoryRamGridTable::GetValue(int row, int col)
{
    ULLONG iValue = GetValueAsULLong(row, col);

    if (col == A || col == T || col > Stack_Addr)
        return iValue ? "*" : "";

#if defined(_MSC_VER)
#define FormatL(x, y) wxString::Format(#x "I64" #y , iValue)
#else
#define FormatL(x, y) wxString::Format(#x "L" #y , iValue)
#endif

    if (col > T && col <= Stack_Addr)
        return FormatL(0x%, X);

    return FormatL(%, d);
}

void
CSCHistoryRamGridTable::SetValue(int row, int col, const wxString & value)
{
    ULLONG iValue = 0;

    CSCBuCommon::Str2Ullong(iValue, value);

    SetValueAsULLong(row, col, iValue);
}

void
CSCHistoryRamGridTable::Init(unsigned int uiRows, unsigned int uiCols,
                             unsigned int *pColWidths, int iLongSize /*64 */ )
{
    m_uiRows = uiRows;
    m_uiCols = uiCols;
    m_iLongSize = iLongSize;
    m_puiColWidths = new unsigned int[uiCols];

    m_puiBefColInts = new unsigned int[uiCols];
    m_puiColOffsets = new unsigned int[uiCols];

    m_puiColMasks = new ULLONG[uiCols][2];

    m_puiColShs = new int[uiCols];

    unsigned int uiRowBitWidth = 0;
    unsigned int uiColWidth;
    unsigned int uiPrevSum = 0;
    unsigned int iIntOffset;
    int iBits;


    for (unsigned int i = 0; i < uiCols; ++i) {
        uiColWidth = pColWidths[i];
        m_puiColWidths[i] = uiColWidth;
        uiRowBitWidth += uiColWidth;

        iIntOffset = uiPrevSum % iLongSize;

        m_puiBefColInts[i] = uiPrevSum / iLongSize;
        m_puiColOffsets[i] = iIntOffset;

        iBits = iIntOffset + uiColWidth - iLongSize;
        m_puiColShs[i] = iBits;

        unsigned int j = 0;

        if (iBits <= 0) {
            ULLONG uiOne = ((ULLONG) 1 << (iLongSize - 1));     //0x80000000 00000000;
            ULLONG num = uiOne;

            for (j = 0; j < uiColWidth - 1; ++j) {
                uiOne >>= 1;
                num |= uiOne;
            }

            num = num >> iIntOffset;
            m_puiColMasks[i][0] = num;
        } else {
            unsigned int uiFirstP = iLongSize - iIntOffset;

            ULLONG uiOne = ((ULLONG) 1 << (iLongSize - 1));     //0x80000000 00000000;
            ULLONG num = uiOne;

            for (int k = 0; k < iBits - 1; ++k) {
                uiOne >>= 1;
                num |= uiOne;
            }

            m_puiColMasks[i][0] = num;

            num = 0x1;
            for (j = 0; j < uiFirstP - 1; ++j)
                num |= num << 1;

            m_puiColMasks[i][1] = num;
        }

        uiPrevSum = uiRowBitWidth;
    }


    m_uiRowIntWidth =
        uiRowBitWidth / iLongSize + !!(uiRowBitWidth % iLongSize);
    m_grdata = (unsigned int *) (new ULLONG[m_uiRows * m_uiRowIntWidth]);
}

void
CSCHistoryRamGridTable::Deletes()
{
    delete[]m_puiBefColInts;
    delete[]m_puiColOffsets;
    delete[]m_puiColMasks;
    delete[]m_puiColShs;
}

ULLONG
CSCHistoryRamGridTable::GetValueAsULLong(int row, int col)
{
    unsigned int uiBefColInts = m_puiBefColInts[col];

    unsigned int iInts = row * m_uiRowIntWidth + uiBefColInts;

    //unsigned int iIntOffset = m_puiColOffsets[col];

    ULLONG *pAddrData = (ULLONG *) m_grdata + iInts;

    //unsigned int uiColWidth = m_puiColWidths[col];

    int iBits = m_puiColShs[col];

    ULLONG num = 0;

    if (iBits <= 0) {
        num = m_puiColMasks[col][0];
        return (*pAddrData & num) >> (-1 * iBits);
    } else {
        ULLONG uiValue = 0;

        //ULLONG ul_1 = 1;
        num = m_puiColMasks[col][0];

        uiValue = (*(pAddrData + 1) & num);
        uiValue = uiValue >> (m_iLongSize - iBits);

        num = m_puiColMasks[col][1];
        uiValue |= (*pAddrData & num) << iBits;
        return uiValue;
    }
}

void
CSCHistoryRamGridTable::SetValueAsULLong(int row, int col, ULLONG value1)
{
    unsigned int uiBefColInts = m_puiBefColInts[col];

    unsigned int iInts = row * m_uiRowIntWidth + uiBefColInts;

    //unsigned int iIntOffset = m_puiColOffsets[col];

    ULLONG *pAddrData = (ULLONG *) m_grdata + iInts;

    //unsigned int uiColWidth = m_puiColWidths[col];
    ULLONG value = value1;

    int iBits = m_puiColShs[col];
    ULLONG num = 0, num1 = 0;

    if (iBits <= 0) {
        num1 = num = m_puiColMasks[col][0];
        num = ~num;

        *pAddrData = *pAddrData & num | (value << (-1 * iBits)) & num1;

    } else {
        //ULLONG ul_1 = 1;
        num = num1 = m_puiColMasks[col][0];
        num = ~num;
        *(pAddrData + 1) =
            (*(pAddrData + 1) & num) | (value << (m_iLongSize - iBits)) &
            num1;

        num = num1 = m_puiColMasks[col][1];
        num = ~num;

        *pAddrData = (*pAddrData & num) | (value >> iBits) & num1;

    }
}

//===============================================================================
//      CSCHistoryRamGridCellEditor          
//===============================================================================

void
CSCHistoryRamGridCellEditor::Create(wxWindow * parent,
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
        //     Text()->SetValidator(wxTextValidator(wxFILTER_ALPHANUMERIC));
#endif // wxUSE_VALIDATORS
    }
}

void
CSCHistoryRamGridCellEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    CSCHistoryRamGridTable *table =
        (CSCHistoryRamGridTable *) grid->GetTable();
    m_strOldValue = table->GetValue(row, col);

    if (table->CanGetValueAs(row, col, wxGRID_VALUE_NUMBER)) {
        m_valueOld = table->GetValueAsULLong(row, col);
    } else {
        //m_valueOld = 0;
        //wxString sValue = table->GetValue(row, col);
        //if (! sValue.ToLong(&m_valueOld) && ! sValue.IsEmpty())
        {
            wxFAIL_MSG(_T("this cell doesn't have numeric value"));
            return;
        }
    }

/*    if ( HasRange() )
    {
        Spin()->SetValue((int)m_valueOld);
        Spin()->SetFocus();
    }
    else
    {
*/
    DoBeginEdit(GetString());
//    }
}


bool
CSCHistoryRamGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
{
    bool changed;
    ULLONG value = 0;
    wxString text;

/*  
  if ( HasRange() )
  {
    value = Spin()->GetValue();
    changed = value != m_valueOld;
    if (changed)
      text = wxString::Format(wxT("%ld"), value);
  }
  else
  {
*/
    text = Text()->GetValue();
    ULLONG uiData = ~0L;

    if (col == A || col == T || col > Stack_Addr) {
        if (text == "*")
            uiData = 1;
        else if (text == "")
            uiData = 0;
        else {
            GridMessageBox(grid,
                           wxString::Format(wxT("'%s' : invalid value"),
                                            text.c_str()));
            return false;
        }
    } else if (!CSCBuCommon::Str2Ullong(uiData, text.c_str())) {
        GridMessageBox(grid,
                       wxString::Format(wxT("'%s' : invalid value"),
                                        text.c_str()));
        return false;
    }


    value = uiData;
    changed = value != m_valueOld;
//  }

    if (changed) {
        if (grid->GetTable()->CanSetValueAs(row, col, wxGRID_VALUE_NUMBER))
            ((CSCHistoryRamGridTable *) grid->GetTable())->
                SetValueAsULLong(row, col, value);
        else
            grid->GetTable()->SetValue(row, col, text);
    }

    return changed;
}

wxString
CSCHistoryRamGridCellEditor::GetString() const
{
    return m_strOldValue;
}

//===============================================================================
//      CSCHistoryRamGridCellRenderer          
//===============================================================================

void
CSCHistoryRamGridCellRenderer::Draw(wxGrid & grid,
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
    CSCHistoryRamGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
    CSCHistoryRamGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}
