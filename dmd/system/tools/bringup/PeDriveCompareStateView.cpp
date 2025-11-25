// PeDriveCompareStateView.cpp: implementation of the CSCPeDriveCompareStateView class.
//
//////////////////////////////////////////////////////////////////////


#include <wx/event.h>
#include <wx/valtext.h>

#include <list>
#include "wx/defs.h"
#include "PeDriveCompareStateView.h"
#include "PeDriveCompareStateDoc.h"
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
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IMPLEMENT_DYNAMIC_CLASS(CSCPeDriveCompareStateView, CSCInteractView)
/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCPeDriveCompareStateView, CSCInteractView)    
EVT_GRID_CELL_CHANGE( CSCPeDriveCompareStateView::OnCellValueChanged )
END_EVENT_TABLE()
/* *INDENT-ON* */


const int CSCPeDriveCompareStateView::sm_iBuses[CSCPeDrvCmpStGridTable::COLS] = {
	-1,
	CSCDpin96PinElectronics::CB_D_FFEA,
	CSCDpin96PinElectronics::CB_D_CFEA,
	CSCDpin96PinElectronics::CB_D_FD,
	CSCDpin96PinElectronics::CB_D_CD,
	-1,
	CSCDpin96PinElectronics::CB_EN_FFEA,
	CSCDpin96PinElectronics::CB_EN_CFEA,
	CSCDpin96PinElectronics::CB_EN_FD,
	CSCDpin96PinElectronics::CB_EN_CD,
	-1,
	CSCDpin96PinElectronics::CB_CB_FFEA,
	CSCDpin96PinElectronics::CB_CB_CD,
	CSCDpin96PinElectronics::CB_CB_FD,
	-1,
	CSCDpin96PinElectronics::CB_CA_FFEA,
	CSCDpin96PinElectronics::CB_CA_CD,
	CSCDpin96PinElectronics::CB_CA_FD
};


CSCPeDriveCompareStateView::CSCPeDriveCompareStateView()
{

}

CSCPeDriveCompareStateView::~CSCPeDriveCompareStateView()
{

}

