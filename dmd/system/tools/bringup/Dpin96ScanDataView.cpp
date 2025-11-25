//===============================================================================
//      CSCDpin96ScanDataView          
//===============================================================================

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif
#include "wx/txtstrm.h"

#if !wxUSE_DOC_VIEW_ARCHITECTURE
#error You must set wxUSE_DOC_VIEW_ARCHITECTURE to 1 in setup.h!
#endif

#include "wx/spinctrl.h"
#include "wx/textctrl.h"

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"

#include "Dpin96ScanData.h"
#include "Dpin96ScanDataView.h"
#include "Dpin96ScanDataDoc.h"

using namespace ngrid;

//===============================================================================
//      CSCDramRawView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDpin96ScanDataView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDpin96ScanDataView, CSCInteractView)    
EVT_GRID_CELL_CHANGE( CSCDpin96ScanDataView::OnCellValueChanged )
END_EVENT_TABLE()
/* *INDENT-ON* */


CSCDpin96ScanDataView::CSCDpin96ScanDataView():
CSCInteractView()
{
}

CSCDpin96ScanDataView::~CSCDpin96ScanDataView()
{
}

void
CSCDpin96ScanDataView::CreateView()
{
	m_pGrid =
        new CSCDpin96ScanDataGrid(m_pChildFrame, -1, wxPoint(0, 0),
                                wxSize(50, 50));

    int iAddrBeg, iAddrEnd;
    CSCDpin96ScanDataDoc *pDoc = ((CSCDpin96ScanDataDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

	unsigned int widths[SCAN_DATA_COL_COUNT];
	for(int i = 0; i < SCAN_DATA_COL_COUNT; i++)
		if(i == 0 || i == SCAN_DATA_COL_COUNT_HALF)
			widths[i] = 4;
		else
			widths[i] = 3;

    int iCols = sizeof(widths) / sizeof(unsigned int);  //8*4;  

    CSCDpin96ScanDataGridTable *table =
        new CSCDpin96ScanDataGridTable((CSCDpin96ScanDataGrid *) m_pGrid,
                                     iAddrBeg, iAddrEnd, eAddrRadix, iCols,
                                     widths, m_pMainFrame->GetReadDataRadix());


    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCDpin96ScanDataGridCellRenderer(table),
                              new CSCDpin96ScanDataGridCellEditor(table));

    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

	 ((CSCDpin96ScanDataGrid*)m_pGrid)->SetColWidths();
	 SetAttributes();
}

void
CSCDpin96ScanDataView::AddrRadixChange(wxString strAddrRadix)
{
    CSCDpin96ScanDataGridTable *pTable = (CSCDpin96ScanDataGridTable *) (GetGrid()->GetTable());    //CSCDpin96ScanDataGridTable 
	
	CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();
	
    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}

void
CSCDpin96ScanDataView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
	int iCol = event.GetCol();
	
	CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
		DocInstDpin96());
	m_pMainFrame->EnableDebug(false);
	((CSCDpin96ScanData *) ((CSCDpin96ScanDataDoc *) GetDocument())->GetMemory())->
		WriteMem(iRow, iCol);
	m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
}

void
CSCDpin96ScanDataView::SetAttributes()
{
    wxGridCellAttr *attr1 = new wxGridCellAttr;
	
    attr1->SetBackgroundColour(wxColour(180, 180, 230));
    m_pGrid->SetColAttr(SCAN_DATA_COL_COUNT - 1, attr1);
	 attr1->IncRef();
    m_pGrid->SetColAttr(SCAN_DATA_COL_COUNT_HALF - 1, attr1);
    attr1->IncRef();

	 attr1->DecRef();
}

//===============================================================================
//      CSCDpin96ScanDataGrid          
//===============================================================================

CSCDpin96ScanDataGrid::CSCDpin96ScanDataGrid(wxWindow * parent, wxWindowID id,
											 const wxPoint & pos, const wxSize & size,
											 long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    SetDefaultCellTextColour(wxColour(0, 0, 0));
    SetDefaultCellBackgroundColour(wxColour(0xDC, 0xE1, 0xEE));
	
    SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

	 SetColLabelSize(40);
	
    EnableDragRowSize(false);
	
    SetCornerLabel("Address");
}

wxString CSCDpin96ScanDataGrid::GetGridColLabel(int i)
{
	if(i == 0 || i == SCAN_DATA_COL_COUNT_HALF)
		return "Scan\n  ID"; 
	else
		return wxString::Format("vec\n %d", i - (i < SCAN_DATA_COL_COUNT_HALF ? 1 : 2) );
}

void
CSCDpin96ScanDataGrid::SetColWidths()
{
	wxClientDC dc((wxWindow *) m_colLabelWin);
	long length;
   long height;
	long descent;
	dc.GetTextExtent("   0b0000", &length, &height, &descent); //max
	for(int i = 0; i < SCAN_DATA_COL_COUNT; i++)
		SetColumnWidth(i, length);
}

//===============================================================================
//      CSCDpin96ScanDataGridTable          
//===============================================================================

