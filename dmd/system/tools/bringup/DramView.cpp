// DramView.cpp: implementation of the CSCDramView class.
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

#include "wx/spinctrl.h"
#include "wx/textctrl.h"
#include "wx/valtext.h"

#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"       //getparent
#include "DramView.h"
#include "DramDoc.h"
#include "Dram.h"
#include "GridHorizontalHeader.h"
#include <wx/string.h>


using namespace ngrid;

wxColor
CSCDramView::m_TextInitClr(0, 0, 0);
wxColor
CSCDramView::m_TextChngClr(255, 0, 0);
wxColor
CSCDramView::m_BackClr(0xDC, 0xE1, 0xEE);

wxColor
CSCDramView::m_DiffTextClr(255, 255, 255);
wxColor
CSCDramView::m_DiffBackClr(255, 0, 0);


#define Is_Ctrl_Fld_Dec(x) ((x) == CSCDram::CLN_FSET  || \
(x) == CSCDram::CLN_TSET      || \
(x) == CSCDram::CLN_REPEAT    || \
(x) == CSCDram::CLN_FC_END    || \
(x) == CSCDram::CLN_FC_START  )

#define Is_Ctrl_Fld_Hex(x) ((x) == CSCDram::CLN_ICS || (x) == CSCDram::CLN_STIL_TAG)


#ifndef BU_WXWIN_2_8
#define Contains Inside
#endif

wxString
CSCDramGridTable::gridContrlColLabel[] =
    { "STIL tag", "Fc_end", "Fc_start", "ICS ", "repeat", "TSET", "FSET" };


wxString
    CSCDramCGridTable::gridContrlColLabel_[] =
    { "Op Code", "Assert\nScan\nData", "FC_End", "FC_Start",
    "Cycle\nType\nData", "Cycle\nType\nError", "Ignore\nFail", "Scope",
        "Store\nVector", "Operand",
    "STIL", "TSet", "FSet"
};


wxString
    CSCDramCGridTable::gridContrlColLabel_v[] =
    { "Op Code", "FC_End", "FC_Start",
    "Cycle\nType\nData", "Cycle\nType\nError", "Ignore\nFail", "Scope",
        "Store\nVector", "Operand",
    "STIL", "TSet", "FSet"
};


//===============================================================================
//      CSCDramView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDramView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDramView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCDramView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCDramView::CSCDramView():
CSCInteractView()
{
}

CSCDramView::~CSCDramView()
{

}

void
CSCDramView::CreateView()
{
    m_pGrid =
        new CSCDramGrid(m_pChildFrame, -1, wxPoint(0, 0), wxSize(50, 50));
    m_pGrid->SetDefaultCellTextColour(m_TextInitClr);
    m_pGrid->SetDefaultCellBackgroundColour(m_BackClr);


    int iAddrBeg, iAddrEnd;
    CSCDramDoc *pDoc = ((CSCDramDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    int iChnlGrps = pDoc->GetChnlGrps();
    int iChnlCols = iChnlGrps * CSCDram::m_iChnlDataBits;
    wxArrayString arChannels;

    GetChannels(arChannels);

    unsigned int pCtrlColWidths[] = { 15, 1, 1, 3, 12, 8, 8 };
    int iCtrlCols = sizeof(pCtrlColWidths) / sizeof(unsigned int);      //CSCDram::CTRLS
    int iCols = iChnlCols + iCtrlCols;
    unsigned int *pColWidths = new unsigned int[iCols];

    int i;

    for (i = 0; i < iChnlCols; ++i)
        pColWidths[i] = 1;
    for (; i < iCols; ++i)
        pColWidths[i] = pCtrlColWidths[i - iChnlCols];

    CSCDramGridTable *table = new CSCDramGridTable((CSCDramGrid *) m_pGrid,
                                                   iAddrBeg, iAddrEnd,
                                                   eAddrRadix,
                                                   iCols, arChannels,
                                                   pColWidths);

    delete [] pColWidths;

//???
//  m_pGrid->SetDefaultEditor();
//  m_pGrid->SetDefaultRenderer();
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCDramGridCellRenderer(),
                              new CSCDramGridCellEditor());


    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

    ((CSCDramGrid *) m_pGrid)->SetColWidths();

    //m_pGrid->ForceRefresh();

///////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();
    
	CSCGridColumnLabelItem *pItem;
    int iChannCount = arChannels.GetCount();

	for(i=0; i < iChannCount; i++)
	{
		pItem = pHorizHeader->AppendItem("Chnl " + arChannels[i]);

			pItem->SetChildsHeightFactor(1./2);

			pItem->AppendItem("O");
			pItem->AppendItem("N");
			pItem->AppendItem("M");
	}


	int iCtrls = sizeof(CSCDramCGridTable::gridContrlColLabel) / sizeof(wxString); 
	for(i=0; i < iCtrls; i++)
		pItem = pHorizHeader->AppendItem(CSCDramCGridTable::gridContrlColLabel[i]);

	pHorizHeader->Init();

}

void
CSCDramView::AddrRadixChange(wxString strAddrRadix)
{
    CSCUintGridTable *pTable = (CSCUintGridTable *) (GetGrid()->GetTable());

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}


void
CSCDramView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCDram *) ((CSCDramDoc *) GetDocument())->GetMemory())->WriteMem(iRow,
                                                                        iCol);
    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
}

//===============================================================================
//      CSCDramGrid          
//===============================================================================

CSCDramGrid::CSCDramGrid(wxWindow * parent, wxWindowID id,
                         const wxPoint & pos, const wxSize & size, long style,
                         const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    m_nColsInOne = 3;
    m_iChnlGroups = 0;          //48;

    //SetDefaultCellBackgroundColour(wxColour(0xFF,0xFF,0xE7));
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    SetColLabelSize(70);
    EnableDragRowSize(false);

    SetCornerLabel("Address");
};


void
CSCDramGrid::SetColWidths()
{
    int iEndCol =
        m_iChnlGroups * m_nColsInOne /*CSCDram::m_iChnlDataBits */  - 1;

    for (int i = iEndCol; i >= 0; i--)
        SetColumnWidth(i, 30);

    SetColumnWidth(iEndCol + 1, 80);
    SetColumnWidth(iEndCol + 2, 60);
    SetColumnWidth(iEndCol + 3, 60);
    SetColumnWidth(iEndCol + 4, 50);
    SetColumnWidth(iEndCol + 5, 70);
    SetColumnWidth(iEndCol + 6, 60);
    SetColumnWidth(iEndCol + 7, 60);
}

int
CSCDramGrid::GetStartColumn(int dragRowOrCol)
{
    if (dragRowOrCol < m_iChnlGroups * m_nColsInOne)
		return CSCGrid::GetStartColumn(dragRowOrCol);

	return dragRowOrCol;
}


//===============================================================================
//      CSCDramGridTable          
//===============================================================================

wxString
CSCDramGridTable::gridColLabelAll[] = { "Chnl", "O", "N", "M" };
wxString
CSCDramGridTable::gridColLabel[] = { "O", "N", "M" };

//wxString CSCDramGridTable::gridColLabelSec[] = { "STIL tag", "Fc_end","Fc_start", "ICS ", "repeat", "TSET","FSET"};

