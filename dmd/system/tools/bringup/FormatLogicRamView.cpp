// FormatLogicRamView.cpp: implementation of the CSCFormatLogicRamView class.
//
//////////////////////////////////////////////////////////////////////
#include <wx/tokenzr.h>


#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"       //getparent
#include "FormatLogicRamView.h"
#include "FormatLogicRamDoc.h"


using namespace std;
using namespace ngrid;

#define LOGIC_FUNCTION_COUNT 12
#define ROWS_COUNT 64
#define MNEMONICS_SIZE 32
#define ROW_MAX_STRING_LENGTH 12        //Max string - DLV_N__PRE_Z  - 12 chars

#define IsLastCol (col==11)

IMPLEMENT_DYNAMIC_CLASS(CSCFormatLogicRamView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCFormatLogicRamView, CSCInteractView)    
  EVT_GRID_CELL_CHANGE( CSCFormatLogicRamView::OnCellValueChanged )
END_EVENT_TABLE()
 /* *INDENT-ON* */

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
    CSCFormatLogicRamView::CSCFormatLogicRamView()
{

}

CSCFormatLogicRamView::~CSCFormatLogicRamView()
{

}

void
CSCFormatLogicRamView::CreateView()
{
    m_pGrid =
        new CSCFormatLogicRamGrid(m_pChildFrame, -1, wxPoint(0, 0),
                                  wxDefaultSize);

    CSCFormatLogicRamGridTable *table =
        new CSCFormatLogicRamGridTable((CSCFormatLogicRamGrid *) m_pGrid);

    m_pGrid->SetTable(table, TRUE);

    m_pGrid->RegisterDataType(wxGRID_VALUE_CHOICE,
                              new CSCFormatLogicRamGridSetRenderer(table),
                              new CSCFormatLogicRamGridSetEditor(table));

    m_pGrid->SetMargins(0, 0);
}


void
CSCFormatLogicRamView::OnCellValueChanged(wxGridEvent & event)
{
    int row = event.GetRow();
    int col = event.GetCol();

    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->
                               DocInstDpin96());

    m_pMainFrame->EnableDebug(false);
    ((CSCFormatLogicRam *) ((CSCFormatLogicRamDoc *) GetDocument())->
     GetMemory())->WriteData(row, col, GetGrid()->GetTable()->GetValue(row,
                                                                       col));
    m_pMainFrame->EnableDebug(true);
}

//////////////////////////////////////////////////////////////////////////////////////
//             CSCFormatLogicRamGrid
//////////////////////////////////////////////////////////////////////////////////////

CSCFormatLogicRamGrid::CSCFormatLogicRamGrid(wxWindow * parent, wxWindowID id,
                                             const wxPoint & pos,
                                             const wxSize & size, long style,
                                             const wxString & name):
CSCComboGrid(parent, id, pos, size, style, name)
{
    SetDefaultCellBackgroundColour(wxColour(0xFF, 0xFF, 0xE7));
    SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetDefaultCellAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);

    SetColLabelSize(70);
    SetLabelFont(wxFont(12, wxTELETYPE, wxNORMAL, wxBOLD, FALSE, "Courier"));
    SetRowLabelSize(195);
}

void
CSCFormatLogicRamGrid::OnTgChannelChange(wxCommandEvent & event)
{
    if (GetCurrChnl() != event.GetInt()) {
        SetCurrChnl(event.GetInt());
        CSCBringupFrame *pMainFrame = wxGetApp().GetFrame();
        CSCInteractDoc *pDoc =
            (CSCInteractDoc *) ((CSCDocMDIChildFrame *) GetParent())->
            GetDocument();
        CSCBiPageSaver BiPageSaver(*pDoc->DocInstDpin96());

        pMainFrame->EnableDebug(false);
        ((CSCFormatLogicRam *) pDoc->GetMemory())->HwToTable();
        pMainFrame->EnableDebug(true);
        ForceRefresh();
    }
}

