// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif
//#include <wx/xrc/xmlres.h>
#include <wx/image.h>
#include <wx/config.h>
//#include <wx/grid.h>
#include "TestProg.hxx"

#include "GridHeader.h"
#include <vector>
#include <wx/string.h>
#include "SmcMainFrame.h"
#include "SmcImages.h"
#include "wx/imagjpeg.h"
#include "wx/imagpcx.h"
#include "wx/imagtga.h"
#include "wx/imagxpm.h"
#include "wx/imagpng.h"
#include "wx/imaggif.h"
#include "wx/object.h"
#include <wx/imaglist.h>
#include "wx/imagtiff.h"
#include "wx/hashmap.h"
#include "string.h"
#include "wx/imagbmp.h"
#include "wx/variant.h"
#include "wx/defs.h"
#include "wx/stream.h"
#include "wx/imagpnm.h"
#include "wx/imagiff.h"
#include "SmcRoleManager.h"
#include "SmcPreferencesDlg.h"

static const int ID_TEXT = -1;
static const int ID_LISTCTRL = -1;
static const int ID_TEXTCTRL = -1;
static const int ID_GRID = -1;


const char* SmcTaskPropertyWnd::ms_szLayoutName = "PropertiesWindow";
const char* SmcSVDetailedWnd::ms_szLayoutName = "DetailedWindow";
const char* SmcSVDetailLoopSlotResults::ms_szLayoutName = "SlotFailsPerLoopWnd";
const char* SmcTaskPropertyDialog::ms_szLayoutName = "PopupPropertiesWnd";

//SmcTaskDef* GetActiveTask_Level2();

////////////////////////////////////////////////////////////////////////////////////////
//   SmcSVDetailedWndBase implementation

BEGIN_EVENT_TABLE(SmcSVDetailedWndBase, wxPanel)
//    EVT_CLOSE(SmcSVDetailProperties::OnClose)
    EVT_SIZE(SmcSVDetailedWndBase::OnSize)
//    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcSVDetailedWndBase::OnSmcSignal)
END_EVENT_TABLE()


SmcSVDetailedWndBase::SmcSVDetailedWndBase(wxWindow* parent, bool bIsPopup, wxWindowID id, const wxSize& size)
    : wxPanel(parent, id, wxDefaultPosition, size)
    , m_pCurrTask(NULL)
    , m_pWndToCheckShowState(NULL)
    , m_bPopup(bIsPopup)
{
//    CreateGUI();
}


SmcSVDetailedWndBase::~SmcSVDetailedWndBase()
{
}


//void SmcSVDetailedWndBase::CreateGUI()
//{
//}


void SmcSVDetailedWndBase::OnSize(wxSizeEvent& event)
{
    Layout();
}


////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
//   SmcGridStatusCellRenderer (nneded for SmcSVDetailProperties)

struct SLastGrgImage
{
    wxGrid*   pGrid;
    int       status;
};

// One for popup (PDB) instance, other for session detailed view instance
SLastGrgImage g_tmpGridTaskStatusImages[2] = { {NULL, IMGID_NONE}, {NULL, IMGID_NONE} };

class SmcGridStatusCellRenderer   :  public wxGridCellStringRenderer
{
public:
    virtual void Draw(wxGrid& grid, wxGridCellAttr& atr, wxDC& dc, const wxRect& rect, int row, int col, bool isSelected);
};

void SmcGridStatusCellRenderer::Draw(wxGrid& grid, wxGridCellAttr& atr, wxDC& dc, const wxRect& rect, int row, int col, bool isSelected)
{
    // Find proper status icon
    int lastStatus = 0;
    if(&grid == g_tmpGridTaskStatusImages[0].pGrid)
    {
        lastStatus = g_tmpGridTaskStatusImages[0].status;
    }
    else if(&grid == g_tmpGridTaskStatusImages[1].pGrid)
    {
        lastStatus = g_tmpGridTaskStatusImages[1].status;
    }

    if(lastStatus)
    {
        wxRect rctText(rect.width > 22   ?   rect.x + 22 : rect.x, 
                       rect.y, 
                       rect.width,
                       rect.height);
    
        wxGridCellRenderer::Draw(grid, atr, dc, rect, row, col, isSelected);
    //    wxGridCellStringRenderer::Draw(grid, atr, dc, rctText, row, col, isSelected);
    
        dc.DrawIcon(SmcMainFrame::GetInstance()->GetSessionTreeImgList()->GetIcon(lastStatus),
                    rect.x, rect.height > 16  ?   rect.y + (rect.height - 16) / 2   :  rect.y);
    
        wxGridCellStringRenderer::Draw(grid, atr, dc, rctText, row, col, isSelected);
    }
    else
    {
        wxGridCellStringRenderer::Draw(grid, atr, dc, rect, row, col, isSelected);
    }
}

////////////////////////////////////////////////////////////////////////////////////////
//   SmcSVDetailProperties implementation

BEGIN_EVENT_TABLE(SmcSVDetailProperties, SmcSVDetailedWndBase)
//    EVT_CLOSE(SmcSVDetailProperties::OnClose)
    EVT_SIZE(SmcSVDetailProperties::OnSize)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcSVDetailProperties::OnSmcSignal)
END_EVENT_TABLE()


SmcSVDetailProperties::SmcSVDetailProperties(wxWindow* parent, bool bIsPopup, wxWindowID id, 
                                             const wxSize& size)
    : SmcSVDetailedWndBase(parent, bIsPopup, id, size)
    , m_pGrid(NULL)
    , m_pList(NULL)
//    , m_bPopup(bIsPopup)
//    , m_txtInstrument(NULL)
//    , m_txtLibName(NULL)
//    , m_txtDescription(NULL)
{
    CreateGUI();
}


SmcSVDetailProperties::~SmcSVDetailProperties()
{
/*
    if(g_tmpGridTaskStatusImages[0].pGrid == m_pGrid)
    {
        g_tmpGridTaskStatusImages[0].pGrid = NULL;
    }
    else if(g_tmpGridTaskStatusImages[1].pGrid == m_pGrid)
    {
        g_tmpGridTaskStatusImages[1].pGrid = NULL;
    }
*/
}


#define USE_GRID_IN_PROP

void SmcSVDetailProperties::CreateGUI()
{
    const char* szNames[] = {
                                "Type:",
                                "Hardware Type:",
                                "Associated HW Type:",
                                "Loadboard Type:",
                                "Selected Slots:",
                                "Attributes:",
                                "Last Status:",
                                "External Name:",
                                "Internal Name:",
                                "Is Group:",
                                "Index in Global Task list:",
                                "Order:",
                                "Class Name:",
                                "Library:",
                                "STDF Name:",
                                "Cal Interval:",
                                "DCV_TEST_LIB",
                                "DCV_TEST_CLASS"
                            };

    int i;
    wxWindow* parent = this;
    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

#ifdef USE_GRID_IN_PROP
    m_pGrid = new wxGrid( parent, -1, wxDefaultPosition, wxSize(50,50), wxWANTS_CHARS | wxSUNKEN_BORDER);

    i = (m_bPopup   ?   1 : 0);

    g_tmpGridTaskStatusImages[i].pGrid = m_pGrid;
    g_tmpGridTaskStatusImages[i].status = IMGID_NONE;

    m_pGrid->CreateGrid(rowTotal, 1, wxGrid::wxGridSelectRows);

    m_pGrid->SetLabelBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
    //    grdLoops->SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));

    m_pGrid->SetRowLabelSize(80);
    m_pGrid->SetRowLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
    m_pGrid->SetColLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);
    m_pGrid->EnableDragGridSize(false);
    m_pGrid->EnableEditing(false);
    m_pGrid->SetSelectionMode(wxGrid::wxGridSelectRows);

    m_pGrid->SetColSize(0, 200);
    m_pGrid->SetColLabelValue(0, "");

    for(i = 0;   i < rowTotal;   ++i)
    {
        m_pGrid->SetRowLabelValue(i, szNames[i]);
        m_pGrid->SetCellValue(i, 0, "");
    }

    m_pGrid->SetCellRenderer(rowLastStatus, 0, new SmcGridStatusCellRenderer);

    szrMain->Add(m_pGrid, 1, +wxEXPAND|wxALL, 5);
#else
    m_pList = new wxListCtrl( parent, ID_LISTCTRL, wxDefaultPosition, wxSize(50,50), wxLC_REPORT|wxSUNKEN_BORDER|wxLC_SINGLE_SEL|wxLC_HRULES|wxLC_VRULES);

    m_pList->InsertColumn(0, "");
    m_pList->InsertColumn(1, "");

    for(i = 0;   i < rowTotal;   ++i)
    {
        m_pList->InsertItem(i, szNames[i]);
        m_pList->SetItem(i, 1, "");
    }

    szrMain->Add(m_pList, 1, wxEXPAND|wxALL, 5);
#endif
    SetSizer(szrMain);
    Layout();
/*
    wxWindow* parent = this;
    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

    wxStaticBox* sb = new wxStaticBox( parent, -1, "Check Dps16 Memory" );
    wxStaticBoxSizer* szrSb = new wxStaticBoxSizer( sb, wxVERTICAL );

    wxFlexGridSizer* szrFlexGrd = new wxFlexGridSizer( 2, 0, 0 );
//    szrFlexGrd->SetFlexibleDirection(wxVERTICAL); //wxHORIZONTAL);
//    szrFlexGrd->AddGrowableCol(0, 0);
    szrFlexGrd->AddGrowableCol(1, 0);
    szrFlexGrd->SetNonFlexibleGrowMode(wxFLEX_GROWMODE_SPECIFIED);
//    szrFlexGrd->RemoveGrowableCol(0);

//    szrFlexGrd->AddGrowableCol(0, 0);
//    szrFlexGrd->AddGrowableRow(1, 1);
        const int iRightSize = 300;

        wxStaticText *item11 = new wxStaticText( parent, ID_TEXT, wxT("Status:"), wxDefaultPosition, wxDefaultSize, 0 );
        szrFlexGrd->Add( item11, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
//        szrFlexGrd->Add( item11, 0, wxALIGN_RIGHT|wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        wxStaticText *item12 = new wxStaticText( parent, ID_TEXT, wxT("(not impl) Passed 1, Failed 4, Aborted 1"), wxDefaultPosition, wxSize(iRightSize, -1), 0 );
//        szrFlexGrd->Add( item12, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
        szrFlexGrd->Add( item12, 1, wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        wxStaticText *item13 = new wxStaticText( parent, ID_TEXT, wxT("Device:"), wxDefaultPosition, wxDefaultSize, 0 );
        szrFlexGrd->Add( item13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
//        szrFlexGrd->Add( item13, 0, wxALIGN_RIGHT|wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        m_txtInstrument = new wxStaticText( parent, ID_TEXT, wxT(""), wxDefaultPosition, wxSize(iRightSize, -1), 0 );
//        szrFlexGrd->Add( item14, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
        szrFlexGrd->Add( m_txtInstrument, 0, wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        wxStaticText *item15 = new wxStaticText( parent, ID_TEXT, wxT("Time:"), wxDefaultPosition, wxDefaultSize, 0 );
        szrFlexGrd->Add( item15, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
//        szrFlexGrd->Add( item15, 0, wxALIGN_RIGHT|wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        wxStaticText *item16 = new wxStaticText( parent, ID_TEXT, wxT("0.1 (not impl)"), wxDefaultPosition, wxSize(iRightSize, -1), 0 );
        szrFlexGrd->Add( item16, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
//        szrFlexGrd->Add( item16, 0, wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        wxStaticText *item17 = new wxStaticText( parent, ID_TEXT, wxT("Library:"), wxDefaultPosition, wxDefaultSize, 0 );
        szrFlexGrd->Add( item17, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
//        szrFlexGrd->Add( item17, 0, wxALIGN_RIGHT|wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        m_txtLibName = new wxStaticText( parent, ID_TEXT, wxT(""), wxDefaultPosition, wxSize(iRightSize, -1), 0 );
//        szrFlexGrd->Add( item18, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
        szrFlexGrd->Add( m_txtLibName, 0, wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        wxStaticText *item19 = new wxStaticText( parent, ID_TEXT, wxT("Description:\n \n "), wxDefaultPosition, wxSize(-1, 60), 0 );
        szrFlexGrd->Add( item19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
//        szrFlexGrd->Add( item19, 0, wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

        m_txtDescription = new wxStaticText( parent, ID_TEXT, wxT("Check Dps16 Memory (actually could contain blah blah blah"), wxDefaultPosition, wxSize(iRightSize, 60), 0 );
        m_txtDescription->Wrap(iRightSize - 10);
//        szrFlexGrd->Add( item20, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
        szrFlexGrd->Add( m_txtDescription, 0, wxEXPAND|wxLEFT|wxRIGHT|wxTOP, 5 );

///@        szrFlexGrd->Add( 20, 20, 0, wxALIGN_CENTER|wxALL, 5 );
//        szrFlexGrd->Add( 20, 20, 0, wxEXPAND|wxALL, 5 );

///@        wxStaticText *item21 = new wxStaticText( parent, ID_TEXT, wxT("more text here)"), wxDefaultPosition, wxDefaultSize, 0 );
///@        szrFlexGrd->Add( item21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

//    szrSb->Add(szrFlexGrd, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    szrSb->Add( szrFlexGrd, 1, wxEXPAND|wxFIXED_MINSIZE|wxALL, 5 );

    szrMain->Add(szrSb, 0, wxALIGN_CENTER_VERTICAL, 0);

    SetSizer(szrMain);
    Layout();
    //Fit();
//    szrMain->SetSizeHints(this);
*/
}