void
CSCPeDriveCompareStateView::CreateView()
{
	CSCPeDriveCompareStateDoc *pDoc = (CSCPeDriveCompareStateDoc *) GetDocument();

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
	
	CSCPeDrvCmpStGridTable *table = new CSCPeDrvCmpStGridTable(pDoc, pDoc->GetChanRangeList());
	
    m_pGrid->RegisterDataType(wxGRID_VALUE_NUMBER,
		new wxGridCellStringRenderer(),
		new CSCPeDrvCmpStGridSwitchCellEditor(table));
	
    m_pGrid->RegisterDataType(wxGRID_VALUE_CHOICE,
                              new CSCPeDrvCmpStGridCellRenderer(),
                              new CSCPeDrvCmpStGridCellChoiceEditor(table));

    m_pGrid->SetTable(table, TRUE);
	
    m_pGrid->SetMargins(0, 0);

    wxGridCellAttr *attr = new wxGridCellAttr;
	attr->SetBackgroundColour(wxColour(186,241,255));
	m_pGrid->SetColAttr(CSCPeDrvCmpStGridTable::COL_DRIVE_STATE, attr);
    attr->IncRef();
	m_pGrid->SetColAttr(CSCPeDrvCmpStGridTable::COL_HI_Z_STATE, attr);
    attr->IncRef();
	m_pGrid->SetColAttr(CSCPeDrvCmpStGridTable::COL_COMP_B_STATE, attr);
    attr->IncRef();
	m_pGrid->SetColAttr(CSCPeDrvCmpStGridTable::COL_COMP_A_STATE, attr);

	m_pGrid->AutoSizeColumns(false);

#define VRANGE_COL_WIDTH 80
    m_pGrid->SetColumnWidth(CSCPeDrvCmpStGridTable::COL_DRIVE_STATE, VRANGE_COL_WIDTH);
    m_pGrid->SetColumnWidth(CSCPeDrvCmpStGridTable::COL_HI_Z_STATE, VRANGE_COL_WIDTH);
    m_pGrid->SetColumnWidth(CSCPeDrvCmpStGridTable::COL_COMP_B_STATE, VRANGE_COL_WIDTH);
    m_pGrid->SetColumnWidth(CSCPeDrvCmpStGridTable::COL_COMP_A_STATE, VRANGE_COL_WIDTH);


/////////////////

	CSCGridHorizontalHeader* pHorizHeader = ((CSCGrid*)m_pGrid)->CreateHorizontalHeader();

	CSCGridColumnLabelItem *pItem0;

	pItem0 = pHorizHeader->AppendItem("Drive");
		pItem0->SetChildsHeightFactor(1./2);
		
		pItem0->AppendItem("State");
		pItem0->AppendItem("D-FFEA");
		pItem0->AppendItem("D-CFEA");
		pItem0->AppendItem("D-FD");
		pItem0->AppendItem("D-CD");

	pItem0 = pHorizHeader->AppendItem("Hi-Z");
		pItem0->SetChildsHeightFactor(1./2);
		
		pItem0->AppendItem("State");
		pItem0->AppendItem("En-FFEA");
		pItem0->AppendItem("En-CFEA");
		pItem0->AppendItem("En-FD");
		pItem0->AppendItem("En-CD");

	pItem0 = pHorizHeader->AppendItem("CompB");
		pItem0->SetChildsHeightFactor(1./2);
		
		pItem0->AppendItem("State");
		pItem0->AppendItem("CB-FFEA");
		pItem0->AppendItem("CB-CD");
		pItem0->AppendItem("CB-FD");

	pItem0 = pHorizHeader->AppendItem("CompA");
		pItem0->SetChildsHeightFactor(1./2);
		
		pItem0->AppendItem("State");
		pItem0->AppendItem("CA-FFEA");
		pItem0->AppendItem("CA-CD");
		pItem0->AppendItem("CA-FD");

	pHorizHeader->Init();
}

void
CSCPeDriveCompareStateView::OnCellValueChanged(wxGridEvent & event)
{
	int iRow = event.GetRow();
    int iCol = event.GetCol();
	
    CSCBiPageSaver BiPageSaver(*((CSCInteractDocBase *) GetDocument())->DocInstDpin96());
    m_pMainFrame->EnableDebug(false);

	WriteChnlsGrp(iRow, iCol);
    
	m_pMainFrame->EnableDebug(true);
}