CSCDramGridTable::CSCDramGridTable(CSCDramGrid * pGrid, int iFrom, int iTo,
                                   CSCBuCommon::EDataRadix eAddrRadix,
                                   int iCols,
                                   const wxArrayString & arColLabels,
                                   unsigned int *pColWidths):
CSCRBitGridTable(iTo - iFrom + 1, iCols, pColWidths),
m_iFrom(iFrom),
m_iTo(iTo),
m_pGrid(pGrid)
{
    SetAddrRadix(eAddrRadix);
    m_iChnlGroups = arColLabels.GetCount();
    m_pGrid->SetGroupsCount(m_iChnlGroups);
    m_colLabels = arColLabels;

    m_nColsInOneCol = m_pGrid->GetColsInOne();

//  m_iColInFirst = sizeof(gridContrlColLabel)/sizeof(wxString);

};

CSCDramGridTable::~CSCDramGridTable()
{

}

wxString
CSCDramGridTable::GetRowLabelValue(int row)
{
    return CSCBuCommon::Uint2Str(m_iFrom + row, m_eAddrRadix);
}

wxString
CSCDramGridTable::GetColLabelValue(int col)
{
    int iColInFirst = m_iChnlGroups * m_nColsInOneCol;

    if (col < iColInFirst) {
        int subCol = col;

        subCol = subCol % m_nColsInOneCol;
        wxString strTemp = gridColLabel[subCol];

        return gridColLabel[subCol];
    } else
        return gridContrlColLabel[col - iColInFirst];
}

wxString
CSCDramGridTable::GetColLabelValueInCol(int iCol, int subCol)
{
    if (subCol == 0) {
        return gridColLabelAll[0] + " " + m_colLabels[iCol];
    } else {
        return gridColLabelAll[subCol];
    }
}

wxString
CSCDramGridTable::GetValue(int row, int col)
{
    unsigned int iValue = GetValueAsLong(row, col);
    int iCol = GetNumberCols() - col - 1;


    if (Is_Ctrl_Fld_Dec(iCol)) {
        return wxString::Format("%d", iValue);
    } else if (Is_Ctrl_Fld_Hex(iCol)) {
        return wxString::Format("0x%X", iValue);
    } else {
        return iValue ? "1" : "0";
    }
    assert(false);
    return "";
}

void
CSCDramGridTable::SetValue(int row, int col, const wxString & value)
{
    unsigned int iValue = 0;
    int iCol = GetNumberCols() - col - 1;

    if (iCol < CSCDram::CTRLS) {
        CSCBuCommon::Str2Uint(iValue, value);
    } else {
        assert(value == "1" || value == "0");
        iValue = value == "1";
    }
    SetValueAsLong(row, col, iValue);
}

long
CSCDramGridTable::GetValueAsLong(int row, int col)
{
    unsigned int *pUintArry = TableRowData(row);
    int uiCtrl = GetNumberCols() - col - 1;
    unsigned int uiMsb, uiLsb;

    if (uiCtrl < CSCDram::CTRLS) {
        uiLsb = CSCDram::sm_arrCtrlStartBit[uiCtrl];
        uiMsb = CSCDram::sm_arrCtrlStartBit[uiCtrl + 1] - 1;
    } else {
        uiLsb = uiMsb = col + CSCDram::m_iCtrlBits;
    }
    return CSCBuCommon::getUintArryBits(pUintArry, uiMsb, uiLsb);

}

void
CSCDramGridTable::SetValueAsLong(int row, int col, long value)
{
    unsigned int *pUintArry = TableRowData(row);
    int uiCtrl = GetNumberCols() - col - 1;
    unsigned int uiMsb, uiLsb;

    if (uiCtrl < CSCDram::CTRLS) {
        uiLsb = CSCDram::sm_arrCtrlStartBit[uiCtrl];
        uiMsb = CSCDram::sm_arrCtrlStartBit[uiCtrl + 1] - 1;
    } else {
        uiLsb = uiMsb = col + CSCDram::m_iCtrlBits;
    }

    CSCBuCommon::setUintArryBits(value, pUintArry, uiMsb, uiLsb);
}

//===============================================================================
//      CSCDramGridCellEditor          
//===============================================================================

void
CSCDramGridCellEditor::Create(wxWindow * parent,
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
CSCDramGridCellEditor::BeginEdit(int row, int col, wxGrid * grid)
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
CSCDramGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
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
        bool bValid = false;
        unsigned int uiData = (unsigned int) -1;
        int iCol = grid->GetCols() - col - 1;

        if (iCol < CSCDram::CTRLS) {
            if (!CSCBuCommon::Str2Uint(uiData, text.c_str())) {
                GridMessageBox(grid,
                               wxString::Format(wxT("'%s' : invalid value"),
                                                text.c_str()));
                return false;
            }

            switch (iCol) {
             case CSCDram::CLN_FSET:
             case CSCDram::CLN_TSET:
                 bValid = uiData >= 0 && uiData <= 0xFF;
                 break;
             case CSCDram::CLN_REPEAT:
                 bValid = uiData >= 0 && uiData <= 0xFFF;
                 break;
             case CSCDram::CLN_ICS:
                 bValid = uiData >= 0 && uiData <= 0x7;
                 break;
             case CSCDram::CLN_FC_END:
             case CSCDram::CLN_FC_START:
                 bValid = uiData >= 0 && uiData <= 0x1;
                 break;
             case CSCDram::CLN_STIL_TAG:
                 bValid = uiData >= 0 && uiData <= 0x7FFF;
                 break;
            }
        } else {
            bValid = text == "1" || text == "0";
            if (bValid)
                uiData = text == "1";
        }

        if (!bValid) {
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
CSCDramGridCellEditor::GetString() const
{
    return m_strOldValue;
}

//===============================================================================
//      CSCDramGridCellRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
    CSCDramGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
    CSCDramGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}




//===============================================================================
//      CSCDramRawView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDramRawView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDramRawView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCDramRawView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCDramRawView::CSCDramRawView():
CSCInteractView()
{
}

CSCDramRawView::~CSCDramRawView()
{

}

void
CSCDramRawView::CreateView()
{
    m_pGrid = new CSCDramRawGrid(m_pChildFrame, -1);

    int iAddrBeg, iAddrEnd;
    CSCDramRawDoc *pDoc = (CSCDramRawDoc *) GetDocument();

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);
    //int iBitMode = pDoc->GetBitMode();
    int iDataWidth = pDoc->GetDataWidth();

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    //CSCDramRawGridTable *table = new CSCDramRawGridTable((CSCDramRawGrid*)m_pGrid, iAddrBeg, iAddrEnd, eAddrRadix, iBitMode ? iBitMode*2 : 7, m_pMainFrame->GetReadDataRadix());
    CSCDramRawGridTable *table =
        new CSCDramRawGridTable((CSCDramRawGrid *) m_pGrid, iAddrBeg,
                                iAddrEnd, eAddrRadix, iDataWidth,
                                m_pMainFrame->GetReadDataRadix());

    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCGridCellFrmtNumberRenderer(table),
                              new CSCRawGridCellEditor(table));

    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);
}

