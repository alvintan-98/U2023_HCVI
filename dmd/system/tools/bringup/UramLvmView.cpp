// UramLvmView.cpp: implementation of the CSCUramLvmView class.
//
//////////////////////////////////////////////////////////////////////

#include <wx/spinctrl.h>
#include <wx/textctrl.h>
#include <wx/valtext.h>
#include <wx/tokenzr.h>
#ifdef BU_WXWIN_2_8
#include <wx/dcclient.h>
#endif

#include "Uram.h"

using namespace std;
using namespace ngrid;

#include "UramLvmView.h"
#include "UramLvmDoc.h"
#include "BringupFrame.h"
#include "GridHorizontalHeader.h"
#include <wx/string.h>


#ifndef BU_WXWIN_2_8
#define Contains Inside
#endif

wxString
    CSCUramLvmGridTable::m_sOPCs[] = {
    "INC",
    "BRA",
    "CALL",
    "RET",
    "INCC",
    "BRAC",
    "CALLC",
    "RETC",
};

wxString
    CSCUramLvmGridTable::m_sLD_OPCs[] = {
    "LCE",
    "LCP",
    "LCI",
    "LCC",
    "LC",
    "spare",
    "LRP",
    "LLC",
    "LRR",
    "LIA",
    "LCYC",
    "LCYCC",
    "LCOM",
    "LSF",
    "LCF",
    "LFE",
    "LSW",
    "LANC",
    "LBBR",
    "LDRAM",
    "LMDR"
};

wxString
    CSCUramLvmGridTable::m_sEMU_MEM_SELs[] = {
    "SRAM0 = EMU0",
    "SRAM1 = EMU0",
    "SRAM0 = EMU1",
    "SRAM1 = EMU1",
    "SRAM0 = EMU0; SRAM0 = EMU1",
    "SRAM0 = EMU0; SRAM1 = EMU1",
    "SRAM1 = EMU0; SRAM0 = EMU1",
    "SRAM1 = EMU0; SRAM1 = EMU1"
};

wxString
    CSCUramLvmGridTable::m_sMD_MDF_SELs[] = {
    "PG_MD_FDUT[0]",
    "PG_MD_FDUT[1]",
    "PG_MD_FDUT[2]",
    "PG_MD_FDUT[3]",
    "PG_MD_FDUT[4]",
    "PG_MD_FDUT[5]",
    "PG_MD_FDUT[6]",
    "PG_MD_FDUT[7]",
    "OR of all DUT fail",
    "AND of all DUT fail",
    "PG_MD_FDUT[0] OR _MD_FDUT[1]",
    "PG_MD_FDUT[0] AND _MD_FDUT[1]",
    "PG_MD_DDUT[0] OR _MD_DDUT[1]",
    "PG_MD_DDUT[0] AND _MD_DDUT[1]",
    "PG_MD_DDUT[0]",
    "PG_MD_DDUT[1]"
};

wxString
    CSCUramLvmGridTable::gridColTopLabel[] = {
    "OPC",                      //PG_URAM0
    "TS", "FS", "Source\n Select", "RPT", "Load Data", "STOP",  //PG_URAM7
    "STOP-FAIL", "STOP-MAT", "PF-EN", "BRA-NO-PF", "BRA-PF", "SCOP", "STV", "IGNF", "LVM-EN", "Per-Pin Fail Counters",     //PG_URAM8
    "UR9/\nStart Addr",         //PG_URAM9
    "UR10/\nCyc Cnt",           //PG_URAM10
    "LVM-CNTR-EN", "DBM-EN", "ECR-EN",  //PG_URAM11
    "UR_MAT (Cnt)", "LD_OPC", "EM_CFG_SEL", "REF-LD-EN", "REF-CNT-EN",  //PG_URAM12
    "Repeat loop Cnt", "RST-MAT", "EMU Mem Sel", "MD_MDF_SEL", "MD-SET-EN", "MD_SET_SEL", "CYC-CNT-EN" //PG_URAM13
};

