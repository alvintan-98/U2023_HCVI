// PElevelsView.cpp: implementation of the CSCPElevelsView class.
//
//////////////////////////////////////////////////////////////////////
#include <wx/event.h>
#include <wx/valtext.h>

#include <list>
#include "wx/defs.h"
#include "PElevelsView.h"
#include "PElevelsDoc.h"
#include "BringupApp.h"
#include "wx/mdi.h"
#include "wx/docmdi.h"
#include <wx/thread.h>
#include "BringupFrame.h"
#include "Dpin96Pate.h"
#include "GridHorizontalHeader.h"
#include <wx/string.h>


using namespace std;
using namespace ngrid;


//////////////////////////////////////////////////////////////////////
// CSCPElevelsView
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPElevelsView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCPElevelsView, CSCInteractView)    
EVT_GRID_CELL_CHANGE( CSCPElevelsView::OnCellValueChanged )
END_EVENT_TABLE()
/* *INDENT-ON* */


CSCPElevelsView::CSCPElevelsView()
{
	setViewDataRadix(CSCBuCommon::DATA_FLOAT);
}

CSCPElevelsView::~CSCPElevelsView()
{
#ifdef __WXMSW__
	((CSCPElevelsGridTable *)m_pGrid->GetTable())->SetDoc(NULL);
#endif
}

void
CSCPElevelsView::CreateView()
{
	CSCPElevelsDoc *pDoc = (CSCPElevelsDoc *) GetDocument();

    CSCBringupFrame *pMainFrame = GetMainFrame();

    pMainFrame->AppendFloatReadDataRadix();
    pMainFrame->SetReadDataRadix(getViewDataRadix());

    m_pGrid = new CSCGrid((wxWindow *)m_pChildFrame, -1, wxDefaultPosition,	wxDefaultSize, wxWANTS_CHARS | wxVSCROLL);

    m_pGrid->SetRowLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    m_pGrid->SetDefaultCellAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
    m_pGrid->SetColLabelAlignment(wxALIGN_CENTRE, wxALIGN_CENTRE);
	
    m_pGrid->SetRowLabelSize(100);
    m_pGrid->SetColLabelSize(90);
    m_pGrid->EnableDragRowSize(false);
	
    dynamic_cast<CSCGrid*>(m_pGrid)->SetCornerLabel("Channels");
	
    wxFont font = m_pGrid->GetLabelFont();
    font.SetWeight(wxNORMAL);
	
    m_pGrid->SetDefaultCellBackgroundColour(wxColour(200, 220, 240));  
    m_pGrid->SetDefaultCellAlignment(wxALIGN_RIGHT, wxALIGN_CENTRE);
    //m_pGrid->SetGridLineColour(wxColour(0x0, 0x0, 0x0));

	
	CSCPElevelsGridTable *table = new CSCPElevelsGridTable(pDoc, pDoc->GetChanRangeList());
	
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
		new wxGridCellStringRenderer(),
		new CSCPeLevelsGridCellLvlEditor(table));
	
    m_pGrid->RegisterDataType(wxGRID_VALUE_CHOICE,
                              new CSCPeLevelsGridCellRenderer(),
                              new CSCPeLevelsGridCellChoiceEditor(table));

    m_pGrid->SetTable(table, TRUE);
	
    m_pGrid->SetMargins(0, 0);

    wxGridCellAttr *attr = new wxGridCellAttr;
	attr->SetBackgroundColour(wxColour(186,241,255));
	m_pGrid->SetColAttr(CSCPElevelsGridTable::COL_VR_DRIVE, attr);
    attr->IncRef();
	m_pGrid->SetColAttr(CSCPElevelsGridTable::COL_VR_COMP, attr);
    attr->IncRef();
	m_pGrid->SetColAttr(CSCPElevelsGridTable::COL_VR_PPMU, attr);
    attr->IncRef();
	m_pGrid->SetColAttr(CSCPElevelsGridTable::COL_VR_FV, attr);

	attr = new wxGridCellAttr;
	attr->SetBackgroundColour(wxColour(186,241,255));
	attr->SetReadOnly(true);
	m_pGrid->SetColAttr(CSCPElevelsGridTable::COL_VR_FI, attr);

	m_pGrid->AutoSizeColumns(false);

