//===============================================================================
//      CSCDpin96FailCounterView          
//===============================================================================

#include <wx/spinctrl.h>
#include <wx/textctrl.h>
#include <wx/valtext.h>
#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "Dpin96FailCounterMem.h"

using namespace std;
using namespace ngrid;

#include "Dpin96FailCounterView.h"
#include "Dpin96FailCounterDoc.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "GridHorizontalHeader.h"
#include <wx/string.h>


IMPLEMENT_DYNAMIC_CLASS(CSCDpin96FailCounterView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDpin96FailCounterView, CSCInteractView)    
EVT_GRID_CELL_CHANGE( CSCDpin96FailCounterView::OnCellValueChanged )
END_EVENT_TABLE()
/* *INDENT-ON* */


CSCDpin96FailCounterView::CSCDpin96FailCounterView():
CSCInteractView()
{
}

CSCDpin96FailCounterView::~CSCDpin96FailCounterView()
{
	
}

void
CSCDpin96FailCounterView::CreateView()
{
	CSCDpin96FailCounterDoc *pDoc = (CSCDpin96FailCounterDoc *) GetDocument();
    m_pGrid =
        new CSCDpin96FailCounterGrid(m_pChildFrame, -1, wxDefaultPosition,
		wxDefaultSize, wxWANTS_CHARS | wxVSCROLL);
	
    m_pGrid->SetDefaultCellBackgroundColour(wxColour(200, 220, 240));  
    
    m_pGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
	
    m_pGrid->SetGridLineColour(wxColour(0x0, 0x0, 0x0));
	
	CSCDpin96FailCounterGridTable *table =
        new CSCDpin96FailCounterGridTable(m_pMainFrame->GetReadDataRadix(),
		pDoc->GetChanRangeList());
	
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
		new CSCDpin96FailCounterGridCellRenderer(table),
		new CSCDpin96FailCounterGridCellEditor(table));
	
    m_pGrid->SetTable(table, TRUE);
	
    m_pGrid->SetMargins(0, 0);
	
	SetAttributes();
/////////////////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();

	CSCGridColumnLabelItem *pItem = pHorizHeader->AppendItem("Fail Counter");
	
		pItem->SetChildsHeightFactor(2./3);
		
		CSCGridColumnLabelItem *pItem1 = pItem->AppendItem("A");
			
			pItem1->SetChildsHeightFactor(1./2);
		
			pItem1->AppendItem("overflow");
			pItem1->AppendItem("value");

		pItem1 = pItem->AppendItem("B");

			pItem1->SetChildsHeightFactor(1./2);
		
			pItem1->AppendItem("overflow");
			pItem1->AppendItem("value");

	pHorizHeader->Init();

	//	pHorizHeader->dump();
}

void
CSCDpin96FailCounterView::OnCellValueChanged(wxGridEvent & event)
{
	int iRow = event.GetRow();
    int iCol = event.GetCol();
	
    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
		DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
	
	((CSCDpin96FailCounterDoc *) GetDocument())->
		GetDpin96FailCounterMem()->WriteChnlsGrp(iRow, false, iCol);
    
	m_pMainFrame->EnableDebug(true);
}

void
CSCDpin96FailCounterView::SetAttributes()
{
    wxGridCellAttr *attr1 = new wxGridCellAttr;
	
    attr1->SetBackgroundColour(wxColour(0xFF, 0xFF, 0xE7));
    attr1->SetAlignment(wxALIGN_CENTER, wxALIGN_CENTER);
    m_pGrid->SetColAttr(A_Over, attr1);
	attr1->IncRef();
    m_pGrid->SetColAttr(B_Over, attr1);
    attr1->IncRef();

	 attr1->DecRef();
}

//////////////////////////////////////////////////////////////////////////////////////
//             CSCDpin96FailCounterGrid


CSCDpin96FailCounterGrid::CSCDpin96FailCounterGrid(wxWindow * parent, wxWindowID id,
												   const wxPoint & pos, const wxSize & size,
												   long style, const wxString & name):

CSCGrid(parent, id, pos, size, style, name)
{
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetDefaultCellAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
	
    SetRowLabelSize(100);
    SetColLabelSize(70);
    EnableDragRowSize(false);
	
    SetCornerLabel("Channels");
	
    wxFont font = GetLabelFont();
	
    font.SetWeight(wxNORMAL);
	
	m_nColsInOne = 4;
}

wxString
CSCDpin96FailCounterGrid::gridColLabel[] =
{ "overflow", "value", "overflow", "value"};


