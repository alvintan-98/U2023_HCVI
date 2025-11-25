// InteractView.cpp: implementation of the CSCInteractView class.
//
//////////////////////////////////////////////////////////////////////

#include "wx/spinctrl.h"
#include "wx/textctrl.h"
#include "wx/valtext.h"

#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"       //AA. for show/hide toolbars
#include "UramBraView.h"
#include "MenubarManager.h"

using namespace std;
using namespace ngrid;

#ifdef __WXDEBUG__
#include <fstream>
#include <iostream>
using
    std::ofstream;
using
    std::cout;

//ofstream debug("view.txt");
#include <wx/log.h>
#endif

//===============================================================================
//      CSCInteractView          
//===============================================================================

IMPLEMENT_DYNAMIC_CLASS(CSCInteractView, wxView)

     int
         CSCInteractView::m_iInteractViews = 0;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CSCInteractView::CSCInteractView():
m_pGrid(NULL)
{
    ++m_iInteractViews;
    ++m_iViews;
}

CSCInteractView::~CSCInteractView()
{
    --m_iInteractViews;
    --m_iViews;
}

bool
CSCInteractView::OnCreate(wxDocument * pDoc, long WXUNUSED(flags))
{
    m_pChildFrame = wxGetApp().CreateTransViewChildFrame(pDoc, this);
    m_pMainFrame = wxGetApp().GetFrame();

	((CSCBringupFrame*)GetMainFrame())->SetReadDataRadix(getViewDataRadix());

    CSCToolbarManager *pToolMng = m_pMainFrame->GetToolbarManager();
    bool bBraView = this->IsKindOf(CLASSINFO(CSCUramBraView));

    if (bBraView && !pToolMng->ToolBarPtr(CSCToolbarManager::ID_BRA_TOOLBAR)) {
        pToolMng->CreateBraToolbar();
    }

	 if (!pToolMng->ToolBarPtr(CSCToolbarManager::ID_TRANS_TOOLBAR))
        pToolMng->CreateTransToolbar();

	 if (!pToolMng->ToolBarPtr(CSCToolbarManager::ID_COLSIZE_TOOLBAR))
        pToolMng->CreateColSizeToolbar();

    int iWidth, iHeight;

    m_pChildFrame->GetClientSize(&iWidth, &iHeight);

    CreateView();

#ifdef __X__
    // X seems to require a forced resize
    int x, y;

    m_pChildFrame->GetSize(&x, &y);
    m_pChildFrame->SetSize(-1, -1, x, y);
#endif

    m_pChildFrame->Show(TRUE);
    Activate(TRUE);

    return TRUE;
}

bool
CSCInteractView::OnClose(bool bDeleteWindow)
{
    if (!GetDocument()->Close())
        return FALSE;

    Activate(FALSE);

    bool bBraView = this->IsKindOf(CLASSINFO(CSCUramBraView));
    CSCBringupFrame *pParentFrame = GetMainFrame();


    if (bBraView) {
        if (CSCUramBraView::UramBraViewCount() == 1)
            pParentFrame->GetToolbarManager()->
                DeleteToolbar(CSCToolbarManager::ID_BRA_TOOLBAR);
    }

	 if (CSCInteractView::InteractViewCount() == 1 && m_iViews == 1)
   {
		 pParentFrame->GetToolbarManager()->
                DeleteToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);

     pParentFrame->GetToolbarManager()->
                DeleteToolbar(CSCToolbarManager::ID_COLSIZE_TOOLBAR);
   }

    if (bDeleteWindow) {
        delete m_pChildFrame;

        return TRUE;
    }
    return TRUE;
}

void
CSCInteractView::OnActivateView(bool activate, wxView * activeView,
                                wxView * deactiveView)
{
#ifdef __WXDEBUG__
// wxLogDebug(wxString::Format("CSCInteractView::OnActivateView -  this 0x%x, act 0x%x, activeView 0x%x, deactiveView 0x%x \n", this, activate, activeView, deactiveView ));
#endif

    CSCBringupFrame *pFrame = wxGetApp().GetFrame();

    bool bBraView = activeView->IsKindOf(CLASSINFO(CSCUramBraView));
    CSCToolbarManager *pToolMng = GetMainFrame()->GetToolbarManager();

    if (deactiveView && (!activate || activeView != deactiveView)) {
        if (!activate
            || activeView->GetClassInfo() != deactiveView->GetClassInfo())
            ((CSCView *) deactiveView)->RemoveMenus();

        ((CSCView *) deactiveView)->OnDeactiveView(activeView);
    }

    if (activate) {
		AddMenus();
		DoOnActivate();
		((CSCBringupFrame*)GetMainFrame())->SetReadDataRadix(getViewDataRadix());
		//((CSCBringupFrame*)GetMainFrame())->ReadDataRadixByActiveView(activeView);
    }


	 if (bBraView) {
        if (activate)
            pToolMng->ShowToolbar(CSCToolbarManager::ID_BRA_TOOLBAR);
        else
            pToolMng->HideToolbar(CSCToolbarManager::ID_BRA_TOOLBAR);
    } 
	 
	 if (activate)
   {
        pToolMng->ShowToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);
     pToolMng->ShowToolbar(CSCToolbarManager::ID_COLSIZE_TOOLBAR);
   }
    else
    {
        pToolMng->HideToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);
      pToolMng->HideToolbar(CSCToolbarManager::ID_COLSIZE_TOOLBAR);
    }


    wxSizeEvent event;

    pFrame->OnSize(event);
}