void SmcSVDetailProperties::Update(const SmcTaskDef* pTaskDef)
{
    int i, ndxStatus = (m_bPopup  ?  1 : 0);
    g_tmpGridTaskStatusImages[ndxStatus].pGrid = m_pGrid;

    g_tmpGridTaskStatusImages[ndxStatus].status = IMGID_NONE;

    // Show empty data for if pTaskDef is not selected in deailed window
    if(pTaskDef   &&   (m_bPopup   ||   wxCHK_UNCHECKED != pTaskDef->GetSelectionState()))
    {
        int ndxTask = pTaskDef->GetUDSTaskIndex();

        if(ndxTask >= 0)
        {
            const char* szTxt;
            // The information taken here is read-only and is not expected to change.
            // So, do not use semaphore to avoid some deadlock situations
            ///@ SharedMemory::lock shmLock;

            UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
            if(globalTaskList)
            {
                UDS::UTL_UDSTaskDesc* taskDesc = globalTaskList->GetTaskDesc(ndxTask);
                if(taskDesc)
                {
#ifdef USE_GRID_IN_PROP
                    m_pGrid->SetCellValue(rowType, 0, pTaskDef->GetTaskTypeStr());

                    szTxt = taskDesc->GetHardwareTypeStr();
                    m_pGrid->SetCellValue(rowHwType, 0, szTxt);

                    szTxt = taskDesc->GetAssociatedHwTypeStr();
                    m_pGrid->SetCellValue(rowAssocHwType, 0, szTxt);

                    if(pTaskDef->IsGroup())
                    {
                        szTxt = pTaskDef->GetLoadboardsString(false, !m_bPopup, false);
                    }
                    else
                    {
                        szTxt = taskDesc->GetLoadboards();
                    }
                    m_pGrid->SetCellValue(rowLoadboards, 0, (szTxt ? szTxt : ""));

                    szTxt = pTaskDef->GetSelectedSlotsString();
                    m_pGrid->SetCellValue(rowSelectedSlots, 0, szTxt);

                    szTxt = taskDesc->GetAttributes();
                    m_pGrid->SetCellValue(rowAttributes, 0, szTxt);

                        smcASSERT(SmcMainFrame::GetInstance());
//                    bool bUsePdb = SmcMainFrame::GetInstance()->IsShowingPdbData(); 
                        smcASSERT(!pTaskDef->IsRoot());
                    int lastStatus;
                    if(m_bPopup)
                    {
                        lastStatus = pTaskDef->GetGeneralPdbStatus(true, false);
                        if((pTaskDef->IsGroup()  ||  0 == (lastStatus & IMGID_FAILED))
                           &&   pTaskDef->HasExpiredCalibration())
                        {
                            lastStatus |= IMGID_EXPCAL;
                        }
                        szTxt = SmcGuiDataManager::StatusToString(lastStatus, false);
                    }
                    else
                    {
                        lastStatus = pTaskDef->GetWiseSessionTreeImage(); //(bUsePdb  ?  pTaskDef->GetGeneralPdbStatus(true, true) : pTaskDef->GetLastRunGeneralStatus());
                        szTxt = SmcGuiDataManager::StatusToString(lastStatus, true);
                    }

                    g_tmpGridTaskStatusImages[ndxStatus].status = lastStatus;

                    m_pGrid->SetCellValue(rowLastStatus, 0, szTxt);

                    m_pGrid->SetCellValue(rowExtName, 0, pTaskDef->GetExtName());

                    szTxt = taskDesc->GetInternalName();
                    m_pGrid->SetCellValue(rowIntName, 0, szTxt);

                    m_pGrid->SetCellValue(rowIsGroup, 0, pTaskDef->IsGroup() ? "Yes" : "No");

                    m_pGrid->SetCellValue(rowIndex, 0, wxString::Format("%d", ndxTask).c_str());

                    m_pGrid->SetCellValue(rowOrder, 0, wxString::Format("%d", taskDesc->GetOrder()).c_str());

                    szTxt = taskDesc->GetClassName();
                    m_pGrid->SetCellValue(rowClassName, 0, szTxt);

                    szTxt = taskDesc->GetSourceLibrary();
                    m_pGrid->SetCellValue(rowLibrary, 0, szTxt);

                    szTxt = taskDesc->GetStdfName();
                    m_pGrid->SetCellValue(rowStdfName, 0, szTxt);

                    int calInterval = 0;
                    taskDesc->GetTaskParameter("CalInterval", calInterval);
                    if (calInterval == 0)
                    {
                        m_pGrid->SetCellValue(rowCalInterval, 0, "");
                    }
                    else
                    {
                        char szBuf[64];
                        sprintf(szBuf, "%d", calInterval);
                        m_pGrid->SetCellValue(rowCalInterval, 0, szBuf);
                    }

                    const char* szDCV_TEST_LIB;
                    if (taskDesc->GetTaskParameter("DCV_TEST_LIB", szDCV_TEST_LIB))
                    {
                        m_pGrid->SetCellValue(rowDcvTestLib, 0, szDCV_TEST_LIB);
                    }
                    else
                    {
                        m_pGrid->SetCellValue(rowDcvTestLib, 0, "");
                    }

                    const char* szDCV_TEST_CLASS;
                    if (taskDesc->GetTaskParameter("DCV_TEST_CLASS", szDCV_TEST_CLASS))
                    {
                        m_pGrid->SetCellValue(rowDcvTestClass, 0, szDCV_TEST_CLASS);
                    }
                    else
                    {
                        m_pGrid->SetCellValue(rowDcvTestClass, 0, "");
                    }

#endif                    
//                    m_txtInstrument->SetLabel(szTxt  ?  szTxt  :  wxEmptyString);

//                    m_txtLibName->SetLabel(szTxt  ?  szTxt  :  wxEmptyString);

//                    szTxt = taskDesc->GetDescription();
//                    m_txtDescription->SetLabel(szTxt  ?  szTxt  :  wxEmptyString);

                    return;
                }
            }
        }
    }

    // Make data empty
#ifdef USE_GRID_IN_PROP
    for(i = 0;   i < rowTotal;   ++i)
    {
        m_pGrid->SetCellValue(i, 0, "");
    }
#endif
//    m_txtInstrument->SetLabel(wxEmptyString);
//    m_txtLibName->SetLabel(wxEmptyString);
//    m_txtDescription->SetLabel(wxEmptyString);
}


void SmcSVDetailProperties::OnSize(wxSizeEvent& event)
{
    Layout();

    int w, h;
#ifdef USE_GRID_IN_PROP
    m_pGrid->GetSize(&w, &h);
#else
    m_pList->GetSize(&w, &h);
#endif

    h = w/2;
    if(h < 70)
    {
        h = 70;
    }
    else if(h > 175)
        h = 175;

    w -= h;
    if(w < 400)
        w = 400;

#ifdef USE_GRID_IN_PROP
    m_pGrid->SetRowLabelSize(h);
    m_pGrid->SetColSize(0, w);
#else
    m_pList->SetColumnWidth(0, h);
    m_pList->SetColumnWidth(1, w);
#endif
}


void SmcSVDetailProperties::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(IsReallyShown()) //GetParent()->IsShown())
    {
        if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
        {
            const SmcTaskDef* pTask = event.GetDetailViewTask();
            Update(pTask);
        }
        else if(smcSig_EndOfTask  &  event.GetSignalType())
        {
            size_t n = event.GetEndedTasks().GetCount();
                smcASSERT(n > 0);
            while(n--)
            {
                if(m_pCurrTask == event.GetEndedTasks()[n])
                {
                    Update(m_pCurrTask);
                    break;
                }
            }
        }
        else if(m_pCurrTask   &&   (smcSig_ShowPdbDataChanged  &  event.GetSignalType())  
                              &&   (smcSig_ShowPdbDataChanged  &  event.GetSubscriptionMask()))
        {
            Update(m_pCurrTask);
        }
    }
}


////////////////////////////////////////////////////////////////////////////////////////
//   class SmcGridCellNumberEditor implementation
////////////////////////////////////////////////////////////////////////////////////////
bool SmcGridCellNumberEditor::EndEdit(int row, int col, wxGrid* grid)
{
    if (!SmcMainFrame::GetInstance()->IsTesterBusy())
        return wxGridCellNumberEditor::EndEdit(row, col, grid);
    else
        return false;
}

////////////////////////////////////////////////////////////////////////////////////////
//   class SmcGridCellTextEditor implementation
////////////////////////////////////////////////////////////////////////////////////////
bool SmcGridCellTextEditor::EndEdit(int row, int col, wxGrid* grid)
{
    if (!SmcMainFrame::GetInstance()->IsTesterBusy())
        return wxGridCellTextEditor::EndEdit(row, col, grid);
    else
        return false;
}

////////////////////////////////////////////////////////////////////////////////////////
//   class SmcGridCellChoiceEditor implementation
////////////////////////////////////////////////////////////////////////////////////////
bool SmcGridCellChoiceEditor::EndEdit(int row, int col, wxGrid* grid)
{
    if (!SmcMainFrame::GetInstance()->IsTesterBusy())
        return wxGridCellChoiceEditor::EndEdit(row, col, grid);
    else
        return false;
}

////////////////////////////////////////////////////////////////////////////////////////
//   class SmcGridCellFloatEditor implementation
////////////////////////////////////////////////////////////////////////////////////////
bool SmcGridCellFloatEditor::EndEdit(int row, int col, wxGrid* grid)
{
    if (!SmcMainFrame::GetInstance()->IsTesterBusy())
        return wxGridCellFloatEditor::EndEdit(row, col, grid);
    else
        return false;
}

////////////////////////////////////////////////////////////////////////////////////////
//   class SmcCharParamGrid implementation
////////////////////////////////////////////////////////////////////////////////////////
BEGIN_EVENT_TABLE( SmcCharParamGrid, wxGrid )
    EVT_GRID_EDITOR_SHOWN   ( SmcCharParamGrid::OnGridEditorShown )
    EVT_GRID_CELL_CHANGE    ( SmcCharParamGrid::OnGridCellChanged )
    EVT_GRID_CELL_LEFT_CLICK( SmcCharParamGrid::OnGridCellLeftClick )
END_EVENT_TABLE()


SmcCharParamGrid::SmcCharParamGrid(wxWindow* parent, wxWindowID id, const wxPoint& pos,
              const wxSize& size, signed int style)
            : wxGrid(parent, id, pos, size, style)
            , m_iTaskNdx(-1)
            , m_commandStart(std::chrono::high_resolution_clock::now())
{
}

void SmcCharParamGrid::OnGridEditorShown( wxGridEvent& event )
{
    int iCol = event.GetCol();

    if(iCol == 0   ||   SmcMainFrame::GetInstance()->IsTesterBusy()
       ||   !SmcRoleManager::getInstance().IsFeatureAllowed(eEditCharParameters))
    {
        event.Veto();
        return;
    }
    event.Skip();
}

void SmcCharParamGrid::OnGridCellChanged( wxGridEvent& event )
{
    m_commandStart = std::chrono::high_resolution_clock::now();

    SaveResults(event.GetRow());
    event.Skip();
}

void SmcCharParamGrid::OnGridCellLeftClick( wxGridEvent& event )
{    
    // Get the time from the last cell click / change event
    auto elapsed               = std::chrono::high_resolution_clock::now() - m_commandStart;
    long long msFromLastChange = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();

    int row = event.GetRow();
    int col = event.GetCol();
    
    int iType = m_arrDataTypes.Item(row);

    if (iType == UDS::TYPE_BOOL && col == 1)
    {
        // Reset the command timer due to the checkbox toggle
        m_commandStart = std::chrono::high_resolution_clock::now();

        // Don't toggle the checkbox if another cell was just edited and
        // the user clicked on this checkbox to commit the other change
        // Otherwise, SmcExecNotifier::UpdateTask() will assert because
        // the other change is still in process.
        if (msFromLastChange < 100)
        {
            event.Veto();
            return;
        }

        ClearSelection();

        wxString strVal = GetCellValue(row, col);

        // Toggle the checkbox value
        if (strVal.Cmp("0") == 0 || strVal.IsEmpty())
            strVal = "1";
        else
            strVal = "0";
            
        SetCellValue(row, col, strVal);
        
        SaveResults(row);
        
        event.Veto();
        return;
    }

    event.Skip();
}

void SmcCharParamGrid::SaveResults(int iRow)
{
    SharedMemory::lock shmLock;

    UDS::UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if (globalTaskList)
    {
        UDS::UTL_UDSTaskDesc* taskDesc = globalTaskList->GetTaskDesc(m_iTaskNdx);
        if (taskDesc)
        {
            int iType = m_arrDataTypes.Item(iRow);
            if (iType == UDS::TYPE_INT)
            {
                long iValue;
                GetCellValue(iRow, 1).ToLong(&iValue);
                taskDesc->SetTaskCharacterization(GetCellValue(iRow, 0).c_str(), (int)iValue);
            }
            else if (iType == UDS::TYPE_UINT)
            {
                unsigned long iValue;
                GetCellValue(iRow, 1).ToULong(&iValue);
                taskDesc->SetTaskCharacterization(GetCellValue(iRow, 0).c_str(), (unsigned int)iValue);
            }
            else if (iType == UDS::TYPE_STRING)
            {
                taskDesc->SetTaskCharacterization(GetCellValue(iRow, 0).c_str(), GetCellValue(iRow, 1).c_str());
            }
            else if (iType == UDS::TYPE_DOUBLE || iType == UDS::TYPE_FLOAT)
            {
                double iValue;
                GetCellValue(iRow, 1).ToDouble(&iValue);
                taskDesc->SetTaskCharacterization(GetCellValue(iRow, 0).c_str(), iValue);
            }
            else if (iType == UDS::TYPE_BOOL)
            {
                taskDesc->SetTaskCharacterization(GetCellValue(iRow, 0).c_str(), GetCellValue(iRow, 1).Cmp("1") == 0 ? true : false);
            }
        }
        assert(SmcMainFrame::GetInstance());
        SmcMainFrame::GetInstance()->UpdateTaskCharParams(m_iTaskNdx);
    }
}

void SmcCharParamGrid::ClearCharacParams()
{
    ClearGrid();
    int iRows = GetNumberRows();
    if (iRows > 0)
    {
        DeleteRows(0, iRows);
    }
    m_arrDataTypes.Clear();
    Refresh();
}

void SmcCharParamGrid::LoadTaskCharParameters(int iTaskNdx)
{
    ClearCharacParams();
    m_iTaskNdx = iTaskNdx;

    if(iTaskNdx < 0)
    {
        if(iTaskNdx == -55)
        {
            // Initializing...
            if(1 > GetNumberRows())
            {
                AppendRows(1);
            }
            SetCellValue(0, 0, "Initializing...");
        }
        return;
    }

    // The information taken here is read-only and is not expected to change.
    // So, do not use semaphore to avoid some deadlock situations
    ///@ SharedMemory::lock shmLock;

    UDS::UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if (globalTaskList)
    {
        UDS::UTL_UDSTaskDesc* taskDesc = globalTaskList->GetTaskDesc(iTaskNdx);
        if (taskDesc)
        {
            const char* charName = taskDesc->GetInternalName();
            const char* charDescription;

            for (int i = 0; i < taskDesc->GetNumberOfTaskChars(); ++i)
            {
                UDS::DataType dType;
                taskDesc->GetTaskCharacterization(i, charName, dType);

                // To read the description we need to use the default value API
                int defaultValue;
                taskDesc->GetTaskCharacterization(charName, defaultValue, charDescription);

                // create item
                AppendRows();
                int iRow = GetNumberRows() - 1;
                SetCellValue(iRow, 0, charName);
                SetCellValue(iRow, 2, charDescription);
                SetCellAlignment(wxALIGN_CENTER, iRow, 1);
                AutoSizeColumn(0, false);      // Autosize the Name column but allow it to be made smaller
                SetReadOnly   (iRow, 2, true); // Don't go into Edit mode for the description

                if (dType == UDS::TYPE_INT)
                {
                    m_arrDataTypes.Add(UDS::TYPE_INT);
                    SetCellEditor(iRow, 1, new SmcGridCellNumberEditor());
                    int iValue;
                    taskDesc->GetTaskCharacterization(charName, iValue);
                    SetCellValue(iRow, 1, wxString::Format("%d", iValue));
                }
                else if (dType == UDS::TYPE_UINT)
                {
                    m_arrDataTypes.Add(UDS::TYPE_UINT);
                    SetCellEditor(iRow, 1, new SmcGridCellNumberEditor(0, 0x7FFFFFFF));
                    unsigned int uiValue;
                    taskDesc->GetTaskCharacterization(charName, uiValue);
                    SetCellValue(iRow, 1, wxString::Format("%u", uiValue));
                }
               else if (dType == UDS::TYPE_STRING)
                {
                    m_arrDataTypes.Add(UDS::TYPE_STRING);
                    SetCellEditor(iRow, 1, new SmcGridCellTextEditor);
                    const char* strValue;
                    taskDesc->GetTaskCharacterization(charName, strValue);
                    SetCellValue(iRow, 1, wxString::Format("%s", strValue));
                }
                else if (dType == UDS::TYPE_DOUBLE || dType == UDS::TYPE_FLOAT)
                {
                    m_arrDataTypes.Add(UDS::TYPE_DOUBLE);
                    SetCellEditor(iRow, 1, new SmcGridCellFloatEditor);
                    double dValue;
                    taskDesc->GetTaskCharacterization(charName, dValue);
                    SetCellValue(iRow, 1, wxString::Format("%g", dValue));
                }
                else if (dType == UDS::TYPE_BOOL)
                {
                    // Show a single-click checkbox
                    m_arrDataTypes.Add(UDS::TYPE_BOOL);
                    SetCellRenderer(iRow, 1, new wxGridCellBoolRenderer);
                    SetCellEditor  (iRow, 1, new wxGridCellBoolEditor);
                    SetReadOnly    (iRow, 1, true);  // Don't go into Edit mode for a checkbox
                    bool bValue;
                    taskDesc->GetTaskCharacterization(charName, bValue);
                    SetCellValue(iRow, 1, bValue == false ? "0" : "1");
                }
            }
        }
    }
    Refresh();
}




#ifdef UNUSED_SMC_CODE
void SmcCharParamGrid::ResetEditState()
{
    EnableEditing(SmcRoleManager::getInstance().IsFeatureAllowed(eEditCharParameters));
}
#endif // UNUSED_SMC_CODE

////////////////////////////////////////////////////////////////////////////////////////
//   end of SmcCharParamGrid implementation
////////////////////////////////////////////////////////////////////////////////////////
 
////////////////////////////////////////////////////////////////////////////////////////
//   SmcSVDetailCharParams implementation

SmcArrayConstTaskDefs SmcSVDetailCharParams::ms_arrTasksPendingInit;

BEGIN_EVENT_TABLE(SmcSVDetailCharParams, SmcSVDetailedWndBase)
//    EVT_CLOSE(SmcSVDetailCharParams::OnClose)
//    EVT_UPDATE_UI(ID_GRID, SmcSVDetailCharParams::OnCharParamGridUi)
    EVT_SIZE(SmcSVDetailCharParams::OnSize)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcSVDetailCharParams::OnSmcSignal)
END_EVENT_TABLE()


