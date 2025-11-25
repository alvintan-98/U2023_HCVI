// SramView.cpp: implementation of the CSCSramView class.
//
//////////////////////////////////////////////////////////////////////

#include "SramView.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"       //getparent
#include "SramDoc.h"
#include "Sram.h"
using namespace std;
using namespace ngrid;

//===============================================================================
//      CSCSramView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCSramView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCSramView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCSramView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCSramView::CSCSramView()
{

}

CSCSramView::~CSCSramView()
{

}

void
CSCSramView::CreateView()
{
    m_pGrid =
        new CSCSramGrid(m_pChildFrame, -1, wxPoint(0, 0), wxSize(50, 50));
    m_pGrid->EnableDragRowSize(false);
    m_pGrid->SetDefaultCellTextColour(m_TextInitClr);
    m_pGrid->SetDefaultCellBackgroundColour(m_BackClr);
    m_pGrid->SetColLabelSize(50);

    m_pGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    m_pGrid->SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    int iAddrBeg, iAddrEnd;
    CSCSramDoc *pDoc = ((CSCSramDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    int iChnlGrps = pDoc->GetChnlGrps();
    int iChnlCols = iChnlGrps * CSCDram::m_iChnlDataBits;
    wxArrayString arChannels;

    GetChannels(arChannels);

    unsigned int pCtrlColWidths[] = { 15, 1, 1, 3, 12, 8, 8 };
    int iCtrlCols = sizeof(pCtrlColWidths) / sizeof(unsigned int);      //CSCDram::m_iCtrlCols
    int iCols = iChnlCols + iCtrlCols;
    unsigned int *pColWidths = new unsigned int[iCols];

    int i;

    for (i = 0; i < iChnlCols; ++i)
        pColWidths[i] = 1;
    for (; i < iCols; ++i)
        pColWidths[i] = pCtrlColWidths[i - iChnlCols];

    CSCSramGridTable *table = new CSCSramGridTable((CSCDramGrid *) m_pGrid,
                                                   iAddrBeg, iAddrEnd,
                                                   eAddrRadix,
                                                   iCols, arChannels,
                                                   pColWidths);

    delete[]pColWidths;

//???
//  m_pGrid->SetDefaultEditor();
//  m_pGrid->SetDefaultRenderer();
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCDramGridCellRenderer(),
                              new CSCDramGridCellEditor());


    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

    int iEndCol = iChnlGrps * CSCDram::m_iChnlDataBits - 1;

    for (i = iEndCol; i >= 0; i--)
        m_pGrid->SetColumnWidth(i, 30);

    m_pGrid->SetColumnWidth(iEndCol + 1, 80);
    m_pGrid->SetColumnWidth(iEndCol + 2, 60);
    m_pGrid->SetColumnWidth(iEndCol + 3, 60);
    m_pGrid->SetColumnWidth(iEndCol + 4, 50);
    m_pGrid->SetColumnWidth(iEndCol + 5, 70);
    m_pGrid->SetColumnWidth(iEndCol + 6, 60);
    m_pGrid->SetColumnWidth(iEndCol + 7, 60);

    //m_pGrid->ForceRefresh();
}

void
CSCSramView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCSram *) ((CSCSramDoc *) GetDocument())->GetMemory())->WriteMem(iRow,
                                                                        iCol);
    m_pMainFrame->EnableDebug(true);
}



//===============================================================================
//      CSCSramGrid          
//===============================================================================

CSCSramGrid::CSCSramGrid(wxWindow * parent, wxWindowID id,
                         const wxPoint & pos, const wxSize & size, long style,
                         const wxString & name):
CSCDramGrid(parent, id, pos, size, style, name)
{
};



//===============================================================================
//      CSCSramGridTable          
//===============================================================================                  
CSCSramGridTable::CSCSramGridTable(CSCDramGrid * pGrid, int iFrom, int iTo,
                                   CSCBuCommon::EDataRadix eAddrRadix,
                                   int iCols,
                                   const wxArrayString & arColLabels,
                                   unsigned int *pColWidths):
CSCDramGridTable(pGrid, iFrom, iTo, eAddrRadix, iCols, arColLabels,
                 pColWidths)
{
};


CSCSramGridTable::~CSCSramGridTable()
{
}

/*
long CSCSramGridTable::GetValueAsLong( int row, int col )
{
   return GetAddrValue( row, col );
}
*/

//===============================================================================
//      CSCSramRawView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCSramRawView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCSramRawView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCSramRawView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCSramRawView::CSCSramRawView()
{

}

CSCSramRawView::~CSCSramRawView()
{

}

void
CSCSramRawView::CreateView()
{
    m_pGrid = new CSCSramRawGrid(m_pChildFrame, -1);

    int iAddrBeg, iAddrEnd;
    CSCSramRawDoc *pDoc = ((CSCSramRawDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    CSCSramRawGridTable *table =
        new CSCSramRawGridTable((CSCSramRawGrid *) m_pGrid, iAddrBeg,
                                iAddrEnd, eAddrRadix,
                                m_pMainFrame->GetReadDataRadix());

    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCGridCellFrmtNumberRenderer(table),
                              new CSCRawGridCellEditor(table));

    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);
}

void
CSCSramRawView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCSramRaw *) ((CSCSramRawDoc *) GetDocument())->GetMemory())->
        WriteMem(iRow, iCol);
    m_pMainFrame->EnableDebug(true);
}



//===============================================================================
//      CSCSramRawGridTable          
//===============================================================================

CSCSramRawGridTable::CSCSramRawGridTable(CSCSramRawGrid * pGrid, int iFrom,
                                         int iTo,
                                         CSCBuCommon::EDataRadix eAddrRadix,
                                         CSCBuCommon::EDataRadix eDataRadix):
CSCDramRawGridTable(pGrid, iFrom, iTo, eAddrRadix, SRAM_3BIT_DATA_WIDTH,
                    eDataRadix)
{
}