wxString
    CSCUramLvmGridTable::gridColLabel[] = {
    "OPC",                      //PG_URAM0
    "TS", "FS", "Source\n Select", "RPT", "Load Data", "STOP",  //PG_URAM7
    "STOP-FAIL", "STOP-MAT", "PF-EN", "BRA-NO-PF", "BRA-PF", "SCOP", "STV", "IGNF", "LVM-EN", "FC-A-EN", "FC-A-RST", "FC-B-EN", "FC-B-RST",     //PG_URAM8
    "UR9/\nStart Addr",         //PG_URAM9
    "UR10/\nCyc Cnt",           //PG_URAM10
    "LVM-CNTR-EN", "DBM-EN", "ECR-EN",  //PG_URAM11
    "UR_MAT (Cnt)", "LD_OPC", "EM_CFG_SEL", "REF-LD-EN", "REF-CNT-EN",  //PG_URAM12
    "0", "1", "2", "3", "RST-MAT", "EMU Mem Sel", "MD_MDF_SEL", "MD-SET-EN", "MD_SET_SEL", "CYC-CNT-EN" //PG_URAM13
};


IMPLEMENT_DYNAMIC_CLASS(CSCUramLvmView, CSCInteractView)
/* *INDENT-OFF* */
BEGIN_EVENT_TABLE(CSCUramLvmView, CSCInteractView)
  EVT_GRID_CELL_CHANGE( CSCUramLvmView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */


     wxColour
     CSCUramLvmView::m_BackClr(0xDC, 0xE1, 0xEE);
     wxColour
     CSCUramLvmView::m_DisBackClr(0xCC, 0xD1, 0xDE);
     wxColour
     CSCUramLvmView::m_clrDisable(192, 192, 192);

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCUramLvmView::CSCUramLvmView()
{

}

CSCUramLvmView::~CSCUramLvmView()
{

}

void
CSCUramLvmView::CreateView()
{
    m_pGrid =
        new CSCUramLvmGrid((wxWindow *) m_pChildFrame, -1, wxPoint(0, 0),
                           wxSize(50, 50));
    m_pGrid->EnableDragRowSize(false);
    m_pGrid->SetColLabelSize(190);
    m_pGrid->SetDefaultCellBackgroundColour(m_BackClr);
    m_pGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    m_pGrid->SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    int iAddrBeg, iAddrEnd;
    CSCUramLvmDoc *pDoc = ((CSCUramLvmDoc *) GetDocument());

    pDoc->GetMemAddrRange(iAddrBeg, iAddrEnd);

    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(pDoc->GetAddrRadix());

    unsigned int pColWidths[] =
        { 3, 8, 8, 8, 1, 40, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 32, 32,
1, 1, 1, 16, 5, 2, 1, 1, 1, 1, 1, 1, 1, 3, 4, 1, 2, 1 };
    CSCUramLvmGridTable *table =
        new CSCUramLvmGridTable((CSCUramLvmGrid *) m_pGrid, iAddrBeg,
                                iAddrEnd, eAddrRadix, pColWidths);

    m_pGrid->SetTable(table, TRUE);
    m_pGrid->SetMargins(0, 0);

     /**/ unsigned int pColIndices[] = { CSCUramLvmGridTable::LD_DAT,
        CSCUramLvmGridTable::PF_EN,
        CSCUramLvmGridTable::EM_CFG_SEL,
        CSCUramLvmGridTable::MD_SET_SEL
    };
    int size = sizeof(pColIndices) / sizeof(unsigned int);

    table->SetAttrCols(pColIndices, size, false);
     /**/
        m_pGrid->RegisterDataType(wxGRID_VALUE_LONG,
                                  new CSCRBitGridCellRenderer(),
                                  new CSCUramLvmGridCellEditor(table));


    m_pGrid->RegisterDataType(wxGRID_VALUE_LONG_LONG,
                              new CSCRBitGridCellRenderer(),
                              new CSCUramLvmGridCellEditor(table));

#ifndef __WXMSW__
    m_pGrid->RegisterDataType(wxGRID_VALUE_BOOL,
                              new CSCGridCellBoolRenderer(),
                              new wxGridCellBoolEditor());
#endif

    m_pGrid->RegisterDataType(wxGRID_VALUE_CHOICE,
                              new CSCRBitGridCellRenderer(),
                              new CSCRBitGridCellChoiceEditor(table));

    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::RPT, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::STOP, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::STOP_FAIL, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::STOP_MAT, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::PF_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::BRA_NO_PF, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::BRA_PF, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::SCOP, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::STV, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::IGNF, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::LVM_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::FC_A_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::FC_A_RST, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::FC_B_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::FC_B_RST, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::LVM_CNTR_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::DBM_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::ECR_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::REF_LD_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::REF_CNT_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::RST_LC0, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::RST_LC1, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::RST_LC2, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::RST_LC3, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::RST_MAT, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::MD_SET_EN, 30);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::CYC_CNT_EN, 30);

    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::OPC, 75);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::TS, 60);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::FS, 60);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::SS, 60);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::LD_DAT, 120);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::PG_URAM9, 100);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::PG_URAM10, 100);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::MAT, 100);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::EM_CFG_SEL, 100);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::EMU_MEM_SEL, 240);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::MD_MDF_SEL, 250);
    m_pGrid->SetColumnWidth(CSCUramLvmGridTable::MD_SET_SEL, 100);

    wxGridCellAttr *attr = new wxGridCellAttr;

    attr->SetEditor(new CSCRBitGridCellChoiceEditor(table,
                                                    sizeof
                                                    (CSCUramLvmGridTable::
                                                     m_sOPCs) /
                                                    sizeof(wxString),
                                                    CSCUramLvmGridTable::
                                                    m_sOPCs));
    m_pGrid->SetColAttr(CSCUramLvmGridTable::OPC, attr);

    attr = new wxGridCellAttr;
    attr->SetEditor(new CSCRBitGridCellChoiceEditor(table,
                                                    sizeof
                                                    (CSCUramLvmGridTable::
                                                     m_sLD_OPCs) /
                                                    sizeof(wxString),
                                                    CSCUramLvmGridTable::
                                                    m_sLD_OPCs));
    m_pGrid->SetColAttr(CSCUramLvmGridTable::LD_OPC, attr);

    attr = new wxGridCellAttr;
    attr->SetEditor(new CSCRBitGridCellChoiceEditor(table,
                                                    sizeof
                                                    (CSCUramLvmGridTable::
                                                     m_sEMU_MEM_SELs) /
                                                    sizeof(wxString),
                                                    CSCUramLvmGridTable::
                                                    m_sEMU_MEM_SELs));
    m_pGrid->SetColAttr(CSCUramLvmGridTable::EMU_MEM_SEL, attr);

    attr = new wxGridCellAttr;
    attr->SetEditor(new CSCRBitGridCellChoiceEditor(table,
                                                    sizeof
                                                    (CSCUramLvmGridTable::
                                                     m_sMD_MDF_SELs) /
                                                    sizeof(wxString),
                                                    CSCUramLvmGridTable::
                                                    m_sMD_MDF_SELs));
    m_pGrid->SetColAttr(CSCUramLvmGridTable::MD_MDF_SEL, attr);