SmcSVDetailCharParams::SmcSVDetailCharParams(wxWindow* parent, bool bIsPopup, wxWindowID id, const wxSize& size)
    : SmcSVDetailedWndBase(parent, bIsPopup, id, size)
    , m_pgrdChrParams(NULL)
    , m_ndxTask(-1)
{
    CreateGUI();

//        smcASSERT(SmcSignalManager::GetInstance());
//    SmcSignalManager::GetInstance()->Register(this, smcSig_TaskInitFinished);
}

SmcSVDetailCharParams::~SmcSVDetailCharParams()
{
    if(SmcSignalManager::GetInstance())
        SmcSignalManager::GetInstance()->Unregister(this);
}


void SmcSVDetailCharParams::CreateGUI()
{
    wxWindow* parent = this;
    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

//    wxStaticBox* sb = new wxStaticBox( parent, -1, "Characterization Parameters:" );
//    wxStaticBoxSizer* szrSb = new wxStaticBoxSizer( sb, wxVERTICAL );
    wxBoxSizer* szrSb = new wxBoxSizer(wxVERTICAL);


    m_pgrdChrParams = new SmcCharParamGrid( parent, SMC::ID_CHAR_PARAM_GRID, wxDefaultPosition, wxDefaultSize, wxSUNKEN_BORDER|wxHSCROLL|wxVSCROLL );

    m_pgrdChrParams->SetDefaultColSize(170);
    m_pgrdChrParams->SetDefaultRowSize(25);
    m_pgrdChrParams->SetColLabelSize(25);
    m_pgrdChrParams->SetRowLabelSize(0);
    m_pgrdChrParams->CreateGrid(0, 3, wxGrid::wxGridSelectCells);
    m_pgrdChrParams->SetColLabelValue(0, "Name");
    m_pgrdChrParams->SetColLabelValue(1, "Value");
    m_pgrdChrParams->SetColLabelValue(2, "Description");

    m_pgrdChrParams->SetColumnWidth  (0, 260);
    m_pgrdChrParams->SetColumnWidth  (1, 120);

    szrSb->Add( m_pgrdChrParams, 1, wxEXPAND|wxFIXED_MINSIZE|wxALL, 5 );

    szrMain->Add(szrSb, 1, wxEXPAND, 0);

    SetSizer(szrMain);

    Layout();
}


#ifdef UNUSED_SMC_CODE
void SmcSVDetailCharParams::TaskCharParamsReady(int ndxTask)
{
        smcASSERT(false); // Obsolete. Deprecated.
        smcASSERT(m_pgrdChrParams);
    if(ndxTask == m_ndxTask) // m_pgrdChrParams->GetCurrentTaskIndex())
    {
        m_pgrdChrParams->LoadTaskCharParameters(ndxTask);
    }

        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcTaskDef* pTask = SmcGuiDataManager::GetInstance()->GetTaskFromUdsIndex(ndxTask);
        smcASSERT(pTask);
    if(!pTask->IsInitialized())
        pTask->MarkInitialized();
}
#endif // UNUSED_SMC_CODE


void SmcSVDetailCharParams::Update(const SmcTaskDef* pTask)
{
    if(pTask   &&   (m_bPopup   ||   wxCHK_UNCHECKED != pTask->GetSelectionState()))
    {
        m_ndxTask = pTask->GetUDSTaskIndex();
        if(!pTask->IsGroup())
        {
            if(!pTask->IsInitialized()  &&  m_ndxTask >= 0)
            {
                // Try to initialize parameter
                m_pgrdChrParams->LoadTaskCharParameters(-55);
                m_pgrdChrParams->Enable(false);

                // SmcMainFrame::GetInstance()->LoadTaskCharParams(m_ndxTask);
                WiseRequestCharParamInitialization(pTask);

                return;
            }
            else
            {
                RemoveTaskFromPendingInitialization(pTask);
            }

            m_pgrdChrParams->LoadTaskCharParameters(m_ndxTask);
            m_pgrdChrParams->Enable(true);
        }
        else
        {
            m_pgrdChrParams->LoadTaskCharParameters(-1);
            m_pgrdChrParams->Enable(false);
        }
    }
    else
    {
        m_pgrdChrParams->LoadTaskCharParameters(-1);
        m_ndxTask = -1;
        m_pgrdChrParams->Enable(false);
    }
}


// Since SmcMainFrame::GetInstance()->LoadTaskCharParams() is not safe to call twice
// create wise funstion in SmcSVDetailCharParams dialog
void SmcSVDetailCharParams::WiseRequestCharParamInitialization(const SmcTaskDef* pTask)
{
    if(pTask)
    {
        int n = GetPendingInitTaskIndex(pTask);
        if(n < 0)
        {
            ms_arrTasksPendingInit.Add(pTask);
            SmcMainFrame::GetInstance()->LoadTaskCharParams(pTask->GetUDSTaskIndex());
        }
    }
}


bool SmcSVDetailCharParams::RemoveTaskFromPendingInitialization(const SmcTaskDef* pTask)
{
    if(pTask)
    {
        int n = GetPendingInitTaskIndex(pTask);
        if(n >= 0)
        {
            ms_arrTasksPendingInit.RemoveAt(n);
            return true;
        }
    }

    return false;
}


int SmcSVDetailCharParams::GetPendingInitTaskIndex(const SmcTaskDef* pTask)
{
    int n = ms_arrTasksPendingInit.GetCount();
    while(n--)
    {
        if(pTask == ms_arrTasksPendingInit[n])
        {
            break;
        }
    }

    return n;
}


void SmcSVDetailCharParams::OnSize(wxSizeEvent& event)
{
    int w, h;
    int colWidths = 0;

    Layout();

    m_pgrdChrParams->GetSize(&w, &h);
    
    // Get all the column widths so we can resize the last column to fit
    for (int col=0; col < m_pgrdChrParams->GetNumberCols()-1; ++col)
    {
        colWidths += m_pgrdChrParams->GetColumnWidth(col);
    }

    // Resize the last column to fit (give some padding so the scrollbar doesn't appear)
    m_pgrdChrParams->SetColumnWidth(m_pgrdChrParams->GetNumberCols()-1, w-colWidths-16);
}

//void SmcSVDetailCharParams::OnCharParamGridUi(wxUpdateUIEvent& event)
//{
//    m_pgrdChrParams->EnableEditing(!SmcMainFrame::GetInstance()->IsTesterBusy()
//                                   && SmcRoleManager::getInstance().IsFeatureAllowed(eEditCharParameters));
//}


void SmcSVDetailCharParams::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(IsReallyShown()) //GetParent()->IsShown())
    {
//        if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
//        {
//            SmcTaskDef* pTask = event.GetDetailViewTask();
//            Update(pTask);
//        }
        if(smcSig_TaskInitFinished  &  event.GetSignalType())
        {
            const SmcArrayTaskDefs& arrJustInitTasks = event.GetJustInitializedTasks();
            size_t n = arrJustInitTasks.GetCount();
            while(n--)
            {
                    smcASSERT(arrJustInitTasks[n]);
                if(m_ndxTask == arrJustInitTasks[n]->GetUDSTaskIndex())
                {
                    Update(arrJustInitTasks[n]);
                }
            }
        }
//        if(smcSig_UserRoleChanged  &  event.GetSignalType())
//        {
//            m_pgrdChrParams->ResetEditState();
//        }
    }
}


////////////////////////////////////////////////////////////////////////////////////////
//   SmcSVDetailPinResults implementation

BEGIN_EVENT_TABLE(SmcSVDetailPinResults, SmcSVDetailedWndBase)
//    EVT_CLOSE(SmcSVDetailPinResults::OnClose)
    EVT_SIZE(SmcSVDetailPinResults::OnSize)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcSVDetailPinResults::OnSmcSignal)
END_EVENT_TABLE()


SmcSVDetailPinResults::SmcSVDetailPinResults(wxWindow* parent, bool bIsPopup, wxWindowID id, const wxSize& size, bool bShowPdbPins)
        : SmcSVDetailedWndBase(parent, bIsPopup, id, size)
        , m_sbTitle(NULL)
        , m_pGrid(NULL)
        , m_ndxRealLoop(-1)
        , m_bShowPdbPins(bShowPdbPins)
{
    CreateGUI();
}


SmcSVDetailPinResults::~SmcSVDetailPinResults()
{
    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
    if(pSignalManager)
    {
        pSignalManager->Unregister(this);
    }
}


#define USE_LABELS_ROWS_FOR_SLOTS


void SmcSVDetailPinResults::CreateGUI()
{
    wxWindow* parent = this;
//    wxBoxSizer* szrMain = new wxBoxSizer(wxHORIZONTAL);

    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

    m_sbTitle = new wxStaticBox( parent, -1, "Pins:" );
    wxStaticBoxSizer* szrSb = new wxStaticBoxSizer( m_sbTitle, wxHORIZONTAL );

    m_pGrid = new CSCGrid( parent, -1, wxDefaultPosition, wxSize(400,100), wxWANTS_CHARS |wxSUNKEN_BORDER);

#ifdef USE_LABELS_ROWS_FOR_SLOTS
    m_pGrid->CreateGrid(0, 1);
#else
    m_pGrid->CreateGrid(0, 3);
#endif

    m_pGrid->SetLabelBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
//    m_pGrid->SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));

    m_pGrid->SetRowLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
    m_pGrid->EnableDragGridSize(false);
    m_pGrid->EnableEditing(false);
    m_pGrid->SetSelectionMode(ngrid::wxGrid::wxGridSelectRows);

#ifdef USE_LABELS_ROWS_FOR_SLOTS
    m_pGrid->SetRowLabelSize(140);
    m_pGrid->SetColSize(0, 2000);

    m_pGrid->SetColLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
    m_pGrid->SetColLabelValue(0, "Pins");
#else
    m_pGrid->SetColLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);
    m_pGrid->SetRowLabelSize(1);

    m_pGrid->SetColSize(0, 80);
    m_pGrid->SetColLabelValue(0, "Slots");
    m_pGrid->SetColSize(1, 80);
    m_pGrid->SetColLabelValue(1, "Result");
    m_pGrid->SetColSize(2, 800);
    m_pGrid->SetColLabelValue(2, "Pins");
#endif
    szrSb->Add(m_pGrid, 1, wxEXPAND, 0);

    m_pVertHeader = ((CSCGrid*)m_pGrid)->CreateVerticalHeader();//AA.28.07.11

    Update(NULL);

    szrMain->Add(szrSb, 1, wxEXPAND, 0);

    SetSizer(szrMain);
    Layout();
}


void SmcSVDetailPinResults::Update(const SmcTaskDef* pTaskDef)
{
        smcASSERT(m_pGrid);

    if(pTaskDef   &&   !m_bPopup   &&   wxCHK_UNCHECKED == pTaskDef->GetSelectionState())
    {
        // Show 'empty' data for not selected tasks in case of showing in detailed panel
        m_pCurrTask = NULL;
    }
    else
    {
        m_pCurrTask = pTaskDef;
    }

        smcASSERT(SmcMainFrame::GetInstance());
    if(m_bShowPdbPins) //   ||   SmcMainFrame::GetInstance()->IsShowingPdbData())
    {
        UpdatePdb(m_pCurrTask);
        return;
    }

    if(m_pCurrTask   &&   !(m_pCurrTask->IsGroup()   
                         ||  m_pCurrTask->HasAlreadyRun()   ||   m_pCurrTask->HasDataResetState()))
    {
#ifdef USE_LABELS_ROWS_FOR_SLOTS
        m_pGrid->SetColLabelValue(0, "Pins (from previously saved data)");
#else
            smcASSERT(NULL == "This #if case should be cleaned up");
#endif
        UpdatePdb(m_pCurrTask);
        m_pGrid->ForceRefresh();
        return;
    }

#ifdef USE_LABELS_ROWS_FOR_SLOTS
    m_pGrid->SetColLabelValue(0, "Pins");
        smcASSERT(1 == m_pGrid->GetNumberCols());
#else
        smcASSERT(3 == m_pGrid->GetNumberCols());
#endif

    int nRows = m_pGrid->GetNumberRows();
    size_t nSlots = 0;
    SmcArraySlotEntries arrpSlots;

    if(m_pCurrTask  &&  !m_pCurrTask->IsGroup()   &&   !m_pCurrTask->IsUtility())
    {
        m_pCurrTask->GetAllTestedSots(arrpSlots);
        nSlots = arrpSlots.GetCount();
    }

    if(nSlots > 0)
    {
//        wxString strEmpty("-");

        // Update slots columns number
            smcASSERT(nRows % 2 == 0);
        int i, nDiff = 2 * nSlots  -  nRows;

        if(nDiff > 0)
        {
            m_pGrid->AppendRows(nDiff);

#ifndef USE_LABELS_ROWS_FOR_SLOTS
            for(i = nRows;   i < nDiff;   ++i)
            {
                // For each two rows

                // Make first ("Slot") cell take 2 rows
                m_pGrid->SetCellSize(i, 0, 2, 1);

                // Force labels be empty
                m_pGrid->SetRowLabelValue(i, "");
                m_pGrid->SetRowLabelValue(++i, "");
            }
#endif
        }
        else if(nDiff < 0)
        {
            // Delete redundant rows
            m_pGrid->DeleteRows(nRows + nDiff, -nDiff);
            m_pVertHeader->RemoveItems(2 * nSlots, -nDiff);			
        }

        // Update loop in title
        wxString str("Pins");
        if(m_ndxRealLoop >= 0)
        {
            str += wxString::Format(" (Loop #%d)", m_ndxRealLoop + 1);
        }
        str += ":";
        m_sbTitle->SetLabel(str);

            smcASSERT(2 * nSlots == m_pGrid->GetNumberRows());

        for(i = 0;   i < nSlots;   ++i)
        {
            UpdateSlot(m_pCurrTask, i, arrpSlots[i], m_ndxRealLoop);
        }
    }
    else
    {
        if(nRows > 0)
        {
            m_pGrid->DeleteRows(0, nRows);
            m_pVertHeader->RemoveItems(0, nRows);
        }
        m_sbTitle->SetLabel("Pins (no data):");
    }

    m_pVertHeader->Init();
//    m_pGrid->ForceRefresh();
}


void SmcSVDetailPinResults::UpdateSlot(const SmcTaskDef* pTask, const int ndx, SmcInventoryEntry* pSLot, int loop)
{
        smcASSERT(ndx >= 0  &&  pSLot);
        smcASSERT(ndx < m_pGrid->GetNumberRows() - 1);

#ifdef USE_LABELS_ROWS_FOR_SLOTS

    wxString str;
/*
    wxString str = wxString::Format("Slot %d  Passed:", pSLot->GetSlot());
    m_pGrid->SetRowLabelValue(2 * ndx, str);
    m_pGrid->SetRowLabelValue(2 * ndx + 1, "             Failed:");
*/

    wxString strSlot = wxString::Format("Slot %d", pSLot->GetSlot());
    CSCGridLabelItem *pItemSlot = m_pVertHeader->GetItem(ndx); 
    if( pItemSlot == NULL) {
        pItemSlot = m_pVertHeader->AppendItem( strSlot, wxALIGN_CENTER,wxALIGN_CENTER,wxHORIZONTAL);
        pItemSlot->SetChildsWidthFactor(1./2);
        pItemSlot->AppendItem("Passed:");
        pItemSlot->AppendItem("Failed:");
    
        //pVertHeader->Init();
    }
    else
    {
        pItemSlot->UpdateLabel(strSlot);
    }
    
    const int dataColNdx = 0;

#else
    wxString str = wxString::Format("Slot %d", pSLot->GetSlot());
    m_pGrid->SetCellValue(2 * ndx, 0, str);

    m_pGrid->SetCellValue(2 * ndx, 1, "Passed:");
    m_pGrid->SetCellValue(2 * ndx + 1, 1, "Failed:");

    const int dataColNdx = 2;
#endif

    if( !(pTask->IsGroup()  ||  pTask->IsUtility()) )
    {
        // Get results
        SmcSlotResults* pResult = pTask->GetTestResult(pSLot, loop);

        // Output passed:
        str = (pResult  ?  pResult->GetPassedPins()  :  "");
        m_pGrid->SetCellValue(2 * ndx, dataColNdx, str);

        // Output failed
        str = (pResult  ?  pResult->GetFailedPins()  :  "");
        m_pGrid->SetCellValue(2 * ndx + 1, dataColNdx, str);
    }
}