#define VRANGE_COL_WIDTH 60
    m_pGrid->SetColumnWidth(CSCPElevelsGridTable::COL_VR_DRIVE, VRANGE_COL_WIDTH);
    m_pGrid->SetColumnWidth(CSCPElevelsGridTable::COL_VR_COMP, VRANGE_COL_WIDTH);
    m_pGrid->SetColumnWidth(CSCPElevelsGridTable::COL_VR_PPMU, VRANGE_COL_WIDTH);
    m_pGrid->SetColumnWidth(CSCPElevelsGridTable::COL_VR_FV, VRANGE_COL_WIDTH);
    m_pGrid->SetColumnWidth(CSCPElevelsGridTable::COL_VR_FI, 30);


/////////////////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();

	CSCGridColumnLabelItem *pItem0;
	CSCGridColumnLabelItem *pItem1;

	pItem0 = pHorizHeader->AppendItem("Drive");
		pItem0->SetChildsHeightFactor(2./3);
		
		pItem0->AppendItem("VR");

		pItem1 = pItem0->AppendItem("DC Level");
			pItem1->SetChildsHeightFactor(1./2);

			pItem1->AppendItem("DVH");
			pItem1->AppendItem("DVL");
			pItem1->AppendItem("VTT");


	pItem0 = pHorizHeader->AppendItem("Comp");
		pItem0->SetChildsHeightFactor(2./3);

		pItem0->AppendItem("VR");

		pItem1 = pItem0->AppendItem("DC Level");
			pItem1->SetChildsHeightFactor(1./2);

			pItem1->AppendItem("CVA");
			pItem1->AppendItem("CVB");

	pItem0 = pHorizHeader->AppendItem("PPMU");
		pItem0->SetChildsHeightFactor(2./3);

		pItem0->AppendItem("VR");

		pItem1 = pItem0->AppendItem("DC Level");
			pItem1->SetChildsHeightFactor(1./2);

			pItem1->AppendItem("CVA-PPMU");
			pItem1->AppendItem("CVB-PPMU");

	pItem0 = pHorizHeader->AppendItem("FV");
		pItem0->SetChildsHeightFactor(2./3);

		pItem0->AppendItem("VR");

		pItem1 = pItem0->AppendItem("DC Level");
			pItem1->SetChildsHeightFactor(1./2);

			pItem1->AppendItem("V-Cl-Hi");
			pItem1->AppendItem("V-Cl-Lo");
			pItem1->AppendItem("V-FV");

	pItem0 = pHorizHeader->AppendItem("FI");
		pItem0->SetChildsHeightFactor(2./3);

				pItem0->AppendItem("VR");

		pItem1 = pItem0->AppendItem("DC Level");
			pItem1->SetChildsHeightFactor(1./2);

			pItem1->AppendItem("V-FI");

	pHorizHeader->Init();
	
//	pHorizHeader->dump();
}

void
CSCPElevelsView::OnCellValueChanged(wxGridEvent & event)
{
	int iRow = event.GetRow();
    int iCol = event.GetCol();
	
    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->DocInstDpin96());
    m_pMainFrame->EnableDebug(false);

	WriteChnlsGrp(iRow, iCol);
    
	m_pMainFrame->EnableDebug(true);
}