void
CSCDramRawView::AddrRadixChange(wxString strAddrRadix)
{
    CSCUintGridTable *pTable = (CSCUintGridTable *) (GetGrid()->GetTable());    //CSCDramRawGridTable 

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}

void
CSCDramRawView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCDramRaw *) ((CSCDramRawDoc *) GetDocument())->GetMemory())->
        WriteMem(iRow, iCol);
    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
}


//===============================================================================
//      CSCDramRawGrid          
//===============================================================================

CSCDramRawGrid::CSCDramRawGrid(wxWindow * parent, wxWindowID id,
                               const wxPoint & pos, const wxSize & size,
                               long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    SetDefaultCellTextColour(CSCDramView::m_TextInitClr);
    SetDefaultCellBackgroundColour(wxColour(0x99, 0xAF, 0xC9));
    //SetDefaultCellBackgroundColour(CSCDramView::m_BackClr);

    SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    EnableDragRowSize(false);

    SetCornerLabel("Address");
}

//===============================================================================
//      CSCDramRawGridTable          
//===============================================================================


CSCDramRawGridTable::CSCDramRawGridTable(CSCDramRawGrid * pGrid, int iFrom,
                                         int iTo,
                                         CSCBuCommon::EDataRadix eAddrRadix,
                                         int iCols,
                                         CSCBuCommon::EDataRadix eDataRadix):
CSCMemRawGridTable(iFrom, iTo, eAddrRadix, iCols, eDataRadix),
m_pGrid(pGrid)
{

};


CSCDramRawGridTable::~CSCDramRawGridTable()
{
}


wxString
CSCDramRawGridTable::GetColLabelValue(int col)
{
    return wxString::Format("%d", m_uiCols - col - 1);
}

wxString
CSCDramRawGridTable::GetRowLabelValue(int row)
{
    //return wxString::Format("0x%X", m_iFrom + row);  
    return CSCBuCommon::Uint2Str(m_iFrom + row, m_eAddrRadix);
}

long
CSCDramRawGridTable::GetValueAsLong(int row, int col)
{
    return *(TableRowData(row) + m_uiCols - col - 1);
}

void
CSCDramRawGridTable::SetValueAsLong(int row, int col, long value)
{
    *(TableRowData(row) + m_uiCols - col - 1) = value;
}

//===============================================================================
//      CSCDramFailCapView          
//===============================================================================
wxColor
CSCDramFailCapView::m_TextInitClr(0, 0, 0);
wxColor
CSCDramFailCapView::m_TextChngClr(255, 0, 0);
wxColor
CSCDramFailCapView::m_BackClr(0xDC, 0xE1, 0xEE);

wxColor
CSCDramFailCapView::m_DiffTextClr(255, 255, 255);
wxColor
CSCDramFailCapView::m_DiffBackClr(255, 0, 0);

IMPLEMENT_DYNAMIC_CLASS(CSCDramFailCapView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDramFailCapView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCDramFailCapView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCDramFailCapView::CSCDramFailCapView():
CSCInteractView()
{
}

CSCDramFailCapView::~CSCDramFailCapView()
{

}

void
CSCDramFailCapView::CreateView()
{
    m_pGrid =
        new CSCDramFailCapGrid(1, m_pChildFrame, -1, wxPoint(0, 0),
                               wxSize(50, 50));
    m_pGrid->SetDefaultCellTextColour(m_TextInitClr);
    m_pGrid->SetDefaultCellBackgroundColour(m_BackClr);


    int iAddrBeg, iAddrEnd;
    CSCDramFailCapDoc *pDoc = ((CSCDramFailCapDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    int iChnlGrps = pDoc->GetChnlGrps();

    //int iBitWidth = iChnlGrps * CSCDram::m_iChnlDataBits + CSCDram::m_iCtrlBits;
    //int iIntWidth = iBitWidth / 32 + !!(iBitWidth % 32);
    int iCols = iChnlGrps + 1;  //CSCDram::CTRLS; 

    wxArrayString arChannels;

    GetChannels(arChannels);

    unsigned int *pColWidths = new unsigned int[iCols];

    pColWidths[0] = 16;         //15;//16 ?
	int i;
    for ( i = 1; i < iCols; ++i)
        pColWidths[i] = 1;

    CSCDramFailCapGridTable *table =
        new CSCDramFailCapGridTable((CSCDramFailCapGrid *) m_pGrid,
                                    iAddrBeg, iAddrEnd, eAddrRadix,
                                    iCols, arChannels, pColWidths);

    delete [] pColWidths;

//???
//  m_pGrid->SetDefaultEditor();
//  m_pGrid->SetDefaultRenderer();
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCDramGridCellRenderer(),
                              new CSCDramFailCapGridCellEditor());


    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

    ((CSCDramFailCapGrid *) m_pGrid)->SetColWidths();
    //m_pGrid->ForceRefresh();

/////
///////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();
    
	CSCGridColumnLabelItem *pItem;

	pItem = pHorizHeader->AppendItem("STIL tag");

	pItem = pHorizHeader->AppendItem("Channel");
	pItem->SetChildsHeightFactor(1./2);

    int iChannCount = arChannels.GetCount();
	for(i=0; i < iChannCount; i++)
		pItem->AppendItem(arChannels[i]);

	pHorizHeader->Init();

}

void
CSCDramFailCapView::AddrRadixChange(wxString strAddrRadix)
{
    CSCRBitGridTable *pTable = (CSCRBitGridTable *) (GetGrid()->GetTable());

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}


void
CSCDramFailCapView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCDramFailCap *) ((CSCDramFailCapDoc *) GetDocument())->GetMemory())->
        WriteMem(iRow, iCol);
    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
}

//===============================================================================
//      CSCDramFailCapGrid          
//===============================================================================

CSCDramFailCapGrid::CSCDramFailCapGrid(int iColInFirst, wxWindow * parent,
                                       wxWindowID id, const wxPoint & pos,
                                       const wxSize & size, long style,
                                       const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    m_nColsInOne = 1; //at least one channel is selected
    m_iColInFirst = iColInFirst;

    //SetDefaultCellBackgroundColour(wxColour(0xFF,0xFF,0xE7));
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    SetColLabelSize(50);
    EnableDragRowSize(false);

    SetCornerLabel("Address");
};

void
CSCDramFailCapGrid::SetColWidths()
{
    wxClientDC dc((wxWindow *) m_colLabelWin);
    long length;
    long height;
    long descent;
    wxString str;
    long l, l1, sum = 0;

    l = 5;
    int i;

    for (i = m_iColInFirst; i <= m_iChnlCount + m_iColInFirst - 1; ++i) {
        str = GetColLabelValue(i);
        dc.GetTextExtent(str, &length, &height, &descent);
        l1 = (length > l ? length : l) + 10;
        sum += l1;
        SetColumnWidth(i, l1);
    }

    dc.GetTextExtent("Channel", &length, &height, &descent);
    length += 10;
    if (sum < length) {
        l = (length - sum) / m_iChnlCount;      //+1?
        for (i = m_iColInFirst; i <= m_iChnlCount + m_iColInFirst - 1; ++i) {
            SetColumnWidth(i, l + GetColumnWidth(i));
        }
    }
}