void SmcSVDetailPinResults::UpdatePdb(const SmcTaskDef* pTaskDef)
{
        smcASSERT(m_pGrid);

    m_pCurrTask = pTaskDef;

#ifdef USE_LABELS_ROWS_FOR_SLOTS
        smcASSERT(1 == m_pGrid->GetNumberCols());
#else
        smcASSERT(3 == m_pGrid->GetNumberCols());
#endif

    int nRows = m_pGrid->GetNumberRows();
    size_t nSlots = 0;

    SmcArraySlotEntries arrpSlots;
    
    if(pTaskDef   &&   !pTaskDef->IsGroup()   &&   !pTaskDef->IsUtility())
    {
        const SmcArrayInstrTypes& arrpInstTypes = pTaskDef->GetHwTypes();
            smcASSERT(SmcGuiDataManager::GetInstance());
        SmcGuiDataManager::GetInstance()->GetAllSlots(arrpInstTypes, arrpSlots);

        nSlots = arrpSlots.GetCount();

        // Pick only selected slots from the list we got
        while(nSlots--)
        {
            if(wxCHK_CHECKED != arrpSlots[nSlots]->GetCheckState())
            {
                arrpSlots.RemoveAt(nSlots);
            }
        }

        nSlots = arrpSlots.GetCount();
    }

    if(nSlots > 0)
    {
//        wxString strEmpty("-");

        // Update slots columns number
            smcASSERT(nRows % 2 == 0);
        int i, nDiff = 2 * nSlots  -  nRows;

        if(nDiff > 0)
        {
            m_pGrid->AppendRows(nDiff);

#ifndef USE_LABELS_ROWS_FOR_SLOTS
            for(i = nRows;   i < nDiff;   ++i)
            {
                // For each two rows

                // Make first ("Slot") cell take 2 rows
                m_pGrid->SetCellSize(i, 0, 2, 1);

                // Force labels be empty
                m_pGrid->SetRowLabelValue(i, "");
                m_pGrid->SetRowLabelValue(++i, "");
            }
#endif
        }
        else if(nDiff < 0)
        {
            // Delete redundant rows
            m_pGrid->DeleteRows(nRows + nDiff, -nDiff);
            m_pVertHeader->RemoveItems(nRows + nDiff, -nDiff);
        }


        // Update loop in title
        wxString str("Pins");
        if(m_ndxRealLoop >= 0)
        {
            str += wxString::Format(" (Loop #%d)", m_ndxRealLoop + 1);
        }
        str += ":";
        m_sbTitle->SetLabel(str);

            smcASSERT(2 * nSlots == m_pGrid->GetNumberRows());

        for(i = 0;   i < nSlots;   ++i)
        {
            UpdatePdbSlot(pTaskDef, i, arrpSlots[i]);
        }
    }
    else
    {
        if(nRows > 0)
        {
            m_pGrid->DeleteRows(0, nRows);
            m_pVertHeader->RemoveItems(0, nRows);
        }
        m_sbTitle->SetLabel("Pins (no data):");
    }

    m_pVertHeader->Init();//AA.
}


void SmcSVDetailPinResults::UpdatePdbSlot(const SmcTaskDef* pTask, const int ndx, SmcInventoryEntry* pSLot)
{
        smcASSERT(ndx >= 0  &&  pSLot);
        smcASSERT(ndx < m_pGrid->GetNumberRows() - 1);

#ifdef USE_LABELS_ROWS_FOR_SLOTS

    wxString str;
/*   wxString str = wxString::Format("Slot %d  Passed:", pSLot->GetSlot());
    m_pGrid->SetRowLabelValue(2 * ndx, str);
    m_pGrid->SetRowLabelValue(2 * ndx + 1, "             Failed:");
*/

    wxString strSlot = wxString::Format("Slot %d", pSLot->GetSlot());
    CSCGridLabelItem *pItemSlot = m_pVertHeader->GetItem(ndx); 
    if(pItemSlot == NULL)
    {
        pItemSlot = m_pVertHeader->AppendItem( strSlot, wxALIGN_CENTER,wxALIGN_CENTER,wxHORIZONTAL);
        pItemSlot->SetChildsWidthFactor(1./2);
        pItemSlot->AppendItem("Passed:");
        pItemSlot->AppendItem("Failed:");
    }
    else
    {
        pItemSlot->UpdateLabel(strSlot);
    }

    const int dataColNdx = 0;
#else

    wxString str = wxString::Format("Slot %d", pSLot->GetSlot());
    m_pGrid->SetCellValue(2 * ndx, 0, str);

    m_pGrid->SetCellValue(2 * ndx, 1, "Passed:");
    m_pGrid->SetCellValue(2 * ndx + 1, 1, "Failed:");

    const int dataColNdx = 2;
#endif

    if(!(pTask->IsGroup()   ||   pTask->IsUtility()))
    {
        // Get results
        SmcSlotResults* pResult = pTask->GetPdbTestResult(pSLot);

        // Output "passed"
        str = (pResult  ?  pResult->GetPassedPins()  :  "");
        m_pGrid->SetCellValue(2 * ndx, dataColNdx, str);

        // Output "failed"
        str = (pResult  ?  pResult->GetFailedPins()  :  "");
        m_pGrid->SetCellValue(2 * ndx + 1, dataColNdx, str);
    }
}


void SmcSVDetailPinResults::OnSize(wxSizeEvent& event)
{
    Layout();

    int cntUseMinRules = 0;

    const int minWidth = 75;
    const int minHeight = 75;

    wxSize sz = event.GetSize();

    if (sz.GetWidth() < minWidth)
    {
        sz.SetWidth(minWidth);
        ++cntUseMinRules;
    }

    if (sz.GetHeight() < minHeight)
    {
        sz.SetHeight(minHeight);
        ++cntUseMinRules;
    }

    if (cntUseMinRules > 0)
    {
        m_sbTitle->SetSize(sz);
    }

//    sz.DecBy(15, 25);
//    m_pGrid->SetSize(sz);

    #if 0
        int w, h;
    
        m_pGrid->GetSize(&w, &h);
        w -= 20;
    
        h = m_pGrid->GetRowLabelSize() + m_pGrid->GetColSize(0) + m_pGrid->GetColSize(1);
    
        h = w - h;
    
        if(h < 100)
        {
            h = 100;
        }
    
        m_pGrid->SetColSize(2, h);
    #endif
}