/////////////////

	static
	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();
	int iTopLabels = sizeof(CSCUramLvmGridTable::gridColTopLabel) / sizeof(wxString);

	int iColNum =0;

	int t;
	for (t = 0; t < iTopLabels; t++)
	{
		CSCGridColumnLabelItem *pItem1;

		if(t == CSCUramLvmGridTable::PER_PIN_FAIL_CNT)
		{
			pItem1 = pHorizHeader->AppendItem(CSCUramLvmGridTable::gridColTopLabel[t]);

			pItem1->SetChildsHeightFactor(4./5);

			for(; iColNum < CSCUramLvmGridTable::PG_URAM9; iColNum++)
				pItem1->AppendItem(CSCUramLvmGridTable::gridColLabel[iColNum], wxALIGN_CENTER, wxALIGN_BOTTOM, wxVERTICAL);

			continue;
		}
		else if (t == CSCUramLvmGridTable::REPEAT_LOOP_CNT)
		{
			pItem1 = pHorizHeader->AppendItem(CSCUramLvmGridTable::gridColTopLabel[t]);

			pItem1->SetChildsHeightFactor(4./5);

			for(; iColNum < CSCUramLvmGridTable::RST_MAT; iColNum++)
				pItem1->AppendItem(CSCUramLvmGridTable::gridColLabel[iColNum], wxALIGN_CENTER, wxALIGN_BOTTOM, wxVERTICAL);

			continue;
		}
		else
		{
			wxOrientation eOrient= pColWidths[iColNum]==1 ? wxVERTICAL : wxHORIZONTAL;

			pHorizHeader->AppendItem(CSCUramLvmGridTable::gridColTopLabel[t], wxALIGN_CENTER, wxALIGN_BOTTOM, eOrient);
		}

		iColNum++;
	}

	pHorizHeader->Init();
}