int
CSCDramFailCapGrid::GetStartColumn(int dragRowOrCol)
{
    if (dragRowOrCol < m_iColInFirst)
		return dragRowOrCol;
	else
		return m_iColInFirst;
}


//===============================================================================
//      CSCDramFailCapGridTable          
//===============================================================================

CSCDramFailCapGridTable::CSCDramFailCapGridTable(CSCDramFailCapGrid * pGrid, int iFrom, int iTo, CSCBuCommon::EDataRadix eAddrRadix, int iCols, const wxArrayString & arColLabels, unsigned int *pColWidths):
CSCRBitGridTable(iTo - iFrom + 1, iCols, pColWidths),
m_iFrom(iFrom), m_iTo(iTo), m_pGrid(pGrid)
{
    SetAddrRadix(eAddrRadix);
    m_iChnl = arColLabels.GetCount();
    m_pGrid->SetChnlCount(m_iChnl);

    m_colLabels = arColLabels;

    m_nColsInOneCol = m_pGrid->GetColsInOne();  //?  

};

CSCDramFailCapGridTable::~CSCDramFailCapGridTable()
{

}

wxString
CSCDramFailCapGridTable::GetRowLabelValue(int row)
{
    return CSCBuCommon::Uint2Str(m_iFrom + row, m_eAddrRadix);
}

wxString
CSCDramFailCapGridTable::GetColLabelValue(int col)
{
    int iColInFirst = 0;

    if (col == iColInFirst)
        return "STIL tag";
    else
        return m_colLabels[col - 1];    //m_colLabels[m_iChnl - col];
}

wxString
CSCDramFailCapGridTable::GetValue(int row, int col)
{
    unsigned int iValue = GetValueAsLong(row, col);

    if (col == 0) {
        return wxString::Format("0x%X", iValue);
    } else {
        return iValue ? "1" : "0";
    }

    assert(false);
    return "";
}

void
CSCDramFailCapGridTable::SetValue(int row, int col, const wxString & value)
{
    unsigned int iValue = 0;

    CSCBuCommon::Str2Uint(iValue, value);

    SetValueAsLong(row, col, iValue);
}

long
CSCDramFailCapGridTable::GetValueAsLong(int row, int col)
{
    unsigned int *pUintArry = TableRowData(row);
    unsigned int uiMsb, uiLsb;

    if (col < CSCDramFailCap::CTRLS) {
        uiLsb =
            CSCDramFailCap::sm_arrCtrlStartBit[col] -
            CSCDramFailCap::sm_iChnlDataBits;
        uiMsb =
            CSCDramFailCap::sm_arrCtrlStartBit[col + 1] - 1 -
            CSCDramFailCap::sm_iChnlDataBits;
    } else {
        // 15+1=16, as memcpy uses 2 bytes
        uiLsb = uiMsb =
            col - CSCDramFailCap::CTRLS + CSCDramFailCap::sm_iCtrlBits + 1;
    }
    return CSCBuCommon::getUintArryBits(pUintArry, uiMsb, uiLsb);
}

void
CSCDramFailCapGridTable::SetValueAsLong(int row, int col, long value)
{
    unsigned int *pUintArry = TableRowData(row);
    unsigned int uiMsb, uiLsb;

    if (col < CSCDramFailCap::CTRLS) {
        uiLsb =
            CSCDramFailCap::sm_arrCtrlStartBit[col] -
            CSCDramFailCap::sm_iChnlDataBits;
        uiMsb =
            CSCDramFailCap::sm_arrCtrlStartBit[col + 1] - 1 -
            CSCDramFailCap::sm_iChnlDataBits;
    } else {
        // 15+1=16, as memcpy uses 2 bytes
        uiLsb = uiMsb =
            col - CSCDramFailCap::CTRLS + CSCDramFailCap::sm_iCtrlBits + 1;
    }

    CSCBuCommon::setUintArryBits(value, pUintArry, uiMsb, uiLsb);
}

//===============================================================================
//      CSCDramFailCapGridCellEditor          
//===============================================================================