void
CSCPElevelsView::WriteChnlsGrp(unsigned int uiChnlGrp, unsigned int uiCol)
{
	CSCPElevelsDoc* pDoc = (CSCPElevelsDoc *) GetDocument();
	CSCPElevelsGridTable *pTasble = (CSCPElevelsGridTable*)m_pGrid->GetTable();

	unsigned int uiValue = pTasble->GetValueAsLong(uiChnlGrp, uiCol);
	unsigned int uiChnlFrom, uiChnlTo;
	int iK, iNum;

	
	pDoc->ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);
	
	
    for (int i = 0; i < iNum; i++) 
	{
		if(CSCPElevelsDoc::sm_iDacCol[uiCol] == CSCDpin96PinElectronics::DAC_NULL) 
			pDoc->GetDpin96PinElct(uiChnlFrom)->WriteDacLvlGrpRangeIndex(pDoc, pDoc->Col2VRangeGroup(uiCol), uiValue);
		else
			pDoc->GetDpin96PinElct(uiChnlFrom)->WriteDacIntValue(pDoc, CSCPElevelsDoc::sm_iDacCol[uiCol], uiValue);
		
		uiChnlFrom += iK;
    }

	m_pGrid->SetCellTextColour(uiChnlGrp, uiCol,*wxRED);

    pDoc->UpdateChnlsGrp(uiChnlGrp, uiCol, uiValue);

	m_pGrid->ForceRefresh();
}


void
CSCPElevelsView::SetCellData(unsigned int uiRow, unsigned int uiCol, unsigned int uiData, EDataState eDataState)
{
    if (eDataState == DATA_INIT) 
        m_pGrid->SetCellTextColour(uiRow, uiCol,*wxBLACK);
	else
        m_pGrid->SetCellTextColour(uiRow, uiCol,*wxRED);

	m_pGrid->GetTable()->SetValueAsLong(uiRow, uiCol, uiData);
}

void
CSCPElevelsView::OnDeactiveView(wxView * activeView)
{
    ((CSCBringupFrame*)GetMainFrame())->RemoveFloatReadDataRadix();

	CSCInteractView::OnDeactiveView(activeView);
}

void 
CSCPElevelsView::DoOnActivate()
{
	((CSCBringupFrame*)GetMainFrame())->AppendFloatReadDataRadix();
}


////////////////////////////////////////////////////////////////////////////////
//      CSCPElevelsGridTable          
////////////////////////////////////////////////////////////////////////////////
wxString
CSCPElevelsGridTable::gridColLabel[] =
{
	"VR", "DVH", "DVL", "VTT", 
	"VR", "CVA", "CVB",
	"VR", "CVA-PPMU", "CVB-PPMU",
	"VR", "V-Cl-Hi", "V-Cl-Lo", "V-FV", 
	"VR", "V-FI" 
};

wxString
CSCPElevelsGridTable::sm_strVoltageRange[] = 
{
#if 0
	"-0.5..+3.5",
	"  -1..+7  ",
	"  -2..+14 ",
	"  -1..+1  ",
#else
	"VR0",
	"VR1",
	"VR2",
	"VRI",
#endif
};


CSCPElevelsGridTable::CSCPElevelsGridTable(CSCPElevelsDoc *pDoc, const ChanRangeList *pChanRangeList):
CSCUintGridTable(pChanRangeList->size(), GRID_COLS),
m_pDoc(pDoc)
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

CSCPElevelsGridTable::~CSCPElevelsGridTable()
{
    delete[]m_arrChnlGrps;
}

wxString
CSCPElevelsGridTable::GetValue(int row, int col)
{
	int iDac = CSCPElevelsDoc::sm_iDacCol[col];

	if( iDac == CSCDpin96PinElectronics::DAC_NULL)
		return sm_strVoltageRange[GetValueAsLong(row, col)];
	else
	{
#ifdef __WXMSW__
		if(!m_pDoc)	return "";
#endif
		unsigned int uiVal = CSCUintGridTable::GetValueAsLong(row, col);

		CSCDpin96PinElectronics* pPe = m_pDoc->GetDpin96PinElct(RowChnl(row));
		CSCBuCommon::EDataRadix dataRadix = m_pDoc->GetMainFrame()->GetReadDataRadix();

		return pPe->DacValToStr((CSCDpin96PinElectronics::EDac)iDac, uiVal, dataRadix);
	}
}