void CSCInteractView::DoOnActivate()
{

}


void
CSCInteractView::OnDeactiveView(wxView * activeView)
{
    CSCBringupFrame *pParentFrame = GetMainFrame();
    bool bBraView = this->IsKindOf(CLASSINFO(CSCUramBraView));

    if (pParentFrame->GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_TRANS_TOOLBAR))     //wxASSERT(parentFrame);
    {
        pParentFrame->GetToolbarManager()->
	        HideToolbar(CSCToolbarManager::ID_TRANS_TOOLBAR);
    }

    if (pParentFrame->GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_COLSIZE_TOOLBAR))     //wxASSERT(parentFrame);
    {
        pParentFrame->GetToolbarManager()->
	        HideToolbar(CSCToolbarManager::ID_COLSIZE_TOOLBAR);
    }

    if (pParentFrame->GetToolbarManager()->ToolBarPtr(CSCToolbarManager::ID_BRA_TOOLBAR))       //wxASSERT(parentFrame);
    {
        if (bBraView)
            pParentFrame->GetToolbarManager()->
                HideToolbar(CSCToolbarManager::ID_BRA_TOOLBAR);
    }
}

void
CSCInteractView::AddrRadixChange(wxString strAddrRadix)
{
}

void
CSCInteractView::CreateView()
{
}


void
CSCInteractView::GetChannels(wxArrayString & arChannels)
{
    CSCChanSelCombo *pChanSel = m_pMainFrame->GetChannelSelCombo();
    int iSel = pChanSel->GetSelection();

    if (iSel == -1)
        return;
    wxString sItem;
    ChanRangeList *pChanList =
        (ChanRangeList *) pChanSel->GetClientData(iSel);
    ChanRangeList::iterator it = pChanList->begin();
    for (; it != pChanList->end(); ++it) {
        int iFrom = (*it).m_iFrom;
        int iTo = (*it).m_iTo;

        if (iFrom == iTo) {
            sItem = wxString::Format("%d", iFrom);
        } else {
            sItem = wxString::Format("(%d..%d)", iFrom, iTo);
        }
        arChannels.Add(sItem);
    }
}

CSCBuCommon::EDataRadix CSCInteractView::AddrRadix(wxString strAddrRadix)
{
    CSCBuCommon::EDataRadix eAddrRadix(CSCBuCommon::DATA_AUTO);
    if (strAddrRadix == "Hex")
        eAddrRadix = CSCBuCommon::DATA_HEX;
    else if (strAddrRadix == "Dec")
        eAddrRadix = CSCBuCommon::DATA_DEC;
    else if (strAddrRadix == "Oct")
        eAddrRadix = CSCBuCommon::DATA_OCT;
    else if (strAddrRadix == "Bin")
        eAddrRadix = CSCBuCommon::DATA_BIN;
    return eAddrRadix;
}

void
CSCInteractView::AddMenus()
{
   GetMainFrame()->GetMenubarManager()->
	AddMenu(CSCMenubarManager::MN_TOOLS_TRANSFER_COLSIZE);
}

void
CSCInteractView::RemoveMenus()
{
   GetMainFrame()->GetMenubarManager()->
	Remove(CSCMenubarManager::MN_TOOLS_TRANSFER_COLSIZE);
}



//===============================================================================
//      CSCUintGridTable          
//===============================================================================

CSCUintGridTable::CSCUintGridTable(unsigned int uiRows, unsigned int uiCols, CSCBuCommon::EDataRadix eDataRadix, CSCBuCommon::EDataRadix eAddrRadix):
m_uiRows(uiRows), m_uiCols(uiCols), m_eDataRadix(eDataRadix),
m_eAddrRadix(eAddrRadix)
{
    m_grdata = new unsigned int[m_uiRows * m_uiCols];
#if 1
	memset(m_grdata, 0, m_uiRows * m_uiCols * sizeof(int));
#endif
}