void SmcSVDetailPinResults::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(IsReallyShown())  // GetParent()->IsShown())
    {
            smcASSERT(SmcGuiDataManager::GetInstance());
        int curLoop = SmcGuiDataManager::GetInstance()->GetLoopShown();
        bool bUpdated = false;
        size_t n;

        // If task has been changed
        if((smcSig_DetailViewTask_Changed  &  event.GetSignalType())  
           &&  (smcSig_DetailViewTask_Changed  &  event.GetSubscriptionMask()))
        {
                smcASSERT(false); // Seems that not registered. Instead handled from parent SmcTaskPropertyWnd
            const SmcTaskDef* pTask = event.GetDetailViewTask();
    
            if(pTask != m_pCurrTask   ||   curLoop != m_ndxRealLoop)
            {
                m_ndxRealLoop = curLoop;
                Update(pTask);
                bUpdated = true;
            }
        }

        // If slot has been added/removed
        if(!bUpdated    &&   m_pCurrTask
           &&  (smcSig_SlotSelectionChanged  &  event.GetSignalType())  
           &&  (smcSig_SlotSelectionChanged  &  event.GetSubscriptionMask()))
        {
                smcASSERT(m_bShowPdbPins);  // <-- valid for only this case

            // Check if it affects current task
            bool bNeedToUpdate = false;

            const SmcArraySlotEntries& arrSlotsOn = event.GetSlotsOn();
            n = arrSlotsOn.GetCount();
            while(n--)
            {
                if(m_pCurrTask->WorksForInstrument(arrSlotsOn[n]->GetInstrument()))
                {
                    bNeedToUpdate = true;
                    break;
                }
            }

            if(!bNeedToUpdate)
            {
                const SmcArraySlotEntries& arrSlotsOff = event.GetSlotsOff();
                n = arrSlotsOff.GetCount();
                while(n--)
                {
                    if(m_pCurrTask->WorksForInstrument(arrSlotsOff[n]->GetInstrument()))
                    {
                        bNeedToUpdate = true;
                        break;
                    }
                }
            }

            if(bNeedToUpdate)
            {
                m_ndxRealLoop = curLoop;
                Update(m_pCurrTask);
                bUpdated = true;
            }
        }

        // If task results have been updated
        if(!bUpdated   &&   (smcSig_EndOfTask  &  event.GetSignalType())  
           &&  (smcSig_EndOfTask  &  event.GetSubscriptionMask()))
        {
            // See if current task results have been updated
                smcASSERT(false);  // Seems that not registered. Instead handled from parent SmcTaskPropertyWnd

            n = event.GetEndedTasks().GetCount();
                smcASSERT(n > 0);
            while(n--)
            {
                if(m_pCurrTask == event.GetEndedTasks()[n])
                {
                    m_ndxRealLoop = curLoop;
                    Update(m_pCurrTask);
                    bUpdated = true;
                    break;
                }
            }
        }

        // See if 'current' loop has been changed
        if(!bUpdated   &&   m_pCurrTask
           &&  (smcSig_SelectedLoopChanged  &  event.GetSignalType())  
           &&  (smcSig_SelectedLoopChanged  &  event.GetSubscriptionMask()))
        {
                smcASSERT(!m_bShowPdbPins);  // <-- valid for only this case

            if(curLoop != m_ndxRealLoop)
            {
                m_ndxRealLoop = curLoop;
                Update(m_pCurrTask);
                bUpdated = true;
            }
        }

        if(!bUpdated   &&   m_pCurrTask
           &&  (smcSig_ShowPdbDataChanged  &  event.GetSignalType())  
           &&  (smcSig_ShowPdbDataChanged  &  event.GetSubscriptionMask()))
        {
            Update(m_pCurrTask);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////////////
//   SmcSVDetailLoopSlotResults implementation


wxString GetFormattedDuration(const timeval& tVal);  // in SmcGuiDataManager.cpp

BEGIN_EVENT_TABLE(SmcSVDetailLoopSlotResults, wxPanel)
//    EVT_CLOSE(SmcSVDetailLoopSlotResults::OnClose)
    EVT_SIZE(SmcSVDetailLoopSlotResults::OnSize)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcSVDetailLoopSlotResults::OnSmcSignal)
    EVT_GRID_CMD_LABEL_LEFT_CLICK(SMC::ID_DTLVIEW_LOOPSLOTS_GRID, SmcSVDetailLoopSlotResults::OnLabelLeftClick)
    EVT_GRID_CMD_CELL_LEFT_CLICK(SMC::ID_DTLVIEW_LOOPSLOTS_GRID, SmcSVDetailLoopSlotResults::OnCellLeftClick)
END_EVENT_TABLE()


SmcSVDetailLoopSlotResults::SmcSVDetailLoopSlotResults(wxWindow* parent, wxWindowID id, const wxSize& size, wxConfigBase* pCfg)
        : wxPanel(parent, id, wxDefaultPosition, size)
        , m_pCurrTask(NULL)
        , m_sbTitle(NULL)
        , m_grdLoops(NULL)
        , m_clrNormal(0,0,0)
//        , m_widthSlotColumn(50)
//        , m_ndxSelectedLoop(-1)
{
//    m_pFrame = (SmcMainFrame*)parent;
    UpdateAbortColumnSettings(false);

    CreateGUI(pCfg);
}


SmcSVDetailLoopSlotResults::~SmcSVDetailLoopSlotResults()
{
}


#define USE_WXGRID

#ifndef USE_WXGRID
/*
    void SmcSVDetailLoopSlotResults::CreateGUI(wxConfigBase* pCfg)
    {
        assert(false);  // This version is to be removed after quarantine
            wxASSERT(SmcMainFrame::GetInstance());
            wxASSERT(SmcMainFrame::GetInstance()->Get16x16ImgList());

        wxWindow* parent = this;
        wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

    //    SmcMainFrame::m_p16x16ImageList = new wxImageList(16, 16, TRUE);
    //    SmcMainFrame::m_p16x16ImageList->Add(GetImg16x16(0));
    //    SmcMainFrame::m_p16x16ImageList->Add(GetImg16x16(1));
    //    SmcMainFrame::m_p16x16ImageList->Add(GetImg16x16(2));

        wxListCtrl* lstLoops = new wxListCtrl( parent, ID_LISTCTRL, wxDefaultPosition, wxSize(100,50), wxLC_REPORT|wxSUNKEN_BORDER|wxLC_SINGLE_SEL  );
        lstLoops->SetImageList(SmcMainFrame::GetInstance()->Get16x16ImgList(), wxIMAGE_LIST_SMALL);
        lstLoops->InsertColumn(0, "# Loop");
        lstLoops->InsertColumn(1, "Failed");
        lstLoops->InsertColumn(2, "Aborted");

    //    lstLoops->InsertColumn(2, "# aborted");
        lstLoops->InsertColumn(3, "Slot 1");
        lstLoops->InsertColumn(4, "Slot 2");

        lstLoops->InsertItem(0, "TOTAL:", IMG16_NONE);
        lstLoops->InsertItem(1, "1", IMG16_NONE); //IMG16_FAILED);

        int n = 2;
        lstLoops->InsertItem(n, "2", IMG16_NONE);
        lstLoops->SetItem(n, 1, "-", IMG16_NONE);
        lstLoops->SetItem(n, 2, "-", IMG16_NONE);
        lstLoops->SetItem(n, 3, "-", IMG16_NONE);
        lstLoops->SetItem(n, 4, "-", IMG16_NONE);

        lstLoops->InsertItem(++n, "3", IMG16_NONE);
        lstLoops->SetItem(n, 1, "-", IMG16_NONE);
        lstLoops->SetItem(n, 2, "-", IMG16_NONE);
        lstLoops->SetItem(n, 3, "-", IMG16_NONE);
        lstLoops->SetItem(n, 4, "-", IMG16_NONE);

        lstLoops->InsertItem(4, "4", IMG16_NONE); //IMG16_FAILED);

        n = 5;
        lstLoops->InsertItem(n, "5", IMG16_NONE);
        lstLoops->SetItem(n, 1, "-", IMG16_NONE);
        lstLoops->SetItem(n, 2, "-", IMG16_NONE);
        lstLoops->SetItem(n, 3, "-", IMG16_NONE);
        lstLoops->SetItem(n, 4, "-", IMG16_NONE);

        lstLoops->InsertItem(6, "6", IMG16_ABORTED); //IMG16_NONE); //IMG16_ABORTED);

        lstLoops->SetItem(0, 1, "3", IMG16_NONE);
    //    lstLoops->SetItem(0, 2, "1", IMG16_NONE);
        lstLoops->SetItem(0, 2, "1", IMG16_NONE);  // IMG16_FAILED);
        lstLoops->SetItem(0, 3, "2", IMG16_NONE);  // IMG16_FAILED);
        lstLoops->SetItem(0, 4, "1", IMG16_NONE);  // IMG16_FAILED);

        lstLoops->SetItem(1, 1, "1", IMG16_NONE);
    //    lstLoops->SetItem(1, 2, ".", IMG16_NONE);
        lstLoops->SetItem(1, 2, "-", IMG16_NONE);
        lstLoops->SetItem(1, 3, "", IMG16_FAILED); //"Fail", IMG16_FAILED);
        lstLoops->SetItem(1, 4, "-", IMG16_PASSED);

        lstLoops->SetItem(4, 1, "2", IMG16_NONE);
    //    lstLoops->SetItem(2, 2, ".", IMG16_NONE);
        lstLoops->SetItem(4, 2, "-", IMG16_NONE);
        lstLoops->SetItem(4, 3, "", IMG16_FAILED); //"Fail", IMG16_FAILED);
        lstLoops->SetItem(4, 4, "", IMG16_FAILED); //"Fail", IMG16_FAILED);

        lstLoops->SetItem(6, 1, "-", IMG16_NONE);
    //    lstLoops->SetItem(3, 2, "1", IMG16_NONE);
        lstLoops->SetItem(6, 2, "", IMG16_ABORTED); //"Aborted", IMG16_ABORTED);
        lstLoops->SetItem(6, 3, "", IMG16_ABORTED); //"Aborted", IMG16_ABORTED);
        lstLoops->SetItem(6, 4, "", IMG16_ABORTED); //"Aborted", IMG16_ABORTED);

        lstLoops->SetItemTextColour(1, *wxRED);
        lstLoops->SetItemTextColour(4, *wxRED);


        n = 7;
        lstLoops->InsertItem(n, "7", IMG16_NONE);
        lstLoops->SetItem(n, 1, "-", IMG16_NONE);
        lstLoops->SetItem(n, 2, "-", IMG16_NONE);
        lstLoops->SetItem(n, 3, "-", IMG16_NONE);
        lstLoops->SetItem(n, 4, "-", IMG16_NONE);

        szrMain->Add(lstLoops, 1, wxEXPAND|wxALL, 5);

        SetSizer(szrMain);
        Layout();
    }
*/
#else

    void SmcSVDetailLoopSlotResults::CreateGUI(wxConfigBase* pCfg)
    {
            wxASSERT(SmcMainFrame::GetInstance());
            wxASSERT(SmcMainFrame::GetInstance()->Get16x16ImgList());

        wxWindow* parent = this;
        wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

        m_sbTitle = new wxStaticBox( parent, -1, "Fails summary:" );
        wxStaticBoxSizer* szrSb = new wxStaticBoxSizer( m_sbTitle, wxHORIZONTAL );

    //    SmcMainFrame::m_p16x16ImageList = new wxImageList(16, 16, TRUE);
    //    SmcMainFrame::m_p16x16ImageList->Add(GetImg16x16(0));
    //    SmcMainFrame::m_p16x16ImageList->Add(GetImg16x16(1));
    //    SmcMainFrame::m_p16x16ImageList->Add(GetImg16x16(2));

        m_grdLoops = new wxGrid( parent, SMC::ID_DTLVIEW_LOOPSLOTS_GRID, wxDefaultPosition, wxSize(100,100), wxWANTS_CHARS |wxSUNKEN_BORDER);

        // See if we are going to have Abort column or not
        m_grdLoops->CreateGrid(0, (m_ndxAbortedColumn >= 0   ?   5 : 4));

        m_grdLoops->SetLabelBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
    //    m_grdLoops->SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));

        m_grdLoops->SetRowLabelSize(80);
        m_grdLoops->SetColLabelAlignment(wxALIGN_CENTER, wxALIGN_CENTER);
        m_grdLoops->SetRowLabelAlignment(wxALIGN_LEFT, wxALIGN_CENTER);
        m_grdLoops->EnableDragGridSize(false);
        m_grdLoops->EnableEditing(false);
        m_grdLoops->SetSelectionMode(wxGrid::wxGridSelectRows);

//        grdLoops->SetColSize(0, 30);
//        grdLoops->SetColLabelValue(0, "# Loop");

        m_grdLoops->SetColSize(m_ndxDurationColumn, 80);
        m_grdLoops->SetColLabelValue(m_ndxDurationColumn, "Duration");

        if(m_ndxAbortedColumn >= 0)
        {
            m_grdLoops->SetColSize(m_ndxAbortedColumn, 80);
            m_grdLoops->SetColLabelValue(m_ndxAbortedColumn, "Aborted");
        }

        m_grdLoops->SetColSize(m_ndxFailedColumn, 80);
        m_grdLoops->SetColLabelValue(m_ndxFailedColumn, "Failed");

        m_grdLoops->SetColSize(m_ndxSlotStartColumn, 80);
        m_grdLoops->SetColLabelValue(m_ndxSlotStartColumn, ""); //<Not run>");

        Update(NULL);
/*
        grdLoops->SetColLabelValue(2, "Slot 1");
        grdLoops->SetColSize(3, 70);
        grdLoops->SetColLabelValue(3, "Slot 2");

        grdLoops->AppendRows(8);


        grdLoops->SetRowLabelValue(0, "TOTAL:");
        grdLoops->SetRowLabelValue(1, "Loop  1");
        grdLoops->SetRowLabelValue(2, "Loop  2");
        grdLoops->SetRowLabelValue(3, "Loop  3");
        grdLoops->SetRowLabelValue(4, "Loop  4");
        grdLoops->SetRowLabelValue(5, "Loop  5");
        grdLoops->SetRowLabelValue(6, "Loop  6");
        grdLoops->SetRowLabelValue(7, "Loop  7");

        int n = 0;
        grdLoops->SetCellValue(n, 0, "3");
        grdLoops->SetCellValue(n, 1, "1");
        grdLoops->SetCellValue(n, 2, "2");
        grdLoops->SetCellValue(n, 3, "1");

        n = 1;
        grdLoops->SetCellValue(n, 0, "1");
        grdLoops->SetCellValue(n, 1, "-");
        grdLoops->SetCellValue(n, 2, "(!)");
        grdLoops->SetCellValue(n, 3, "-");

        grdLoops->SetCellTextColour(n, 0, *wxRED);
        grdLoops->SetCellTextColour(n, 2, *wxRED);

        n = 2;
        grdLoops->SetCellValue(n, 0, "-");
        grdLoops->SetCellValue(n, 1, "-");
        grdLoops->SetCellValue(n, 2, "-");
        grdLoops->SetCellValue(n, 3, "-");

        n = 3;
        grdLoops->SetCellValue(n, 0, "-");
        grdLoops->SetCellValue(n, 1, "-");
        grdLoops->SetCellValue(n, 2, "-");
        grdLoops->SetCellValue(n, 3, "-");

        n = 4;
        grdLoops->SetCellValue(n, 0, "2");
        grdLoops->SetCellValue(n, 1, "-");
        grdLoops->SetCellValue(n, 2, "(!)");
        grdLoops->SetCellValue(n, 3, "(!)");

        grdLoops->SetCellTextColour(n, 0, *wxRED);
        grdLoops->SetCellTextColour(n, 2, *wxRED);
        grdLoops->SetCellTextColour(n, 3, *wxRED);

        n = 5;
        grdLoops->SetCellValue(n, 0, "-");
        grdLoops->SetCellValue(n, 1, "-");
        grdLoops->SetCellValue(n, 2, "-");
        grdLoops->SetCellValue(n, 3, "-");

        n = 6;
        grdLoops->SetCellValue(n, 0, "-");
        grdLoops->SetCellValue(n, 1, "X");
        grdLoops->SetCellValue(n, 2, "X");
        grdLoops->SetCellValue(n, 3, "X");

        wxColour clr(0xcc, 0x32, 0x32);
        grdLoops->SetCellTextColour(n, 1, clr);
        grdLoops->SetCellTextColour(n, 2, clr);
        grdLoops->SetCellTextColour(n, 3, clr);


        n = 7;
        grdLoops->SetCellValue(n, 0, "-");
        grdLoops->SetCellValue(n, 1, "-");
        grdLoops->SetCellValue(n, 2, "-");
        grdLoops->SetCellValue(n, 3, "-");


        for(int row = 0;   row <= n;   ++row)
        {
            for(int col = 0;   col < 4;   ++col)
            {
                grdLoops->SetCellAlignment(row, col, wxALIGN_CENTER, wxALIGN_CENTER);
            }
        }

    //    lstLoops->SetItemTextColour(1, *wxRED);
    //    lstLoops->SetItemTextColour(4, *wxRED);
*/

        szrSb->Add(m_grdLoops, 1, wxEXPAND, 0);
        szrMain->Add(szrSb, 1, +wxEXPAND|wxALL, 5);
//        szrMain->Add(m_grdLoops, 1, wxEXPAND|wxALL, 5);

        SetSizer(szrMain);
        Layout();
    }

#endif

void SmcSVDetailLoopSlotResults::UpdateAbortColumnSettings(bool bUpdateInGrid)
{
    if(Preferences::GetContOnErrorCB())
    {
        m_ndxDurationColumn = 0;
        m_ndxAbortedColumn = 1;
        m_ndxFailedColumn = 2;

        if(bUpdateInGrid   &&   m_ndxSlotStartColumn < 3)
        {
            m_ndxSlotStartColumn = 3;

            m_grdLoops->InsertCols(m_ndxAbortedColumn);
            m_grdLoops->SetColSize(m_ndxAbortedColumn, 80);
            m_grdLoops->SetColLabelValue(m_ndxAbortedColumn, "Aborted");

            // Update column label, because it is being reset due to a bug in wxGrid class
            if(m_pCurrTask == NULL)
            {
                m_grdLoops->SetColLabelValue(m_ndxSlotStartColumn, "");
            }

            Update(m_pCurrTask);
        }
        else
        {
            m_ndxSlotStartColumn = 3;
        }

    }
    else
    {
        m_ndxDurationColumn = 0;
        m_ndxFailedColumn = 1;
        m_ndxSlotStartColumn = 2;

        if(bUpdateInGrid   &&   m_ndxAbortedColumn >= 0)
        {
            m_grdLoops->DeleteCols(m_ndxAbortedColumn);

            // Update "Fails" and "Duration" column labels, because it is being reset when 
            // deleted previous column due to a bug in wxGrid class
            m_grdLoops->SetColLabelValue(m_ndxDurationColumn, "Duration");
            m_grdLoops->SetColLabelValue(m_ndxFailedColumn, "Failed");
            if(m_pCurrTask == NULL)
            {
                m_grdLoops->SetColLabelValue(m_ndxSlotStartColumn, "");
            }

            m_ndxAbortedColumn = -1;

            Update(m_pCurrTask);
        }
        else
        {
            m_ndxAbortedColumn = -1;
        }
    }
}


#define SHOW_UTILITY_AS_SLOT

void SmcSVDetailLoopSlotResults::UpdateRow(const SmcTaskDef* pTaskDef, const int row, size_t loop, const SmcArraySlotEntries& arrpSlots)
{
    wxString strEmpty("-");

    // Number of slots failed for a loop
    int n = pTaskDef->GetNumberOfSessionFaileds(NULL, loop, true);
        smcASSERT(n >= 0);
    wxString str = (n > 0   ?   wxString::Format("%d", n) : strEmpty);
    m_grdLoops->SetCellTextColour(row, m_ndxFailedColumn, (n > 0  ?  *wxRED  :  m_clrNormal));
    m_grdLoops->SetCellValue(row, m_ndxFailedColumn, str);
    m_grdLoops->SetCellAlignment(row, m_ndxFailedColumn, wxALIGN_CENTER, wxALIGN_CENTER);

    // Duration
    timeval tVal = pTaskDef->GetLoopDuration(loop);

    str = GetFormattedDuration(tVal);
    m_grdLoops->SetCellValue(row, m_ndxDurationColumn, str);
    m_grdLoops->SetCellAlignment(row, m_ndxDurationColumn, wxALIGN_RIGHT, wxALIGN_CENTER);

    if(m_ndxAbortedColumn >= 0)
    {
            smcASSERT(m_ndxSlotStartColumn == 3);

        // Number of tasks aborted for a loop (for subgroups)
        n = pTaskDef->GetAbortedTasksCount(loop);
        if(n == 0)
        {
            str = strEmpty;
        }
        else
        {
            str = (pTaskDef->IsGroup()   ?   wxString::Format("%d", n) : "X");
        }
        m_grdLoops->SetCellTextColour(row, m_ndxAbortedColumn, (n > 0  ?  *wxRED  :  m_clrNormal));
        m_grdLoops->SetCellAlignment(row, m_ndxAbortedColumn, wxALIGN_CENTER, wxALIGN_CENTER);
        m_grdLoops->SetCellValue(row, m_ndxAbortedColumn, str);
    }

#ifndef SHOW_UTILITY_AS_SLOT
    if(!pTaskDef->IsUtility())
    {
#endif
        // Faileds per slots
        SmcInventoryEntry* pSlot;
        size_t nSlots = arrpSlots.GetCount();
        for(size_t i = 0;   i < nSlots;   ++i)
        {
            pSlot = arrpSlots[i];
                smcASSERT(pSlot);
    
            n = pTaskDef->GetNumberOfSessionFaileds(pSlot, loop);
            if(n == 0)
            {
                str = strEmpty;
            }
            else
            {
                str = (pTaskDef->IsGroup()   ?   wxString::Format("%d", n) : "F");
            }
            m_grdLoops->SetCellTextColour(row, m_ndxSlotStartColumn + i, (n > 0  ?  *wxRED  :  m_clrNormal));
            m_grdLoops->SetCellAlignment(row, m_ndxSlotStartColumn + i, wxALIGN_CENTER, wxALIGN_CENTER);
            m_grdLoops->SetCellValue(row, m_ndxSlotStartColumn + i, str);
        }
#ifndef SHOW_UTILITY_AS_SLOT
    }
    else
    {
            smcASSERT(m_ndxSlotStartColumn + 1 == m_grdLoops->GetNumberCols());

        m_grdLoops->SetCellValue(row, m_ndxSlotStartColumn + i, "");
    }
#endif
}


void SmcSVDetailLoopSlotResults::Update(const SmcTaskDef* pTaskDef)
{
        smcASSERT(m_grdLoops);

    m_pCurrTask = pTaskDef;

    int nCols = m_grdLoops->GetNumberCols();
        smcASSERT(nCols >= m_ndxSlotStartColumn + 1);
    int nRows = m_grdLoops->GetNumberRows();
    size_t nSlots = 0;
    SmcArraySlotEntries arrpSlots;

    int loopBase = -1;
    int nLoops = (pTaskDef   ?   pTaskDef->GetTestedLoopsCount(loopBase)  :  0);
    
    if(nLoops > 0)
    {
        pTaskDef->GetAllTestedSots(arrpSlots);
        nSlots = arrpSlots.GetCount();
    
            smcASSERT(nSlots > 0);
            smcASSERT(!pTaskDef->IsUtility()  ||   nSlots == 1); // nSlots should be 1 for Utilities

        wxString strEmpty("-");

        // Update slots columns number
        int i, n = nSlots - (nCols - m_ndxSlotStartColumn);
        if(n > 0)
        {
            m_grdLoops->AppendCols(n);

//            i = nSlots + 2;
//                smcASSERT(i == m_grdLoops->GetNumberCols());
//            while(--i >= 2)
//            {
//                m_grdLoops->SetColSize(i, m_widthSlotColumn);
//            }
        }
        else if(n < 0)
        {
            m_grdLoops->DeleteCols(nCols + n, -n);
        }

        int colSize = CalculateSlotColSize(nSlots);

        SmcInventoryEntry* pSlot;
        wxString str;
    
        if(pTaskDef->IsUtility())
        {
                smcASSERT(nSlots == 1);

            #ifdef SHOW_UTILITY_AS_SLOT
                m_grdLoops->SetColLabelValue(m_ndxSlotStartColumn, "Utility");
            #else
                m_grdLoops->SetColLabelValue(m_ndxSlotStartColumn, "");
            #endif

            if(n) // number of columns changed
            {
                m_grdLoops->SetColSize(m_ndxSlotStartColumn, colSize);
            }
        }
        else
        {
            // Update column names
            for(i = 0;   i < nSlots;   ++i)
            {
                pSlot = arrpSlots[i];
                if(pSlot == SMC::UTILITY_FAKE_PTR)
                {
                    str = "Utility";
                }
                else
                {
                    str = wxString::Format("Slot %d", pSlot->GetSlot());
                }
    
                m_grdLoops->SetColLabelValue(m_ndxSlotStartColumn + i, str);

                if(n) // number of columns changed 
                {
                    m_grdLoops->SetColSize(m_ndxSlotStartColumn + i, colSize);
                }
            }
        }

        // Now update rows

        // Update number of rows
//        if(nLoops == 0)
//        {
//            m_grdLoops->DeleteRows(0, nRows);
//        }
//        else 

            smcASSERT(SmcGuiDataManager::GetInstance());

        if(nLoops == 1   &&   1 == SmcGuiDataManager::GetInstance()->GetLoopsNumber())
        {
            // Make control to have exactly 1 row
            if(nRows > 1)
            {
                m_grdLoops->DeleteRows(1, nRows - 1);
            }
            else if(nRows == 0)
            {
                m_grdLoops->AppendRows(1);
            }

            // Single row label value
            m_grdLoops->SetRowLabelValue(0, "Result:");

            UpdateRow(pTaskDef, 0, 0, arrpSlots);
        }
        else
        {
            n = nLoops - (nRows - 1);
            if(n > 0)
            {
                m_grdLoops->AppendRows(n);
            }
            else if(n < 0)
            {
                m_grdLoops->DeleteRows(nRows + n, -n);
            }

            // Update rows

            // Total:
            m_grdLoops->SetRowLabelValue(0, "TOTAL");

            n = pTaskDef->GetNumberOfSessionFaileds(NULL, -1, true);
            str = (n > 0   ?   wxString::Format("%d", n) : strEmpty);
            m_grdLoops->SetCellValue(0, m_ndxFailedColumn, str);
            m_grdLoops->SetCellTextColour(0, m_ndxFailedColumn, m_clrNormal);
            m_grdLoops->SetCellAlignment(0, m_ndxFailedColumn, wxALIGN_CENTER, wxALIGN_CENTER);

            timeval tVal = pTaskDef->GetLoopDuration(-1);
            str = GetFormattedDuration(tVal);

            m_grdLoops->SetCellValue(0, m_ndxDurationColumn, str);
            m_grdLoops->SetCellAlignment(0, m_ndxDurationColumn, wxALIGN_RIGHT, wxALIGN_CENTER);


#if USE_ABORTED_COLUMN

            if(m_ndxAbortedColumn >= 0)
            {
                n = pTaskDef->GetNumberOfSessionAborteds();
                str = (n > 0   ?   wxString::Format("%d", n) : strEmpty);
                m_grdLoops->SetCellValue(0, m_ndxAbortedColumn, str);
                m_grdLoops->SetCellTextColour(0, m_ndxAbortedColumn, m_clrNormal);
                m_grdLoops->SetCellAlignment(0, m_ndxAbortedColumn, wxALIGN_CENTER, wxALIGN_CENTER);
            }
#endif

            if(!pTaskDef->IsUtility())
            {
                for(i = 0;   i < nSlots;  ++i)
                {
                    pSlot = arrpSlots[i];
                        smcASSERT(pSlot);
                    n = pTaskDef->GetNumberOfSessionFaileds(pSlot, -1);
                    str = (n > 0   ?   wxString::Format("%d", n) : strEmpty);
                    m_grdLoops->SetCellValue(0, m_ndxSlotStartColumn + i, str);
                    m_grdLoops->SetCellTextColour(0, m_ndxSlotStartColumn + i, m_clrNormal);
                    m_grdLoops->SetCellAlignment(0, m_ndxSlotStartColumn + i, wxALIGN_CENTER, wxALIGN_CENTER);
                }
            }

            for(i = 0;   i < nLoops;   ++i)
            {
                // Row label
                str = wxString::Format("%s%d", (loopBase < 100000 ? "Loop " : "L:"), loopBase + i + 1);
                m_grdLoops->SetRowLabelValue(1 + i, str);

                UpdateRow(pTaskDef, 1 + i, loopBase + i, arrpSlots);
            }

            // Get current loop (row) to select
                smcASSERT(SmcGuiDataManager::GetInstance());
            n = SmcGuiDataManager::GetInstance()->GetLoopShown();
    
            // Set 'i' to a row to select
            i = 0;  // 'Total' row:
            if(n >= 0   &&   n >= loopBase   &&   n < loopBase + nLoops)
            {
                i = 1 + n - loopBase;
            }
    
            m_grdLoops->SelectRow(i);
        }

        m_sbTitle->SetLabel("Fails summary: ");
    }
    else // i.e. nLoops == 0
    {
        // Empty state - no rows
        if(nCols > m_ndxSlotStartColumn + 1)
        {
            m_grdLoops->DeleteCols(m_ndxSlotStartColumn + 1, nCols - (m_ndxSlotStartColumn + 1));
            m_grdLoops->SetColLabelValue(m_ndxSlotStartColumn, "");

            m_grdLoops->SetColSize(m_ndxSlotStartColumn, CalculateSlotColSize(1));

            m_sbTitle->SetLabel("Fails summary: (no data ready)");
        }

        if(nRows > 0)
        {
            m_grdLoops->DeleteRows(0, nRows);
        }
    }
}


void SmcSVDetailLoopSlotResults::SelectLoop(int row)
{
        smcASSERT(row >= 0);
        smcASSERT(m_pCurrTask);
    
    int loopBase = -1;
    size_t nLoops = m_pCurrTask->GetTestedLoopsCount(loopBase);
    
    if(1 == SmcGuiDataManager::GetInstance()->GetLoopsNumber()   &&   loopBase == 0)
    {
            smcASSERT(row == 0);
        return; // Do nothing. No loop switch
    }
    
    int selectedLoop = -1;
    if(row == 0)
    {
        selectedLoop = -1;
    }
    else
    {
        selectedLoop = loopBase + row - 1; 
    }
    
        smcASSERT(SmcGuiDataManager::GetInstance());
    SmcGuiDataManager::GetInstance()->SetLoopShown(selectedLoop);
}


int SmcSVDetailLoopSlotResults::CalculateSlotColSize(int nSlots)
{
    const int slotMinSize = 50;
    int w, h;

    m_grdLoops->GetSize(&w, &h);
    w -= 20;

    int nCols = m_grdLoops->GetNumberCols();

    h = m_grdLoops->GetRowLabelSize() + m_grdLoops->GetColSize(0);

#if USE_ABORTED_COLUMN
    if(m_ndxAbortedColumn >= 0)
    {
        h += m_grdLoops->GetColSize(m_ndxAbortedColumn);
    }
#endif

    h = (w - h) / nSlots;

    if(h < slotMinSize)
    {
        h = slotMinSize;
    }

    return h;
}


void SmcSVDetailLoopSlotResults::AdjustColumnsSize()
{
    int nCols = m_grdLoops->GetNumberCols();

    int colSize = CalculateSlotColSize(nCols - m_ndxSlotStartColumn);

    for(int i = m_ndxSlotStartColumn;   i < nCols;   ++i)
    {
        m_grdLoops->SetColSize(i, colSize);
    }
}


void SmcSVDetailLoopSlotResults::SaveLayout(wxConfigBase* pCfg) const
{
    if(pCfg->Exists(ms_szLayoutName))
    {
        pCfg->DeleteGroup(ms_szLayoutName);
    }

    // Nothing to save in current design
}


void SmcSVDetailLoopSlotResults::OnSize(wxSizeEvent& event)
{
    Layout();

    int cntUseMinRules = 0;

    const int minWidth = 75;
    const int minHeight = 75;

    wxSize sz = event.GetSize();

    if (sz.GetWidth() < minWidth)
    {
        sz.SetWidth(minWidth);
        ++cntUseMinRules;
    }

    if (sz.GetHeight() < minHeight)
    {
        sz.SetHeight(minHeight);
        ++cntUseMinRules;
    }

    if (cntUseMinRules > 0)
    {
        m_sbTitle->SetSize(sz);
    }

    AdjustColumnsSize();
}


void SmcSVDetailLoopSlotResults::OnLabelLeftClick(wxGridEvent& event)
{
    int row = event.GetRow();
    
    if(row >= 0)
    {
        SelectLoop(row);
    }

    event.Skip();
}


void SmcSVDetailLoopSlotResults::OnCellLeftClick(wxGridEvent& event)
{
    int row = event.GetRow();
    
    if(row >= 0)
    {
        SelectLoop(row);
    }

    event.Skip();
}


void SmcSVDetailLoopSlotResults::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(GetParent()->GetParent()->IsShown())  // parent -> SmcSVDetailedWnd->m_pHSplitter -> SmcSVDetailedWnd
    {
        if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
        {
            const SmcTaskDef* pTask = event.GetDetailViewTask();
            Update(pTask);
        }
        else if(smcSig_EndOfTask  &  event.GetSignalType())
        {
            size_t n = event.GetEndedTasks().GetCount();
                smcASSERT(n > 0);
            while(n--)
            {
                if(m_pCurrTask == event.GetEndedTasks()[n])
                {
                    Update(m_pCurrTask);
                    break;
                }
            }
        }

        if(smcSig_OptionsChanged  &  event.GetSignalType())
        {
            if(smcOpt_ContinueOnError  &  event.GetOptionsChanged())
            {
                UpdateAbortColumnSettings(true);
            }
        }

        if(smcSig_SlotSelectionChanged  &  event.GetSignalType())
        {
            // See if we need this... 
        }
    }
}