////////////////////////////////////////////////////////////////////////////////
//      CSCFormatLogicRamGridTable          
////////////////////////////////////////////////////////////////////////////////

wxString
    CSCFormatLogicRamGridTable::m_rowLabel[] = {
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


wxString
    CSCFormatLogicRamGridTable::m_colLabel[] = {
    "DRV", "Misc", "HIZ", "Hi", "Lo", "OpWin",
    "ClWin", "Fail", "IgnF", "Cal", "Fmux", "Drv/Exp"
};

wxString
    CSCFormatLogicRamGridTable::m_sMnemAll[] = {
    "Low", "! Low", "Hi", "! Hi", "addr_m", "! addr_m", "addr_n", "! addr_n",
    "dg_data_m", "! dg_data_m", "dg_data_n", "! dg_data_n", "dg_data_o",
        "! dg_data_o", "dg_data_p", "! dg_data_p",
    "lvm_m", "! lvm_m", "lvm_n", "! lvm_n", "lvm_o", "! lvm_o", "lvm_p",
        "! lvm_p", "data_source_1", "! data_source_1",
    "data_source_2", "! data_source_2", "fail_mux", "! fail_mux", "previous",
        "! previous"
};

wxString
CSCFormatLogicRamGridTable::m_sMnemLast[] = { "E", "D" };

unsigned int
CSCFormatLogicRamGridTable::gridColWidths[] =
    { 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 1 };

CSCFormatLogicRamGridTable::CSCFormatLogicRamGridTable(CSCFormatLogicRamGrid * pGrid):
CSCRBitGridTable(sizeof(m_rowLabel) / sizeof(wxString),
                 sizeof(m_colLabel) / sizeof(wxString), gridColWidths),
m_pGrid(pGrid)
{
}

CSCFormatLogicRamGridTable::~CSCFormatLogicRamGridTable()
{
}

wxString
CSCFormatLogicRamGridTable::GetValue(int row, int col)
{
    unsigned int ui = GetValueAsLong(row, col);

    return IsLastCol ? m_sMnemLast[ui] : m_sMnemAll[ui];
}

void
CSCFormatLogicRamGridTable::SetValue(int row, int col, const wxString & value)
{
    SetValueAsLong(row, col, GetDataIndex(value, col));
}

wxString
CSCFormatLogicRamGridTable::GetColLabelValue(int col)
{
    return m_colLabel[col];
}

wxString
CSCFormatLogicRamGridTable::GetRowLabelValue(int row)
{
    wxString str = m_rowLabel[row];

    return str.Append(' ',
                      ROW_MAX_STRING_LENGTH - str.Len() + (row <
                                                           16)) +
        wxString::Format(" 0x%x", row);
}

unsigned int
CSCFormatLogicRamGridTable::GetDataIndex(const wxString & value, int col)
{
    if (IsLastCol)
        return value == m_sMnemLast[1];
    else {
        for (int i = 0; i < MNEMONICS_SIZE; i++)
            if (m_sMnemAll[i] == value)
                return i;
    }
    assert(false);
    return 0;
}


///===============================================================================
//      CSCFormatLogicRamGridSetEditor          
//===============================================================================

CSCFormatLogicRamGridSetEditor::CSCFormatLogicRamGridSetEditor(CSCFormatLogicRamGridTable * pGridTable):
wxGridCellChoiceEditor(0, NULL), m_pGridTable(pGridTable)
{
};


void
CSCFormatLogicRamGridSetEditor::BeginEdit(int row, int col, wxGrid * grid)
{
#ifndef BU_WXWIN_2_8

    wxASSERT_MSG(m_control,
                 wxT("The wxGridCellEditor must be Created first!"));

    wxComboBox *pCombo = Combo();

    pCombo->Clear();

    wxString *pStr =
        (IsLastCol) ? CSCFormatLogicRamGridTable::
        m_sMnemLast : CSCFormatLogicRamGridTable::m_sMnemAll;

    int count = (IsLastCol) ? 2 : MNEMONICS_SIZE;

    for (int i = 0; i < count; i++)
        pCombo->Append(pStr[i]);

    pCombo->SetSelection(m_pGridTable->GetValueAsLong(row, col));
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

    Combo()->Clear();

    wxString *pStr =
        (IsLastCol) ? CSCFormatLogicRamGridTable::
        m_sMnemLast : CSCFormatLogicRamGridTable::m_sMnemAll;

    int count = (IsLastCol) ? 2 : MNEMONICS_SIZE;

    for (int i = 0; i < count; i++)
        Combo()->Append(pStr[i]);


    Combo()->SetSelection(m_pGridTable->GetValueAsLong(row, col));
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
CSCFormatLogicRamGridSetEditor::EndEdit(int row, int col, wxGrid * grid)
{
    wxString value = Combo()->GetValue();
    int pos = Combo()->GetSelection();

    bool changed = pos != int (m_pGridTable->GetValueAsLong(row, col));

    if (changed)
        grid->GetTable()->SetValue(row, col, value);

    return changed;
}

//===============================================================================
//      CSCFormatLogicRamGridSetRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
    CSCFormatLogicRamGridSetRenderer::GetString(wxGrid & grid, int row, int col)
#else
    CSCFormatLogicRamGridSetRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}

//////////////////////////////////////////////////////////////////////////////////////
//             CSCFormatLogicRam
//////////////////////////////////////////////////////////////////////////////////////
unsigned int
    CSCFormatLogicRam::m_uiOffsets[LOGIC_FUNCTION_COUNT][2] = {
    {0x00, 0xffffffe0}, {0x05, 0xfffffc1f}, {0x0a, 0xffff83ff}, {0x0f,
                                                                 0xfff07fff},
    {0x14, 0xff0fffff}, {0x01, 0xffffffc1}, {0x06, 0xfffff83f}, {0x0b,
                                                                 0xffff07ff},
    {0x10, 0xffe0ffff}, {0x15, 0xfc1fffff}, {0x1a, 0x83ffffff}, {0x00,
                                                                 0x00000000}
};

CSCFormatLogicRam::CSCFormatLogicRam(CSCInstDpin96 * pInstDpin96,
                                     int iSectInd):
CSCMemory(pInstDpin96, iSectInd)
{
}

CSCFormatLogicRam::~CSCFormatLogicRam()
{

}

void
CSCFormatLogicRam::InitMemGrid(wxGrid * pMemGrid)
{
    m_wxMemGrid = pMemGrid;
    m_pGridTable = (CSCFormatLogicRamGridTable *) m_wxMemGrid->GetTable();

    m_wxMemGrid->SetDefaultColSize(120, true);
}

unsigned int
CSCFormatLogicRam::GetDataIndex(const wxString & value, int col)
{
    unsigned int retValue = m_pGridTable->GetDataIndex(value, col);

    if (!IsLastCol) {
        int i_Invert = retValue % 0x2;

        retValue /= 0x2;
        retValue = i_Invert ? retValue | 0x10 : retValue;
    }
    return retValue;
}

wxString
CSCFormatLogicRam::GetDataString(unsigned int uiData, int col)
{
    if (IsLastCol)
        return CSCFormatLogicRamGridTable::m_sMnemLast[uiData & 0x1];
    uiData &= 0x1f;
    uiData = (uiData & 0xf) * 0x2 + uiData / 0x10;
    return CSCFormatLogicRamGridTable::m_sMnemAll[uiData];
}

void
CSCFormatLogicRam::SetRegValue(unsigned int uiWrData, int iRegInd,
                               unsigned int uiOffset, unsigned char ucVpin)
{
    InstDpin96Prt()->WriteChnlMem(uiWrData, m_iSectInd, iRegInd, uiOffset,
                                ucVpin);
}

unsigned int
CSCFormatLogicRam::GetRegValue(int iRegInd, unsigned int uiOffset,
                               unsigned char ucVpin)
{
    return InstDpin96Prt()->ReadChnlMem(m_iSectInd, iRegInd, uiOffset, ucVpin);
}

void
CSCFormatLogicRam::HwToTable()
{
    unsigned int uiRam0;
    unsigned int uiRam1;

    int j;
    int iCol;

    m_uiChnl = ((CSCFormatLogicRamGrid *) m_wxMemGrid)->GetTGChannel();

    for (int i = 0; i < ROWS_COUNT; i++) {
        uiRam0 = GetRegValue(RegInd::m_TG_FMT_LOG_RAM0, i, m_uiChnl);
        uiRam1 = GetRegValue(RegInd::m_TG_FMT_LOG_RAM1, i, m_uiChnl);

        iCol = 0;

        for (j = 1; j < 5; j++) {
            m_pGridTable->SetValue(i, iCol, GetDataString(uiRam0, iCol));
            uiRam0 >>= 0x5;
            iCol++;
        }

        m_pGridTable->SetValue(i, iCol,
                               GetDataString(uiRam1 & 0x1 ? 0x10 | uiRam0 :
                                             0xf & uiRam0, iCol));
        iCol++;

        uiRam1 >>= 0x1;

        for (j = 1; j < 7; j++) {
            m_pGridTable->SetValue(i, iCol, GetDataString(uiRam1, iCol));
            uiRam1 >>= 0x5;
            iCol++;
        }

        m_pGridTable->SetValue(i, iCol, GetDataString(uiRam1, iCol));
    }
}

void
CSCFormatLogicRam::TableToHw()
{
    for (int i = 0; i < ROWS_COUNT; i++)
        for (int j = 0; j < LOGIC_FUNCTION_COUNT; j++)
            WriteData(i, j, m_pGridTable->GetValue(i, j));
}

void
CSCFormatLogicRam::WriteData(int iRow, int iCol, wxString strData)
{
    unsigned int uiRam0 = 0;
    unsigned int uiRam1 = 0;

    m_uiChnl = ((CSCFormatLogicRamGrid *) m_wxMemGrid)->GetTGChannel();
    unsigned int uiCurData = GetDataIndex(strData, iCol);

    if (iCol < 5)
        uiRam0 = GetRegValue(RegInd::m_TG_FMT_LOG_RAM0, iRow, m_uiChnl);
    if (iCol > 3)
        uiRam1 = GetRegValue(RegInd::m_TG_FMT_LOG_RAM1, iRow, m_uiChnl);

    switch (iCol) {
     case 0:
     case 1:
     case 2:
     case 3:
         {
             uiCurData <<= m_uiOffsets[iCol][0];
             uiRam0 &= m_uiOffsets[iCol][1];
             SetRegValue(uiRam0 | uiCurData, RegInd::m_TG_FMT_LOG_RAM0, iRow,
                         m_uiChnl);
         }
         break;
     case 4:
         {
             SetRegValue(uiCurData & 0x10 ? uiRam1 | 0x1 : uiRam1 &
                         0xfffffffe, RegInd::m_TG_FMT_LOG_RAM1, iRow,
                         m_uiChnl);
             uiCurData &= 0xf;
             uiCurData <<= m_uiOffsets[iCol][0];
             uiRam0 &= m_uiOffsets[iCol][1];
             SetRegValue(uiRam0 | uiCurData, RegInd::m_TG_FMT_LOG_RAM0, iRow,
                         m_uiChnl);
         }
         break;
     case 5:
     case 6:
     case 7:
     case 8:
     case 9:
     case 10:
         {
             uiCurData <<= m_uiOffsets[iCol][0];
             uiRam1 &= m_uiOffsets[iCol][1];
             SetRegValue(uiRam1 | uiCurData, RegInd::m_TG_FMT_LOG_RAM1, iRow,
                         m_uiChnl);
         }
         break;
     case 11:
         {
             if (uiCurData)
                 uiRam1 |= 0x80000000;
             else
                 uiRam1 &= 0x7fffffff;

             SetRegValue(uiRam1, RegInd::m_TG_FMT_LOG_RAM1, iRow, m_uiChnl);
         }
         break;
    }
}