CSCUintGridTable::CSCUintGridTable(unsigned int uiDataWidth,
                                   unsigned int uiRows, unsigned int uiCols):
m_uiRows(uiRows),
m_uiCols(uiCols),
m_eDataRadix(CSCBuCommon::DATA_HEX)
{
    m_grdata = new unsigned int[m_uiRows * uiDataWidth];
#if 1
	memset(m_grdata, 0, m_uiRows * m_uiCols * sizeof(int));
#endif
}

CSCUintGridTable::~CSCUintGridTable()
{
    delete[]m_grdata;
}

int
CSCUintGridTable::GetNumberRows()
{
    return m_uiRows;
}

int
CSCUintGridTable::GetNumberCols()
{
    return m_uiCols;
}

bool
CSCUintGridTable::IsEmptyCell(int row, int col)
{
    wxASSERT_MSG((row < GetNumberRows()) && (col < GetNumberCols()),
                 _T("invalid row or column index in CSCGridStringTable"));

    return false;
}


wxString
CSCUintGridTable::GetValue(int row, int col)
{
    wxASSERT_MSG((row < GetNumberRows()) && (col < GetNumberCols()),
                 _T("invalid row or column index in CSCGridStringTable"));
    return CSCBuCommon::Uint2Str(*(m_grdata + row * m_uiCols + col),
                                 m_eDataRadix);
}

void
CSCUintGridTable::SetValue(int row, int col, const wxString & value)
{
// CSCBuCommon::Str2Uint((unsigned int &)(*(m_grdata + row * m_uiCols + col)), value.c_str());
    assert(false);
}

wxString
CSCUintGridTable::GetTypeName(int WXUNUSED(row), int WXUNUSED(col))
{
    return wxGRID_VALUE_LONG;
}

bool
CSCUintGridTable::CanGetValueAs(int WXUNUSED(row), int WXUNUSED(col),
                                const wxString & typeName)
{
    return typeName == wxGRID_VALUE_LONG;
}

bool
CSCUintGridTable::CanSetValueAs(int row, int col, const wxString & typeName)
{
    return CanGetValueAs(row, col, typeName);
}

long
CSCUintGridTable::GetValueAsLong(int row, int col)
{
    return *(m_grdata + row * m_uiCols + col);
}

void
CSCUintGridTable::SetValueAsLong(int row, int col, long value)
{
    *(m_grdata + row * m_uiCols + col) = value;
}

//===============================================================================
//      CSCRBitGridTable          
//===============================================================================

CSCRBitGridTable::CSCRBitGridTable(unsigned int uiRows, unsigned int uiCols,
                                   unsigned int *pColWidths)
{
    m_uiRows = uiRows;
    m_uiCols = uiCols;
    m_puiColWidths = new unsigned int[uiCols];

    m_puiBefColInts = new unsigned int[uiCols];
    m_puiColOffsets = new unsigned int[uiCols];
    m_puiColMasks = new unsigned int[uiCols][2];

    unsigned int uiRowBitWidth = 0;
    unsigned int uiColWidth;
    unsigned int uiPrevSum = 0;
    unsigned int iIntOffset;
    unsigned int uiShift;


    for (unsigned int i = 0; i < uiCols; ++i) {
        uiColWidth = pColWidths[i];
        m_puiColWidths[i] = uiColWidth;

        iIntOffset = uiPrevSum % 32;

        m_puiBefColInts[i] = uiPrevSum / 32;
        m_puiColOffsets[i] = iIntOffset;

        if (iIntOffset + uiColWidth <= 32) {
            uiShift = 32 - uiColWidth;

            m_puiColMasks[i][0] =
                ((~0U >> iIntOffset) << uiShift) >> (uiShift - iIntOffset);
            m_puiColMasks[i][1] = 0;
        } else {
            uiShift = 32 - (iIntOffset + uiColWidth) % 32;

            m_puiColMasks[i][0] = (~0U >> iIntOffset) << iIntOffset;
            m_puiColMasks[i][1] = (~0U << uiShift) >> uiShift;
        }

        uiRowBitWidth += uiColWidth;
        uiPrevSum = uiRowBitWidth;
    }

    m_uiRowIntWidth = uiRowBitWidth / 32 + !!(uiRowBitWidth % 32);
    m_grdata = new unsigned int[m_uiRows * m_uiRowIntWidth];
}