void
CSCUramLvmView::AddrRadixChange(wxString strAddrRadix)
{
    CSCBitGridTable *pTable = (CSCBitGridTable *) (GetGrid()->GetTable());      // CSCUramLvmGridTable

    CSCInteractDoc *pDoc = (CSCInteractDoc *) GetDocument();

    pDoc->SetAddrRadix(strAddrRadix);
    CSCBuCommon::EDataRadix eAddrRadix = AddrRadix(strAddrRadix);
    pTable->SetAddrRadix(eAddrRadix);
    GetGrid()->ForceRefresh();
}

void
CSCUramLvmView::OnCellValueChanged(wxGridEvent & event)
{
    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());
    int iRow = event.GetRow();
    int iCol = event.GetCol();
    CSCUramLvm *pUramLvm =
        ((CSCUramLvm *) ((CSCUramLvmDoc *) GetDocument())->GetMemory());
    CSCUramLvmGridTable *pGridTbl =
        (CSCUramLvmGridTable *) m_pGrid->GetTable();
    unsigned int uiVal(0);

    if (iCol != CSCUramLvmGridTable::LD_DAT)
        uiVal = pGridTbl->GetValueAsLong(iRow, iCol);

    m_pMainFrame->EnableDebug(false);
    pUramLvm->WriteMem(iRow, iCol);

    switch (iCol) {
     case CSCUramLvmGridTable::RPT:
         m_pGrid->SetReadOnly(iRow, CSCUramLvmGridTable::LD_DAT, !uiVal);
         m_pGrid->SetCellTextColour(iRow, CSCUramLvmGridTable::LD_DAT,
                                    uiVal ? *wxBLACK : CSCUramLvmView::
                                    m_clrDisable);
         break;
     case CSCUramLvmGridTable::PF_EN:
     case CSCUramLvmGridTable::BRA_NO_PF:
     case CSCUramLvmGridTable::BRA_PF:
         pUramLvm->Enable_PF_EN(iRow);
         break;
     case CSCUramLvmGridTable::EM_CFG_SEL:
         m_pGrid->SetCellTextColour(iRow, iCol, uiVal ? *wxRED : *wxBLACK);
         break;
     case CSCUramLvmGridTable::MD_SET_EN:
         m_pGrid->SetReadOnly(iRow, CSCUramLvmGridTable::MD_SET_SEL, !uiVal);
         m_pGrid->SetCellTextColour(iRow, CSCUramLvmGridTable::MD_SET_SEL,
                                    uiVal ? *wxBLACK : CSCUramLvmView::
                                    m_clrDisable);
         break;
    }

    m_pMainFrame->EnableDebug(true);
    m_pGrid->ForceRefresh();
}

////////////////////////////////////////////////////////////////////////////////////////////
//          CSCUramLvmGrid
////////////////////////////////////////////////////////////////////////////////////////////

CSCUramLvmGrid::CSCUramLvmGrid(wxWindow * parent, wxWindowID id,
                               const wxPoint & pos, const wxSize & size,
                               long style, const wxString & name):
CSCGrid(parent, id, pos, size, style, name)
{
    m_nColsInOne = 4;           //in 2 cases

    //SetDefaultCellBackgroundColour(wxColour(0xFF,0xFF,0xE7));
    //SetCornerLabel("Channels");

};
int
CSCUramLvmGrid::GetColLabelTextOrientation(int col)
{
  if(col==-1)
    return wxGrid::GetColLabelTextOrientation();

  wxString *pStr;

  if (((CSCUramLvmGridTable *) m_table)->GetType((CSCUramLvmGridTable::Columns) col,pStr)
    == CSCUramLvmGridTable::check)
    return wxVERTICAL;

  return wxHORIZONTAL;
}