bool
CSCDramFailCapGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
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

        bool bValid = false;
        unsigned int uiData = (unsigned int) -1;

        if (col == 0) {
            if (!CSCBuCommon::Str2Uint(uiData, text.c_str())) {
                GridMessageBox(grid,
                               wxString::Format(wxT("'%s' : invalid value"),
                                                text.c_str()));
                return false;
            }
            bValid = uiData >= 0 && uiData <= 0x7FFF;
        } else {
            bValid = text == "1" || text == "0";
            if (bValid)
                uiData = text == "1";
        }

        if (!bValid) {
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

//===============================================================================
//      CSCDramCView          
//===============================================================================

wxString
    CSCDramCGridTable::m_arrFormats[] = {
    "Increment", "Repeat ", "SCAN Incr", "SCAN Repeat", "Loop1 Head", 
    "Loop2 Head", "Jump", "Conditional Repeat ","Conditional Goto", "LoopTo1", "LoopTo2", "Cache Load",
    "Set Flag", "Clear Flag", "Send trigger", "Evaluate flag/status", "Exit", "Unknown"
};


IMPLEMENT_DYNAMIC_CLASS(CSCDramCView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDramCView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCDramCView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCDramCView::CSCDramCView():
CSCInteractView()
{
}

CSCDramCView::~CSCDramCView()
{

}
void
CSCDramCView::CreateView()
{
    m_pGrid =
        new CSCDramCGrid(m_pChildFrame, -1, wxPoint(0, 0), wxSize(50, 50));
    m_pGrid->SetDefaultCellTextColour(CSCDramView::m_TextInitClr);
    m_pGrid->SetDefaultCellBackgroundColour(CSCDramView::m_BackClr);


    int iAddrBeg, iAddrEnd;
    CSCDramCDoc *pDoc = ((CSCDramCDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    int iChnlGrps = pDoc->GetChnlGrps();
    int iChnlCols = iChnlGrps * CSCDram::m_iChnlDataBits;
    wxArrayString arChannels;

    GetChannels(arChannels);

    CSCInstDpin96::teFirmwareLevel firmwareLevel = pDoc->DocInstDpin96()->getFirmwareLevel();
      
    unsigned int *pCtrlColWidths;
    int iSize;
    if(firmwareLevel != CSCInstDpin96::keDpin96_VMC)
    {
      unsigned int pCtrlColWidths_[] =
      { 4, 1, 1, 1, 1, 1, 1, 1, 1, 32, 16, 8, 8 };
      
      iSize = sizeof(pCtrlColWidths_) / sizeof(unsigned int);
      pCtrlColWidths = new unsigned int[iSize];
      memcpy(pCtrlColWidths, pCtrlColWidths_, iSize * sizeof(unsigned int));
      
      //OP Code(4), Assert Scan Data(1), FC_End(1),FC_Start(1),Cycle Type Data(1),Cycle Type Error(1),Ignore Fail(1),Scope(1),Store Vector(1),Operand(32),STIL(16),TS(8),FS(8)
    }
    else
    { 
      unsigned int pCtrlColWidths_[] =
      {5, 1, 1, 1, 1, 1, 1, 1, 32, 16, 8, 8 };

      iSize = sizeof(pCtrlColWidths_) / sizeof(unsigned int);
      pCtrlColWidths = new unsigned int[iSize];
      memcpy(pCtrlColWidths, pCtrlColWidths_, iSize * sizeof(unsigned int));

      //OP Code(5), !SPARE!(1), FC_End(1),FC_Start(1),Cycle Type Data(1),Cycle Type Error(1),Ignore Fail(1),Scope(1),Store Vector(1),Operand(32),STIL(16),TS(8),FS(8)
    }

    int iCtrlCols = iSize;//sizeof(pCtrlColWidths) / sizeof(unsigned int);
    int iCols = iChnlCols + iCtrlCols;
    unsigned int *pColWidths = new unsigned int[iCols];

    int i;

    for (i = 0; i < iChnlCols; ++i)
        pColWidths[i] = 1;
    for (; i < iCols; ++i)
        pColWidths[i] = pCtrlColWidths[i - iChnlCols];

    CSCDramCGridTable *table = new CSCDramCGridTable((CSCDramCGrid *) m_pGrid,
                                                     iAddrBeg, iAddrEnd,
                                                     eAddrRadix,
                                                     iCols, arChannels,
                                                     pColWidths,
                                                     firmwareLevel);

    delete [] pCtrlColWidths;
    delete [] pColWidths;


    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
      new CSCDramGridCellRenderer(),
      new CSCDramCGridCellEditor(table));
    
    if(firmwareLevel == CSCInstDpin96::keDpin96_VMC)
    {    
      m_pGrid->RegisterDataType(wxGRID_VALUE_CHOICE,
        new CSCDramGridCellRenderer(),
        new CSCDramCGridCellChoiceEditor(table, 
        sizeof(CSCDramCGridTable::m_arrFormats) /sizeof(wxString),
        CSCDramCGridTable::m_arrFormats));
      
    }

    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

    ((CSCDramCGrid *) m_pGrid)->SetColWidths(firmwareLevel);
    //m_pGrid->ForceRefresh();

/////////////////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();
    
	CSCGridColumnLabelItem *pItem;
    int iChannCount = arChannels.GetCount();

	for(i=0; i < iChannCount; i++)
	{
		pItem = pHorizHeader->AppendItem("Chnl "+arChannels[i]);

			pItem->SetChildsHeightFactor(1./2);

			pItem->AppendItem("O");
			pItem->AppendItem("N");
			pItem->AppendItem("M");
	}


	int iCtrls;
	wxString* pLabel; 
    if(table->GetFirmwareLevel() == CSCInstDpin96::keDpin96_VMC)
    {
      iCtrls = sizeof(CSCDramCGridTable::gridContrlColLabel_v) / sizeof(wxString); 
	  pLabel = CSCDramCGridTable::gridContrlColLabel_v;
    }else{
      iCtrls = sizeof(CSCDramCGridTable::gridContrlColLabel_) / sizeof(wxString);        
	  pLabel = CSCDramCGridTable::gridContrlColLabel_;
    }

	for(i=0; i < iCtrls; i++)
		pItem = pHorizHeader->AppendItem(*(pLabel++));

	pHorizHeader->Init();
}

void
CSCDramCView::AddrRadixChange(wxString strAddrRadix)
{
    CSCRBitGridTable *pTable = (CSCRBitGridTable *) (GetGrid()->GetTable());

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}


void
CSCDramCView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCDramC *) ((CSCDramCDoc *) GetDocument())->GetMemory())->
        WriteMem(iRow, iCol); 
    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
}

//===============================================================================
//      CSCDramCGrid          
//===============================================================================

CSCDramCGrid::CSCDramCGrid(wxWindow * parent, wxWindowID id,
                           const wxPoint & pos, const wxSize & size,
                           long style, const wxString & name):
CSCDramGrid(parent, id, pos, size, style, name)
{
};

void
CSCDramCGrid::SetColWidths(int firmwareLevel)
{
  int iEndCol =
    m_iChnlGroups * m_nColsInOne /*CSCDramC::m_iChnlDataBits */  - 1;
  
  int i;
  for (i = iEndCol; i >= 0; i--)
    SetColumnWidth(i, 30);
  
  int *piColWidths;
  unsigned int uiSize;

  if(firmwareLevel != CSCInstDpin96::keDpin96_VMC)
  {
    int iColWidths[] = {70,60,70,70,60,60,60,60,60,100,70,50,50};
    
    uiSize = sizeof(iColWidths) / sizeof(int);
    piColWidths = new int[uiSize];
    memcpy(piColWidths, iColWidths, uiSize * sizeof(int));
    
  }
  else
  {
    int iColWidths[] = {140,   70,70,60,60,60,60,60,100,70,50,50};
    
    uiSize = sizeof(iColWidths) / sizeof(int);
    piColWidths = new int[uiSize];
    memcpy(piColWidths, iColWidths, uiSize * sizeof(int));
  }
  
  for(unsigned j = 0; j< uiSize; ++j)
  {
    SetColumnWidth(iEndCol+1+j, piColWidths[j]);
  }
  delete []piColWidths;
}

//===============================================================================
//      CSCDramCGridTable          
//===============================================================================

#define OPCODE_CONUT 18

int
CSCDramCGridTable::m_arrFormatsValue[OPCODE_CONUT] = {
  0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x8, 0x09, 0x0a, 0x0c, 0x0d, 0x10, 0x18, 0x19, 0x1a, 0x1b, 0x1f, 0x1e
};

CSCDramCGridTable::CSCDramCGridTable(CSCDramCGrid * pGrid, int iFrom, int iTo,
                                     CSCBuCommon::EDataRadix eAddrRadix,
                                     int iCols,
                                     const wxArrayString & arColLabels,
                                     unsigned int *pColWidths,
                                     int firmwareLevel):
CSCDramGridTable(pGrid, iFrom, iTo, eAddrRadix, iCols, arColLabels,
                 pColWidths)
{
  m_firmwareLevel = firmwareLevel;
};

CSCDramCGridTable::~CSCDramCGridTable()
{

}


wxString
CSCDramCGridTable::GetTypeName(int row, int col)
{
  if(m_firmwareLevel != CSCInstDpin96::keDpin96_VMC)
  {
    return CSCDramGridTable::GetTypeName(row,col);
  }
  else
  {   
    int iColInFirst = m_iChnlGroups * m_nColsInOneCol;
    
    if (col == iColInFirst)// CSCDramC::CLN_OP_CODE
      return wxGRID_VALUE_CHOICE;
    else
      return wxGRID_VALUE_NUMBER;
    
    wxFAIL_MSG(_T("unknown column"));
    
    return wxEmptyString;
  }
}

bool
CSCDramCGridTable::CanGetValueAs(int row, int col,
                                 const wxString & typeName)
{
  if(m_firmwareLevel != CSCInstDpin96::keDpin96_VMC)
  {
    return CSCDramGridTable::CanGetValueAs(row,col,typeName);
  }
  else
  {  
    int iColOpCode = m_iChnlGroups * m_nColsInOneCol;
    
    return col  == iColOpCode ?
      typeName == wxGRID_VALUE_CHOICE : typeName == wxGRID_VALUE_NUMBER;
    
  }  
}