void
CSCPElevelsGridTable::SetValue(int row, int col, const wxString & value)
{
    if (CSCPElevelsDoc::sm_iDacCol[col] == CSCDpin96PinElectronics::DAC_NULL)
    {
		for(int i=0; i < CSCDpin96PinElectronics::VRs; i++)
			if(sm_strVoltageRange[i]==value)
				*(m_grdata + row * m_uiCols + col) = i;
    }
	else
	{
		wxASSERT(0);
		//value.ToDouble(m_grdata + row * m_uiCols + col);
	}
}

wxString
CSCPElevelsGridTable::GetTypeName(int WXUNUSED(row), int col)
{
    if (CSCPElevelsDoc::sm_iDacCol[col] == CSCDpin96PinElectronics::DAC_NULL)
		return wxGRID_VALUE_CHOICE;
	else
		return wxGRID_VALUE_NUMBER;
}

bool
CSCPElevelsGridTable::CanGetValueAs(int WXUNUSED(row), int col,
                                const wxString & typeName)
{
    if (CSCPElevelsDoc::sm_iDacCol[col] == CSCDpin96PinElectronics::DAC_NULL)
		 return typeName == wxGRID_VALUE_CHOICE;
	else
		 return typeName == wxGRID_VALUE_NUMBER;
}


wxString
CSCPElevelsGridTable::GetRowLabelValue(int row)
{
    int iFrom = m_arrChnlGrps[row][0];
    int iTo = m_arrChnlGrps[row][1];
	
    if (iFrom == iTo) {
        return wxString::Format("%d", iFrom);
    }
	
    return wxString::Format("(%d..%d)", iFrom, iTo);
}

wxString
CSCPElevelsGridTable::GetColLabelValue(int col)
{
    return CSCPElevelsGridTable::gridColLabel[col];
}

unsigned int CSCPElevelsGridTable::VRangeCol(int iDacCol)
{
	switch (iDacCol) {
	case COL_DVH:
	case COL_DVL:
	case COL_VTT:
		return COL_VR_DRIVE; 
	case COL_CVA:
	case COL_CVB:
		return COL_VR_COMP; 
	case COL_CVA_PPMU:
	case COL_CVB_PPMU:
		return COL_VR_PPMU; 
	case COL_V_Cl_Hi:
	case COL_V_Cl_Lo:
	case COL_V_FV:
		return COL_VR_FV; 
	case COL_V_FI:
		return COL_VR_FI; 
	default:
		wxASSERT(0);
	}
	return 0;
}


//===============================================================================
//      CSCPeLevelsGridCellRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
CSCPeLevelsGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
CSCPeLevelsGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}

///===============================================================================
//      CSCPeLevelsGridCellChoiceEditor          
//===============================================================================

CSCPeLevelsGridCellChoiceEditor::CSCPeLevelsGridCellChoiceEditor(CSCPElevelsGridTable * pGridTable):
	wxGridCellChoiceEditor(0, NULL), m_pGridTable(pGridTable)
{
};


void
CSCPeLevelsGridCellChoiceEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    wxASSERT_MSG(m_control,
                 wxT("The wxGridCellEditor must be created first!"));

    wxGridCellEditorEvtHandler* evtHandler = NULL;
    if (m_control)
        evtHandler = wxDynamicCast(m_control->GetEventHandler(), wxGridCellEditorEvtHandler);

    // Don't immediately end if we get a kill focus event within BeginEdit
    if (evtHandler)
        evtHandler->SetInSetFocus(true);

    Combo()->Clear();

	static const int iRanges[] = {3,2,4,3,1};
	int iCount = 0;

	switch(col) {
	case CSCPElevelsGridTable::COL_VR_DRIVE:
		iCount = iRanges[CSCDpin96PinElectronics::LG_Drive];
		break;
	case CSCPElevelsGridTable::COL_VR_COMP:
		iCount = iRanges[CSCDpin96PinElectronics::LG_Comp];
		break;
	case CSCPElevelsGridTable::COL_VR_PPMU:
		iCount = iRanges[CSCDpin96PinElectronics::LG_PPMU];
		break;
	case CSCPElevelsGridTable::COL_VR_FV:
		iCount = iRanges[CSCDpin96PinElectronics::LG_FV];
		break;
	default:
		wxASSERT(0);
		break;
	}

    for (int i = 0; i < iCount; i++)
        Combo()->Append(CSCPElevelsGridTable::sm_strVoltageRange[i]);


    Combo()->SetSelection((int)m_pGridTable->GetValueAsLong(row, col));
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
}