////////////////////////////////////////////////////////////////////////////////////////
//   SmcSVDetailDescription implementation

BEGIN_EVENT_TABLE(SmcSVDetailDescription, SmcSVDetailedWndBase)
//    EVT_CLOSE(SmcSVDetailDescription::OnClose)
//    EVT_SIZE(SmcSVDetailDescription::OnSize)
END_EVENT_TABLE()


SmcSVDetailDescription::SmcSVDetailDescription(wxWindow* parent, bool bIsPopup, wxWindowID id, const wxSize& size)
    : SmcSVDetailedWndBase(parent, bIsPopup, id, size)
    , m_pTextArea(NULL)
{
    CreateGUI();
}


SmcSVDetailDescription::~SmcSVDetailDescription()
{
}


void SmcSVDetailDescription::CreateGUI()
{
    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

    m_pTextArea = new wxTextCtrl(this, -1, "", wxDefaultPosition, wxDefaultSize, 
                                 wxTE_MULTILINE | wxTE_READONLY | wxVSCROLL );

    m_pTextArea->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
    szrMain->Add(m_pTextArea, 1, +wxEXPAND | wxALL, 5);

//    SetAutoLayout(true);
    SetSizer(szrMain);
    Layout();

//    szrMain->Fit(this);
//    szrMain->SetSizeHints(this);

//    SetSize(wxReportDialog::ms_dlgSize);
}

void SmcSVDetailDescription::Update(const SmcTaskDef* pTaskDef)
{
    if(pTaskDef   &&   (m_bPopup   ||   wxCHK_UNCHECKED != pTaskDef->GetSelectionState()))
    {
        int ndxTask = pTaskDef->GetUDSTaskIndex();

        if(ndxTask >= 0)
        {
            const char* szTxt;
            // The information taken here is read-only and is not expected to change.
            // So, do not use semaphore to avoid some deadlock situations
            ///@ SharedMemory::lock shmLock;

            UDS::UTL_UDSGlobalTaskList* globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
            if(globalTaskList)
            {
                UDS::UTL_UDSTaskDesc* taskDesc = globalTaskList->GetTaskDesc(ndxTask);
                if(taskDesc)
                {
                    szTxt = taskDesc->GetDescription();
                    m_pTextArea->SetValue(szTxt  ?  szTxt  :  wxEmptyString);

                    return;
                }
            }
        }
    }

    m_pTextArea->SetValue(wxEmptyString);
}


/*
void SmcSVDetailDescription::OnSize(wxSizeEvent& event)
{
    Layout();
}
*/
////////////////////////////////////////////////////////////////////////////////////////
//   SmcTaskPropertyWnd implementation

const char* SmcTaskPropertyWnd::ms_szPageNames[] = { "Info", "Description", "Char Params", "Pin Results", NULL };
const int gc_nSmcTaskPropertyWndPages = 4;

BEGIN_EVENT_TABLE(SmcTaskPropertyWnd, wxWindow)
//    EVT_CLOSE(SmcTaskPropertyWnd::OnClose)
    EVT_SIZE(SmcTaskPropertyWnd::OnSize)
    EVT_NOTEBOOK_PAGE_CHANGED(wxID_ANY, SmcTaskPropertyWnd::OnNotebookPageChanged)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcTaskPropertyWnd::OnSmcSignal)
END_EVENT_TABLE()


SmcTaskPropertyWnd::SmcTaskPropertyWnd(wxWindow* parent, wxWindowID id, const wxSize& size, 
                                       bool bIsPopup, wxConfigBase* pCfg) //size_t ndxActiveTab)
    : wxWindow(parent, id, wxDefaultPosition, size)
    , m_bIsPopup(bIsPopup)
    , m_pNotebook(NULL)
    , m_pPropertyListWnd(NULL)
    , m_pDescriptionWnd(NULL)
    , m_pChrParamsWnd(NULL)
    , m_pPinResultsWnd(NULL)
    , m_pCurrentTask(NULL)
{
    CreateGUI(bIsPopup, pCfg);
        smcASSERT(m_pPropertyListWnd);
        smcASSERT(m_pDescriptionWnd);
        smcASSERT(m_pChrParamsWnd);
        smcASSERT(m_pPinResultsWnd);
        smcASSERT(m_pCurrentTask == NULL);

//    m_pNotebook->SetSelection(ndxActiveTab);

//    m_pPropertyListWnd->Update(m_pCurrentTask);
//    m_pDescriptionWnd->Update(m_pCurrentTask);
//    m_pChrParamsWnd->Update(m_pCurrentTask);
//    m_pPinResultsWnd->Update(m_pCurrentTask);

    SmcSVDetailedWndBase* pPage = static_cast<SmcSVDetailedWndBase*>(m_pNotebook->GetCurrentPage());
        smcASSERT(pPage);

    pPage->Update(m_pCurrentTask);
}


SmcTaskPropertyWnd::~SmcTaskPropertyWnd()
{
    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
    if(pSignalManager)
    {
        pSignalManager->Unregister(this);
    }
}


void SmcTaskPropertyWnd::CreateGUI(bool bIsPopup, wxConfigBase* pCfg)
{
    int ndxActivePage = 0;
    if(pCfg)
    {
        wxString strActivePage;
        pCfg->Read("Page", &strActivePage, "Info");

        ndxActivePage = GetPageNdxFromName(strActivePage.c_str());
        if(ndxActivePage < 0)
        {
            ndxActivePage = 0;
        }
    }

    // m_bIsPopup  ?  pWnd = parent = SmcTaskPropertyDialog, else pWnd = SmcSVDetailedWnd::m_pHSplitter ->  SmcSVDetailedWnd
    wxWindow* pWndToCheckShowState = (m_bIsPopup  ?  GetParent()  :  GetParent()->GetParent());
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);

    m_pNotebook = new wxNotebook(parent, -1, wxDefaultPosition, wxDefaultSize, bIsPopup ?  wxNB_DEFAULT : wxNB_BOTTOM);

    m_pPropertyListWnd = new SmcSVDetailProperties(m_pNotebook, bIsPopup, SMC::ID_DTLVIEW_PROP);
    m_pPropertyListWnd->SetWndToCheckShowState(pWndToCheckShowState);
    m_pNotebook->AddPage(m_pPropertyListWnd, ms_szPageNames[0]); // "Info"

    m_pDescriptionWnd = new SmcSVDetailDescription(m_pNotebook, bIsPopup, SMC::ID_TMP_DTLVIEW_DESCRIPTION);
    m_pDescriptionWnd->SetWndToCheckShowState(pWndToCheckShowState);
    m_pNotebook->AddPage(m_pDescriptionWnd, ms_szPageNames[1]); // "Description"

    m_pChrParamsWnd = new SmcSVDetailCharParams(m_pNotebook, bIsPopup, SMC::ID_DTLVIEW_CHARPAR);
    m_pChrParamsWnd->SetWndToCheckShowState(pWndToCheckShowState);
    m_pNotebook->AddPage(m_pChrParamsWnd, ms_szPageNames[2]); // "Char. Params"

    m_pPinResultsWnd = new SmcSVDetailPinResults(m_pNotebook, bIsPopup, SMC::ID_DTLVIEW_PINS, wxDefaultSize, bIsPopup);
    m_pPinResultsWnd->SetWndToCheckShowState(pWndToCheckShowState);
    m_pNotebook->AddPage(m_pPinResultsWnd, ms_szPageNames[3]); // "Pin Results"

    szrMain->Add(m_pNotebook, 1, +wxEXPAND | wxALL, 5);

    SetSizer(szrMain);
    Layout();
    //Fit();
//    szrMain->SetSizeHints(this);
    m_pNotebook->SetSelection(ndxActivePage);
}


bool SmcTaskPropertyWnd::Update(const SmcTaskDef* pTask)
{
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eUpdateTaskPropertyWnd))
    {
      int pageN = m_pNotebook->GetSelection();
      if (pageN > 1 ) // it is either "Char Patrams" or "Pin Info" page 
         m_pNotebook->ChangeSelection(0); // set to Info page
    }
    SmcSVDetailedWndBase* pPage = static_cast<SmcSVDetailedWndBase*>(m_pNotebook->GetCurrentPage());
        smcASSERT(pPage);

    bool bChanged = (m_pCurrentTask != pTask);
    m_pCurrentTask = pTask;

    pPage->Update(pTask);

    return bChanged;
}


void SmcTaskPropertyWnd::ResetSignals() const
{
        smcASSERT(SmcSignalManager::GetInstance());
        smcASSERT(m_pChrParamsWnd);
    SmcSignalManager::GetInstance()->Register(m_pChrParamsWnd, smcSig_TaskInitFinished); // | smcSig_UserRoleChanged);
    if(m_bIsPopup)
    {
        // In popup properties dialog we don't show any loops, but we show data for selected slots only
        SmcSignalManager::GetInstance()->Register(m_pPinResultsWnd, smcSig_SlotSelectionChanged);
    }
    else
    {
        // In detailed summary window we show these slots results of which are available. So, no slot change affects it.
        // But we do care about loop change to show data for selected loop
        SmcSignalManager::GetInstance()->Register(m_pPinResultsWnd, smcSig_SelectedLoopChanged
                                                                    | smcSig_ShowPdbDataChanged);
    }
}