bool
CSCDramCGridTable::CanSetValueAs(int row, int col, const wxString & typeName)
{
    return CanGetValueAs(row, col, typeName);
}

wxString
CSCDramCGridTable::GetColLabelValue(int col)
{
    int iColInFirst = m_iChnlGroups * m_nColsInOneCol;

    if (col < iColInFirst) {
        int subCol = col;

        subCol = subCol % m_nColsInOneCol;
        wxString strTemp = gridColLabel[subCol];

        return gridColLabel[subCol];
    } else{

      if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
      {
        return gridContrlColLabel_v[col - iColInFirst];
      }
      else
        return gridContrlColLabel_[col - iColInFirst];
      
    }
}

wxString
CSCDramCGridTable::GetColLabelValueInCol(int iCol, int subCol)
{
    if (subCol == 0) {
        return gridColLabelAll[0] + " " + m_colLabels[iCol];
    } else {
        return gridColLabelAll[subCol];
    }
}

wxString
CSCDramCGridTable::GetValue(int row, int col)
{
    unsigned int iValue = GetValueAsLong(row, col);
    int iColInFirst = m_iChnlGroups * m_nColsInOneCol;

    if (col < iColInFirst)
        return iValue ? "1" : "0";      //return   wxString::Format("%d", iValue); //if channel //     

    int iCol = GetNumberCols() - col - 1;

    if(col == iColInFirst )//OP_CODE 
    {
      if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
      {
        return m_arrFormats[GetFormatIndex(iValue)];
      }
      else
      {
        return wxString::Format("0x%X", iValue);
      }
      
    }
    else
    if (iCol == 2 /*CSCDramC::CLN_STIL */  ||
        iCol == 3 /*CSCDramC::CLN_OPERAND */ )
        return wxString::Format("0x%X", iValue);
    else
        return wxString::Format("%d", iValue);

    assert(false);
    return "";
}

void
CSCDramCGridTable::SetValue(int row, int col, const wxString & value)
{
  unsigned int iValue = 0;
  
  if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
  {
    int iColInFirst = m_iChnlGroups * m_nColsInOneCol;
    if(col == iColInFirst )//OP_CODE 
    {
      iValue = m_arrFormatsValue[GetFormatIndex(value)];
    }
    else      
      CSCBuCommon::Str2Uint(iValue, value);
  }
  else
  {
    CSCBuCommon::Str2Uint(iValue, value);
  }
  
  
  SetValueAsLong(row, col, iValue);
}


int
CSCDramCGridTable::GetFormatIndex(wxString strName)
{
  for( int i = 0; i< OPCODE_CONUT; ++i)
  {
    if(strcmp(m_arrFormats[i],strName.c_str()) == 0)
      return i;//m_arrFormatsValue[i];
  }
  
  assert(0);
  return 0;
}

int
CSCDramCGridTable::GetFormatIndex(int iValue)
{
  for( int i = 0; i< OPCODE_CONUT; ++i)
  {
    if( m_arrFormatsValue[i] == iValue)
      return i;//m_arrFormats[i];
  }
  
  return OPCODE_CONUT - 1;
}

long
CSCDramCGridTable::GetValueAsLong(int row, int col)
{
    unsigned int *pUintArry = TableRowData(row);
    int uiCtrl = GetNumberCols() - col - 1;
    unsigned int uiMsb, uiLsb;

    if (uiCtrl < GetCtrlsCount()){
        if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
        {
          uiLsb = CSCDramC::sm_arrCtrlStartBit_v[uiCtrl];
          uiMsb = uiLsb + CSCDramC::sm_arrCtrlBits_v[uiCtrl] - 1;
        }
        else
        {
           uiLsb = CSCDramC::sm_arrCtrlStartBit_[uiCtrl];
           uiMsb = uiLsb + CSCDramC::sm_arrCtrlBits_[uiCtrl] - 1;
        }
        
    } else {

      if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
      {
        uiLsb = uiMsb = col + CSCDramC::sm_iCtrlBits_v;
      }
      else
      {
        uiLsb = uiMsb = col + CSCDramC::sm_iCtrlBits_;
      }
    }
    return CSCBuCommon::getUintArryBits(pUintArry, uiMsb, uiLsb);

}

int
CSCDramCGridTable::GetCtrlsCount()
{
  if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
  {
    return CSCDramC::CTRLS-1;
  }
  else
    return CSCDramC::CTRLS;
}

void
CSCDramCGridTable::SetValueAsLong(int row, int col, long value)
{
    unsigned int *pUintArry = TableRowData(row);
    int uiCtrl = GetNumberCols() - col - 1;
    unsigned int uiMsb, uiLsb;

    if (uiCtrl < GetCtrlsCount()){
        
        if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
        {
          uiLsb = CSCDramC::sm_arrCtrlStartBit_v[uiCtrl];
          uiMsb = uiLsb + CSCDramC::sm_arrCtrlBits_v[uiCtrl] - 1;
        }
        else
        {
          uiLsb = CSCDramC::sm_arrCtrlStartBit_[uiCtrl];
          uiMsb = uiLsb + CSCDramC::sm_arrCtrlBits_[uiCtrl] - 1;
        }
        
    } else {
      
      if(m_firmwareLevel == CSCInstDpin96::keDpin96_VMC)
      {
        uiLsb = uiMsb = col + CSCDramC::sm_iCtrlBits_v;
      }
      else
      {
        uiLsb = uiMsb = col + CSCDramC::sm_iCtrlBits_;
      }
      
    }

    CSCBuCommon::setUintArryBits(value, pUintArry, uiMsb, uiLsb);
}


///===============================================================================
//      CSCDramCGridCellChoiceEditor          
//===============================================================================

CSCDramCGridCellChoiceEditor::CSCDramCGridCellChoiceEditor(CSCRBitGridTable * pGridTable, size_t count, const wxString choices[]):
CSCRBitGridCellChoiceEditor(pGridTable,count, choices)
{
};