CSCDpin96ScanDataGridTable::CSCDpin96ScanDataGridTable(CSCDpin96ScanDataGrid * pGrid, int iFrom, int iTo,
													   CSCBuCommon::EDataRadix eAddrRadix, int iCols, unsigned int *pColWidths,
													   CSCBuCommon::EDataRadix eDataRadix):
CSCRBitGridTable(iTo - iFrom + 1, iCols, pColWidths),
m_eDataRadix(eDataRadix),
m_iFrom(iFrom),
m_iTo(iTo),
m_pGrid(pGrid)
{
	SetAddrRadix(eAddrRadix);
}

wxString
CSCDpin96ScanDataGridTable::GetRowLabelValue(int row)
{
    //wxAssert(row<iTo);
    //return wxString::Format("0x%X", m_iFrom+row);  
    return CSCBuCommon::Uint2Str(row + m_iFrom, m_eAddrRadix);
}

wxString
CSCDpin96ScanDataGridTable::GetColLabelValue(int col)
{
    return m_pGrid->GetGridColLabel( ((int)m_uiCols) - col - 1 );          
}

long
CSCDpin96ScanDataGridTable::GetValueAsLong(int row, int col)
{
	return CSCRBitGridTable::GetValueAsLong(row, ((int)m_uiCols) - col - 1);
}

void
CSCDpin96ScanDataGridTable::SetValueAsLong(int row, int col, long value)
{
	CSCRBitGridTable::SetValueAsLong(row, ((int)m_uiCols) - col - 1, value);
}

wxString
CSCDpin96ScanDataGridTable::GetValue(int row, int col)
{
    wxASSERT_MSG((row < GetNumberRows()) && (col < GetNumberCols()),
		_T("invalid row or column index in CSCGridStringTable"));
    return CSCBuCommon::Uint2Str((unsigned int)GetValueAsLong(row, col),
		m_eDataRadix);
}

bool
CSCDpin96ScanDataGridTable::CompareCellMax(unsigned int uiUserData, int col)
{
	col = ((int)m_uiCols) - col - 1;
	if(col == 0 || col == ((int)m_uiCols)/2)
		return uiUserData <= 0xf; // 4 bit
	else
		return uiUserData <= 0x7; // 3 bit
}

//===============================================================================
//      CSCDpin96ScanDataGridCellRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
CSCDpin96ScanDataGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
CSCDpin96ScanDataGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    wxGridTableBase *table = grid.GetTable();
    wxString text;
	
    if (table->CanGetValueAs(row, col, wxGRID_VALUE_NUMBER)) {
        text =
            CSCBuCommon::Uint2Str(table->GetValueAsLong(row, col),
			m_pGridTable->GetDataRadix());
    } else {
        text = table->GetValue(row, col);
    }
	
    return text;
}

//===============================================================================
//      CSCDpin96ScanDataGridCellEditor          
//===============================================================================

void
CSCDpin96ScanDataGridCellEditor::Create(wxWindow * parent,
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
        Text()->SetValidator(wxTextValidator(wxFILTER_ALPHANUMERIC));
#endif // wxUSE_VALIDATORS
    }
}

void
CSCDpin96ScanDataGridCellEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    wxGridTableBase *table = grid->GetTable();
	
    if (table->CanGetValueAs(row, col, wxGRID_VALUE_NUMBER)) {
        m_valueOld = table->GetValueAsLong(row, col);
    } else {
        m_valueOld = 0;
        wxString sValue = table->GetValue(row, col);
		
        // if (! sValue.ToLong(&m_valueOld) && ! sValue.IsEmpty())
		
        if (!sValue.IsEmpty()
            && !CSCBuCommon::Str2Uint((unsigned int &) m_valueOld,
			sValue.c_str())) {
            wxFAIL_MSG(_T("this cell doesn't have numeric value"));
            return;
        }
    }
	
	m_bBegEdit=true;
	
    if (HasRange()) {
        Spin()->SetValue((int) m_valueOld);
        Spin()->SetFocus();
    } else {
        DoBeginEdit(GetString());
    }
}


bool
CSCDpin96ScanDataGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
{
    bool changed = false;
    long value = 0;
    wxString text;
	
    if (HasRange()) {
        value = Spin()->GetValue();
        changed = value != m_valueOld;
        if (changed)
            text = wxString::Format(wxT("%ld"), value);
    } else if(m_bBegEdit) {
		m_bBegEdit = false;
        text = Text()->GetValue();
        unsigned int uiData = (unsigned int) -1;
		
        if (!CSCBuCommon::Str2Uint(uiData, text.c_str()) ||
            !((CSCDpin96ScanDataGridTable *) grid->GetTable())->
            CompareCellMax(uiData, col)) {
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
            grid->GetTable()->SetValueAsLong(row, col, value);
        else
            grid->GetTable()->SetValue(row, col, text);
    }
	
    return changed;
}

wxString
CSCDpin96ScanDataGridCellEditor::GetString() const
{
    return CSCBuCommon::Uint2Str(m_valueOld, m_pGridTable->GetDataRadix());
}