bool
CSCPeLevelsGridCellChoiceEditor::EndEdit(int row, int col, wxGrid * grid)
{
    wxString value = Combo()->GetValue();
    int pos = Combo()->GetSelection();

    bool changed = pos!=-1 && pos != int (m_pGridTable->GetValueAsLong(row, col));

    if (changed)
        grid->GetTable()->SetValue(row, col, value);

    return changed;
}

//===============================================================================
//      CSCPeLevelsGridCellLvlEditor          
//===============================================================================
void
CSCPeLevelsGridCellLvlEditor::Create(wxWindow * parent,
                                    wxWindowID id, wxEvtHandler * evtHandler)
{
    // just a text control
     wxGridCellNumberEditor::Create(parent, id, evtHandler);

#if wxUSE_VALIDATORS
     Text()->SetValidator(wxTextValidator(wxFILTER_ASCII));
#endif // wxUSE_VALIDATORS
}

void
CSCPeLevelsGridCellLvlEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    // first get the value
    wxGridTableBase *table = grid->GetTable();

    m_strOldValue = table->GetValue(row, col);

    if (table->CanGetValueAs(row, col, wxGRID_VALUE_LONG)) {
        m_lValueOld = table->GetValueAsLong(row, col);
    } else {
        wxFAIL_MSG(_T("this cell doesn't have numeric value"));
    }

    DoBeginEdit(GetString());
}


bool
CSCPeLevelsGridCellLvlEditor::EndEdit(int row, int col, wxGrid * grid)
{
    bool changed;
    wxString text(Text()->GetValue());
    unsigned int uiVal = 0;
	wxString strMess;

	if (text.IsEmpty())
		strMess = "Empty data";
	else 
	{
		if(wxGetApp().GetFrame()->GetReadDataRadix()==CSCBuCommon::DATA_FLOAT)
		{
			double dVal = 0;

			if (! text.ToDouble(&dVal))
				strMess = "Invalid value";
			else
			{
				wxASSERT(CSCPElevelsDoc::sm_iDacCol[col]!=CSCDpin96PinElectronics::DAC_NULL);

				wxGridTableBase *table = grid->GetTable();

				int iVoltageRange = table->GetValueAsLong(row, ((CSCPElevelsGridTable*)table)->VRangeCol(col));

				double range = CSCDpin96PinElectronics::sm_arrVoltageRange[iVoltageRange];

				if(!CSCDpin96PinElectronics::CheckRange(range, dVal))
					strMess = wxString::Format("The value %f is not in selected Valtage Range", dVal);
				else
				{
#if !defined(EMULATOR)
					uiVal = ((CSCPElevelsGridTable*)table)->GetDoc()->DocInstDpin96()->BuDpin96CardImpPtr()->
						convertVoltToHex(iVoltageRange, dVal);
#else
					uiVal = 0;

#endif
				}
			}
		}
		else
		{
			if (CSCBuCommon::Str2Uint(uiVal, text)) 
			{
				if (uiVal > 0xFFFF)
					strMess = "Value is not in allowed range : [0..0xFFFF]";
			}
			else
			{
				strMess = "Invalid integer value";
			}
		} 
	}

	if (!strMess.IsEmpty())
	{
		GridMessageBox(grid, strMess.c_str());
		return false;
	}

	changed = uiVal != m_lValueOld;

    if (changed) {
        if (grid->GetTable()->CanSetValueAs(row, col, wxGRID_VALUE_NUMBER))
            grid->GetTable()->SetValueAsLong(row, col, uiVal);
        else
            grid->GetTable()->SetValue(row, col, text);
    }

    return changed;
}

wxString
CSCPeLevelsGridCellLvlEditor::GetString() const
{
    return m_strOldValue;
}