CSCRBitGridTable::~CSCRBitGridTable()
{
    delete[]m_puiBefColInts;
    delete[]m_puiColOffsets;
    delete[]m_puiColMasks;
}

long
CSCRBitGridTable::GetValueAsLong(int row, int col)
{
    unsigned int *pAddrData =
        m_grdata + row * m_uiRowIntWidth + m_puiBefColInts[col];
    unsigned int iIntOffset = m_puiColOffsets[col];
    unsigned int uiColWidth = m_puiColWidths[col];
    long lValue = 0;

    assert(uiColWidth <= 32);

    lValue |= (*pAddrData & m_puiColMasks[col][0]) >> iIntOffset;

    if (iIntOffset + uiColWidth > 32)
        lValue |=
            ((*(pAddrData + 1)) & m_puiColMasks[col][1]) << (32 - iIntOffset);

    return lValue;
}

void
CSCRBitGridTable::SetValueAsLong(int row, int col, long value)
{
    unsigned int *pAddrData =
        m_grdata + row * m_uiRowIntWidth + m_puiBefColInts[col];
    unsigned int iIntOffset = m_puiColOffsets[col];
    unsigned int uiColWidth = m_puiColWidths[col];

    assert(uiColWidth <= 32);

    *pAddrData =
        (*pAddrData & ~m_puiColMasks[col][0]) | (value << iIntOffset);

    if (iIntOffset + uiColWidth > 32)
        *(pAddrData + 1) =
            (*(pAddrData + 1) & ~m_puiColMasks[col][1]) | (value >>
                                                           (32 - iIntOffset));
}

//===============================================================================
//      CSCRBitLLGridTable          
//===============================================================================

CSCRBitLLGridTable::CSCRBitLLGridTable(unsigned int uiRows,
                                       unsigned int uiCols,
                                       unsigned int *pColWidths):
CSCRBitGridTable(uiRows, uiCols, pColWidths)
{
}

CSCRBitLLGridTable::~CSCRBitLLGridTable()
{
}

ULLONG
CSCRBitLLGridTable::GetValueAsLongLong(int row, int col)
{
    ULLONG ullValue = 0;
    unsigned int uiBefColInts = m_puiBefColInts[col];
    unsigned int iIntOffset = m_puiColOffsets[col];
    unsigned int *pAddrData = m_grdata + row * m_uiRowIntWidth + uiBefColInts;
    unsigned int uiColWidth = m_puiColWidths[col];

    assert(uiColWidth <= 64);

    ullValue |= (*pAddrData & m_puiColMasks[col][0]) >> iIntOffset;

    if (iIntOffset + uiColWidth >= 64) {
        ULLONG ullTmp = *(pAddrData + 1);

        ullValue |= ullTmp << (32 - iIntOffset);

        if (iIntOffset + uiColWidth > 64) {
            ullTmp = *(pAddrData + 2);
            ullValue |= (ullTmp & m_puiColMasks[col][1]) << (64 - iIntOffset);
        }
    }
    return ullValue;
}

void
CSCRBitLLGridTable::SetValueAsLongLong(int row, int col, ULLONG value)
{
    unsigned int uiBefColInts = m_puiBefColInts[col];
    unsigned int iIntOffset = m_puiColOffsets[col];
    unsigned int *pAddrData = m_grdata + row * m_uiRowIntWidth + uiBefColInts;
    unsigned int uiColWidth = m_puiColWidths[col];

    assert(uiColWidth <= 64);

    *pAddrData = (*pAddrData & ~m_puiColMasks[col][0]) |
        (unsigned int) (value << iIntOffset);

    if (iIntOffset + uiColWidth >= 64) {
        *(pAddrData + 1) = (unsigned int) ((value << iIntOffset) >> 32);

        if (iIntOffset + uiColWidth > 64)
            *(pAddrData + 2) = (*(pAddrData + 2) & ~m_puiColMasks[col][1]) |
                (unsigned int) (value >> (64 - iIntOffset));
    }
}

wxString
CSCRBitLLGridTable::GetTypeName(int WXUNUSED(row), int WXUNUSED(col))
{
    return wxGRID_VALUE_LONG_LONG;
}

bool
CSCRBitLLGridTable::CanGetValueAs(int WXUNUSED(row), int WXUNUSED(col),
                                  const wxString & typeName)
{
    return typeName == wxGRID_VALUE_LONG_LONG;
}

bool
CSCRBitLLGridTable::CanSetValueAs(int row, int col, const wxString & typeName)
{
    return CanGetValueAs(row, col, typeName);
}



//===============================================================================
//      CSCGridCellFrmtNumberEditor          
//===============================================================================