void
CSCPeDriveCompareStateView::WriteChnlsGrp(unsigned int uiChnlGrp, unsigned int uiCol)
{
	CSCPeDriveCompareStateDoc* pDoc = (CSCPeDriveCompareStateDoc *) GetDocument();
	CSCPeDrvCmpStGridTable *pTasble = (CSCPeDrvCmpStGridTable*)m_pGrid->GetTable();

	unsigned int uiValue = pTasble->GetValueAsLong(uiChnlGrp, uiCol);
	unsigned int uiChnlFrom, uiChnlTo;
	int iK, iNum;

	
	pDoc->ChnlFromTo(iK, iNum, uiChnlFrom, uiChnlTo, uiChnlGrp);
	
    for (int i = 0; i < iNum; i++) 
	{
		CSCDpin96PinElectronics* pPe = pDoc->GetDpin96PinElct(uiChnlFrom);

		if(CSCPeDrvCmpStGridTable::sm_gridColLabel[uiCol]!="State")
		{
			wxASSERT((CSCDpin96PinElectronics::ECpuRegister)sm_iBuses[uiCol]!=-1);
			pPe->WriteCpuRegister(pDoc, (CSCDpin96PinElectronics::ECpuRegister)sm_iBuses[uiCol], uiValue);
		}
		else
		{
			if(uiCol == CSCPeDrvCmpStGridTable::COL_DRIVE_STATE) 
			{
				switch (uiValue) {
				case CSCPeDrvCmpStGridTable::STATE_DIRECT:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D_BP, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_D, 1); 
					break;

				case CSCPeDrvCmpStGridTable::STATE_DELAYED:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_HOLD_D, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_D_DIAG, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D_FFEA, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D_CFEA, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D_FD, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D_CD, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN_OR, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D_OR, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_D_BP, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_D, 1); 
					break;

				case CSCPeDrvCmpStGridTable::STATE_FORCE_1:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_D, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_CPU_D, 1); 
					break;

				case CSCPeDrvCmpStGridTable::STATE_FORCE_0:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_D, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_CPU_D, 0); 
					break;

				default:
					break;
				}
			}
			else if(uiCol == CSCPeDrvCmpStGridTable::COL_HI_Z_STATE) {
				switch (uiValue) {
				case CSCPeDrvCmpStGridTable::STATE_DIRECT:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN_BP, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_EN, 1); 
					break;

				case CSCPeDrvCmpStGridTable::STATE_DELAYED:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_HOLD_EN, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_EN_DIAG, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN_FFEA, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN_CFEA, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN_FD, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN_CD, 1); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_EN_BP, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_EN, 1); 
					break;

				case CSCPeDrvCmpStGridTable::STATE_FORCE_1:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_EN, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_CPU_EN, 1); 
					break;

				case CSCPeDrvCmpStGridTable::STATE_FORCE_0:
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_SEL_RT_EN, 0); 
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_CPU_EN, 0); 
					break;

				default:
					break;
				}
			}
			else
			{
				if( uiValue == CSCPeDrvCmpStGridTable::STATE_DIRECT)
				{
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_C_BP, 1); 

					SetCellData(i, uiCol == CSCPeDrvCmpStGridTable::COL_COMP_B_STATE ? 
											CSCPeDrvCmpStGridTable::COL_COMP_A_STATE :
											CSCPeDrvCmpStGridTable::COL_COMP_B_STATE, 
								uiValue, CSCPeDriveCompareStateView::DATA_CHANGED);
				}
				else
				{
					pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_C_BP, 0); 

					if( uiValue == CSCPeDrvCmpStGridTable::STATE_FORCE_1 || 
						uiValue == CSCPeDrvCmpStGridTable::STATE_FORCE_0)
					{
						pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CPU_C, 1); 
					}

					if(uiCol == CSCPeDrvCmpStGridTable::COL_COMP_B_STATE)
					{
						SetCellData(i, CSCPeDrvCmpStGridTable::COL_COMP_A_STATE, pDoc->CalcCompAState(pPe), 
									CSCPeDriveCompareStateView::DATA_CHANGED);

						if( uiValue == CSCPeDrvCmpStGridTable::STATE_DELAYED)
						{
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CB_FFEA, 1); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CB_CD, 1); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CB_FD, 1); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_MU_B, 0); 
						}
						else
						{
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CB_FFEA, 0); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CB_CD, 0); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CB_FD, 0); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_MU_B, 1); 

							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_CPU_CB, 
												  uiValue == CSCPeDrvCmpStGridTable::STATE_FORCE_1 ? 1 : 0); 
						}
					}
					else 
					{
						SetCellData(i, CSCPeDrvCmpStGridTable::COL_COMP_B_STATE, pDoc->CalcCompBState(pPe), CSCPeDriveCompareStateView::DATA_CHANGED);

						if( uiValue == CSCPeDrvCmpStGridTable::STATE_DELAYED)
						{
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CA_FFEA, 1); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CA_CD, 1); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CA_FD, 1); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_MU_A, 0); 
						}
						else
						{
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CA_FFEA, 0); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CA_CD, 0); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_CA_FD, 0); 
							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_Sel_MU_A, 1); 

							pPe->WriteCpuRegister(pDoc, CSCDpin96PinElectronics::CR_CPU_CA, 
												  uiValue == CSCPeDrvCmpStGridTable::STATE_FORCE_1 ? 1 : 0); 
						}
					}
				}
			}
		}
		
		uiChnlFrom += iK;
    }

	m_pGrid->SetCellTextColour(uiChnlGrp, uiCol,*wxRED);

    pDoc->UpdateChnlsGrp(uiChnlGrp, uiCol, uiValue);

	m_pGrid->ForceRefresh();
}