void
CSCDramCGridCellChoiceEditor::BeginEdit(int row, int col, wxGrid * grid)
{
#ifndef BU_WXWIN_2_8
    wxASSERT_MSG(m_control,
                 wxT
                 ("The CSCDramCGridCellChoiceEditor must be Created first!"));

    wxComboBox *pCombo = Combo();

    int iValue = m_pGridTable->GetValueAsLong(row, col);

    pCombo->SetSelection(CSCDramCGridTable::GetFormatIndex(iValue));
    pCombo->SetInsertionPointEnd();
    pCombo->SetFocus();

#else

    wxASSERT_MSG(m_control,
                 wxT("The wxGridCellEditor must be created first!"));

    wxGridCellEditorEvtHandler* evtHandler = NULL;
    if (m_control)
        evtHandler = wxDynamicCast(m_control->GetEventHandler(), wxGridCellEditorEvtHandler);

    // Don't immediately end if we get a kill focus event within BeginEdit
    if (evtHandler)
        evtHandler->SetInSetFocus(true);

    int iValue = m_pGridTable->GetValueAsLong(row, col);

    Combo()->SetSelection(CSCDramCGridTable::GetFormatIndex(iValue));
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
CSCDramCGridCellChoiceEditor::EndEdit(int row, int col, wxGrid * grid)
{
    int pos = Combo()->GetSelection();

    int iValue = int (m_pGridTable->GetValueAsLong(row, col));
    bool changed = pos != CSCDramCGridTable::GetFormatIndex(iValue);
    
    if (changed)
    {
      iValue = CSCDramCGridTable::m_arrFormatsValue[pos];
      grid->GetTable()->SetValueAsLong(row, col, iValue);
    }

    return changed;
}
//===============================================================================
//      CSCDramCGridCellEditor          
//===============================================================================

bool
CSCDramCGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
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
        bool bValid = false;
        unsigned int uiData = (unsigned int) -1;
        int iCol = grid->GetCols() - col - 1;

        int iCtrlCol = 0;
        if(m_pGridTable->GetFirmwareLevel() == CSCInstDpin96::keDpin96_VMC)
        {
          iCtrlCol = sizeof(CSCDramCGridTable::gridContrlColLabel_v) / sizeof(wxString);        
        }else{
          iCtrlCol = sizeof(CSCDramCGridTable::gridContrlColLabel_) / sizeof(wxString);        
        }
        

        if (iCol < iCtrlCol) {
            if (!CSCBuCommon::Str2Uint(uiData, text.c_str())) {
                GridMessageBox(grid,
                               wxString::Format(wxT("'%s' : invalid value"),
                                                text.c_str()));
                return false;
            }

            switch (iCol) {
             case 0:           //CSCDramC::CLN_FSET:
             case 1:           //CSCDramC::CLN_TSET:
                 bValid = uiData >= 0 && uiData <= 0xFF;
                 break;
             case 2:           //CSCDramC::CLN_STIL:
                 bValid = uiData >= 0 && uiData <= 0xFFFF;
                 break;
             case 3:           //CSCDramC::CLN_OPERAND:
                 bValid = uiData >= 0 && uiData <= 0xFFFFFFFF;
                 break;
             case 4:           //CSCDramC::CLN_STORE_VECTOR:        
             case 5:           //CSCDramC::CLN_SCOPE:      
             case 6:           //CSCDramC::CLN_IGNORE_FAIL:
             case 7:           //CSCDramC::CLN_CYCLE_TYPE_ERROR:      
             case 8:           //CSCDramC::CLN_CYCLE_TYPE_DATA:
             case 9:           //CSCDramC::CLN_FC_START:
             case 10:          //CSCDramC::CLN_FC_END:
             case 11:          //CSCDramC::CLN_ASSERT_SCAN_DATA:
                 bValid = uiData >= 0 && uiData <= 0x1;
                 break;
             case 12:          //CSCDramC::CLN_OP_CODE:
                 bValid = uiData >= 0 && uiData <= 0xF;
                 break;
            }
        } else {
            bValid = text == "1" || text == "0";
            if (bValid)
                uiData = text == "1";
        }

        if (!bValid) {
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


//===============================================================================
//      CSCDramCFailCapView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCDramCFailCapView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCDramCFailCapView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCDramCFailCapView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


CSCDramCFailCapView::CSCDramCFailCapView():
CSCInteractView()
{
}

CSCDramCFailCapView::~CSCDramCFailCapView()
{

}

int
CSCDramCFailCapView::CtrlsColsNum(int context_mode)
{
  switch(context_mode){
  case 0: return 4;
  case 1: return 5;
  case 2:
  case 3: return 4;
  default: return 4;//to mean case 0?
  }
}
void
CSCDramCFailCapView::CreateView()
{
  CSCDramCFailCapDoc *pDoc = ((CSCDramCFailCapDoc *) GetDocument());
  CSCDramFailCapC* pMem = ((CSCDramFailCapC*)pDoc->GetMemory());
  int mode = ((CSCDramFailCapC*)pDoc->GetMemory())->GetContextMode();  
  
  int iCtrlColsNum = CtrlsColsNum(mode);
    m_pGrid =
        new CSCDramFailCapGrid(iCtrlColsNum, m_pChildFrame, -1, wxPoint(0, 0),
                               wxSize(50, 50));
    m_pGrid->SetDefaultCellTextColour(CSCDramView::m_TextInitClr);
    m_pGrid->SetDefaultCellBackgroundColour(CSCDramView::m_BackClr);


    int iAddrBeg, iAddrEnd;

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    int iChnlGrps = pDoc->GetChnlGrps();

    wxArrayString arChannels;

    GetChannels(arChannels);

    unsigned int *pCtrlColWidths;
    int iCtrlCols;
    if(mode==1)
    {
      //{28,1,1,8,8}
      iCtrlCols = 5;
      pCtrlColWidths = new unsigned int[iCtrlCols];
      pCtrlColWidths[0] = 28; pCtrlColWidths[1] = 1; pCtrlColWidths[2] = 1; pCtrlColWidths[3] = 8; pCtrlColWidths[4] = 8;
      
    }
    else
    {
      iCtrlCols = 4;
      pCtrlColWidths = new unsigned int[iCtrlCols];    

      if(mode==2 || mode == 3)              
      {
        //{1,1,10,32}
        pCtrlColWidths[0] = 1; pCtrlColWidths[1] = 1; pCtrlColWidths[2] = 10; pCtrlColWidths[3] = 32;
      }
      else        // mode ==0 or other than 1,2,3
      {
        //{28,1,1,16}
        pCtrlColWidths[0] = 28; pCtrlColWidths[1] = 1; pCtrlColWidths[2] = 1; pCtrlColWidths[3] = 16; 
      }
      
    }
    int iCols = iChnlGrps + iCtrlCols;
    unsigned int *pColWidths = new unsigned int[iCols];

    int i;

    for (i = 0; i < iCtrlCols; ++i)
        pColWidths[i] = pCtrlColWidths[i];
    for (; i < iCols; ++i)
        pColWidths[i] = 1;

    CSCDramCFailCapGridTable *table =
        new CSCDramCFailCapGridTable((CSCDramFailCapGrid *) m_pGrid,
                                     iAddrBeg, iAddrEnd, eAddrRadix,
                                     iCols, arChannels, pColWidths
                                     , pMem
                                     );
    delete [] pCtrlColWidths;
    delete [] pColWidths;

//???
//  m_pGrid->SetDefaultEditor();
//  m_pGrid->SetDefaultRenderer();
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
                              new CSCDramGridCellRenderer(),
                              new CSCDramCFailCapGridCellEditor(
                              mode
                              ));


    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

    ((CSCDramFailCapGrid *) m_pGrid)->SetColWidths();
    SetCtrlColWidths(mode);

    //m_pGrid->ForceRefresh();

///////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();
    
	CSCGridColumnLabelItem *pItem;

	for(i=0; i < iCtrlColsNum; i++)
		pItem = pHorizHeader->AppendItem(table->GetContrlColLabels()[i]);

	pItem = pHorizHeader->AppendItem("Channel");
	pItem->SetChildsHeightFactor(1./2);

    int iChannCount = arChannels.GetCount();
	for(i=0; i < iChannCount; i++)
		pItem->AppendItem(arChannels[i]);

	pHorizHeader->Init();

}

void
CSCDramCFailCapView::SetCtrlColWidths( int mode)
{
  switch(mode){
  case 1:
    m_pGrid->SetColumnWidth(0, 100);
    break;
  case 2:case 3:
    m_pGrid->SetColumnWidth(3, 100);
    break;
  }
}

void
CSCDramCFailCapView::AddrRadixChange(wxString strAddrRadix)
{
    CSCRBitGridTable *pTable = (CSCRBitGridTable *) (GetGrid()->GetTable());

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}


void
CSCDramCFailCapView::OnCellValueChanged(wxGridEvent & event)
{
    int iRow = event.GetRow();
    int iCol = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    m_pMainFrame->EnableDebug(false);
    ((CSCDramFailCapC *) ((CSCDramCFailCapDoc *) GetDocument())->
     GetMemory())->WriteMem(iRow, iCol);
    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
}


//===============================================================================
//      CSCDramCFailCapGridTable          
//===============================================================================
wxString
CSCDramCFailCapGridTable::gridContrlColLabel_0[] =
    { "Cycle", "DUT data", "DUT P/F", "STIL" };

wxString
CSCDramCFailCapGridTable::gridContrlColLabel_1[] =
    { "vector_addr", "D-tag", "F-tag", "tset", "fset" };

wxString
CSCDramCFailCapGridTable::gridContrlColLabel_2[] =
    { "D-tag", "F-tag", "zero", "cycle_count" };

wxString
CSCDramCFailCapGridTable::gridContrlColLabel_3[] =
    { "D-tag", " F-tag", "zero", "xyz_address" };

CSCDramCFailCapGridTable::CSCDramCFailCapGridTable(CSCDramFailCapGrid * pGrid,
                                                   int iFrom, int iTo,
                                                   CSCBuCommon::
                                                   EDataRadix eAddrRadix,
                                                   int iCols,
                                                   const wxArrayString &
                                                   arColLabels,
                                                   unsigned int *pColWidths
                                                   ,CSCDramFailCapC* pMem
                                                   ):
CSCDramFailCapGridTable(pGrid, iFrom, iTo, eAddrRadix, iCols, arColLabels,
                        pColWidths)
{
  m_pMemory = pMem;
  m_contextMode = m_pMemory->GetContextMode();

  switch(m_contextMode){
  case 0: pgridContrlColLabel = gridContrlColLabel_0;break;
  case 1: pgridContrlColLabel = gridContrlColLabel_1;break;
  case 2: pgridContrlColLabel = gridContrlColLabel_2;break;
  case 3: pgridContrlColLabel = gridContrlColLabel_3;break;
  default:
    pgridContrlColLabel = gridContrlColLabel_0;break;
  }

  m_iColInFirst = CSCDramCFailCapView::CtrlsColsNum(m_contextMode);//sizeof(gridContrlColLabel) / sizeof(wxString);
};

CSCDramCFailCapGridTable::~CSCDramCFailCapGridTable()
{

}

wxString
CSCDramCFailCapGridTable::GetColLabelValue(int col)
{
    if (col < m_iColInFirst) {
        return pgridContrlColLabel[col];
    } else {
        return m_colLabels[col - m_iColInFirst];
    }
}

bool
CSCDramCFailCapGridTable::ShowHex(int col)
{
  bool bHex = false;
  switch(m_contextMode){
  case 0:
    {
      bHex = (col == 3);
      break;
    }
  case 1:
    {
      bHex = ( col == 0 || col == 3 || col == 4);      
      break;
    }
  case 3:
    {
      bHex = (col == 3);
      break;
    }    
  }
  
  return bHex;
}
wxString
CSCDramCFailCapGridTable::GetValue(int row, int col)
{
    unsigned int iValue = GetValueAsLong(row, col);
    if (ShowHex(col))
    {
        return wxString::Format("0x%X", iValue);
    } else {
      return wxString::Format("%u", iValue);
    }

    assert(false);
    return "";
}

long
CSCDramCFailCapGridTable::GetValueAsLong(int row, int col)
{
    int CTRLS = m_iColInFirst;//CSCDramFailCapC::CTRLS
    unsigned int *pUintArry = TableRowData(row);
    int uiCtrl = CTRLS - col - 1;
    unsigned int uiMsb, uiLsb;

    if (col < CTRLS) {
      m_pMemory->CtrlMsbLsb(uiCtrl, uiMsb, uiLsb);
        uiLsb -= CSCDramFailCapC::sm_iChnlDataBits;
        uiMsb -= CSCDramFailCapC::sm_iChnlDataBits;
    } else {        
        uiLsb = uiMsb =
            col - CTRLS + CSCDramFailCapC::sm_iLastCtrlBit;
    }
    return CSCBuCommon::getUintArryBits(pUintArry, uiMsb, uiLsb);
}

void
CSCDramCFailCapGridTable::SetValueAsLong(int row, int col, long value)
{
    int CTRLS = m_iColInFirst;

    unsigned int *pUintArry = TableRowData(row);
    int uiCtrl = CTRLS - col - 1;
    unsigned int uiMsb, uiLsb;

    if (col < CTRLS) {
      m_pMemory->CtrlMsbLsb(uiCtrl, uiMsb, uiLsb);
        uiLsb -= CSCDramFailCapC::sm_iChnlDataBits;
        uiMsb -= CSCDramFailCapC::sm_iChnlDataBits;
    } else {        
        uiLsb = uiMsb =
            col - CTRLS + CSCDramFailCapC::sm_iLastCtrlBit;
    }

    CSCBuCommon::setUintArryBits(value, pUintArry, uiMsb, uiLsb);
}

//===============================================================================
//      CSCDramCFailCapGridCellEditor          
//===============================================================================
bool
CSCDramCFailCapGridCellEditor::Valid(int col, unsigned int uiData)
{
  bool bValid = false;
  unsigned int ranges_0[4][2]={ {0,0xFFFFFFF}, {0,0x1}, {0,0x1}, {0,0xFFFF}};
  unsigned int ranges_1[5][2]={ {0,0xFFFFFFF}, {0,0x1}, {0,0x1}, {0,0xFF},{0,0xFF}};
  unsigned int ranges_2[4][2]={ {0,0x1}, {0,0x1}, {0,0x3FF}, {0xFFFFFFFF}};

  int CTRLS = CSCDramCFailCapView::CtrlsColsNum(m_ContextMode);

  if(col>=CTRLS){
    bValid = uiData >= 0 && uiData <= 0x1;
  }
  else{    
  switch(m_ContextMode){
  case 1:
      bValid = uiData >= ranges_1[col][0] && uiData <= ranges_1[col][1];
    break;
  case 2:
  case 3:
    bValid = uiData >= ranges_2[col][0] && uiData <= ranges_2[col][1];
    break;
  case 0:
  default:
    bValid = uiData >= ranges_0[col][0] && uiData <= ranges_0[col][1];
    break;
  }
  }
  return bValid;
}

bool
CSCDramCFailCapGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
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
        bool bValid = false;
        unsigned int uiData = (unsigned int) -1;


        if (!CSCBuCommon::Str2Uint(uiData, text.c_str())) {
            GridMessageBox(grid,
                           wxString::Format(wxT("'%s' : invalid value"),
                                            text.c_str()));
            return false;
        }
        bValid = Valid(col, uiData);

        if (!bValid) {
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