void
CSCGridCellFrmtNumberEditor::Create(wxWindow * parent,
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
CSCGridCellFrmtNumberEditor::BeginEdit(int row, int col, wxGrid * grid)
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
CSCGridCellFrmtNumberEditor::EndEdit(int row, int col, wxGrid * grid)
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
        //changed = (text.IsEmpty() || text.ToLong(&value)) && (value != m_valueOld);
        changed = (text.IsEmpty()
                   || CSCBuCommon::Str2Uint((unsigned int &) value,
                                            text.c_str()))
            && (value != m_valueOld);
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
CSCGridCellFrmtNumberEditor::GetString() const
{
    return CSCBuCommon::Uint2Str(m_valueOld, m_pGridTable->GetDataRadix());
}

//===============================================================================
//      wxGridCellFrmtumberRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
    CSCGridCellFrmtNumberRenderer::GetString(wxGrid & grid, int row, int col)
#else
    CSCGridCellFrmtNumberRenderer::GetString(const wxGrid & grid, int row, int col)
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
//      CSCRawGridCellEditor          
//===============================================================================

bool
CSCRawGridCellEditor::EndEdit(int row, int col, wxGrid * grid)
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
            !((CSCRawMemGridTable *) grid->GetTable())->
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
            grid->GetTable()->SetValueAsLong(row, col, value);
        else
            grid->GetTable()->SetValue(row, col, text);
    }

    return changed;
}

//===============================================================================
//      CSCGridCellLongLongEditor          
//===============================================================================

void
CSCGridCellLongLongEditor::Create(wxWindow * parent,
                                  wxWindowID id, wxEvtHandler * evtHandler)
{
    // just a text control
    wxGridCellTextEditor::Create(parent, id, evtHandler);

#if wxUSE_VALIDATORS
    Text()->SetValidator(wxTextValidator(wxFILTER_ALPHANUMERIC));
#endif // wxUSE_VALIDATORS

}

void
CSCGridCellLongLongEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    wxGridTableBase *table = grid->GetTable();

    if (table->CanGetValueAs(row, col, wxGRID_VALUE_LONG_LONG)) {
        m_llValueOld = table->GetValueAsLongLong(row, col);
    } else {
        m_llValueOld = 0;
        wxString sValue = table->GetValue(row, col);

        if (!sValue.IsEmpty()
            && !CSCBuCommon::Str2Ullong(m_llValueOld, sValue.c_str())) {
            wxFAIL_MSG(_T("this cell doesn't have numeric value"));
            return;
        }
    }

    DoBeginEdit(GetString());
}


bool
CSCGridCellLongLongEditor::EndEdit(int row, int col, wxGrid * grid)
{
    long value = 0;
    wxString text(Text()->GetValue());
    bool changed = (text.IsEmpty() || text.ToLong(&value))
        && (value != m_valueOld);

    if (changed) {
        if (grid->GetTable()->CanSetValueAs(row, col, wxGRID_VALUE_LONG_LONG))
            grid->GetTable()->SetValueAsLongLong(row, col, value);
        else
            grid->GetTable()->SetValue(row, col, text);
    }

    return changed;
}


void
CSCGridCellLongLongEditor::Reset()
{
    DoReset(GetString());
}

wxString
CSCGridCellLongLongEditor::GetString() const
{
#if defined(_MSC_VER)
    return wxString::Format("%I64X", m_llValueOld);
#else
    return wxString::Format("%LX", m_llValueOld);
#endif
}


///===============================================================================
//      CSCRBitGridCellChoiceEditor          
//===============================================================================

CSCRBitGridCellChoiceEditor::CSCRBitGridCellChoiceEditor(CSCRBitGridTable * pGridTable, size_t count, const wxString choices[]):
wxGridCellChoiceEditor(count, choices), m_pGridTable(pGridTable)
{
};


void
CSCRBitGridCellChoiceEditor::BeginEdit(int row, int col, wxGrid * grid)
{
#ifndef BU_WXWIN_2_8
    wxASSERT_MSG(m_control,
                 wxT
                 ("The CSCRBitGridCellChoiceEditor must be Created first!"));

    wxComboBox *pCombo = Combo();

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
CSCRBitGridCellChoiceEditor::EndEdit(int row, int col, wxGrid * grid)
{
    int pos = Combo()->GetSelection();

    bool changed = pos != int (m_pGridTable->GetValueAsLong(row, col));

    if (changed)
        grid->GetTable()->SetValueAsLong(row, col, pos);

    return changed;
}

//===============================================================================
//      CSCRBitGridCellRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
CSCRBitGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
CSCRBitGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}


//////////////////////////////////////////////////////////////////////////////////////