void
CSCPeDriveCompareStateView::SetCellData(unsigned int uiRow, unsigned int uiCol, unsigned int uiData, EDataState eDataState)
{
    if (eDataState == DATA_INIT) 
        m_pGrid->SetCellTextColour(uiRow, uiCol,*wxBLACK);
	else
        m_pGrid->SetCellTextColour(uiRow, uiCol,*wxRED);

	m_pGrid->GetTable()->SetValueAsLong(uiRow, uiCol, uiData);
}

////////////////////////////////////////////////////////////////////////////////
//      CSCPeDrvCmpStGridTable          
////////////////////////////////////////////////////////////////////////////////
wxString
CSCPeDrvCmpStGridTable::sm_gridColLabel[] =
{
	"State", "D-FFEA", "D-CFEA", "D-FD", "D-CD", 
	"State", "En-FFEA", "En-CFEA", "En-FD", "En-CD", 
	"State", "CB-FFEA", "CB-CD", "CB-FD", 
	"State", "CA-FFEA", "CA-CD", "CA-FD"
};

wxString
CSCPeDrvCmpStGridTable::sm_strStates[] = 
{
	"direct",
	"delayed",
	"force 1",
	"force 0",
	"unknown",
};


CSCPeDrvCmpStGridTable::CSCPeDrvCmpStGridTable(CSCPeDriveCompareStateDoc *pDoc, const ChanRangeList *pChanRangeList):
CSCUintGridTable(pChanRangeList->size(), COLS),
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

CSCPeDrvCmpStGridTable::~CSCPeDrvCmpStGridTable()
{
    delete[]m_arrChnlGrps;
}

wxString
CSCPeDrvCmpStGridTable::GetValue(int row, int col)
{
	unsigned int uiVal = GetValueAsLong(row, col);

	if( sm_gridColLabel[col]=="State" )
		return sm_strStates[uiVal];
	else
	{
		return CSCUintGridTable::GetValue(row, col);
	}
}

void
CSCPeDrvCmpStGridTable::SetValue(int row, int col, const wxString & value)
{
	wxASSERT(sm_gridColLabel[col]=="State");

	for(int i=0; i < STATES; i++)
		if(sm_strStates[i]==value)
			*(m_grdata + row * m_uiCols + col) = i;
}

wxString
CSCPeDrvCmpStGridTable::GetTypeName(int WXUNUSED(row), int col)
{
    if (sm_gridColLabel[col]=="State")
		return wxGRID_VALUE_CHOICE;
	else
		return wxGRID_VALUE_NUMBER;
}

bool
CSCPeDrvCmpStGridTable::CanGetValueAs(int WXUNUSED(row), int col,
                                const wxString & typeName)
{
    if (sm_gridColLabel[col]=="State")
		 return typeName == wxGRID_VALUE_CHOICE;
	else
		 return typeName == wxGRID_VALUE_NUMBER;
}


wxString
CSCPeDrvCmpStGridTable::GetRowLabelValue(int row)
{
    int iFrom = m_arrChnlGrps[row][0];
    int iTo = m_arrChnlGrps[row][1];
	
    if (iFrom == iTo) {
        return wxString::Format("%d", iFrom);
    }
	
    return wxString::Format("(%d..%d)", iFrom, iTo);
}

wxString
CSCPeDrvCmpStGridTable::GetColLabelValue(int col)
{
    return CSCPeDrvCmpStGridTable::sm_gridColLabel[col];
}


//===============================================================================
//      CSCPeDrvCmpStGridCellRenderer          
//===============================================================================