void SmcTaskPropertyWnd::SaveLayout(wxConfigBase* pCfg) const
{
    // Unlike other windows set config folder outside of this function
    // since in drtailed window it is going to have separate folder, 
    // while for SmcTaskPropertyDialog - not.
#if 0
    if(pCfg->Exists(ms_szLayoutName))
    {
        pCfg->DeleteGroup(ms_szLayoutName);
    }

    wxString strMainPath = pCfg->GetPath();
    strMainPath << "/" << ms_szLayoutName;
#endif

        smcASSERT(0 <= m_pNotebook->GetSelection());
    wxString strPage = GetPageNameFromNdx(m_pNotebook->GetSelection());

    pCfg->Write("Page", strPage);
}


int SmcTaskPropertyWnd::GetPageNdxFromName(const char* szName)
{
    int i = 0;

    while(ms_szPageNames[i])
    {
        if(0 == ::wxStricmp(szName, ms_szPageNames[i]))
        {
            return i;
        }
        ++i;
    }

    return -1;
}


const char* SmcTaskPropertyWnd::GetPageNameFromNdx(const unsigned int ndx)
{
    if(ndx < gc_nSmcTaskPropertyWndPages)
    {
        return ms_szPageNames[ndx];
    }

    return NULL;
}


void SmcTaskPropertyWnd::OnSize(wxSizeEvent& event)
{
    Layout();
}


void SmcTaskPropertyWnd::OnNotebookPageChanged(wxNotebookEvent& event)
{
    int ndxPage = event.GetSelection();
        smcASSERT(ndxPage >= 0);

    SmcSVDetailedWndBase* pPage = static_cast<SmcSVDetailedWndBase*>(m_pNotebook->GetPage((size_t)ndxPage));
        smcASSERT(pPage);
    pPage->Update(m_pCurrentTask);
}


void SmcTaskPropertyWnd::OnSmcSignal(wxSmcSignalEvent& event)
{
//        smcASSERT(event.GetSignalType()  &  smcSig_DetailViewTask_Changed);
    wxWindow* pWnd = this;
    while(pWnd)
    {
        if(!pWnd->IsShown())
        {
            return;
        }
        pWnd = pWnd->GetParent();
    }

//    if(IsShown()  &&  GetParent()->IsShown())
    {
        if(GetParent()->GetParent()  &&  GetParent()->GetParent()->IsShown())
        {
        }

        if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
        {
            const SmcTaskDef* pTask = event.GetDetailViewTask();
            Update(pTask);
        }
        else if(smcSig_EndOfTask  &  event.GetSignalType())
        {
            size_t n = event.GetEndedTasks().GetCount();
                smcASSERT(n > 0);
            while(n--)
            {
                if(m_pCurrentTask == event.GetEndedTasks()[n])
                {
                    Update(m_pCurrentTask);
                    break;
                }
            }
        }
    }
}

////////////////////////////////////////////////////////////////////////////////////////
//   SmcSVDetailedWnd implementation


BEGIN_EVENT_TABLE(SmcSVDetailedWnd, wxWindow)
//    EVT_CLOSE(SmcSVDetailedWnd::OnClose)
    EVT_SIZE(SmcSVDetailedWnd::OnSize)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcSVDetailedWnd::OnSmcSignal)
END_EVENT_TABLE()


SmcSVDetailedWnd::SmcSVDetailedWnd(wxWindow* parent, wxWindowID id, const wxSize& size, wxConfigBase* pCfg)
    : wxWindow(parent, id, wxDefaultPosition, size)
    , m_btnTitle(NULL)
    , m_pStatusWnd(NULL)
    , m_pLoopGridWnd(NULL)
    , m_pHSplitter(NULL)
{
    if(pCfg)
    {
        pCfg->SetPath(SmcSVDetailedWnd::ms_szLayoutName);
    }
    CreateGUI(pCfg);
}


SmcSVDetailedWnd::~SmcSVDetailedWnd()
{
}


void SmcSVDetailedWnd::OnSize(wxSizeEvent& event)
{
    Layout();
}


void SmcSVDetailedWnd::CreateGUI(wxConfigBase* pCfg)
{
    wxWindow* parent = this;
    wxBoxSizer* szrMain = new wxBoxSizer(wxVERTICAL);


    m_btnTitle = new wxButton( parent, -1, wxT(""), wxDefaultPosition, wxSize(100, -1), 0 );
    m_btnTitle->Enable(false);

    m_pHSplitter = new wxSplitterWindow(parent, -1, wxDefaultPosition, wxSize(300, 400), 
                                        wxSP_LIVE_UPDATE | wxSP_PERMIT_UNSPLIT | wxCLIP_CHILDREN);


    signed int nSashPosition = 0;
    double dSashGravity = 0.5;
    wxString strLayoutPath;
    if(pCfg)
    {
        strLayoutPath = pCfg->GetPath();
        if(pCfg->Read("SashPosition", &nSashPosition))
        {
            if(nSashPosition < 110)
            {
                // Make the window unsplit if split position is too small for property window have useful look
                nSashPosition = 0;
                dSashGravity = 0;
            }
            else
                pCfg->Read("SashGravity", &dSashGravity, 0.5);
        }

        pCfg->SetPath(SmcTaskPropertyWnd::ms_szLayoutName);
    }
    
    m_pStatusWnd = new SmcTaskPropertyWnd(m_pHSplitter, SMC::ID_TMP_DTLVIEW_MULTI, wxSize(200,200), false, pCfg);


    if(pCfg)
    {
        pCfg->SetPath(strLayoutPath);
        pCfg->SetPath(SmcSVDetailLoopSlotResults::ms_szLayoutName);
    }

    m_pLoopGridWnd = new SmcSVDetailLoopSlotResults(m_pHSplitter, SMC::ID_DTLVIEW_LOOPSLOTS);

    m_pHSplitter->SetSplitMode(wxSPLIT_HORIZONTAL);
    m_pHSplitter->SetSashGravity(dSashGravity);
    m_pHSplitter->SplitHorizontally(m_pStatusWnd, m_pLoopGridWnd, nSashPosition);
    // Note! wxSP_PERMIT_UNSPLIT doesn't seem to work for Linux. So, use SetMinimumPaneSize() to prevent unsplit
//    m_pHSplitter->SetMinimumPaneSize(100);

    szrMain->Add(m_pHSplitter, 1, +wxEXPAND|wxALL, 0);

    SetSizer(szrMain);

    Layout();
}


void SmcSVDetailedWnd::Initialize()
{
        smcASSERT(SmcSignalManager::GetInstance());

    SmcSignalManager::GetInstance()->Register(this, smcSig_DetailViewTask_Changed);
    SmcSignalManager::GetInstance()->Register(m_pLoopGridWnd,  smcSig_DetailViewTask_Changed 
                                                             | smcSig_SlotSelectionChanged 
                                                             | smcSig_OptionsChanged
                                                             | smcSig_EndOfTask);

    SmcSignalManager::GetInstance()->Register(m_pStatusWnd,    smcSig_DetailViewTask_Changed 
                                                             | smcSig_EndOfTask
                                                             | smcSig_ShowPdbDataChanged);

    m_pStatusWnd->ResetSignals();
}


void SmcSVDetailedWnd::SaveLayout(wxConfigBase* pCfg) const
{
    if(pCfg->Exists(ms_szLayoutName))
    {
        pCfg->DeleteGroup(ms_szLayoutName);
    }

    wxString strMainPath = pCfg->GetPath();
    strMainPath << "/" << ms_szLayoutName;

    pCfg->SetPath(strMainPath);
    pCfg->Write("Show", (IsShown() ? "Yes" : "No"));

    int n = m_pHSplitter->GetSashPosition();
    pCfg->Write("SashPosition", (signed int)n);

    double d;
    if(m_pHSplitter->IsSplit())
    {
        d = (n / (double)m_pHSplitter->GetSize().GetHeight());
    }
    else
    {
        d = (m_pLoopGridWnd->IsShown()   ?   0.001 : 0.999);
    }

    pCfg->Write("SashGravity", d);

    pCfg->SetPath(SmcTaskPropertyWnd::ms_szLayoutName);
    m_pStatusWnd->SaveLayout(pCfg);

    pCfg->SetPath(strMainPath);
    m_pLoopGridWnd->SaveLayout(pCfg);
}


void SmcSVDetailedWnd::Update(const SmcTaskDef* pTaskDef)
{
    m_btnTitle->SetLabel(pTaskDef  ?  pTaskDef->GetExtName()  :  "");
    m_pStatusWnd->Update(pTaskDef);

    m_pLoopGridWnd->Update(pTaskDef);
    m_pLoopGridWnd->UpdateAbortColumnSettings(true);
}


void SmcSVDetailedWnd::EnsureSplit()
{
    if(!m_pHSplitter->IsSplit())
    {
        int nSashPosition = (m_pLoopGridWnd->IsShown()  ?   1 : -1) ; //m_pHSplitter->GetSize().GetHeight());
        m_pHSplitter->SplitHorizontally(m_pStatusWnd, m_pLoopGridWnd, nSashPosition);
    }
}


void SmcSVDetailedWnd::OnSmcSignal(wxSmcSignalEvent& event)
{
//        smcASSERT(event.GetSignalType()  &  smcSig_DetailViewTask_Changed);

    if(IsShown())
    {
        if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
        {
            const SmcTaskDef* pTask = event.GetDetailViewTask();

            m_btnTitle->SetLabel(pTask  ?  pTask->GetExtName()  :  "");
            //Update(pTask);
        }
    }
}


////////////////////////////////////////////////////////////////////////////////////////
//   SmcTaskPropertyDialog implementation

SmcTaskPropertyDialog* SmcTaskPropertyDialog::ms_ptrThis = NULL;
wxPoint SmcTaskPropertyDialog::ms_Position = wxDefaultPosition;
wxSize SmcTaskPropertyDialog::ms_Size = wxSize(800, 600);
size_t SmcTaskPropertyDialog::ms_ndxActivePage = 0;


BEGIN_EVENT_TABLE(SmcTaskPropertyDialog, wxDialog)
    EVT_INIT_DIALOG(SmcTaskPropertyDialog::OnInitDialog)
    EVT_CLOSE(SmcTaskPropertyDialog::OnClose)
    EVT_SMC_SIGNAL_RAISED(wxID_ANY, SmcTaskPropertyDialog::OnSmcSignal)
//    EVT_SIZE(SmcTaskPropertyDialog::OnSize)
END_EVENT_TABLE()