int
CSCUramLvmGrid::GetStartColumn(int dragRowOrCol)
{
    if (dragRowOrCol >= CSCUramLvmGridTable::FC_A_EN  && dragRowOrCol <= CSCUramLvmGridTable::FC_B_RST)
		return CSCUramLvmGridTable::FC_A_EN;
	else if(dragRowOrCol >= CSCUramLvmGridTable::RST_LC0 && dragRowOrCol <= CSCUramLvmGridTable::RST_LC3)
		return CSCUramLvmGridTable::RST_LC0;
	else
		return dragRowOrCol;
}


/////////////////////////////////////////////////////////////////////////////////////
//                            CSCUramLvmGridTable
///////////////////////////////////////////////////////////////////////////////////

CSCUramLvmGridTable::CSCUramLvmGridTable(CSCUramLvmGrid * pGrid, int iFrom, int iTo, CSCBuCommon::EDataRadix eAddrRadix, unsigned int *pColWidths):
CSCRBitLLGridTable(iTo - iFrom + 1, 40, pColWidths),
m_iFrom(iFrom), m_iTo(iTo)
{
    SetAddrRadix(eAddrRadix);
    m_pGrid = pGrid;

    //int numRows = iTo - iFrom + 1;
    //int numCols = 40;//? gridColLabel;

    m_sOPC_Choices = "INC,BRA,CALL,RET,INCC,BRAC,CALLC,RETC";

    m_sLD_OPC_Choices = "\
LCE,LCP,LCI,LCC,LC,spare, LRP,LLC,LRR,LIA,LCYC,LCYCC,LCOM,LSF,LCF,\
LFE,LSW,LANC,LBBR,LDRAM,LMDR";

    m_sEMU_MEM_SEL_Choices = "\
SRAM0 = EMU0,\
SRAM1 = EMU0,\
SRAM0 = EMU1,\
SRAM1 = EMU1,\
SRAM0 = EMU0; SRAM0 = EMU1,\
SRAM0 = EMU0; SRAM1 = EMU1,\
SRAM1 = EMU0; SRAM0 = EMU1,\
SRAM1 = EMU0; SRAM1 = EMU1";
//','- delimiter which separate tokens in the string

    m_sMD_MDF_SEL_Choices = "PG_MD_FDUT[0],\
PG_MD_FDUT[1],\
PG_MD_FDUT[2],\
PG_MD_FDUT[3],\
PG_MD_FDUT[4],\
PG_MD_FDUT[5],\
PG_MD_FDUT[6],\
PG_MD_FDUT[7],\
OR of all DUT fail,\
AND of all DUT fail,\
PG_MD_FDUT[0] OR _MD_FDUT[1],\
PG_MD_FDUT[0] AND _MD_FDUT[1],\
PG_MD_DDUT[0] OR _MD_DDUT[1],\
PG_MD_DDUT[0] AND _MD_DDUT[1],\
PG_MD_DDUT[0],\
PG_MD_DDUT[1]";

};
wxString
CSCUramLvmGridTable::GetValue(int row, int col)
{
    ULLONG ullValue(0);
    long lValue(0);

    if (col == LD_DAT)
        ullValue = GetValueAsLongLong(row, col);
    else
        lValue = GetValueAsLong(row, col);

    wxString *pChoices = 0;
    EditType eType = GetType((Columns) col, pChoices);

    switch (eType) {
     case hex:
         return wxString::Format("0x%lX", lValue);

     case ll_hex:
#if defined(_MSC_VER)
         return wxString::Format("0x%I64X", ullValue);
#else
         return wxString::Format("0x%LX", ullValue);
#endif

     case dec:
         return wxString::Format("%ld", lValue);
     case check:
         return lValue ? "1" : "0";
     case combo:
         return GetChoiceString(lValue, *pChoices);
    }

    assert(false);
    return "";
}

void
CSCUramLvmGridTable::SetValue(int row, int col, const wxString & value)
{
    ULLONG ullValue = 0;
    unsigned int lValue = 0;

    wxString *pChoices = 0;
    EditType eType = GetType((Columns) col, pChoices);

    switch (eType) {
     case ll_hex:
         CSCBuCommon::Str2Ullong(ullValue, value);
         break;
     case hex:
     case dec:
     case check:
         CSCBuCommon::Str2Uint(lValue, value);
         break;
     case combo:
         lValue = GetChoiceUint(value, *pChoices);
         break;
    }

    if (col == LD_DAT)
        SetValueAsLongLong(row, col, ullValue);
    else
        SetValueAsLong(row, col, lValue);
}

