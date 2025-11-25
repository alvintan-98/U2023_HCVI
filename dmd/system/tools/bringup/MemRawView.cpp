// MemRawView.cpp: implementation of the CSCMemRawView class.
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


#include <wx/colour.h>

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "MemRawView.h"
#include "MemRawDoc.h"
#include "wx/string.h"
#include "RawMemory.h"

using namespace ngrid;

IMPLEMENT_DYNAMIC_CLASS(CSCMemRawView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCMemRawView, CSCInteractView)    
//    EVT_SIZE(CSCMemRawView::OnSize)
EVT_GRID_CELL_CHANGE( CSCMemRawView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


    CSCMemRawView::~CSCMemRawView()
{                               /* delete m_pGrid; */
}

void
CSCMemRawView::CreateView()
{
    m_pGrid =
        new CSCMemRawGrid(m_pChildFrame, -1, wxDefaultPosition,
                          wxDefaultSize);
    m_pGrid->SetRowLabelSize(200);

    m_pGrid->SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    m_pGrid->SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);      //??
    m_pGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    m_pGrid->SetDefaultCellBackgroundColour(wxColour(0x99, 0xAF, 0xC9));

    wxString strRegName;
    int iRegAddrBeg, iRegAddrEnd;
    CSCMemRawDoc *pDoc = ((CSCMemRawDoc *) GetDocument());
	CSCInstrument *pInst = pDoc->DocInstrument();

    pDoc->GetRegAttr(strRegName, iRegAddrBeg, iRegAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    ((CSCMemRawGrid *) m_pGrid)->SetCornerLabel(strRegName);

    int iRegInd = pInst->RegIndex(strRegName.c_str());

    unsigned int uiCellMaxValue = pInst->GetRegMaxValue(iRegInd);

    CSCMemRawGridTable *table =
        new CSCMemRawGridTable(iRegAddrBeg, iRegAddrEnd, eAddrRadix,
                               m_pMainFrame->GetReadDataRadix(), strRegName,
                               uiCellMaxValue);

    //???
    //m_pGrid->SetDefaultEditor(new CSCGridCellFrmtNumberEditor(table));
    //m_pGrid->SetDefaultRenderer(new CSCGridCellFrmtNumberRenderer(table));
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCGridCellFrmtNumberRenderer(table),
                              new CSCRawGridCellEditor(table));

    m_pGrid->SetTable(table, TRUE);

    m_pGrid->SetMargins(0, 0);

    //m_pGrid->ForceRefresh();
}

void
CSCMemRawView::AddrRadixChange(wxString strAddrRadix)
{
    CSCUintGridTable *pTable = (CSCUintGridTable *) (GetGrid()->GetTable());    // CSCMemRawGridTable

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}


void
CSCMemRawView::OnCellValueChanged(wxGridEvent & event)
{
	CSCMemRawDoc *pDoc = (CSCMemRawDoc *) GetDocument();

	if (pDoc->DocInstrument()->IsKindOf(CLASSINFO(CSCInstDpin96)))
		pDoc->DocInstDpin96()->SaveBiPage();

    m_pMainFrame->EnableDebug(false);
    ((CSCRawMemory *)pDoc->GetMemory())->WriteMem(event.GetRow(), event.GetCol());
    m_pMainFrame->EnableDebug(true);

	if (pDoc->DocInstrument()->IsKindOf(CLASSINFO(CSCInstDpin96)))
		pDoc->DocInstDpin96()->RestoreBiPage();
}

//////////////////////////////////////////////////////////////////////////////////////
//             CSCMemRawGrid
//////////////////////////////////////////////////////////////////////////////////////

CSCMemRawGrid::CSCMemRawGrid(wxWindow * parent, wxWindowID id,
                             const wxPoint & pos, const wxSize & size,
                             long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    //SetCornerLabel("Channels");  
}

////////////////////////////////////////////////////////////////////////////////
//      CSCMemRawGridTable          
////////////////////////////////////////////////////////////////////////////////

CSCMemRawGridTable::CSCMemRawGridTable(int iFrom, int iTo,
                                       CSCBuCommon::EDataRadix eAddrRadix,
                                       CSCBuCommon::EDataRadix eDataRadix,
                                       const wxString & sLabel,
                                       unsigned int uiCellMaxValue):
CSCRawMemGridTable(iTo - iFrom + 1, 1, uiCellMaxValue, eDataRadix,
                   eAddrRadix),
m_colLabel("Data"),
m_rowLabel(sLabel),
m_iFrom(iFrom),
m_iTo(iTo)
{
    m_colLabel = "Data";        //sColLabel;
}

CSCMemRawGridTable::CSCMemRawGridTable(int iFrom, int iTo,
                                       CSCBuCommon::EDataRadix eAddrRadix,
                                       int iCols,
                                       CSCBuCommon::EDataRadix eDataRadix):
CSCRawMemGridTable(iTo - iFrom + 1, iCols, ~0U, eDataRadix, eAddrRadix),
m_iFrom(iFrom),
m_iTo(iTo)
{
}


wxString
CSCMemRawGridTable::GetColLabelValue(int col)
{
    //wxASSERT(col<1);
    return m_colLabel;
}

wxString
CSCMemRawGridTable::GetRowLabelValue(int row)
{
    //wxAssert(row<iTo);
    return CSCBuCommon::Uint2Str(row + m_iFrom, m_eAddrRadix);
    //return m_rowLabel+wxString::Format("[%d]", row+m_iFrom);  
}