wxString
#ifndef BU_WXWIN_2_8
CSCPeDrvCmpStGridCellRenderer::GetString(wxGrid & grid, int row, int col)
#else
CSCPeDrvCmpStGridCellRenderer::GetString(const wxGrid & grid, int row, int col)
#endif
{
    return grid.GetTable()->GetValue(row, col);
}

///===============================================================================
//      CSCPeDrvCmpStGridCellChoiceEditor          
//===============================================================================

CSCPeDrvCmpStGridCellChoiceEditor::CSCPeDrvCmpStGridCellChoiceEditor(CSCPeDrvCmpStGridTable * pGridTable):
	wxGridCellChoiceEditor(0, NULL), m_pGridTable(pGridTable)
{
};


void
CSCPeDrvCmpStGridCellChoiceEditor::BeginEdit(int row, int col, wxGrid * grid)
{
    wxASSERT_MSG(m_control, wxT("The wxGridCellEditor must be created first!"));

    wxGridCellEditorEvtHandler* evtHandler = NULL;
    if (m_control)
        evtHandler = wxDynamicCast(m_control->GetEventHandler(), wxGridCellEditorEvtHandler);

    // Don't immediately end if we get a kill focus event within BeginEdit
    if (evtHandler)
        evtHandler->SetInSetFocus(true);

    Combo()->Clear();

    for (int i = 0; i < CSCPeDrvCmpStGridTable::STATES-1; i++)
        Combo()->Append(CSCPeDrvCmpStGridTable::sm_strStates[i]);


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
CSCPeDrvCmpStGridCellChoiceEditor::EndEdit(int row, int col, wxGrid * grid)
{
    wxString value = Combo()->GetValue();
    int pos = Combo()->GetSelection();

    bool changed = pos!=-1 && pos != int (m_pGridTable->GetValueAsLong(row, col));

    if (changed)
        grid->GetTable()->SetValue(row, col, value);

    return changed;
}

//===============================================================================
//      CSCPeDrvCmpStGridSwitchCellEditor          
//===============================================================================
void
CSCPeDrvCmpStGridSwitchCellEditor::Create(wxWindow * parent,
                                    wxWindowID id, wxEvtHandler * evtHandler)
{
    // just a text control
     wxGridCellNumberEditor::Create(parent, id, evtHandler);

#if wxUSE_VALIDATORS
     Text()->SetValidator(wxTextValidator(wxFILTER_ASCII));
#endif // wxUSE_VALIDATORS
}

void
CSCPeDrvCmpStGridSwitchCellEditor::BeginEdit(int row, int col, wxGrid * grid)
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
CSCPeDrvCmpStGridSwitchCellEditor::EndEdit(int row, int col, wxGrid * grid)
{
	const unsigned int uiBusMaxValue[CSCPeDrvCmpStGridTable::COLS] = {
		0,
		0xf,                        // CB_D_FFEA,
		0xf,                        // CB_D_CFEA,
		0xf,                        // CB_D_FD,
		0x1f,                       // CB_D_CD, 

		0,
		0xf,                        // CB_EN_FFEA,
		0xf,                        // CB_EN_CFEA,
		0xf,                        // CB_EN_FD,
		0x1f,                       // CB_EN_CD,

		0,
		0x1f,                       // CB_CB_FFEA
		0x1f,                       // CB_CB_CD
		0xf,                        // CB_CB_FD

		0,
		0x1f,                       // CB_CA_FFEA
		0x1f,                       // CB_CA_CD
		0xf							// CB_CA_FD
	};


    bool changed;

    wxString text(Text()->GetValue());
    unsigned int uiVal = 0;
	wxString strMess;

	if (text.IsEmpty())
		strMess = "Empty data";
	else 
	{
		if (CSCBuCommon::Str2Uint(uiVal, text)) 
		{
			if (uiVal > uiBusMaxValue[col])
				strMess.Printf("Value is not in allowed range : [0..0x%X]", uiBusMaxValue[col]);
		}
		else
		{
			strMess = "Invalid integer value";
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
CSCPeDrvCmpStGridSwitchCellEditor::GetString() const
{
    return m_strOldValue;
}