wxString
CSCUramLvmGridTable::GetTypeName(int WXUNUSED(row), int col)
{
    wxString *pChoices = 0;
    EditType eType = GetType(((Columns) col), pChoices);

    switch (eType) {
     case ll_hex:
         return wxGRID_VALUE_LONG_LONG;
     case combo:
         //return wxString::Format(_T("%s:"+ *pChoices), wxGRID_VALUE_CHOICE);
         return wxGRID_VALUE_CHOICE;
     case hex:
     case dec:
         return wxGRID_VALUE_LONG;
     case check:
         return wxGRID_VALUE_BOOL;
    }

    wxFAIL_MSG(_T("unknown column"));

    return wxEmptyString;
}

bool
CSCUramLvmGridTable::CanGetValueAs(int WXUNUSED(row), int col,
                                   const wxString & typeName)
{
    wxString *pChoices = 0;
    EditType eType = GetType((Columns) col, pChoices);

    switch (eType) {
     case hex:
     case dec:
         return typeName == wxGRID_VALUE_LONG;
     case check:
         return typeName == wxGRID_VALUE_BOOL;
     case combo:
         return typeName == wxGRID_VALUE_CHOICE;
     case ll_hex:
         return typeName == wxGRID_VALUE_LONG_LONG;
    }

    return FALSE;
}

bool
CSCUramLvmGridTable::CanSetValueAs(int row, int col,
                                   const wxString & typeName)
{
    return CanGetValueAs(row, col, typeName);
}

bool
CSCUramLvmGridTable::GetValueAsBool(int row, int col)
{
    return !!GetValueAsLong(row, col);
}

void
CSCUramLvmGridTable::SetValueAsBool(int row, int col, bool value)
{
    SetValueAsLong(row, col, value);
}

wxString
CSCUramLvmGridTable::GetRowLabelValue(int row)
{
// return wxString::Format("0x%X", m_iFrom + row);
    return CSCBuCommon::Uint2Str(row + m_iFrom, m_eAddrRadix);
}

wxString
CSCUramLvmGridTable::GetColLabelValue(int col)
{
    return gridColLabel[col];
}


CSCUramLvmGridTable::EditType CSCUramLvmGridTable::
GetType(CSCUramLvmGridTable::Columns col, wxString * &pChoices)
{
    switch (col) {
     case OPC:
         pChoices = &m_sOPC_Choices;
         return combo;
     case TS:
     case FS:
     case SS:
         return dec;
     case RPT:
         return check;
     case LD_DAT:
         return ll_hex;
     case STOP:
         return check;
     case STOP_FAIL:
     case STOP_MAT:
     case PF_EN:
     case BRA_NO_PF:
     case BRA_PF:
     case SCOP:
     case STV:
     case IGNF:
     case LVM_EN:
     case FC_A_EN:
     case FC_A_RST:
     case FC_B_EN:
     case FC_B_RST:
         return check;
     case PG_URAM9:
     case PG_URAM10:
         return hex;
     case LVM_CNTR_EN:
     case DBM_EN:
     case ECR_EN:
         return check;
     case MAT:
         return hex;
     case LD_OPC:
         pChoices = &m_sLD_OPC_Choices;
         return combo;
     case EM_CFG_SEL:
         return hex;
     case REF_LD_EN:
         return check;
     case REF_CNT_EN:
         return check;
     case RST_LC0:
     case RST_LC1:
     case RST_LC2:
     case RST_LC3:
         return check;
     case RST_MAT:
         return check;
     case EMU_MEM_SEL:
         pChoices = &m_sEMU_MEM_SEL_Choices;
         return combo;
     case MD_MDF_SEL:
         pChoices = &m_sMD_MDF_SEL_Choices;
         return combo;
     case MD_SET_EN:
         return check;
     case MD_SET_SEL:
         return hex;
     case CYC_CNT_EN:
         return check;
     default:
         return dec;
    }
}