SmcTaskPropertyDialog::SmcTaskPropertyDialog(const char* szTitle, wxWindow* pParent, wxWindowID id, bool bTempMagic, wxConfigBase* pCfg) 
    : wxDialog(pParent, id, wxString(szTitle), ms_Position, ms_Size, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    , m_pTaskPropertyWnd(NULL)
    , m_strTitle(szTitle)
{
    if(bTempMagic)
    {
        CreateGUI(pCfg);
    
        ms_ptrThis = this;

            smcASSERT(m_pTaskPropertyWnd);
            smcASSERT(SmcSignalManager::GetInstance());
        SmcSignalManager::GetInstance()->Register(m_pTaskPropertyWnd, smcSig_DetailViewTask_Changed);
        m_pTaskPropertyWnd->ResetSignals();
    }
    SmcSignalManager::GetInstance()->Register(this, smcSig_DetailViewTask_Changed);
}


SmcTaskPropertyDialog::~SmcTaskPropertyDialog()
{
    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
    if(pSignalManager)
    {
        pSignalManager->Unregister(this);
    }

    if(ms_ptrThis == this)
    {
        ms_ptrThis = NULL;
    }
}


void SmcTaskPropertyDialog::CreateGUI(wxConfigBase* pCfg)
{
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer( wxVERTICAL );

    m_pTaskPropertyWnd = new SmcTaskPropertyWnd(this, -1, wxDefaultSize, true, pCfg);
    szrMain->Add(m_pTaskPropertyWnd, 1, +wxEXPAND|wxALL, 5);

    parent->SetAutoLayout(true);
    parent->SetSizer(szrMain);

    szrMain->Fit(parent);
    szrMain->SetSizeHints(parent);

    SetSize(ms_Size);
//    CenterOnParent();
}

extern bool g_bUseZOrder; // in SmcTaskSelectionWnd

SmcTaskPropertyDialog* SmcTaskPropertyDialog::Create(wxWindow* pParent, bool bTempMagic)
{
    wxConfigBase* pCfg = wxConfigBase::Get();
    pCfg->SetPath("/Layout");
    pCfg->SetPath(SmcTaskPropertyDialog::ms_szLayoutName);

    signed int width, height;

    pCfg->Read("Left",   &(ms_Position.x),   ms_Position.x);
    pCfg->Read("Top",    &(ms_Position.y),    ms_Position.y);
    pCfg->Read("Width",  &width,  ms_Size.GetWidth());
    pCfg->Read("Height", &height, ms_Size.GetHeight());
    ms_Size = wxSize(width, height);

    return new SmcTaskPropertyDialog("Properties:", (g_bUseZOrder ? pParent : NULL), 
                                     SMC::ID_TOP_DLG_PROPERTIES, true, pCfg);
}


void SmcTaskPropertyDialog::Update(const SmcTaskDef* pTask)
{
    if(m_pTaskPropertyWnd->Update(pTask))
        UpdateTitle(pTask);
}


void SmcTaskPropertyDialog::CloseAndDestroy()
{  
    if(ms_ptrThis == this)
        ms_ptrThis = NULL;

    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
    if(pSignalManager)
    {
        pSignalManager->Unregister(this);
    }

    SaveLayout();

    Destroy();
}


void SmcTaskPropertyDialog::SaveLayout()
{
    if(IsShown())
    {
        ms_Position = GetScreenPosition();
        ms_Size = GetSize();
        ms_ndxActivePage = m_pTaskPropertyWnd->GetActiveTab();

        wxConfigBase* pCfg = wxConfigBase::Get();

        wxString strPath = "/Layout/";
        strPath += ms_szLayoutName;

        pCfg->SetPath(strPath);

        pCfg->Write("Left",   (signed int)ms_Position.x);
        pCfg->Write("Top",    (signed int)ms_Position.y);
        pCfg->Write("Width",  (signed int)ms_Size.GetWidth());
        pCfg->Write("Height", (signed int)ms_Size.GetHeight());

        m_pTaskPropertyWnd->SaveLayout(pCfg);
    }
}


void SmcTaskPropertyDialog::OnInitDialog(wxInitDialogEvent& event)
{
        smcASSERT(SmcGuiDataManager::GetInstance());

    const SmcTaskDef* pTask = SmcGuiDataManager::GetInstance()->GetDetailedTaskShown();

    Update(pTask);
}


void SmcTaskPropertyDialog::OnClose(wxCloseEvent& event)
{
    CloseAndDestroy();
}


void SmcTaskPropertyDialog::OnSmcSignal(wxSmcSignalEvent& event)
{
    if(IsShown())
    {
        if(smcSig_DetailViewTask_Changed  &  event.GetSignalType())
        {
            const SmcTaskDef* pTask = NULL;
            pTask = event.GetDetailViewTask();

            UpdateTitle(pTask);
        }
    }
}


void SmcTaskPropertyDialog::UpdateTitle(const SmcTaskDef* pTask)
{
    wxString strTitle = m_strTitle;
    if(pTask)
    {
        strTitle << " - " << pTask->GetExtName();
    }

    SetTitle(strTitle);
}










/*
//#############################################################################
//#############################################################################
 
////////////////////////////////////////////////////////////////////////////////////////
//   SmcPopupTaskProperty implementation

SmcPopupTaskProperty* SmcPopupTaskProperty::ms_pThis = NULL;


BEGIN_EVENT_TABLE(SmcPopupTaskProperty, SmcTaskPropertyDialog)
//    EVT_INIT_DIALOG(SmcPopupTaskProperty::OnInitDialog)
//    EVT_CLOSE(SmcPopupTaskProperty::OnClose)
//    EVT_SIZE(SmcPopupTaskProperty::OnSize)
END_EVENT_TABLE()

SmcPopupTaskProperty::SmcPopupTaskProperty(const char* szTitle, wxWindow* pParent, wxWindowID id, 
                                           const wxPoint& pos, const wxSize& size) 
    : SmcTaskPropertyDialog(szTitle, pParent, id, pos, size)
    , m_pTaskPropertyWnd(NULL)
{
    CreateGUI();

    ms_pThis = this;

        smcASSERT(m_pTaskPropertyWnd);
        smcASSERT(SmcSignalManager::GetInstance());
    SmcSignalManager::GetInstance()->Register(m_pTaskPropertyWnd, smcSig_DetailViewTask_Changed);
}


SmcPopupTaskProperty::~SmcPopupTaskProperty()
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    ms_pThis = NULL;
}


void SmcPopupTaskProperty::CreateGUI()
{
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer( wxVERTICAL );

    m_pTaskPropertyWnd = new SmcSVDetailProperties(this, bIsPopup, -1); //, wxSize(200,200));
    szrMain->Add(m_pTaskPropertyWnd, 1, wxEXPAND|wxALL, 5);

    parent->SetAutoLayout(true);
    parent->SetSizer(szrMain);

    szrMain->Fit(parent);
    szrMain->SetSizeHints(parent);

    SetSize(wxSize(400, 300));

    CenterOnParent();
}


void SmcPopupTaskProperty::Update(SmcTaskDef* pTask)
{
        smcASSERT(m_pTaskPropertyWnd);
    m_pTaskPropertyWnd->Update(pTask);
}



void SmcPopupTaskProperty::OnInitDialog(wxInitDialogEvent& event)
{
}


void SmcPopupTaskProperty::OnClose(wxCloseEvent& event)
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    Destroy();
}
* /


////////////////////////////////////////////////////////////////////////////////////////
//   SmcPopupCharParams implementation

SmcPopupCharParams* SmcPopupCharParams::ms_pThis = NULL;


BEGIN_EVENT_TABLE(SmcPopupCharParams, SmcTaskPropertyDialog)
//    EVT_INIT_DIALOG(SmcPopupCharParams::OnInitDialog)
//    EVT_CLOSE(SmcPopupCharParams::OnClose)
//    EVT_SIZE(SmcPopupCharParams::OnSize)
END_EVENT_TABLE()

SmcPopupCharParams::SmcPopupCharParams(const char* szTitle, wxWindow* pParent, wxWindowID id, 
                                           const wxPoint& pos, const wxSize& size) 
//    : wxDialog(pParent, id, wxString(szTitle), pos, size, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    : SmcTaskPropertyDialog(szTitle, pParent, id, pos, size)
    , m_pCharParamWnd(NULL)
{
    CreateGUI();

    ms_pThis = this;

        smcASSERT(m_pCharParamWnd);
        smcASSERT(SmcSignalManager::GetInstance());
//    SmcSignalManager::GetInstance()->Register(m_pCharParamWnd, smcSig_DetailViewTask_Changed);
}


SmcPopupCharParams::~SmcPopupCharParams()
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    ms_pThis = NULL;
}


void SmcPopupCharParams::CreateGUI()
{
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer( wxVERTICAL );

    m_pCharParamWnd = new SmcSVDetailCharParams(this, -1); //, wxSize(200,200));
    szrMain->Add(m_pCharParamWnd, 1, wxEXPAND|wxALL, 5);

    parent->SetAutoLayout(true);
    parent->SetSizer(szrMain);

    szrMain->Fit(parent);
    szrMain->SetSizeHints(parent);

    SetSize(wxSize(400, 300));

    CenterOnParent();
}


void SmcPopupCharParams::Update(SmcTaskDef* pTask)
{
        smcASSERT(m_pCharParamWnd);
    m_pCharParamWnd->Update(pTask);
}


void SmcPopupCharParams::OnInitDialog(wxInitDialogEvent& event)
{
}


void SmcPopupCharParams::OnClose(wxCloseEvent& event)
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    Destroy();
}
* /


////////////////////////////////////////////////////////////////////////////////////////
//   SmcPopupPinResults implementation

SmcPopupPinResults* SmcPopupPinResults::ms_pThis = NULL;


BEGIN_EVENT_TABLE(SmcPopupPinResults, SmcTaskPropertyDialog)
//    EVT_INIT_DIALOG(SmcPopupPinResults::OnInitDialog)
//    EVT_CLOSE(SmcPopupPinResults::OnClose)
//    EVT_SIZE(SmcPopupPinResults::OnSize)
END_EVENT_TABLE()

SmcPopupPinResults::SmcPopupPinResults(const char* szTitle, wxWindow* pParent, wxWindowID id, 
                                           const wxPoint& pos, const wxSize& size) 
//    : wxDialog(pParent, id, wxString(szTitle), pos, size, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    : SmcTaskPropertyDialog(szTitle, pParent, id, pos, size)
    , m_pPinResultsWnd(NULL)
{
    CreateGUI();

    ms_pThis = this;

        smcASSERT(m_pPinResultsWnd);
        smcASSERT(SmcSignalManager::GetInstance());
    SmcSignalManager::GetInstance()->Register(m_pPinResultsWnd, smcSig_DetailViewTask_Changed);
}


SmcPopupPinResults::~SmcPopupPinResults()
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    ms_pThis = NULL;
}


void SmcPopupPinResults::CreateGUI()
{
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer( wxVERTICAL );

    m_pPinResultsWnd = new SmcSVDetailPinResults(this, -1); //, wxSize(200,200));
    szrMain->Add(m_pPinResultsWnd, 1, wxEXPAND|wxALL, 5);

    parent->SetAutoLayout(true);
    parent->SetSizer(szrMain);

    szrMain->Fit(parent);
    szrMain->SetSizeHints(parent);

    SetSize(wxSize(400, 300));

    CenterOnParent();
}


void SmcPopupPinResults::Update(SmcTaskDef* pTask)
{
        smcASSERT(m_pPinResultsWnd);
    m_pPinResultsWnd->Update(pTask);
}
*/
/*
void SmcPopupPinResults::OnInitDialog(wxInitDialogEvent& event)
{
}


void SmcPopupPinResults::OnClose(wxCloseEvent& event)
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    Destroy();
}
*/


////////////////////////////////////////////////////////////////////////////////////////
//   SmcPopupLoopSlotResults implementation

SmcPopupLoopSlotResults* SmcPopupLoopSlotResults::ms_pThis = NULL;

BEGIN_EVENT_TABLE(SmcPopupLoopSlotResults, SmcTaskPropertyDialog)
//    EVT_INIT_DIALOG(SmcPopupLoopSlotResults::OnInitDialog)
//    EVT_CLOSE(SmcPopupLoopSlotResults::OnClose)
//    EVT_SIZE(SmcPopupLoopSlotResults::OnSize)
END_EVENT_TABLE()

#ifdef UNUSED_SMC_CODE
SmcPopupLoopSlotResults::SmcPopupLoopSlotResults(const char* szTitle, wxWindow* pParent, wxWindowID id, 
                                           const wxPoint& pos, const wxSize& size) 
//    : wxDialog(pParent, id, wxString(szTitle), pos, size, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    : SmcTaskPropertyDialog(szTitle, pParent, id)
    , m_pLoopSlotResultsWnd(NULL)
{
    CreateGUI();

    ms_pThis = this;

        smcASSERT(m_pLoopSlotResultsWnd);
        smcASSERT(SmcSignalManager::GetInstance());
    SmcSignalManager::GetInstance()->Register(m_pLoopSlotResultsWnd, smcSig_DetailViewTask_Changed | smcSig_SlotSelectionChanged | smcSig_EndOfTask);
}
#endif // UNUSED_SMC_CODE


SmcPopupLoopSlotResults::~SmcPopupLoopSlotResults()
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    ms_pThis = NULL;
}


#ifdef UNUSED_SMC_CODE
void SmcPopupLoopSlotResults::CreateGUI()
{
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer( wxVERTICAL );

    m_pLoopSlotResultsWnd = new SmcSVDetailLoopSlotResults(this, -1); //, wxSize(200,200));
    szrMain->Add(m_pLoopSlotResultsWnd, 1, wxEXPAND|wxALL, 5);

    parent->SetAutoLayout(true);
    parent->SetSizer(szrMain);

    szrMain->Fit(parent);
    szrMain->SetSizeHints(parent);

    SetSize(wxSize(400, 300));

    CenterOnParent();
}
#endif // UNUSED_SMC_CODE


void SmcPopupLoopSlotResults::Update(const SmcTaskDef* pTask)
{
        smcASSERT(m_pLoopSlotResultsWnd);
    m_pLoopSlotResultsWnd->Update(pTask);
}

/*
void SmcPopupLoopSlotResults::OnInitDialog(wxInitDialogEvent& event)
{
}


void SmcPopupLoopSlotResults::OnClose(wxCloseEvent& event)
{
//    SmcSignalManager* pSignalManager = SmcSignalManager::GetInstance();
//    if(pSignalManager)
//    {
//        pSignalManager->Unregister(this);
//    }

    Destroy();
}
*/

/////////////////////////////////////////////////////////////////////////////////////////
// SmcDlgFindByName

BEGIN_EVENT_TABLE(SmcDlgFindByName, wxDialog)
//    EVT_INIT_DIALOG(SmcDlgFindByName::OnInitDialog)
    EVT_CLOSE(SmcDlgFindByName::OnClose)
//    EVT_SIZE(SmcDlgFindByName::OnSize)
    EVT_BUTTON(SMC::ID_FIND_DLG_BTN_FINDFIRST,    SmcDlgFindByName::OnBtnFindFirst)
    EVT_BUTTON(SMC::ID_FIND_DLG_BTN_MAKEBOLD,     SmcDlgFindByName::OnBtnMakeBold)
    EVT_BUTTON(SMC::ID_FIND_DLG_BTN_SELECTINTREE, SmcDlgFindByName::OnBtnSelectInTree)

    EVT_UPDATE_UI(SMC::ID_FIND_DLG_BTN_FINDFIRST,    SmcDlgFindByName::UI_EnableWhenNotEmpty)
    EVT_UPDATE_UI(SMC::ID_FIND_DLG_BTN_MAKEBOLD,     SmcDlgFindByName::UI_EnableWhenNotEmpty)
    EVT_UPDATE_UI(SMC::ID_FIND_DLG_BTN_SELECTINTREE, SmcDlgFindByName::UI_EnableWhenNotEmpty)
END_EVENT_TABLE()

wxString SmcDlgFindByName::ms_strQuery = "";
wxPoint SmcDlgFindByName::ms_Position = wxDefaultPosition;
bool SmcDlgFindByName::ms_bUseIntNames = false;
bool SmcDlgFindByName::ms_bMatchCase = false;
bool SmcDlgFindByName::ms_bIncludeGrpNames = false;

SmcDlgFindByName::SmcDlgFindByName(wxWindow* pParent, int source) 
    : wxDialog(pParent, -1, "Find Task", ms_Position, wxDefaultSize, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    , m_findSourceType(source)
{
    CreateGUI();
}


SmcDlgFindByName::~SmcDlgFindByName()
{
}


void SmcDlgFindByName::CreateGUI()
{
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer( wxVERTICAL );

    wxStaticText* pText = new wxStaticText(parent, ID_TEXT, "Please enter the name (may contain '*' and '?' wildcards):", wxDefaultPosition, wxDefaultSize, 0);
    szrMain->Add(pText, 0, +wxEXPAND|wxALL, 5);

    m_pEditNameCtrl = new wxTextCtrl(parent, SMC::ID_FIND_DLG_EDT_NAME, ms_strQuery, wxDefaultPosition, wxSize(200, -1));
    szrMain->Add(m_pEditNameCtrl, 0, +wxEXPAND|wxALL, 5);

    m_pChkUseIntNames = new wxCheckBox(parent, -1, "Look in internal names", wxDefaultPosition, wxDefaultSize, 0);
    szrMain->Add(m_pChkUseIntNames, 0, +wxEXPAND|wxALL, 5);

    m_pChkMatchCase = new wxCheckBox(parent, -1, "Match Case", wxDefaultPosition, wxDefaultSize, 0);
    szrMain->Add(m_pChkMatchCase, 0, +wxEXPAND|wxALL, 5);

    m_pChkIncludeGrpNames = new wxCheckBox(parent, -1, "Including group names", wxDefaultPosition, wxDefaultSize, 0);
    szrMain->Add(m_pChkIncludeGrpNames, 0, +wxEXPAND|wxALL, 5);

    szrMain->Add(20, 20, 0, +wxEXPAND|wxALL, 5);

    wxBoxSizer* szrButtons = new wxBoxSizer(wxVERTICAL);

    m_pBtnFindFirst = new wxButton(parent, SMC::ID_FIND_DLG_BTN_FINDFIRST, "Find First...", wxDefaultPosition, wxDefaultSize, 0);
    szrButtons->Add(m_pBtnFindFirst, 0, +wxEXPAND|wxALL, 5);

    m_pBtnMakeBold = new wxButton(parent, SMC::ID_FIND_DLG_BTN_MAKEBOLD, "Mark as bold", wxDefaultPosition, wxDefaultSize, 0);
    szrButtons->Add(m_pBtnMakeBold, 0, +wxEXPAND|wxALL, 5);

    m_pBtnSelectInTree = new wxButton(parent, SMC::ID_FIND_DLG_BTN_SELECTINTREE, "Select in the tree", wxDefaultPosition, wxDefaultSize, 0);
    szrButtons->Add(m_pBtnSelectInTree, 0, +wxEXPAND|wxALL, 5);

    wxButton* pBtnCancel = new wxButton(parent, wxID_CANCEL, "Cancel", wxDefaultPosition, wxDefaultSize, 0);
    szrButtons->Add(pBtnCancel, 0, +wxEXPAND|wxALL, 5);

    szrMain->Add(szrButtons, 0, wxEXPAND, 0);

    parent->SetAutoLayout(true);
    parent->SetSizer(szrMain);

    szrMain->Fit(parent);
    szrMain->SetSizeHints(parent);
//    CenterOnParent();

    // Initialize:
    m_pChkUseIntNames->SetValue(ms_bUseIntNames);
    m_pChkMatchCase->SetValue(ms_bMatchCase);
    m_pChkIncludeGrpNames->SetValue(ms_bIncludeGrpNames);

    m_pBtnFindFirst->SetDefault();
    m_pEditNameCtrl->SetFocus();
}


bool SmcDlgFindByName::Save(bool bOnlyPosition)
{
    // Save position
    ms_Position = GetScreenPosition();

    if(bOnlyPosition)
    {
        return true;
    }

    wxString str = m_pEditNameCtrl->GetValue();

    // Check that there is no multiple '*' in a row in the given string
    int ndxBadPos = str.Find("**");
    if(ndxBadPos != wxNOT_FOUND)
    {
        ::wxMessageBox("Please use only one '*' wildcard in a row", "Invalid willdcard", wxOK|wxICON_HAND, this);
        m_pEditNameCtrl->SetFocus();
        m_pEditNameCtrl->SetSelection(ndxBadPos, ndxBadPos + 2);

        return false;
    }

    str.Trim(true);
    str.Trim(false);

    ms_strQuery = str;

    ms_bUseIntNames = m_pChkUseIntNames->GetValue();
    ms_bMatchCase = m_pChkMatchCase->GetValue();
    ms_bIncludeGrpNames = m_pChkIncludeGrpNames->GetValue();

    return true;
}


bool SmcDlgFindByName::DoFind()
{
    Save(false);

        smcASSERT(SmcGuiDataManager::GetInstance());
    wxString strWildcard = m_pEditNameCtrl->GetValue();
    strWildcard.Trim(true);
    strWildcard.Trim(false);

    if(0 == SmcGuiDataManager::GetInstance()->ApplyFind(strWildcard.c_str(), ms_bUseIntNames, 
                                                        ms_bMatchCase, ms_bIncludeGrpNames,
                                                        (SMC::teCmdSource)m_findSourceType))
    {
        if(strWildcard.IsEmpty())
        {
            return true;
        }

        ::wxMessageBox("No match!", "Find results:", wxOK | wxICON_EXCLAMATION, this);
        m_pEditNameCtrl->SetFocus();

        return false;
    }

    return true;
}


void SmcDlgFindByName::OnClose(wxCloseEvent& event)
{
    Save(true);
    EndModal(wxCANCEL);
}


void SmcDlgFindByName::OnBtnFindFirst(wxCommandEvent& event)
{
    if(DoFind())
    {
        EndModal(FindFirst);
    }
}


void SmcDlgFindByName::OnBtnMakeBold(wxCommandEvent& event)
{
    if(DoFind())
    {
        EndModal(MakeBold);
    }
}


void SmcDlgFindByName::OnBtnSelectInTree(wxCommandEvent& event)
{
    if(DoFind())
    {
        EndModal(SelectInTree);
    }
}


void SmcDlgFindByName::UI_EnableWhenNotEmpty(wxUpdateUIEvent& event)
{
    wxString str = m_pEditNameCtrl->GetValue();
    str.Trim(true);
    str.Trim(false);

    event.Enable(!str.IsEmpty());
}