////////////////////////////////////////////////////////////////////////////////
//      CSCDpin96FailCounterGridTable          
////////////////////////////////////////////////////////////////////////////////

CSCDpin96FailCounterGridTable::CSCDpin96FailCounterGridTable(CSCBuCommon::
															 EDataRadix eDataRadix,
															 const ChanRangeList *
															 pChanRangeList):
CSCUintGridTable(pChanRangeList->size(), 4, eDataRadix),
m_uiCellMaxValue(0xFFFF) // max 16 bit 0...15
{
    unsigned int uiChnlGrps = pChanRangeList->size();
    m_arrChnlGrps = new unsigned int[uiChnlGrps][2];
	
    ChanRangeList::const_iterator i;
    int k = 0;
	
    for (i = pChanRangeList->begin(); i != pChanRangeList->end(); ++i) {
        m_arrChnlGrps[k][0] = i->m_iFrom;
        m_arrChnlGrps[k++][1] = i->m_iTo;
    }
}

CSCDpin96FailCounterGridTable::~CSCDpin96FailCounterGridTable()
{
    delete[]m_arrChnlGrps;
}

wxString
CSCDpin96FailCounterGridTable::GetRowLabelValue(int row)
{
    int iFrom = m_arrChnlGrps[row][0];
    int iTo = m_arrChnlGrps[row][1];
	
    if (iFrom == iTo) {
        return wxString::Format("%d", iFrom);
    }
	
    return wxString::Format("(%d..%d)", iFrom, iTo);
}

wxString
CSCDpin96FailCounterGridTable::GetColLabelValue(int col)
{
    return CSCDpin96FailCounterGrid::gridColLabel[col];
}

wxString
CSCDpin96FailCounterGridTable::GetValue(int row, int col)
{
    unsigned int iValue = GetValueAsLong(row, col);

    if (col == A_Over || col == B_Over)
        return iValue ? "*" : "";

    return CSCBuCommon::Uint2Str(iValue, m_eDataRadix);
}

void
CSCDpin96FailCounterGridTable::SetValue(int row, int col, const wxString & value)
{
    unsigned int iValue = 0;
	
    CSCBuCommon::Str2Uint(iValue, value);
	
    SetValueAsLong(row, col, iValue);
}

///////////////////////////////////////////////////////////////////////////////

//===============================================================================
//      CSCDpin96FailCounterGridCellEditor          
//===============================================================================

void
CSCDpin96FailCounterGridCellEditor::Create(wxWindow * parent,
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
CSCDpin96FailCounterGridCellEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    CSCDpin96FailCounterGridTable *table =
        (CSCDpin96FailCounterGridTable *) grid->GetTable();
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
	
	m_bBegEdit=true;
	
    DoBeginEdit(GetString());
}


bool
CSCDpin96FailCounterGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
{
    bool changed = false;
    unsigned int value = 0;
    wxString text;
	unsigned int uiData = ~0L;
	
	if(m_bBegEdit) {
		m_bBegEdit = false;
		text = Text()->GetValue();
		
		if (col == A_Over || col == B_Over) {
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
		} else if (!CSCBuCommon::Str2Uint(uiData, text.c_str()) ||
			!((CSCDpin96FailCounterGridTable *) grid->GetTable())->
			CompareCellMax(uiData)) {
			GridMessageBox(grid,
				wxString::Format(wxT("'%s' : invalid value"),
				text.c_str()));
			return false;
		}	
		
		value = uiData;
		changed = value != m_valueOld;
	}
	
    if (changed) {
        if (grid->GetTable()->CanSetValueAs(row, col, wxGRID_VALUE_NUMBER))
            ((CSCDpin96FailCounterGridTable *) grid->GetTable())->
			SetValueAsLong(row, col, value);
        else
            grid->GetTable()->SetValue(row, col, text);
    }
	
    return changed;
}

wxString
CSCDpin96FailCounterGridCellEditor::GetString() const
{
    return m_strOldValue;
}

//===============================================================================
//      CSCDpin96FailCounterGridCellRenderer          
//===============================================================================

void
CSCDpin96FailCounterGridCellRenderer::Draw(wxGrid & grid,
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
	
	//hAlign = wxALIGN_CENTER;
	
    wxRect rect = rectCell;
	
    rect.Inflate(-1);
	
    grid.DrawTextRectangle(dc, GetString(grid, row, col), rect, hAlign,
		vAlign);
}

wxString
#ifndef BU_WXWIN_2_8
CSCDpin96FailCounterGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
CSCDpin96FailCounterGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}