wxString
CSCUramLvmGridTable::GetChoiceString(int iValue, const wxString & choices)
{
    int i = -1;
    wxString value;
    wxStringTokenizer tk(choices, _T(','));

    while (i < iValue && tk.HasMoreTokens()) {
        i++;
        value = tk.GetNextToken();
    }
    if (i == iValue)
        return value;
    else
        return "";
}


unsigned int
CSCUramLvmGridTable::GetChoiceUint(const wxString & value,
                                   const wxString & choices)
{
    int i = -1;
    wxStringTokenizer tk(choices, _T(','));

    while (tk.HasMoreTokens()) {
        i++;
        if (tk.GetNextToken() == value)
            return i;
    }
    return (unsigned int) -1;
}

//===============================================================================
//      CSCUramLvmGridCellEditor
//===============================================================================

void
CSCUramLvmGridCellEditor::Create(wxWindow * parent,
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
CSCUramLvmGridCellEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    wxGridTableBase *table = grid->GetTable();

    m_strOldValue = table->GetValue(row, col);

    if (table->CanGetValueAs(row, col, wxGRID_VALUE_LONG_LONG)) {
        m_ullValueOld = table->GetValueAsLongLong(row, col);
    } else if (table->CanGetValueAs(row, col, wxGRID_VALUE_LONG)) {
        m_lValueOld = table->GetValueAsLong(row, col);
    } else {
        wxFAIL_MSG(_T("this cell doesn't have numeric value"));
    }

    DoBeginEdit(GetString());
}


bool
CSCUramLvmGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
{
    bool changed;
    wxString text(Text()->GetValue());

    bool bValid = false;
    unsigned int value = 0;
    ULLONG lValue = 0;

    CSCUramLvmGridTable::Columns eCol = (CSCUramLvmGridTable::Columns) col;

    if (eCol == CSCUramLvmGridTable::LD_DAT) {
        if (!CSCBuCommon::Str2Ullong(lValue, text.c_str())) {
            GridMessageBox(grid,
                           wxString::Format(wxT("'%s' : invalid value"),
                                            text.c_str()));
            return false;
        }
    } else {
        if (!CSCBuCommon::Str2Uint(value, text.c_str())) {
            GridMessageBox(grid,
                           wxString::Format(wxT("'%s' : invalid value"),
                                            text.c_str()));
            return false;
        }

    }

    switch (eCol) {
     case CSCUramLvmGridTable::TS:
     case CSCUramLvmGridTable::FS:
     case CSCUramLvmGridTable::SS:
         bValid = value >= 0 && value <= 0xFF;  //decimal field
         break;
     case CSCUramLvmGridTable::LD_DAT:
         bValid = lValue >= 0 && lValue <= ULL(0xFFFFFFFFFF);
         break;
     case CSCUramLvmGridTable::PG_URAM9:
     case CSCUramLvmGridTable::PG_URAM10:
         bValid = value >= 0 && value <= 0xFFFFFFFF;
         break;
     case CSCUramLvmGridTable::MAT:
         bValid = value >= 0 && value <= 0xFFFF;
         break;
     case CSCUramLvmGridTable::EM_CFG_SEL:
     case CSCUramLvmGridTable::MD_SET_SEL:
         bValid = value >= 0 && value <= 0x3;
         break;
     default:
         break;
    }

    if (!bValid) {
        GridMessageBox(grid,
                       wxString::Format(wxT("'%s' : invalid value"),
                                        text.c_str()));
        return false;
    }

    changed =
        col == CSCUramLvmGridTable::LD_DAT ? lValue !=
        m_ullValueOld : value != m_lValueOld;

    if (changed) {
        if (grid->GetTable()->CanSetValueAs(row, col, wxGRID_VALUE_LONG_LONG)) {
            grid->GetTable()->SetValueAsLongLong(row, col, lValue);
            m_ullValueOld = lValue;
        } else if (grid->GetTable()->
                   CanSetValueAs(row, col, wxGRID_VALUE_LONG)) {
            grid->GetTable()->SetValueAsLong(row, col, value);
            m_lValueOld = value;
        } else
            assert(0);
    }

    return changed;
}

wxString
CSCUramLvmGridCellEditor::GetString() const
{
    return m_strOldValue;
}

