/////////////////////////////////////////////////////////////////////////////
// Name:        TestEditor.h
// Purpose:     Unison Test editor
// Author:      Val Greene
// Licence:	  LTX Propretiory Licence 06/25/09 Denise Nguyen
//    Port SpecFinder portion from xmotif to wxWidget
/////////////////////////////////////////////////////////////////////////////

#include "Sheetworks.h"
#include "UTL_ToolCellMatrix.h"
#include "UnisonFramework.h"
#include "include/dev/ToolManager.h"
#include "mtplib/evx_typedefs.hxx"
#include <mutex>
#ifndef TESTEDITOR_H
#include "TestEditor.h"
#endif
#ifndef CTEST_EDITOR_H
#include "CTestEditor.h"
#endif

#ifndef IDEFRAME_H
#endif
#ifndef SUPPORT_DLOGS_H
#include <SupportDlogs.h>
#endif
#ifndef __WX__SIZERPROD__
#endif

#ifndef ENVISIONSUPPORTH
#endif

#include <wx/sheet/sheetspt.h>
#include <wx/sheet/sheetatr.h>
#include <wx/toolbar.h>
#include <wx/choicdlg.h>
#include <wx/clipbrd.h>
#include <wx/statline.h>
#include <wx/html/htmlwin.h>
#include <EVSODescription.hxx>
#include <UTL_BaseMid.h>
#ifndef DEVICE_HXX
#endif

#ifndef UNISON_FRAMEWORK_H
#endif
#include "TestEditorPrintout.h"
#ifndef MULTILINETEXTDIALOG_H
#include <MultilineTextDialog.h>
#endif

#include <FindHelper.h> //AA.

#include <wx/dataobj.h>
#include "UTL_LimitTable.h"
#include "LimitTableEditor.h"
#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
#include "crash_handler/CrashHandler.h"
#include <string>

#include "4gl/privacy_wrappers/Wrap_UNO_TestGroup.h"

#ifndef GHOST_EXEC_HXX
#include <GhostExec.hxx>
#endif

#include <boost/filesystem.hpp>

using namespace stgcore;
namespace fs = boost::filesystem;

WX_DEFINE_OBJARRAY(AdapterMap);
using namespace LTXC::GUI;
extern std::vector<ToolManager::LaunchPoint> mylaunchpoints;
extern ToolManager::LaunchPoint myCharToolLaunchPoint;

extern const char   *breakpoint_unset[], *breakpoint_set[];

namespace SureTestBreakpoints {
    extern const char   *suretest_bp_set_disabled[],    *suretest_bp_set_disabled_active[],
                        *suretest_bp_enabled[],         *suretest_bp_enabled_active[],
                        *suretest_bp_fail_only[],       *suretest_bp_fail_only_active[],
                        *suretest_bp_disabled[],        *suretest_bp_disabled_active[];
}

extern EV_Comm *parent_comm;
extern EV_Comm *flow_comm;

bool doWhat(int bits, int what)
{
  return (bits & what) == what;
}

/**
* Returns the filename used by the exec object
*/
wxString GetExecFilename(const char *methodname, const BaseSymbol *what)
{
  if (what == NULL)
  {
    return (wxEmptyString);
  }
  UTL_BaseMid *base = (UTL_BaseMid *)what;
  wxString filename = wxEmptyString;

  // check that system execution is at some breakpoint or is ready to roll // 127942 MEM 04-19-2010
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCanAccessSharedMemory() || !tryShmLock) // is the semaphore avaliable?
  {
    return (wxEmptyString);
  }

  EV_RefString fileRefString; // used to keep pointer to ALO's full source file path

  // this is code that assumes many things. First, it assumes that the file and the ALO
  // exists. It also assumes that when we're in this state, the exec object has never been
  // compiled.
  if (base->HasNeverBeenLoaded())
  {
    wxString programName = EV_CURTP->GetProgName();
    wxString programFile = programName + ".cpp";
    wxString aloName = programName + "AppLib";

    UTL_ApplicationLibrary *al = (UTL_ApplicationLibrary *)TR_FindSymbol(aloName.c_str(), EV_APPL_LIB);
    if (al)
    {
      int num_files = al->getNumSourceFiles();
      for (int ff = 0; ff < num_files; ff++)
      {
        // comb through the default test program ALO and find the default cpp file
        wxString source_file = al->getSourceFile(ff);
        if (!source_file.IsEmpty() && programFile.Cmp(source_file) == 0)
        {
          // we've got a winner!
          fileRefString = al->getSourceFileFullname(ff);
          filename = fileRefString.getSafeString();
          break;
        }
      }
    }
  }
  else
  {
    EV_RefString fileRefString = UTL_ApplicationLibrary::getMethodSourceFile(methodname);
    filename = fileRefString.getSafeString();
  }
  return (filename); // file name will be wxEmptyString if we didn't get the semaphore
}

bool CheckIsSureTest(BaseSymbol const* baseMid)
{
    return ((UTL_BaseMid *)baseMid)->GetIsSureTest();
}

int result_bg_colors[9] = {
    EX_RESULT_FAIL_COLOR,
    EX_RESULT_PASS_COLOR,
    EX_RESULT_DUT_SETUP_FAIL_COLOR,
    EX_RESULT_PARAM_FAIL_COLOR,
    EX_RESULT_SEARCH_FAIL_COLOR,
    EX_RESULT_TIME_OUT_FAIL_COLOR,
    EX_RESULT_NO_TEST_COLOR,
    EX_RESULT_REPAIR_COLOR,
    EX_RESULT_FLOW_SIM_OFF_COLOR};

const char *Results[9] = {
    "TM_RESULT:TM_FAIL",
    "TM_RESULT:TM_PASS",
    "TM_RESULT:TM_DUT_SETUP_FAIL",
    "TM_RESULT:TM_PARAM_FAIL",
    "TM_RESULT:TM_SEARCH_FAIL",
    "TM_RESULT:TM_TIMEOUT",
    "TM_RESULT:TM_NOTEST",
    "TM_RESULT:TM_REPAIRABLE",
    "TM_RESULT:TM_FLOW_SIM_OFF"};

int resultToColor(const char *cell_value, const char *cell_expr)
{
  if (cell_value != NULL || cell_expr != NULL)
  {
    std::string TMResultPlusCellValue = std::string("TM_RESULT:") + (cell_value ?: "");
    for (int i = 0; i < XtNumber(result_bg_colors); i++)
    {
      if ((cell_expr && !strcmp(cell_expr, Results[i])) || (cell_value && !strcmp(cell_value, Results[i]))
        || TMResultPlusCellValue == Results[i])
      {
        return (result_bg_colors[i]);
      }
    }
  }
  return (0);
}

wxString blockHeading[] = {"Block Title", "Enable", "Exec", "Value", "Result", "ContinueOnFail", "Breakpoint"};

void wxsca_dump(const wxString &str, wxSheetCellAttr &sca)
{
  fprintf(stderr, "wxSheetCellAttr dump %s\n", str.c_str());
  fprintf(stderr, " Ok() = %d\n", sca.Ok());
  fprintf(stderr, " HasForegroundColour() = %d,", sca.HasForegroundColour());
  fprintf(stderr, " HasBackgroundColour() = %d,", sca.HasBackgroundColour());
  fprintf(stderr, " HasFont() = %d,", sca.HasFont());
  fprintf(stderr, " HasAlignment() = %d\n", sca.HasAlignment());
  fprintf(stderr, " HasOrientation() = %d,", sca.HasOrientation());
  fprintf(stderr, " HasLevel() = %d,", sca.HasLevel());
  fprintf(stderr, " HasOverflowMode() = %d,", sca.HasOverflowMode());
  fprintf(stderr, " HasOverflowMarkerMode() = %d\n", sca.HasOverflowMarkerMode());
  fprintf(stderr, " HasShowEditorMode() = %d,", sca.HasShowEditorMode());
  fprintf(stderr, " HasReadWriteMode() = %d,", sca.HasReadWriteMode());
  fprintf(stderr, " HasRenderer() = %d,", sca.HasRenderer());
  fprintf(stderr, " HasEditor() = %d,", sca.HasEditor());
  fprintf(stderr, " HasDefaultAttr() = %d,", sca.HasDefaultAttr());
  fprintf(stderr, " IsComplete() = %d\n", sca.IsComplete());
  fprintf(stderr, " GetAlignment() = %d,", sca.GetAlignment());
  fprintf(stderr, " GetOrientation()= %d,", (int)sca.GetOrientation());
  fprintf(stderr, " GetLevel() = %d,", (int)sca.GetLevel());
  fprintf(stderr, " GetOverflow()= %d\n", sca.GetOverflow());
  fprintf(stderr, " GetOverflowMarker() = %d,", sca.GetOverflowMarker());
  fprintf(stderr, " GetShowEditor()= %d,", sca.GetShowEditor());
  fprintf(stderr, " GetReadOnly()= %d,", sca.GetReadOnly());
  fprintf(stderr, " GetKind() = %d\n\n", (int)sca.GetKind());
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////               Test Window            /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_CLASS(TestWindow, BaseTestWindow)

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE(TestWindow, BaseTestWindow)
EVT_CHILD_FOCUS(TestWindow::OnChildFocus)
EVT_SIZE(TestWindow::OnSize)
// EVT_CONTEXT_MENU(           TestWindow::OnGridContextMenu)
//  EVT_MENU_RANGE (IDE_POPUP_TESTLIST_FIRST, IDE_POPUP_TESTLIST_LAST, TestWindow::OnCommand )
EVT_BUTTON(IDE_BREAKPOINT_BUTTON, TestWindow::OnCommand)
// EVT_MENU( MAKE_LOCAL_MENU_ID, TestWindow::OnMakeLocal )
END_EVENT_TABLE()

TestWindow::TestWindow(ewView *vv, wxWindow *parentTab, const wxPoint &pos, const wxSize &size, signed int)
    : BaseTestWindow(vv, parentTab, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("TestEditor"))),
      m_blocks_sheet(NULL)
{
  TestDocument *tdoc = NULL;
  bool show_tool_tips = true;
  int tip_delay = 1000; //milliseconds

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame && frame->GetSettings())
  {
    m_double_click = frame->GetSettings()->GetLong("/TestEditor/DoubleClick");
    m_setup_expanded = frame->GetSettings()->GetBool("/TestEditor/SetupObjects/Expanded");
    // 145634 vsargsya 2013_11_07
    m_block_height = frame->GetSettings()->GetDouble("/TestEditor/Setup/Height");
    m_port_height = frame->GetSettings()->GetDouble("/TestEditor/Port/Height");
    tip_delay = frame->GetSettings()->GetLong(wxT("/Appearance/ToolTips/Delay"));
    show_tool_tips = frame->GetSettings()->GetBool(wxT("/Appearance/ToolTips/Enable"));
  }

  //////////////////////////////////////////////////////////////////
  //////////////////    Main Panel is this    //////////////////////
  //////////////////////////////////////////////////////////////////

  wxBoxSizer *mainSizer = new wxBoxSizer(wxVERTICAL);

  //////////////////////////////////////////////////////////////////
  //////////////////    Test Dashboard        //////////////////////
  //////////////////////////////////////////////////////////////////

  // 145634 vsargsya 2013_11_07
  m_dashboard = new Dashboard(this, wxID_ANY);
  m_dashboard->Show();
  wxBoxSizer *dbSizer = new wxBoxSizer(wxHORIZONTAL);
  dbSizer->Add(m_dashboard, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand());
  mainSizer->Add(dbSizer, 0, wxEXPAND);

  //////////////////////////////////////////////////////////////////
  //////////////////       Formula Bar        //////////////////////
  //////////////////////////////////////////////////////////////////

  m_command_text = new FormulaBar(this, wxID_ANY);
  m_command_text->Show();
  wxBoxSizer *formulaSizer = new wxBoxSizer(wxHORIZONTAL);
  formulaSizer->Add(m_command_text, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand());
  mainSizer->Add(formulaSizer, 0, wxEXPAND);

  wxTextCtrl *txt = m_command_text->GetTextControl();
  disableRightClick(txt);

  //////////////////////////////////////////////////////////////////
  //////////////        Create the Bar Manager          ////////////
  //////////////////////////////////////////////////////////////////

  UnisonBarTender *uniBarMan = new UnisonBarTender(this);
  uniBarMan->SetDoubleClick(m_double_click);
  mainSizer->Add(uniBarMan, 1, wxEXPAND | wxFIXED_MINSIZE);

  //////////////////////////////////////////////////////////////////
  //////////////            Setup  Objects              ////////////
  //////////////////////////////////////////////////////////////////

  UnisonBarPanel *setupBar = uniBarMan->AddUnisonBarPanel(wxT("Setup Objects"), 0.0, m_setup_expanded);
  wxPanel *setupPanel = new wxPanel(setupBar);

  if (m_view)
  {
    tdoc = (TestDocument *)m_view->GetDocument();
  }

  // 145634 vsargsya 2013_11_07

  wxBoxSizer *setupsizer = new wxBoxSizer(wxHORIZONTAL);
  // create setup sheet
  m_setup_sheet = new TestSetupSheet(setupPanel, wxID_ANY);
  // Set the height of a row or width of a col, -1 notation for labels
  //  use height/width = -1 to autosize from the row/col labels
  //  if ignore_min_size then set the value as is
  m_setup_sheet->SetRowHeight(-1, 0);
  m_setup_sheet->SetColWidth(-1, 0);
  //Remove m_setup_sheet->SetEqualColWidths(1) function call because it was not possible to expand the column.
  // After expanding the column's width became equal to other columns's width
  // SPR154849 16.12.2014 Lidia
  m_setup_sheet->SetFormulaBar(m_command_text);
  m_setup_sheet->SetView(m_view);

  if (tdoc)
    m_setup_sheet->SetTable(tdoc->GetSetupTable(), true);

  setupsizer->Add(m_setup_sheet, 1, wxEXPAND);
  setupPanel->SetSizerAndFit(setupsizer);
  setupPanel->SetMinSize(wxDefaultSize);
  setupBar->SetBarContents(setupPanel);

  //////////////////////////////////////////////////////////////////
  //////////////            Test Blocks                ////////////
  //////////////////////////////////////////////////////////////////

  UnisonBarPanel *blockBar = uniBarMan->AddUnisonBarPanel(wxT("Test Blocks"), m_block_height);
  wxPanel *blockPane = new wxPanel(blockBar);

  wxBoxSizer *blockSizer = new wxBoxSizer(wxHORIZONTAL);

  // create test sheet
  m_blocks_sheet = new TestSheet(blockPane, wxID_ANY, wxDefaultPosition, wxDefaultSize);
  // Set the height of a row or width of a col, -1 notation for labels
  //  use height/width = -1 to autosize from the row/col labels
  //  if ignore_min_size then set the value as is
  m_blocks_sheet->SetRowHeight(-1, 0);
  m_blocks_sheet->SetColWidth(-1, 0);
  m_blocks_sheet->SetFormulaBar(m_command_text);
  m_blocks_sheet->SetView(m_view);

  m_blocks_sheet->SetShowToolTips(show_tool_tips);
  m_blocks_sheet->SetTipDelay(tip_delay);

  if (tdoc)
  {
    TestSheetTable *i_table = tdoc->GetTableData();
    // wxLogMessage( wxT("TestWindow::TestWindow() i_table = 0x%X"), (int)i_table );
    m_blocks_sheet->SetTable(i_table, false); // TRUE
  }

  m_blocks_sheet->Connect(m_blocks_sheet->GetId(), wxEVT_UPDATE_UI,
                          wxUpdateUIEventHandler(TestWindow::OnUpdateUI), NULL, this);

  //   m_grid->Connect( wxID_ANY,
  // 		   wxEVT_SHEET_CELL_RIGHT_DOWN, //wxEVT_CONTEXT_MENU,
  // 		   wxSheetEventFunction(TestWindow::OnGridContextMenu),
  // 		   (wxObject*) NULL,
  // 		   this );
  blockSizer->Add(m_blocks_sheet, 1, wxEXPAND);
  blockPane->SetSizerAndFit(blockSizer); // put this level of sizer in the panel
  blockPane->SetMinSize(wxDefaultSize);
  blockBar->SetBarContents(blockPane); // put our contents into the bar as its contents

  //////////////////////////////////////////////////////////////////
  //////////////          Port Definitions              ////////////
  //////////////////////////////////////////////////////////////////

  UnisonBarPanel *bottomBar = uniBarMan->AddUnisonBarPanel(wxT("Port Definitions"), m_port_height);
  wxBoxSizer *bottomsizer = new wxBoxSizer(wxHORIZONTAL);
  wxPanel *bottomPane = new wxPanel(bottomBar);
  // create port sheet

  m_port_sheet = new PortSheet(bottomPane, wxID_ANY, wxDefaultPosition, wxDefaultSize);
  // Set the height of a row or width of a col, -1 notation for labels
  //  use height/width = -1 to autosize from the row/col labels
  //  if ignore_min_size then set the value as is
  m_port_sheet->SetColWidth(-1, 0);
  m_port_sheet->AutoSizeCols(false);
  m_port_sheet->SetDefaultRowHeight(20);
  m_port_sheet->SetFormulaBar(m_command_text);
  m_port_sheet->SetView(m_view);

  if (tdoc)
  {
    m_port_sheet->SetTable(tdoc->GetPortTable(), false);
  }

  bottomsizer->Add(m_port_sheet, 1, wxEXPAND);
  bottomPane->SetSizerAndFit(bottomsizer);
  bottomPane->SetMinSize(wxDefaultSize);
  bottomBar->SetBarContents(bottomPane);

  //////////////////////////////////////////////////////////////////
  //////////////////        Finish It        //////////////////////
  //////////////////////////////////////////////////////////////////
  SetSizerAndFit(mainSizer);
  SetMinSize(wxDefaultSize);
  m_command_text->SetActiveId(m_blocks_sheet->GetId());
  // DoRefresh();
}

TestWindow::~TestWindow()
{
  if (m_imageList)
  {
    delete m_imageList;
    m_imageList = NULL;
  }
}

//Global Result Expression Dialog
void TestWindow::DoGlobalResultDialog() // wxID_CANCEL or wxID_OK
{
  TestEditorView *view = (TestEditorView *)GetView();

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (view == NULL || view->GetDocument() == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock) //127942  must be READY or break
  {
    return;
  }
  TestDocument *tdoc = (TestDocument *)view->GetDocument();
  if (tdoc == NULL || tdoc->GetTestGroup() == NULL)
  {
    return;
  }

  static wxSize sessionResultSize(590, 290);

  // check the project state -- it should be good!
  int returncode = wxID_ANY; // the results of the dialog box interaction

  // create the custom dialog box
  GlobalResultDialog dlg(this, tdoc, sessionResultSize);

  // show dialog and capture results
  {
    SharedMemory::reverse_lock reverseShmLock;
    returncode = dlg.ShowModal();
  }

  if (returncode == wxID_OK) // do the dialog function
  {
    sessionResultSize = dlg.GetSize(); // save the size for use later in this session
    dlg.ApplyDialogChanges();
  }
}

void TestWindow::OnUpdateUI(wxUpdateUIEvent &event)
{
  ewView *view = GetView();

  if (view && view->GetDocument())
  {
    TestDocument *tdoc = (TestDocument *)view->GetDocument();
    if (tdoc->IsDisplayModified() && tdoc->GetTestGroup() != NULL)
    {
      tdoc->DisplayModify(false);
      wxSheet *blockSheet = get_blocks_grid();
      wxSheet *portSheet = get_port_grid();
      if (blockSheet)
      {
        blockSheet->RefreshGridWindow();
      }
      if (portSheet)
      {
        portSheet->RefreshGridWindow();
      }
      // 145634 vsargsya 2013_11_07
      BaseSetupSheet *setupSheet = get_setup_sheet();
      if (setupSheet)
      {
        setupSheet->RefreshGridWindow();
      }
    }
  }

  event.Skip(true);
}

void TestWindow::refreshBlocks(bool flushCache)
{
  ewView *viewx = GetView();
  if (viewx) // make it wake up and smell the context change?
  {
    TestDocument *tdoc = (TestDocument *)viewx->GetDocument();
    if (tdoc && m_blocks_sheet)
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (flushCache && UnisonCanAccessSharedMemory() && tryShmLock)
      {
        // if we have access to shared memory, then it is ok to rebuild
        // otherwise, use the stale data. GetAttr will return the insensitive default cell
        TestSheetTable *block_table = tdoc->GetTableData();
        block_table->FlushCache();
        block_table->makeAll();
      }
      m_blocks_sheet->Refresh(); //ForceRefresh ();
    }
  }
}

// update the visualization of the block spreadsheet
void TestWindow::rebuildBlocks(bool redrawTable)
{
  ewView *viewx = GetView();
  if (viewx) // make it wake up and smell the context change?
  {
    TestDocument *tdoc = (TestDocument *)viewx->GetDocument();
    if (tdoc && m_blocks_sheet)
    {
      TestSheetTable *block_table = tdoc->GetTableData();
      block_table->Rebuild();
      if (redrawTable)
        m_blocks_sheet->Refresh(); //ForceRefresh ();
    }
  }
}

void TestWindow::DoRefresh(int flushWhat) // get the sheet to redraw
{
  ewView *viewx = GetView();
  if (viewx && viewx->GetDocument()) // make it wake up and smell the context change?
  {
    TestDocument *tdoc = (TestDocument *)viewx->GetDocument();
    tdoc->DisplayFreeze(); // designed to be semaphore free function
  }
  refreshBlocks((flushWhat & TestWindow::TE_REBUILD_BLOCK_INFO) != TestWindow::TE_REBUILD_BLOCK_INFO);
  refreshPorts((flushWhat & TestWindow::TE_REBUILD_PORT_INFO) != TestWindow::TE_REBUILD_PORT_INFO);

  // 145634 vsargsya 2013_11_07
  refreshSetup((flushWhat & TestWindow::TE_REBUILD_SETUP_OBJECTS) != TestWindow::TE_REBUILD_SETUP_OBJECTS);
}

// 145634 vsargsya 2013_11_07
void TestWindow::refreshSetup(bool flushCache)
{
  ewView *viewx = GetView();
  if (viewx) // make it wake up and smell the context change?
  {
    TestDocument *tdoc = (TestDocument *)viewx->GetDocument();
    if (tdoc && m_setup_sheet)
    {
      if (flushCache && UnisonCanAccessSharedMemory())
      {
        BaseSetupSheetTable *setupTable = tdoc->GetSetupTable();
        setupTable->FlushCache();
        setupTable->makeAll();
      }
      m_setup_sheet->Refresh();
    }
  }
}

void TestWindow::OnSize(wxSizeEvent &event)
{
  /**
*   The EVT_SIZE handler function will be called when the window
*   has been resized. You may wish to use this for frames to
*   resize their child windows as appropriate.
*
*   Note that the size passed is of the whole window: call
*   wxWindow::GetClientSize for the area which may be used by
*   the application.
*
*   When a window is resized, usually only a small part of the
*   window is damaged and you may only need to repaint that
*   area. However, if your drawing depends on the size of the
*   window, you may need to clear the DC explicitly and repaint
*   the whole window. In which case, you may need to call
*   wxWindow::Refresh to invalidate the entire window.
*/
  wxSize newSize = event.GetSize();
  if (newSize.GetWidth() != m_oldSize.GetWidth())
  {
    ewView *view = GetView();
    if (view && view->GetDocument())
    {
      TestDocument *tdoc = (TestDocument *)view->GetDocument();
      if (tdoc->IsWrapped() && UnisonCanAccessSharedMemory())
      {
        TestSheetTable *ltxTable = tdoc->GetTableData();
        ltxTable->UserChangedColumnWidth();
      }
      if (UnisonCanAccessSharedMemory())
      {
        BaseSetupSheetTable *setupTable = (BaseSetupSheetTable *)tdoc->GetSetupTable();
        setupTable->SetWindowWidth(newSize);
        setupTable->UserChangedColumnWidth();
      }
    }
  }

  m_oldSize = newSize;
  event.Skip(true);
}

/**
 * Tell the window's parent (should be the wxAuiNotebook)
 * that one of it's children grabbed to focus. In this way, the
 * wxAuiManager is told which tab to make active.
 *
 * @param event
 */
void TestWindow::OnChildFocus(wxChildFocusEvent &event)
{
  UnisonFrame *uniFrame = UnisonGetFrame();

  // We need to stop spamming. If our parent is already active,
  // then there is no need to spam the auimanager. This will cut
  // down on flickering when we click in the major id or global result
  // text fields.
  if (GetParent() != uniFrame->GetActivePane())
  {
    UnisonAuiChildFocusEvent(GetParent());
  }
  event.Skip(false);
}

bool TestWindow::DoMakeLocal()
{
  ewView *viewx = GetView();
  if (viewx != NULL && viewx->GetDocument() != NULL)
  {
    TestDocument *tdoc = (TestDocument *)viewx->GetDocument();

    bool amCurrentView = tdoc == tdoc->GetDocumentManager()->GetCurrentDocument();
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (amCurrentView && UnisonCanAccessSharedMemory() && tryShmLock)
    {
      auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));
      if (tgroup)
      {
        tgroup->MakeLocal();
        return true;
      }
    }
  }
  return false;
}

void TestWindow::OnCommand(wxCommandEvent &event)
{
  ewView *viewx = GetView();
  if (viewx == NULL || viewx->GetDocument() == NULL)
  {
    return;
  }
  TestDocument *tdoc = (TestDocument *)viewx->GetDocument();

  bool amCurrentView = tdoc == tdoc->GetDocumentManager()->GetCurrentDocument();
  if (!amCurrentView || !UnisonCanAccessSharedMemory())
  {
    // instruct event processing to keep processing. this isn't the correct
    // test editor or I can't get the shared memory
    event.Skip(!amCurrentView);
    return;
  }

  switch (event.GetId())
  {

  case IDE_BREAKPOINT_BUTTON:
  {
    wxArrayString choices;
    wxArrayInt selected;
    wxString newBP = wxEmptyString;

    EVO_SharedFlowNode *sharedFlowNode = tdoc->GetTestGroup();
    UTL_BreakpointList bpList;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() // 127942
        && sharedFlowNode && tryShmLock)
    {
      auto tobj = tdoc->GetUTest_no_sem();
      bpList = tobj->GetBreakpointList();
      parseBreakpointInfo(bpList, choices, selected);
    } // <---- so we release the semaphore while the dialog is up

    if (LtxEditBreakpointsDialog(this, choices, selected, newBP) == wxID_OK)
    {
      setBreakpointInfo(bpList, choices, selected);
      if (UnisonCanAccessSharedMemory() // 127942
          && tryShmLock)
      {
        auto tobj = tdoc->GetUTest_no_sem();
        tobj->SetBreakpointList(bpList);

        if (!newBP.IsEmpty())
        {
          tobj->AddNewBreakpoint(newBP.c_str());
        }

        tdoc->UpdateBreakpointText(); // update the setting for breakpoint text field
      }
    }
  }
  break;
  }
}

//***********************************************************************************************************
//***********************************************************************************************************
//
//                                         BaseTestEditorView
//
//***********************************************************************************************************
//***********************************************************************************************************
IMPLEMENT_DYNAMIC_CLASS(TestEditorView, BaseTestEditorView)
BEGIN_EVENT_TABLE(TestEditorView, BaseTestEditorView)
EVT_MENU_RANGE(TEST_PARAMCHECK_ID, TEST_EXECUTE_ID, TestEditorView::OnCommand)
EVT_MENU_RANGE(EXPAND_ALL_ID, COLLAPSE_ALL_ID, TestEditorView::OnCommand)
EVT_MENU_RANGE(UNDO_MENU_ID, REDO_MENU_ID, TestEditorView::OnCommand)
EVT_MENU(COMMENTS_MENU_ID, TestEditorView::OnCommand)
EVT_MENU(MAKE_LOCAL_MENU_ID, TestEditorView::OnCommand)
END_EVENT_TABLE()

TestEditorView::TestEditorView() : BaseTestEditorView()
{
  Connect(wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(TestEditorView::OnCommand));
  Connect(wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler(TestEditorView::OnFind));
  Connect(wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler(TestEditorView::OnFind));

  Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler(TestEditorView::OnFind));      //AA.
  Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler(TestEditorView::OnFind)); //AA.
  Connect(wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler(TestEditorView::OnFind));  //AA.
}

TestEditorView::~TestEditorView()
{
}

int TestEditorView::GetLockedIcon()
{
  TestDocument *tdoc = (TestDocument *)GetDocument();
  if (tdoc)
  {
    // more than likely, this will not be able to get the semaphore
    // to check the base symbol privacy value without delaying execution
    // (since this method is called when program is running) 
    // so use the cached privacy value  in that case
    // It's not important to delay execution for a Privacy icon...
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (tryShmLock) 
    {
      BaseSymbol * bs = GetBaseSymbol();
      if (bs)
        cachePrivacy = bs->GetDerivedPrivacy();
    }
    if (cachePrivacy == stgcore::Privacy::Private)
      return MINI_16x16_LOCK;
    else
      return tdoc->IsTestInherited(true) ? MINI_LOCKED_INH_TEST : MINI_LOCKED_TEST;
  }
  return MINI_LOCKED_TEST;
}

int TestEditorView::GetIcon()
{
  TestDocument *tdoc = (TestDocument *)GetDocument();
  if (tdoc)
  {
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (tryShmLock) 
    {
      BaseSymbol * bs = GetBaseSymbol();
      if (bs)
      {
        cachePrivacy = bs->GetDerivedPrivacy();
      }
    }
    if (cachePrivacy == stgcore::Privacy::Private)
      return MINI_16x16_LOCK;
    else
      return tdoc->IsTestInherited(true) ? MINI_INH_TEST : MINI_TEST;
  }
  return MINI_TEST;
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
		ewDocTemplate. Just after the ewDocTemplate creates the ewView,
		it calls ewView::OnCreate. In its OnCreate member function, the
		ewView can create a ewDocChildFrame or a derived class. This
		ewDocChildFrame provides user interface elements to view and/or
		edit the contents of the ewDocument. By default, simply returns
		true. If the function returns false, the view will be deleted.
*/
bool TestEditorView::OnCreate(ewDocument *doc, signed int) // flags)
{
  bool addpageselect = false;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame && frame->GetSettings())
    addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");

  wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
  if (editorfarm && doc)
  {
    // create the menu table for this test object
    const char **data = ExprFinderMetaObject::GetMenuStrings();
    int ii = 0;
    while (data && data[ii] != NULL)
    {
      m_context_menus.Add(data[ii]);
      ii++;
    }

    m_panel = new TestWindow(this, editorfarm, wxDefaultPosition, wxDefaultSize, 0); // m_parent
    if (m_panel)
    {
      SetWindow(m_panel);
      wxString title;
      doc->GetPrintableName(title);
      editorfarm->AddPage(m_panel, title, addpageselect);
      ChangeAuiBitmap(EwIconObject);

      return (true); // success
    }
  }
  return (false); // didnt work
}

void TestEditorView::OnChangeFilename()
{
  TestDocument *tdoc = (TestDocument *)GetDocument();
  if (tdoc)
  {
    ChangeAuiTitle(tdoc->GetFilename());
  }
}

void TestEditorView::OnActivateView(bool activate, ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView))
{
  TestDocument *tdoc = (TestDocument *)GetDocument();
  if (activate && tdoc && tdoc->GetTestGroup() != NULL)
  {
    // MEM 2012-04-16 SPR 142201 Don't try to activate if the tool is closing.
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame && !frame->IsClosing())
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (UnisonCanAccessSharedMemory() && tryShmLock)
      {
        // execute the context
        tdoc->MakeActiveContext(tdoc->GetUTest_no_sem());
        TestSheetTable *block_table = tdoc->GetTableData();
        block_table->Rebuild();
      }
      tdoc->DisplayFreeze();
    }
  }
}

exIdHandles TestEditorView::GetMenuHandles()
{
  exIdHandles viewMenuHandles;
  TestDocument *tdoc = (TestDocument *)GetDocument();

  bool amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();
  bool hasContext = false;
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory(); // 127942
  bool canExecGhost = UnisonCanExecGhost();                   // must be READY
  bool compileInProcess = UnisonCompileInProcess();
  bool canMakeLocal = false;

  if (tdoc)
  {
    hasContext = tdoc->GetTestGroup() == NULL; // MEM 2009-10-17 && tdoc->HasInputContext();
    canMakeLocal = tdoc->IsTestInherited(true);
  }
  if (amCurrentView)
  {
    viewMenuHandles.Add(EXPAND_ALL_ID);
    viewMenuHandles.Add(COLLAPSE_ALL_ID);
    viewMenuHandles.Add(CLOSE_MENU_ID);
    viewMenuHandles.Add(wxID_PRINT_SETUP);
    viewMenuHandles.Add(wxID_PREVIEW);
    viewMenuHandles.Add(wxID_PRINT);
    viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);

    viewMenuHandles.Add(REPLACE_MENU_ID); //AA.

    if (canAccessSharedMemory)
    {
      if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo())
      {
        viewMenuHandles.Add(UNDO_MENU_ID);
      }
      if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo())
      {
        viewMenuHandles.Add(REDO_MENU_ID);
      }

      viewMenuHandles.Add(CUT_MENU_ID);
      {
        SharedMemory::reverse_lock rlock;
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
          viewMenuHandles.Add(PASTE_MENU_ID);
      }
      viewMenuHandles.Add(COMMENTS_MENU_ID);

      if (canExecGhost && !compileInProcess)
      {
        viewMenuHandles.Add(CLONE_MENU_ID);
        viewMenuHandles.Add(RENAME_MENU_ID);
        viewMenuHandles.Add(DELETE_MENU_ID);

        // 144853 MEM 2012-09-27
        if (canMakeLocal)
        {
          viewMenuHandles.Add(MAKE_LOCAL_MENU_ID);
        }

        if (hasContext)
        {
          viewMenuHandles.Add(TEST_PARAMCHECK_ID);
          viewMenuHandles.Add(TEST_INITIALIZE_ID);
          viewMenuHandles.Add(TEST_EXECUTE_ID);
        }
      }
    }
  }
  viewMenuHandles.Add(CLOSE_ALL_MENU_ID);

  return (viewMenuHandles);
}

exIdHandles TestEditorView::GetToolbarHandles()
{
  exIdHandles viewToolbarHandles;
  TestDocument *tdoc = (TestDocument *)GetDocument();
  bool amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();

  // add the test execution menus as appropriate
  bool hasContext = false;
  auto utest = tdoc->GetUTest_no_sem();

  if (tdoc)
  {
    hasContext = tdoc->GetTestGroup() != NULL; // MEM 2009-10-17  && tdoc->HasInputContext();
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory(); // 127942
  bool canExecGhost = UnisonCanExecGhost();                   // must be READY
  bool compileInProcess = UnisonCompileInProcess();

  if (amCurrentView)
  {
    // add Find and Find Again
    //  viewMenuHandles.Add(FIND_MENU_ID);
    //  viewMenuHandles.Add(FINDAGAIN_MENU_ID);
    viewToolbarHandles.Add(REPLACE_MENU_ID); //AA.
    viewToolbarHandles.Add(wxID_PRINT);
    viewToolbarHandles.Add(COPY_PRIMARY_MENU_ID);
    if (canAccessSharedMemory)
    {
      viewToolbarHandles.Add(CUT_MENU_ID);
      {
        SharedMemory::reverse_lock rlock;
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
          viewToolbarHandles.Add(PASTE_MENU_ID);
      }

      if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo())
      {
        viewToolbarHandles.Add(UNDO_MENU_ID);
      }
      if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo())
      {
        viewToolbarHandles.Add(REDO_MENU_ID);
      }
    }
  }

  if (hasContext && amCurrentView && canExecGhost && !compileInProcess)
  {
    viewToolbarHandles.Add(TEST_EXECUTE_ID);

    /// moved out to doc manager as this should always be avaialable
    //viewToolbarHandles.Add(TEST_RESET_ID);
  }
  ChangeAuiBitmap(EwIconObject); ///< for aui gui changes

  return (viewToolbarHandles);
}

/** Override this function to render the view on the given device context. */
void TestEditorView::OnDraw(wxDC *)
{
  // wxLogMessage( wxT("TestWindow::OnDraw()") );
}

int TestEditorView::checkTestBlock(int hint)
{
  int do_what = TestWindow::TE_DO_NOTHING;

  switch (hint)
  {
  case exVIEW_REASON_SETUP_NEEDS_REFRESH:
  {
    do_what |= TestWindow::TE_REBUILD_SETUP_OBJECTS;
  }
  break;
  case exVIEW_REASON_INHERIT_COMPLETED:
  {
    // everything could have changed. This is a complete rebuild
    do_what |= TestWindow::TE_REBUILD_ALL;
  }
  break;
  case exVIEW_REASON_TEST_MADE_LOCAL:
  {
    // everything needs to be refreshed. NOT rebuilt (except for the setup objects)
    do_what |= TestWindow::TE_RESRESH_ALL | TestWindow::TE_REBUILD_SETUP_OBJECTS;
  }
  break;
  case exVIEW_REASON_BLOCK_MADE_LOCAL:
  {
    do_what |= TestWindow::TE_REFRESH_BLOCK_INFO;
  }
  break;
  case exVIEW_REASON_CONFIG_ANY:
  {
    // check min/max column width here. if column widths are changed, then we have to
    // rebuild everything.
    do_what |= TestWindow::TE_REBUILD_BLOCK_INFO;
  }
  break;
  case exVIEW_REASON_TEST_DATA:
  case exVIEW_REASON_DISPLAY_MODE:
  {
    do_what |= TestWindow::TE_REFRESH_BLOCK_INFO;
  }
  break;
  case exVIEW_REASON_GLOBAL_REFRESH:
  {
    do_what |= TestWindow::TE_REBUILD_ALL;
  }
  break;
  case ewVIEW_REASON_END_OF_TEST:
  case exVIEW_REASON_TEST_STRUCT:
  case exVIEW_REASON_TEST_ANY:
  case exVIEW_REASON_TEST_NEW:
  {
    do_what |= TestWindow::TE_REBUILD_BLOCK_INFO;

    if (hint == ewVIEW_REASON_END_OF_TEST)
    {
      do_what |= TestWindow::TE_UPDATE_TOOL_BAR;
    }
  }
  break;
  }
  return (do_what);
}
int TestEditorView::checkPortInfo(int hint)
{
  int do_what = TestWindow::TE_DO_NOTHING;

  switch (hint)
  {
  case exVIEW_REASON_CONFIG_ANY:
  case exVIEW_REASON_DISPLAY_MODE:
  {
    do_what |= TestWindow::TE_REFRESH_PORT_INFO;
  }
  break;
  case exVIEW_REASON_GLOBAL_REFRESH:
  {
    do_what |= TestWindow::TE_REBUILD_ALL;
  }
  break;
  case exVIEW_REASON_PORT_DATA:
  case exVIEW_REASON_PORTDEF_MADE_LOCAL:
  case exVIEW_REASON_PORT_ANY:
  case exVIEW_REASON_TEST_NEW:
  {
    do_what |= TestWindow::TE_REBUILD_PORT_INFO;
  }
  break;
  }
  return (do_what);
}
/** Called when the view should be updated. sender is a pointer to
		the view that sent the update request, or NULL if no single view
		requested the update (for instance, when the document is opened).
		hint is as yet unused but may in future contain application-specific
		information for making updating more efficient.
*/
void TestEditorView::OnUpdate(ewView *, wxObject *hint)
{
  // wxLogMessage( wxT("TestWindow::OnUpdate() m_panel = 0x%X"), (int)m_panel );
  //  fprintf(stderr, "Enter TestEditorView::OnUpdate hint = %d\n", (int)hint);

  int do_what = TestWindow::TE_DO_NOTHING;
  TestDocument *tdoc = (TestDocument *)GetDocument();

  if (GetEditor() && tdoc && tdoc->GetTestGroup() != NULL)
  {
    /// HACK ALERT!!!!!
    /// This is a hack I had to put in. Basically, it avoids a hole in the source breakpoint flags
    /// when we are in the source editor and breakpoint changes are made. Some how, some one else
    /// gets the semaphore and we're deadlocked.

    std::intptr_t theHint = reinterpret_cast<std::intptr_t>(hint);
    if (theHint == exVIEW_REASON_BRK_ANY || theHint == exVIEW_REASON_BRK_ADD || theHint == exVIEW_REASON_BRK_DEL || theHint == exVIEW_REASON_BRK_STATE || theHint == exVIEW_REASON_DEBUGGER_ANY)
    {
      return;
    }
    if (theHint == exVIEW_REASON_INHERIT_COMPLETED || theHint == exVIEW_REASON_TEST_MADE_LOCAL)
    {
      tdoc->RegisterObjects(); //because inherit deletes what was currently there, Does nothing with TEST MADE LOCAL
      tdoc->IsBlocksInherited(false);
      tdoc->IsTestInherited(false);
    }
    TestWindow *twin = (TestWindow *)GetEditor();

    // update menus and toolbar based upon our current settings if we are the active test
    if (twin && twin->isActiveTest())
    {
      UpdateToolbars();
      UpdateMenus();
    }

    ChangeAuiBitmap(EwIconObject); ///< for aui gui changes

    if (theHint == exVIEW_REASON_CONFIG_ANY)
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
      TestSheet *testSheet = (TestSheet *)twin->get_blocks_grid();
      if (testSheet && frame && frame->GetSettings())
      {
        IdeSettings *settings = frame->GetSettings();

        testSheet->SetShowToolTips(frame->GetShowToolTips());
        testSheet->SetTipDelay(settings->GetLong(wxT("/Appearance/ToolTips/Delay")));
      }
    }
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (!UnisonCanAccessSharedMemory() || !tryShmLock)
    {
      tdoc->DisplayFreeze();
    }
    else
    {
      if (!tdoc->ValidBaseSymbol())
      {
        // pretty much nothing we can do here. We need OnIdle to come through and close this
        // down
        return; // 152294 2014-03-06
      }
      if (theHint == exVIEW_REASON_GLOBAL_REFRESH)
      {
        tdoc->GlobalRefresh();
        return;
      }
      // we need to decide what to do about the message. The hint tells us why we
      // we are called. However, we need to decide where to act upon it, whether
      // to do a complete flush and rebuild, or whether to flush just the stored values
      // and redraw.

      // in the case of exVIEW_REASON_CONFIG_ANY, we have to find out if the view's
      // structural settings have changed
      do_what |= checkTestBlock(theHint);
      do_what |= checkPortInfo(theHint);

      // now work our way through the do_what bits
      if (doWhat(do_what, TestWindow::TE_REBUILD_BLOCK_INFO))
      {
        twin->rebuildBlocks(false);
      }
      if (doWhat(do_what, TestWindow::TE_REBUILD_PORT_INFO))
      {
        twin->rebuildPorts(false);
      }
      if (doWhat(do_what, TestWindow::TE_REFRESH_BLOCK_INFO))
      {
        tdoc->IsBlocksInherited(false);
      }
      if (doWhat(do_what, TestWindow::TE_REBUILD_SETUP_OBJECTS))
      {
        twin->rebuildSetup();
      }
      if (doWhat(do_what, TestWindow::TE_REFRESH_CONTROL_PANEL))
      {
        tdoc->SetControlPanel();
      }
      twin->DoRefresh(do_what); // internally does a DisplayFreeze
    }
  }
}

void TestEditorView::OnFind(wxFindDialogEvent &event) // find event handlers 3-15-07 VG
{
  event.Skip();
  TestWindow *testWindow = (TestWindow *)GetWindow();
  if (testWindow == NULL)
  {
    return;
  }
  TestSheet *sheet = (TestSheet *)testWindow->get_blocks_grid();
  if (sheet == NULL)
  {
    return;
  }

  sheet->OnFind(event);
}

wxString TestEditorView::GetContextMenu(int index)
{
  if (index >= 0 && index < m_context_menus.GetCount())
  {
    return m_context_menus[index];
  }

  return wxEmptyString;
}

/// callable to update the menus based upon the current state of the test editor
void TestEditorView::UpdateMenus()
{
  IdeFrame *mainFrame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TestDocument *tdoc = (TestDocument *)GetDocument();

  if (mainFrame && mainFrame->GetDocManager() && tdoc)
  {
    ex_menubar_manager *menu_bar_manager = mainFrame->GetDocManager()->GetMenuManager();
    if (menu_bar_manager)
    {
      bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();

      // add the test execution menus as appropriate
      bool hasContext = tdoc->GetTestGroup() != NULL && tdoc->HasSubFlowParent(); // 143919 MEM 2012-08-08

      exIdHandles viewMenuHandles;

      viewMenuHandles.Add(TEST_PARAMCHECK_ID);
      viewMenuHandles.Add(TEST_INITIALIZE_ID);
      viewMenuHandles.Add(TEST_EXECUTE_ID);

      // if we're not the current view, then we're not responsible for keeping these up to date
      if (amCurrentView)
      {
        // if we've got a flow node and it's not at a source breakpoing
        if (hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }
        viewMenuHandles.Empty();
        viewMenuHandles.Add(UNDO_MENU_ID);

        if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo() && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }

        viewMenuHandles.Empty();
        viewMenuHandles.Add(REDO_MENU_ID);

        if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo() && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }

        viewMenuHandles.Empty();
        viewMenuHandles.Add(COMMENTS_MENU_ID);
        if (!AtSourceBreakpoint())
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }

        // 144853 MEM 2012-09-27
        viewMenuHandles.Empty();
        viewMenuHandles.Add(MAKE_LOCAL_MENU_ID);
        if (tdoc && UnisonCanExecGhost() && !UnisonCompileInProcess() && tdoc->IsTestInherited(true))
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }
      }
    }
  }
}

void TestEditorView::UpdateToolbars()
{
  IdeFrame *mainFrame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TestDocument *tdoc = (TestDocument *)GetDocument();

  if (mainFrame && mainFrame->GetDocManager() && tdoc)
  {
    ex_toolbar_manager *tool_bar_manager = mainFrame->GetDocManager()->GetToolbarManager();
    if (tool_bar_manager)
    {
      bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();

      // add the test execution menus as appropriate
      bool hasContext = tdoc->GetTestGroup() != NULL; // MEM 2009-10-17 && tdoc->HasInputContext();

      exIdHandles viewToolbarHandles;
      viewToolbarHandles.Add(TEST_EXECUTE_ID);

      // reset should always be available... am moving this to the docmanager.
      // viewToolbarHandles.Add(TEST_RESET_ID);

      // if we're not the current view, then we're not responsible for keeping these up to date
      if (amCurrentView)
      {
        // if we've got a flow node and it's not source breakpoint
        if (hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          tool_bar_manager->enable_on(viewToolbarHandles);
        }
        else
        {
          tool_bar_manager->enable_off(viewToolbarHandles);
        }
        viewToolbarHandles.Empty();
        viewToolbarHandles.Add(UNDO_MENU_ID);

        if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo() && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          tool_bar_manager->enable_on(viewToolbarHandles);
        }
        else
        {
          tool_bar_manager->enable_off(viewToolbarHandles);
        }

        viewToolbarHandles.Empty();
        viewToolbarHandles.Add(REDO_MENU_ID);

        if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo() && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          tool_bar_manager->enable_on(viewToolbarHandles);
        }
        else
        {
          tool_bar_manager->enable_off(viewToolbarHandles);
        }

        tool_bar_manager->update_manager(true);
      }
    }
  }
}

void TestEditorView::OnMakeLocal(wxCommandEvent &event)
{
  // wxLogMessage( wxT("TestEditorView::OnMakeLocal() id = %d"),  event.GetId() );
  TestDocument *tdoc = (TestDocument *)GetDocument();
  TestWindow *twin = (TestWindow *)GetWindow();
  if (tdoc == NULL || m_panel == NULL || twin == NULL)
  {
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCompileInProcess() && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    wxString question = wxString::Format("Make the contents of %s be local?",
                                         tdoc->GetFilename().IsEmpty() ? "this test object" : tdoc->GetFilename().c_str());
    int answer = wxMessageBox(question, "Confirm Make Test Object Local", wxCANCEL | wxOK | wxICON_QUESTION, twin);
    if (answer == wxOK)
    {
      // make it do the make local
      bool success = twin->DoMakeLocal();
      event.Skip(!success);
    }
  }
}

// edit event handlers
void TestEditorView::OnCommand(wxCommandEvent &event)
{
  // wxLogMessage( wxT("TestEditorView::OnCommand() id = %d"),  event.GetId() );
  TestDocument *tdoc = (TestDocument *)GetDocument();
  if (tdoc == NULL || m_panel == NULL)
  {
    return;
  }
  if (!UnisonCanAccessSharedMemory())
  {
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  int the_id = event.GetId();
  bool amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();
  auto tobj = tdoc->GetUTest_sem();
  // don't security wrap; used in execution functions
  auto fn = tdoc->GetFlowNode_sem();

  if (amCurrentView && tobj && fn)
  {
    if (the_id >= TEST_PARAMCHECK_ID && the_id <= TEST_EXECUTE_ID)
    {
      if (!UnisonCanExecGhost() || UnisonCompileInProcess())
      {
        // Although we're really not doing anything,
        // instruct event processing that we have dealt with this event
        // and to go away and never darken our doors again.
        event.Skip(false);
        return;
      }
      if (fn == NULL)
      {
        wxLogMessage(wxT("No flow context is loaded."));
      }
      else
      {
        switch (the_id)
        {
        case TEST_EXECUTE_ID:
        {
          stgcore::CommUtils::CrashHandler::getInstance()->addAction("Execute - execute test begin");

          // Execute the test
          bool success = tobj->DoExecute(fn);

          // Log results to crash handler
          if (success)
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Execute - execute test done (success)");
          else
            stgcore::CommUtils::CrashHandler::getInstance()->addAction("Execute - execute test done (failed)");

          if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
          {
            wxLogMessage(wxT("TestEditorView::OnCommand Execute %d result = %d"),
                         the_id, (int)success);
          }
          event.Skip(false);
        }
        break;
        case TEST_PARAMCHECK_ID:
        {
          bool success = tobj->DoParamCheck(fn);
          if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
          {
            wxLogMessage(wxT("TestEditorView::OnCommand param check %d result = %d"),
                         the_id, (int)success);
          }
          event.Skip(false);
        }
        break;
        case TEST_INITIALIZE_ID:
        {
          bool success = tobj->DoInitialize(fn);
          if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
          {
            wxLogMessage(wxT("TestEditorView::OnCommand Initialize %d result = %d"),
                         the_id, (int)success);
          }
          event.Skip(false);
        }
        break;
        }
      }
    }
    else if (the_id == UNDO_MENU_ID && tryShmLock)
    {
      if (tdoc && tdoc->GetCommandProcessor() && tobj)
      {
        tdoc->GetCommandProcessor()->Undo();
        tdoc->UpdateTest();
      }
    }
    else if (the_id == REDO_MENU_ID && tryShmLock)
    {
      if (tdoc && tdoc->GetCommandProcessor() && tobj)
      {
        tdoc->GetCommandProcessor()->Redo();
        tdoc->UpdateTest();
      }
    }
    else if (the_id >= EXPAND_ALL_ID && the_id <= COLLAPSE_ALL_ID && tryShmLock)
    {
      int num = tobj->GetNumBlocks();
      for (int block = 0; block < num; block++)
      {
        if (the_id == EXPAND_ALL_ID)
        {
          tobj->Open(block);
        }
        else
          tobj->Close(block);
      }
    }
    else if (the_id == COMMENTS_MENU_ID)
    {
      ewObjectCommentDialog(GetEditor(), tobj->GetFullyVisibleBasePtr());

      // instruct event processing that we have dealt with this event
      // and to go away and never darken our doors again.
      event.Skip(false);
    }
    else if (the_id == MAKE_LOCAL_MENU_ID)
    {
      OnMakeLocal(event);
    }
    else if (the_id == wxID_PRINT || the_id == wxID_PREVIEW || the_id == wxID_PRINT_SETUP)
    {
      // print events get handled by the doc manager
      // vsargsya 2014_02_27 SPR 151099
      event.Skip();
    }
    else
    {
      // instruct event processing that we have dealt with this event
      // and to go away and never darken our doors again.
      event.Skip(false);
    }
  }
  else
  {
    event.Skip(false); // let the docmanager handle this event or keep fishing
  }
}

wxPrintout *TestEditorView::OnCreatePrintout()
{
  TestWindow *window = (TestWindow *)this->GetEditor();
  wxString testName = GetDocument()->GetFilename();
  TestEditorPrintout *rval = new TestEditorPrintout(window, wxGP_DEFAULT, testName, testName, testName);

  //    wxLogMessage (wxT("TestEditorView::OnCreatePrintout"));
  return (rval);
}

wxString TestEditorView::GetSelection() //AA.
{
  wxString value = "";

  TestWindow *testWindow = (TestWindow *)GetWindow();
  if (testWindow == NULL)
    return "";

  TestSheet *sheet = (TestSheet *)testWindow->get_blocks_grid();
  wxSheetCoords coords = sheet->GetGridCursorCell();

  LTXSheetCacheTable *table = (LTXSheetCacheTable *)sheet->GetTable();
  //wxSheetTable* table = sheet->GetTable();

  if (table)
  {
    value = table->GetString(coords);
  }

  return value;
}


/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
		used in a C++ implementation file to complete the declaration
		of a class that has run-time type information, and whose
		instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(TestDocument, ewDocument)

TestDocument::TestDocument()
    : BaseTestDocument(),
      m_table(NULL),
      m_is_block_inherited(false)
{
  IdeConfigAccess *access = nullptr;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame)
  {
    access = frame->GetConfigAccess();
  }
  // This is the table that handles the Test Blocks section
  m_table = new TestSheetTable(this, access);

  // 145634 vsargsya 2013_11_07
  _setupArray.Add(new SetupListData(this, SETUP_ON_MASK));
  _setupArray.Add(new SetupListData(this, SETUP_ON_ENTRY));
  _setupArray.Add(new SetupListData(this, SETUP_ON_EXIT));
  _setupArray.Add(new SetupListData(this, SETUP_ON_GLOBAL_RESULT)); // removed misleading comment 157178
  // This is the table that handles the Setup objects section
  m_setupTable = new TestSetupSheetTable(this, access, _setupArray);

  m_portTable = new PortTable(this, new PortInterface(this, access), access);
}

TestDocument::~TestDocument()
{
  // Unison Sheet appropriately checks for who owns it and then
  // delete it if the Sheet doesn't own it. So just set the tables to NULL
  // 145634 vsargsya 2013_11_07
  m_setupTable = nullptr;
  m_table = nullptr;
  m_portTable = nullptr;
}

// these operations must be done sparingly as they cause an infinte loop of
// ev_queue_events

void TestDocument::UpdateGlobalResultDisplay()
{
  SetupListData *setupListData = GetSetupData(SETUP_ON_GLOBAL_RESULT);
  if (setupListData)
  {
    setupListData->IsSetupInherited(false);
  }
}

// 145634 vsargsya 2013_11_07
void TestDocument::ChangeGlobalResultExprImpl(const wxString &exprString)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCanAccessSharedMemory() || !tryShmLock)
  {
    return;
  }

  auto tobj = GetUTest_no_sem();
  if (tobj)
    tobj->ChangeGlobalResultExpr(exprString.c_str());

  // 157178 MEM 2015-06-11 Because we no longer listen when during OnCommand, we need
  // to make sure that the display is properly updated.
  UpdateGlobalResultDisplay();
  UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);

  return;
}

// 145634 vsargsya 2013_11_07
void TestDocument::ChangeGlobalResultExpr(const wxString &exprString)
{
  ChangeGlobalResultExprImpl(exprString);
}

bool TestDocument::UsesGlobalResult()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCanAccessSharedMemory() || !tryShmLock)
  {
    return (false);
  }

  auto tobj = GetUTest_no_sem();
  if (tobj)
    return (tobj->UsesGlobalResult());
  return (false);
}

void TestDocument::UpdateTest()
{
  TestEditorView *view = dynamic_cast<TestEditorView *>(GetFirstView());
  if (view)
  {
    view->UpdateMenus();
    view->UpdateToolbars();
  }
}

bool TestDocument::OnClientMessage(void *client_obj_ptr, int16 message1, int16 message2,
                                   int16 message3, int16 message4, int16 message5)
{
  BaseSymbol *objPtr = (BaseSymbol *)client_obj_ptr;
  wxString localDocumentName = GetFilename().IsEmpty() ? wxT("TestDocument") : GetFilename().c_str();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  ewDocManager *docManager = GetDocumentManager();
  if (docManager && docManager->GetEwdvDebug() & EWDV_DEBUG_07)
  {
    wxLogMessage(wxT("%s::OnClientMessage() message1 = %d %s message2 = %d message3 = %d message4 = %d message5 = %d"),
                 localDocumentName.c_str(),
                 message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
  }

  if (IgnoreNotify()) // 151429 MEM 2014-01-07 We've returned from the dialog so, allow the test editor's
                      // clientmessage handler to listen for notifications
  {
    return (false);
  }

  if (!UnisonCanAccessSharedMemory())
  {
    if (message1 == EV_TEST_PROG && message2 == EV_END_OF_TEST)
    {
      //   wxLogMessage(wxT("TIMING ISSUE !!!!!!!!!!!!!!!!!!!!!!!!!!!!"));
    }
    DisplayFreeze(); // do this to make sure that the icon follows the settings

    return (false);
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock)
  {
    switch (message1)
    {
    case EV_RENAME:
      // at this point, we listen to the EV_RENAME as one of the test's dependents (setup objects)
      // may have been renamed. We only update the setup objects here. If we are renaming the test object
      // and it has a flow node, we'd get this message too. However, we'd also get the EV_UTEST message which is
      // where we do the test object rename re-display (see the EV_UTEST comment below)
      {
        // 145634 vsargsya 2013_11_07
        m_setupTable->Rebuild();
      }
      break;

    case EV_SHARED_FLOWNODE:
      // the BaseSymbol sends out a EV_SHARED_FLOWNODE as the Notify message. treat as rename
      if (GetUTest_no_sem() == objPtr || GetTestGroup() == objPtr)
      {
        wxString title = objPtr->GetDisplayName();
        SetFilename(title, true);
      }

      break;
    case EV_GLOBAL_REFRESH:
    case EV_QUEUED_EVENTS:
      EV_CURTP->UpdateOutputRefDisplayStrings();
      UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_STRUCT);
      break;
    case EV_INTERTOOL:
      if (GetUTest_no_sem() == objPtr || GetTestGroup() == objPtr)
      {
        switch (message2)
        {
        // new messages for inheritance: come in from UNO_TestGroup
        // enum UIEvent { INHERIT_STARTED = 2000, INHERIT_COMPLETED };
        // new messages for inheritance: come in from EVO_Test
        // enum UIEvent { SETUP_OBJ_CHANGED = 1000, LOCAL_TEST_MADE, LOCAL_BLOCK_MADE, LOCAL_PORTDEF_MADE };
        case EVO_Test::SETUP_OBJ_CHANGED:
        {
          UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);
        }
        break;
        case UNO_TestGroup::INHERIT_COMPLETED:
        {
          UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_INHERIT_COMPLETED);
        }
        break;
        case EVO_Test::LOCAL_TEST_MADE:
        {
          UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_MADE_LOCAL);
        }
        break;
        case EVO_Test::LOCAL_BLOCK_MADE:
        {
          UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_BLOCK_MADE_LOCAL);
        }
        break;
        case EVO_Test::LOCAL_PORTDEF_MADE:
        {
          UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_PORTDEF_MADE_LOCAL);
        }
        break;
        case UTL_UTest::STRUCTURE_CHANGED:
        {
          UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_STRUCT);
          // Update showTagname flag in menu if change
        //   frame->GetMenuBar()->Check(ENABLE_TAGNAME_MENU_ID, EV_CURTP->GetShowTagName());
        //   frame->GetSettings()->SetBool(wxT("/TestEditor/TagName"), EV_CURTP->GetShowTagName());
        }
        break;
        case UTL_UTest::VALUE_CHANGED:
        {
          UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_DATA);
        }
        break;
        }
      }
      break;
    case EV_DISPLAY_SITE_CHANGE: // multisite work
      EV_CURTP->IncrementOutputRefDisplayStringsTransactionCount();
      EV_CURTP->UpdateOutputRefDisplayStrings();
      UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_DATA);
      break;
    case EV_TEST_PROG:
      switch (message2)
      {
      case EV_TP_NT_BREAK:
        if (GetUTest_no_sem())
        {
            auto utest = GetUTest_no_sem(); // lock at top of function
            utest->SureTestExpandEnabledBreakpoints();
        }
        UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_DATA);
      break;
      case EV_TP_NT_SHOW_STATE:
      case EV_START_OF_TEST:
        UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_DATA);
        break;
      case EV_END_OF_TEST:
      case EV_TP_NT_ENDBATCH: // MEM 146032 04-15-2013
        if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
        {
          wxLogMessage(wxT("TestEditor::OnClientMessage received message2 = %s : %d"),
                       DeciperNTProgMessage(message2).c_str(), message2);
        }

        UpdateAllViews(NULL, (wxObject *)ewVIEW_REASON_END_OF_TEST);
        break;
      }
      break;
    //Rename Window's Title SPR155341 31.10.2014 Lidia
    case EV_TESTGROUP:
      if (UnisonCanAccessSharedMemory() && tryShmLock)
      {
        if (GetTestGroup() == objPtr)
        {
          wxString title = objPtr->GetName();
          SetFilename(title, true);
        }
      }
      break;
    }
  }
  return (true);
}

TestSheetTable *TestDocument::GetTableData()
{
  return (m_table);
}

/// Get the allowed setup types from the test object.
void TestDocument::GetAllowedSetupTypes(setup_object_type which, wxArrayString &allowedTypesArray)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCanAccessSharedMemory() || GetTestGroup() == NULL || !tryShmLock)
  {
    return;
  }
  auto utest = GetUTest_no_sem();
  evt_object_type objType = SetupListData::ConvertSetupType(which);

  if (utest && objType != -1)
  {
    const ev_type *allowedTypes = utest->GetSetupObjectTypes(objType);
    while (allowedTypes && *allowedTypes != EV_NOTHING)
    {
      wxString typeName = ewObjectTypeName(*allowedTypes);
      allowedTypesArray.Add(typeName);

      allowedTypes++;
    }
  }
}

SetupListData *TestDocument::GetSetupData(setup_object_type which)
{
  //Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014
  if (_setupArray.GetCount() == 4)
  {
    switch (which)
    {
    case SETUP_ON_MASK:
      return _setupArray[0];
    case SETUP_ON_ENTRY:
      return _setupArray[1];
    case SETUP_ON_EXIT:
      return _setupArray[2];
    case SETUP_ON_GLOBAL_RESULT:
      return _setupArray[3];
    }
  }
  return NULL;
}

PrivacyWrapper<UTL_UTest> TestDocument::GetUTest_sem()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    return GetUTest_no_sem();
  }
  return (NULL);
}

PrivacyWrapper<UTL_UTest> TestDocument::GetUTest_no_sem()
{
  if (m_testGroup && m_testGroup->IsTestGroup())
  {
    return PrivacyWrapper<UTL_UTest>(static_cast<UTL_UTest *>(GetTest_no_sem()->GetBasePointer()));
  }
  return (NULL);
}

void TestDocument::GlobalRefresh()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    ewDocManager *docManager = GetDocumentManager();
    if (docManager && docManager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT("%s::GlobalRefresh"), m_test_group_name.IsEmpty() ? "unknown test" : m_test_group_name.c_str());
    }

    // use the name to go out and get the TestGroup again. This is in case of an overlay
    // 147056 MEM 02-25-2013 Removed the EV_SHARED_FLOWNODE ev_type in the TR_FindSymbol call as this
    // now has an EV_TEST_GROUP type. Just find the saved name.
    EVO_SharedFlowNode *newNode = (EVO_SharedFlowNode *)TR_FindSymbol(m_test_group_name.c_str()); //(EVO_FlowNode*)TR_FindDisplaySymbol(m_test_group_name, EV_FLOWNODE);
    SetTestGroup(newNode);
    ewContext context(newNode, newNode ? EV_SHARED_FLOWNODE : EV_NOTHING);
    if (newNode == NULL)
      context.SetContext(NULL, ewContext::EW_CONTEXT_TYPE_NONE);
    SetContext(context);

    //   doSetTestGroup(false); //already done in SetTestGroup
  }
}

/// Get the test object and load it if the test is a UTL_UTest
void TestDocument::doSetTestGroup(bool isReload)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (m_testGroup == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock)
  {
    // if we can't get the semaphore, then we can't get new data.
    DisplayFreeze();
    return;
  }

  if (!isReload)
  {
    // do any initialization stuff necessary
    initTest();
  }
  else
  {
    // just reload
    reloadTest();
  }
}

// execute context. -- caller gets the semaphore
void TestDocument::MakeActiveContext(PrivacyWrapper<UTL_UTest> utest)
{
  ewDocManager *docManager = GetDocumentManager();
  if (docManager && docManager->GetEwdvDebug() & EWDV_DEBUG_07)
  {
    wxLogMessage(wxT("Executing spec and mask"));
  }
  if (docManager)
  {
    // Activate the current Context block
    ewDocument *doc = docManager->GetCurrentDocument();
    if (doc)
    {
      ewContext *context = doc->GetContext();
      const char *searchBlk = context->GetString();
      if (context && searchBlk && utest && m_table)
      {
        int numBlks = utest->GetNumBlocks(false);
        int numRows = 0;
        int startRow = 0;
        // Search for the right context block
        for (int blk = 0; blk < numBlks; blk++)
        {
          UUT_Block *ublk = utest->GetBlock(blk);
          if (ublk)
          {
            startRow = numRows;
            numRows += ublk->GetNumCellRows();
            // found it
            if (strcmp(searchBlk, ublk->GetTitle()) == 0)
            {
              TestWindow *win = m_table->GetTestWindow();
              if (win)
              {
                TestSheet *sheet = win->get_blocks_grid();
                // move cursor to context block name
                if (sheet)
                  sheet->SetGridCursorCell(wxSheetCoords(startRow + 1, 0));
              }
              break;
            }
          }
        }
      }
    }
  }

  // only do this when we first come up or tabbing to the page
  if (m_testGroup)
    m_testGroup->ExecSpec();
  if (utest)
    utest->ExecMasks();
}

// 143919 MEM 2012-08-08 dervied class's OnOpenDocument
/** At this point, all of the widgets have been created. This is
 *  the point at which the object is set into the document.
 */
bool TestDocument::OnOpenDocument(const wxString &filename)
{
  bool success = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!filename.IsEmpty() && tryShmLock)
  {
    EVO_SharedFlowNode *fn = (EVO_SharedFlowNode *)TR_FindSymbol(filename.c_str(), EV_TESTGROUP);
    SetTestGroup(fn);
  }
  return (success);
}

// load,new,close? will call this to change the
// test object context. -- caller gets the semaphore
int TestDocument::initTest()
{
  auto utest = GetUTest_no_sem();
  if (utest == NULL)
  {
    return -1;
  }

  // name is used for the tab
  m_test_group_name = m_testGroup->GetName();
  m_evtype = m_testGroup->GetType();
  m_is_block_inherited = IsBlocksInherited(false);
  m_isTestInherited = IsTestInherited(false);

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame)
  {
    bool show_tag_name = frame->GetSettings()->GetBool(wxT("/TestEditor/TagName"));
    if (EV_CURTP->GetShowTagName() != show_tag_name)
      EV_CURTP->SetShowTagName(show_tag_name);
    utest->SetShowTagName(show_tag_name);
  }

  // tell the object to build it's matrix
  utest->IsBeingLoadedByTestTool();

  SetControlPanel();

  // execute the context
  MakeActiveContext(utest);

  // in the odd event that the context can't be execute, then we'll still
  // show when fields are out of context.
  bool inContext = false;
  bool outContext = false;

  auto fn = m_testGroup->GetFirstFlowNode();
  inContext = utest->InputParamsAreInContext(fn);
  outContext = utest->OutputParamsAreInContext(fn);
  SetInputContext(inContext);
  SetOutputContext(outContext);

    // remove LoadTest call here
    // The building of the table should be done upon activating the view, not prior
  m_table->UpdateSettings();
  m_portTable->Rebuild();

  // 145634 vsargsya 2013_11_07
  UpdateSetupData();
  m_setupTable->UpdateSettings(); // SPR154849 12.01.2015 Lidia
  m_setupTable->Rebuild();

  DisplayFreeze();

  RegisterObjects();
  return (0);
}

void TestDocument::SetControlPanel()
{
}

// load,new,close? will call this to change the
// test object context. -- caller gets the semaphore
int TestDocument::reloadTest()
{
  auto utest = GetUTest_no_sem();
  if (utest == NULL)
  {
    return -1;
  }

  m_test_group_name = m_testGroup->GetName();
  m_is_block_inherited = IsBlocksInherited(false);
  m_isTestInherited = IsTestInherited(false);

  m_table->ReloadTest();
  m_portTable->Rebuild();
  // 145634 vsargsya 2013_11_07
  UpdateSetupData();
  m_setupTable->Rebuild();

  DisplayFreeze();

  SetControlPanel();

  return (0);
}

/** The default implementation calls OnSaveModified and
		DeleteContents, makes a default title for the document,
		and notifies the views that the filename (in fact, the
		title) has changed.

		116488 needed to add new object naming...
		Hmmm this happens too late in the sequence.
*/
bool TestDocument::OnNewDocument()
{
  //wxLogMessage( wxT("TestDocument::OnNewDocument()") );

  if (!UnisonCanAccessSharedMemory())
  {
    return (false);
  }

  // fix the tab, both the filename and (document)title are valid
  if (GetFirstView())
    ((TestEditorView *)GetFirstView())->ChangeAuiTitle(GetFilename());

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock)
  {
    PrivacyWrapper<UTL_UTest> xtest = (UTL_UTest *)new (BASE_SHMINFO) UTL_UTest(GetFilename().c_str());

    // add some blocks ???
    if (xtest)
    {
      xtest->AppendBlock();
    }
    return (true);
  }
  return (false);
}
bool TestDocument::IsBlocksInherited(bool use_cache)
{
  if (use_cache)
  {
    return m_is_block_inherited;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(GetTestGroup()));
    if (tgroup)
    {
      m_is_block_inherited = !tgroup->IsAllBlocksLocal();
    }
  }
  return (m_is_block_inherited);
}

bool TestDocument::IsTestInherited(bool use_cache)
{
  if (use_cache)
  {
    return m_isTestInherited;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(GetTestGroup()));
    if (tgroup)
    {
      m_isTestInherited = tgroup->IsInherited();
    }
  }
  return (m_isTestInherited);
}

bool TestDocument::GetSetupIsInherited(setup_object_type setup_type)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(GetTestGroup()));
    if (tgroup)
    {
      evt_object_type objType = SetupListData::ConvertSetupType(setup_type);
      if (objType != -1)
      {
        return !tgroup->IsLocal(objType);
      }

      // 157174 MEM because of new api, we no longer need to get the Global Result Expr.
      return !(tgroup->IsGlobalResultLocal());
    }
  }
  return (false);
}

bool TestDocument::GetPortsIsInherited()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(GetTestGroup()));
    if (tgroup)
    {
      return !tgroup->IsPortDefinitionLocal();
    }
  }
  return (false);
}

void TestDocument::MakePortDefinitionLocal()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(GetTestGroup()));
    if (tgroup)
    {
      return tgroup->MakePortDefinitionLocal();
    }
  }
}

void TestDocument::MakeListLocal(setup_object_type setup_type)
{
  //Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014
  evt_object_type objType = SetupListData::ConvertSetupType(setup_type);

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (objType != -1)
  {
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
      auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(GetTestGroup()));
      if (tgroup)
      {
        tgroup->MakeSetupObjectLocal(objType);
      }
    }
  }
  else
  {
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
      // 157174 MEM 06-16-2015 because we want to be able to set the expression as
      // local even though technically if doesn't exist.
      auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(GetTestGroup()));
      if (tgroup)
      {
        tgroup->MakeGlobalResultLocal();
      }
    }
  }
}

/// returns true if ANY of the blocks are wrapped.
bool TestDocument::IsWrapped()
{
  TestSheetTable *table = GetTableData();
  if (table)
  {
    TestSheetAdapter *adapter = table->GetTestSheetAdapter();
    if (adapter)
    {
      return (adapter->IsWrapped());
    }
  }
  return (false);
}

/**
 * One stop shopping for updating the list controls,
 * major text, global result, command text, and sheets for
 * foreground and background colors. Additionally disable/enable
 * the list controls based upon if at a source breakpoint.
 *
 * KEEP THIS SEMAPHORE FREE!! It is needed through out the
 * editor in order to react to source breakpoing and freezing.
 */
void TestDocument::DisplayFreeze()
{
  TestEditorView *view = (TestEditorView *)GetFirstView();
  view->UpdateMenus();
  view->UpdateToolbars();

  TestWindow *twin = (TestWindow *)view->GetWindow();
  if (twin)
  {
    // update the visualization of the major id text field
    // 145634 vsargsya 2013_11_07
    twin->updateDashboard();

    twin->widgetHasContext(IDE_BREAKPOINT_BUTTON);
    // 145634 vsargsya 2013_11_07
    twin->widgetHasContext(IDE_ENABLE_ID_BUTTON);
    twin->widgetHasContext(IDE_MAJOR_ID_BUTTON);

    // DON'T DO THIS !!!!! update the visualization of the global result button
    // SPR mmarquez_UTL_127400 2009-12-05 do us both a favor and DON'T update this here.
    // int which = twin->getGlobalResultIconIndex(); // protected by UnisonCanAccessSharedMemory
    //twin->updateResultButton(which);

    twin->Refresh(); // cause the sheets to redraw what they have. The virtual getattr functions will
                     // return default colors if appropriate.
  }
  view->ChangeAuiBitmap(EwIconObject); ///< for aui gui changes
}

// 145634 vsargsya 2013_11_07
int TestDocument::GetNumOfSpecObjects()
{
  int iSpecs = 0;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    int iObjs = TR_GetNumOfNames(EV_SPEC, NULL, NULL, true);

    // cerr << "TR_GetNumOfNames(EV_SPEC) " << iObjs << endl;
    if (iObjs > 0)
    {
      BaseSymbol **base_list = new BaseSymbol *[iObjs];
      memset(base_list, 0, sizeof(BaseSymbol *) * iObjs);

      iObjs = EV_GetObjectPtrList(base_list, iObjs, EV_SPEC, NULL, true);
      for (int i = 0; i < iObjs; i++)
      {
        BaseSymbol *bs = base_list[i];
        if (bs != NULL && bs->GetDisplayName())
        {
          //cerr << "spec " << bs->GetDisplayName() << endl;
          iSpecs++;
        }
      }
      delete[] base_list;
    }
  }
  return iSpecs;
}

// 145634 vsargsya 2013_11_07
BaseSymbol *TestDocument::GetSpecObject(int where)
{
  BaseSymbol *bs = NULL;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock)
  {
    int iSpecs = 0;
    int iObjs = TR_GetNumOfNames(EV_SPEC, NULL, NULL, true);

    if (iObjs > 0)
    {
      BaseSymbol **base_list = new BaseSymbol *[iObjs];
      memset(base_list, 0, sizeof(BaseSymbol *) * iObjs);

      iObjs = EV_GetObjectPtrList(base_list, iObjs, EV_SPEC, NULL, true);
      for (int i = 0; i < iObjs; i++)
      {
        bs = base_list[i];
        if (bs != NULL && bs->GetDisplayName())
        {
          if (where == iSpecs)
            break;
          iSpecs++;
        }
      }
      delete[] base_list;
    }
  }
  return bs;
}

// 145634 vsargsya 2013_11_07
void TestDocument::UpdateSetupData()
{
  for (int i = 0; i < _setupArray.GetCount(); i++)
    _setupArray[i]->IsSetupInherited(false);
}

// 145634 vsargsya 2013_11_07
bool TestDocument::Inherit(const wxString *strTestGroup)
{
  auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(m_testGroup));

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!tgroup || !UnisonCanAccessSharedMemory() || !tryShmLock)
    return false;

  if (!strTestGroup || strTestGroup->IsEmpty())
  {
    tgroup->MakeLocal();
    IsTestInherited(false);
    UpdateSetupData();
  }
  else
  {
    UNO_TestGroup *fromTestGroup = ewGetTestGroupFromName(*strTestGroup);
    if (fromTestGroup && fromTestGroup != tgroup)
    {
      tgroup->Inherit(fromTestGroup);
      IsTestInherited(false);
      UpdateSetupData();
    }
  }
  return true;
}

void TestDocument::DebugDump()
{
  if (!UnisonCanAccessSharedMemory())
  {
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock)
  {
    wxLogMessage(wxT("TestDocument::DebugDump()"));

    for (int ii = 0; ii < _setupArray.GetCount(); ii++)
    {
      wxLogMessage(wxT("SetupListData 0x%tX"), (uintptr_t)_setupArray[ii]);
    }
    wxLogMessage(wxT("TestSheetTable = 0x%tX"), (uintptr_t)m_table);
    if (m_table)
    {
      wxLogMessage(wxT("\t-UTL_UTest = 0x%tX"), (uintptr_t)m_table->GetTest()->GetBasePointer());
      wxLogMessage(wxT("\t-Rows = %d"), m_table->GetNumberRows());
      wxLogMessage(wxT("\t-Cols = %d"), m_table->GetNumberCols());
    }
    wxLogMessage(wxT("UTL_UTest = 0x%tX"), (uintptr_t)GetUTest_no_sem()->GetBasePointer());
    if (GetUTest_no_sem())
    {
      wxLogMessage(wxT("\t-Blocks = %d"), GetUTest_no_sem()->GetNumBlocks());
    }
    wxLogMessage(wxT("view = 0x%tX"), (uintptr_t)GetFirstView());
    if (GetFirstView())
    {
      wxLogMessage(wxT("\t-panel = 0x%tX"), (uintptr_t)((TestEditorView *)GetFirstView())->GetEditor());
    }
  }
}

//Rename m_test_group_name variable  SPR155341 31.10.2014 Lidia
void TestDocument::RenameObject(BaseSymbol *bs)
{
  if (bs->GetName() != NULL)
  {
    if (!m_test_group_name.IsSameAs(bs->GetName()) && bs->GetType() == EV_TESTGROUP)
    {
      m_test_group_name = bs->GetName();
    }
  }
}

TestTreeHouse::TestTreeHouse()
    : tree_house()
{
}

TestTreeHouse::~TestTreeHouse()
{
  // have to delete all of the browser blobs
  int nn, nmax = elist->get_array_length();
  tree_node *tn = NULL, *next = NULL;

  for (nn = 0; nn < nmax; nn++)
  {
    tn = elist->get_widget(nn);
    if (tn)
      tn = tn->get_child();
    while (tn != NULL)
    {
      next = tn->get_next();
      if (tn->get_type() == TF_TREE_FILE)
      {
        int *holder = (int *)tn->get_data();
        tn->set_data(NULL);
        if (holder)
        {
          delete holder;
        }
      }
      // folders will be dumped after
      tn = next;
    }
  }

  // NOW we're ready to be deleted
  Zap();
}

int TestSheetAdapter::GetNumberRows()
{
  // the root should never be shown or counted
  if (m_tree_datasource)
  {
    return (m_tree_datasource->num_visible() - 1);
  }
  return (0);
}
int TestSheetAdapter::GetNumberCols()
{
  if (m_test_wrapper)
  {
    return (m_test_wrapper->GetNumDisplayCols());
  }
  return (0);
}

CacheDisplayWrapper *TestSheetAdapter::ResetWrapper()
{
  if (m_test_wrapper)
  {
    delete m_test_wrapper;
    m_test_wrapper = NULL;
  }
  m_test_wrapper = new CacheDisplayWrapper();
  return (m_test_wrapper);
}

/// convenience function to get the test window from the wxsheet
TestWindow *TestSheetAdapter::GetTestWindow()
{
  TestSheetTable *sheetTable = GetTestSheetTable();
  return (sheetTable->GetTestWindow());
}

TestSheetAdapter::TestSheetAdapter()
    : m_spannedCells(NULL), m_wrapIt(false), m_min_col_width(30), m_max_col_width(100),
      m_test_wrapper(NULL)
{
  m_tree_datasource = new TestTreeHouse();
}

TestSheetAdapter::~TestSheetAdapter()
{
  if (m_spannedCells)
    delete m_spannedCells;
  m_spannedCells = NULL;
  if (m_tree_datasource)
  {
    // zapTree();
    delete m_tree_datasource;
    m_tree_datasource = NULL;
  }
  if (m_test_wrapper)
  {
    delete m_test_wrapper;
    m_test_wrapper = NULL;
  }
}

void TestSheetAdapter::zapTree()
{
  if (m_tree_datasource)
  {
    int num_nodes = m_tree_datasource->num_visible();
    for (int nii = 0; nii < num_nodes; nii++)
    {
      tree_node *node = m_tree_datasource->get_visible(nii);
      if (node)
      {
        int *holder = (int *)node->get_data();
        if (holder)
        {
          delete holder;
        }
        node->set_data(NULL);
      }
    }
    m_tree_datasource->Zap();
  }
}
tree_node *TestSheetAdapter::getNode(int ss_row)
{
  if (m_tree_datasource == NULL)
    return (NULL);
  if (ss_row >= GetNumberRows())
    return (NULL);
  return (m_tree_datasource->get_visible(ss_row + 1));
}

int TestSheetAdapter::ssRowToWrapper(int ss_row)
{
  if (m_tree_datasource == NULL)
    return (-1);
  if (ss_row > GetNumberRows())
    return (-2);
  tree_node *node = getNode(ss_row);
  if (node == NULL)
    return (-3);
  int *row = (int *)node->get_data();
  if (row == NULL)
    return (-4);
  return (*row);
}

int TestSheetAdapter::ssColToWrapper(int ss_col)
{
  if (m_tree_datasource == NULL)
    return (-1);
  return (ss_col);
}

void TestSheetAdapter::fillTree(CacheDisplayWrapper *wrapper)
{
  if (m_tree_datasource && wrapper)
  {
    m_tree_datasource->create_root("root");
    tree_node *root = m_tree_datasource->get_root_node();

    tree_node *current_folder = root;
    int absolute_tree_row = 0;

    int num_groups = wrapper->GetNumGroups();
    for (int group = 0; group < num_groups; group++)
    {
      CacheDisplayGroup *displayGroupPtr = wrapper->GetDisplayGroup(group);
      if (displayGroupPtr)
      {
        int num_rows = displayGroupPtr->GetDisplayRowCount();
        for (int row = 0; row < num_rows; row++)
        {
          char nodeType = (row == 1 && displayGroupPtr->GroupId() == -1) ? TF_TREE_FOLDER : TF_TREE_FILE;
          if (row == 0 && displayGroupPtr->GroupId() == -1)
          {
            current_folder = root;
          }
          tree_node *node = m_tree_datasource->create_node(nodeType, new int(absolute_tree_row));
          absolute_tree_row++;

          m_tree_datasource->into_folder_last(node, current_folder);
          if (nodeType == TF_TREE_FOLDER)
          {
            node->set_state(displayGroupPtr->IsOpen() ? TF_TREE_FOLDER_OPENED : TF_TREE_FOLDER_CLOSED);
            current_folder = node;
          }
        }
      }
    }
    m_tree_datasource->rebuild_visible();
  }
}

/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void TestSheetAdapter::Rebuild()
{
  int cache_row = 0; // part of the cache coordinates and should never start over.
  CacheDisplayWrapper *wrapper = GetWrapper();
  TestSheetTable *ltxTable = GetTestSheetTable();
  if (wrapper == NULL || ltxTable == NULL || ltxTable->GetView() == NULL || ltxTable->GetCacheTablePtr() == NULL)
  {
    return;
  }
  wxSheet *sheet = ltxTable->GetView();
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);

  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr *attr = NULL;            // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths = ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = ltxTable->GetColumnWidthsArray();
  columnWidths = userWidths;

  int max_valid_column = 0; // determines how wide to make the spreadsheet
  m_wrapIt = false;

  // first we have to determine IF we need to rebuild the wrapper

  // rebuilding the wrapper means updating the max columns on all of the groups.
  int num_groups = wrapper->GetNumGroups();
  for (int group = 0; group < num_groups; group++)
  {
    CacheDisplayGroup *displayGroupPtr = wrapper->GetDisplayGroup(group);
    if (displayGroupPtr)
    {
      int max_group_column = 0;
      int num_cache_rows = displayGroupPtr->GetNumCacheRows();
      int num_cache_cols = displayGroupPtr->GetNumCacheCols();

      // safest easiest way to make sure the arrays are of max width. since I don't want to go
      // the object for any of this data.
      columnWidths.SetCount(num_cache_cols, -1);
      userWidths.SetCount(num_cache_cols, -1);

      for (int row = 0; row < num_cache_rows; row++, cache_row++)
      {
        int cursor = 0;
        bool isOpen = displayGroupPtr->IsOpen();

        for (int col = 0; col < num_cache_cols; col++)
        {
          if (!isOpen && col >= BLOCK_HEADING_WIDTH)
          {
            break;
          }
          CacheCellWx *cell = cacheTable->GetCell(cache_row, col);

          // we should only need to go through this once to ge a proper dc
          if (cell && attr == NULL)
          {
            SheetTechCell *sheetTech = cell->GetSheetTechHandler();
            if (sheetTech)
            {
              attr = sheetTech->FetchCellAttrPointer();
              if (attr)
              {
                dc.SetFont(attr->GetFont());
              }
            }
          }

          ////////////////////////////////////////////////////////////////////////////////////////////////////////
          // 1. Adjust the column widths as follows:
          // 1b.if the currently stored width for the current column is < 0
          // AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row), then we need to calcualte a new width
          // 1b.else if the cache_row < 4 AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row),
          // then we need to recalculte the width and take the max (<4 is somewhat arbitrary,
          // but works nicely and the stake holders have agreed to it.)
          // 1c else live with it so no work is needed
          ////////////////////////////////////////////////////////////////////////////////////////////////////////

          m_wrapIt = displayGroupPtr->IsWrapped() ? true : m_wrapIt;

          int stored_col_width = columnWidths[col];
          if ((stored_col_width < 0 || (cache_row < 4 && userWidths[col] == -1)) && (cursor < sheet_width || !displayGroupPtr->IsWrapped() || displayGroupPtr->IsBlockHeading()))
          {
            int calculated_width = CalculateCellWidth(cell, &dc, min_column_width, max_column_width, stored_col_width);
            columnWidths[col] = max(calculated_width, stored_col_width);
          }

          ////////////////////////////////////////////////////////////////////////////////////////////////////////
          // 2. Determine if to add column to the group (or will it wrap below)
          // 2a. If this is a block heading or value, then add it.
          // 2b. If the block is NOT wrapped, then add it.
          // 2c. if the currently stored width for the current column is > 0
          //                AND the cursor + _ColumnWidths[col] < sheet_width, then add it.
          // 2d. else it will be wrapped below.
          ////////////////////////////////////////////////////////////////////////////////////////////////////////
          if (displayGroupPtr->IsBlockHeading() || !displayGroupPtr->IsWrapped() || col < BLOCK_HEADING_WIDTH || (columnWidths[col] > 0 && columnWidths[col] + cursor < sheet_width))
          {
            // this is the global column widths and max column. That is, it is all of the blocks
            // and will be applied to the spreadsheet as part of its dimensions
            max_valid_column = (max_valid_column < col) ? col : max_valid_column;

            // each group  must maintain its own knowledge of what its max column will be since it
            // is dependent upon the block's wrapping setting and how many columns the group contains
            max_group_column = (max_group_column < col) ? col : max_group_column;
          }

          // adjust the width
          cursor += columnWidths[col];
        }
      }
      displayGroupPtr->SetMaxColumn(max_group_column);
    }
  }

  // we will never go beyond this many columns
  wrapper->CalculateDisplay(max_valid_column + 1); // the +1 is to convert from index to count
  //wrapper->DebugDump();

  /// rebuild the tree here
  zapTree();
  fillTree(wrapper);
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);

  /// put the building of the span blocks here
  makeSpans();
}

/// Clears the spanned blocks and applies the newly defined span blocks
void TestSheetAdapter::applySpanning()
{
  wxSheetSelection *sel = GetSpanSelection();
  TestSheetTable *sheetTable = GetTestSheetTable();

  if (sheetTable && sheetTable->HasSpannedCells())
  {
    sheetTable->clearSpans();
  }
  if (sel && sheetTable)
  {
    sheetTable->GetView()->SetDefaultColWidth(m_max_col_width);
    int max_sel = sel->GetCount();
    for (int index = 0; index < max_sel; index++)
    {
      const wxSheetBlock &block = sel->GetBlock(index);
      sheetTable->SetCellSpan(block);
    }
  }
}

/// <summary>
/// Based upon the contents of the tree and wrapper, create the spanned blocks for
/// the sheet
/// </summary>
void TestSheetAdapter::makeSpans()
{
  if (m_spannedCells != NULL)
  {
    delete m_spannedCells;
    m_spannedCells = NULL;
  }
  if (m_tree_datasource == NULL || m_test_wrapper == NULL)
  {
    return;
  }

  int sheet_row = 0;
  int num_display_rows = GetNumberRows();
  int num_groups = m_test_wrapper->GetNumGroups();
  if (num_display_rows > 0 && num_groups > 0)
  {
    for (int group = 0; group < num_groups; group++)
    {
      CacheDisplayGroup *displayGroupPtr = m_test_wrapper->GetDisplayGroup(group);
      if (displayGroupPtr)
      {
        int num_rows = displayGroupPtr->GetDisplayRowCount();
        if (displayGroupPtr->GroupId() != -1 && displayGroupPtr->IsOpen())
        {
          if (m_spannedCells == NULL)
            m_spannedCells = new wxSheetSelection();
          //-----------------------------          start_row, start_column, row count, column count
          m_spannedCells->SelectBlock(wxSheetBlock(sheet_row, 0, num_rows, 1), false);
        }
        sheet_row += num_rows;
      }
    }
  }
}

bool TestSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int &cache_row, int &cache_col)
{
  // switch the sheet coordinates to wrapper coordinates via the tree
  int tree_row = ssRowToWrapper(ss_row);
  int tree_col = ssColToWrapper(ss_col);

  if (m_test_wrapper)
  {
    return (m_test_wrapper->SSCoordsToCacheCoords(tree_row, tree_col, cache_row, cache_col));
  }
  return (false);
}

////////////////////////////////////////////////////////////////////////////////////
//
//          T E S T  S H E E T  T A B L E
//
////////////////////////////////////////////////////////////////////////////////////
TestSheetTable::TestSheetTable(TestDocument *doc, IdeConfigAccess *access)
    : BaseTestCacheTable(doc, access)
{
  TestSheetAdapter *adapter = new TestSheetAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);
  _ColumnWidths.Empty();

  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);
}

TestSheetTable::~TestSheetTable()
{
    auto adapter = (TestSheetAdapter*)GetSheetAdapter();
    if (adapter != nullptr)
    {
        delete adapter;
        adapter = nullptr;
    }
}

/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void TestSheetTable::doViewRebuild()
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  if (adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
    adapter->Rebuild();
    adapter->applySpanning();

    // now update the actual column widths.
    ApplyColumnWidths();
  }
}

/**
 * In response to the user changing the column width either by dragging it or
 * double clicking on the column sizer, recalculates the
 * wrapper, and rebuilds the tree and the spanned blocks.
 */
void TestSheetTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update
  // the view, but not the cache.
//   doViewRebuild();
  Rebuild();
}

bool TestSheetTable::HasExprFinder(ExprFundementalType fund)
{
  switch (fund)
  {
  case EXPR_NONE:
  case EXPR_ANY:
  case EXPR_BASIC_CPLUSPLUS:
  case EXPR_PARAMETRIC_TEST:
  case EXPR_FUNCTIONAL_TEST:
  case EXPR_ILLEGAL_TYPE:
  case EXPR_ARRAY:
  case EXPR_SHMPTR:
    return (false);
  }
  return (true);
}
bool TestSheetTable::HasAStringFinder(ExprFundementalType fund)
{
  return (fund == EXPR_STRING);
}

bool TestSheetTable::HasA(const wxSheetCoords &coords, TestSheetTable::TestCellAttributes attr)
{
  CacheTableWx *cacheTable = GetCacheTablePtr();
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  int cache_row = 0, cache_col = 0;
  if (adapter && cacheTable && adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
    return (HasA(cell, attr));
  }
  return (false);
}
bool TestSheetTable::HasA(CacheCellWx *cell, TestSheetTable::TestCellAttributes attr)
{
  if (cell)
  {
    int spare1 = cell->GetSpare1();
    return (spare1 & attr);
  }
  return (false);
}

/// helper function to get access to this test window
TestWindow *TestSheetTable::GetTestWindow()
{
  TestSheet *sheet = (TestSheet *)GetView(); // get wxsheet we use ..
  // once upon a time, the testwindow was the grandparent. With the addition of
  // the UnisonBar, we have to fish a bit more
  // sheet - content panel -- bar panel --- bar tender ---- test window
  return (sheet->GetTestWindow());
}

void TestSheetTable::ApplyColumnWidths()
{
  TestSheet *sheet = (TestSheet *)GetView();
  if (sheet == NULL)
  {
    return;
  }
  int num_cols = GetNumberCols();
  _ColumnWidths.SetCount(num_cols, -1);
  wxArrayInt userWidths = GetUserColumnWidths();
  userWidths.SetCount(num_cols, -1);

  int col = 0;
  sheet->BeginBatch();
  // regardless whether this is wrapped or not, use what we can
  for (col = 0; col < num_cols; col++)
  {
    // first copy the value into the combined column widths list
    if (userWidths[col] > 0)
    {
      _ColumnWidths[col] = userWidths[col];
    }

    // now figure out what to do about it.
    if (_ColumnWidths[col] > 0)
      sheet->SetColWidth(col, _ColumnWidths[col]);
    else
      sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}

void TestSheetTable::clearSpans()
{
  // clear selection
  if (m_spannedCells)
  {
    m_spannedCells->Clear();
  }
}

int TestSheetTable::GetNumberRows()
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  if (adapter)
  {
    return (adapter->GetNumberRows());
  }
  return (1);
}

int TestSheetTable::GetNumberCols()
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  if (adapter)
  {
    return (adapter->GetNumberCols());
  }
  return (BLOCK_HEADING_WIDTH);
}

PrivacyWrapper<UTL_UTest> TestSheetTable::GetTest()
{
  TestDocument *tdoc = GetTestDocument();
  if (tdoc)
  {
    return tdoc->GetUTest_sem();
  }
  return (NULL);
}

void TestSheetTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();

  TestSheetAdapter *adapter = GetTestSheetAdapter();
  if (adapter)
  {
    if (settings)
    {
      adapter->SetColumnBoundaries(settings->GetLong("/TestEditor/ColumnWidth/Minimum"),
                                   settings->GetLong("/TestEditor/ColumnWidth/Maximum"));
    }
  }

  TestWindow *window = GetTestWindow();
  if (window)
  {
    window->SetDoubleClick(settings->GetLong("/TestEditor/DoubleClick"));
  }
}

void TestSheetTable::makeAll()
{
    TestDocument *tdoc = GetTestDocument();
    if (!UnisonCanAccessSharedMemory() || tdoc == NULL)
        return;

    auto tobj = GetTest();
    wxSheet *sheet = GetView();
    TestSheetAdapter *adapter = GetTestSheetAdapter();
    if (sheet == NULL || adapter == NULL || tobj == NULL)
    {
        // because of the need to figure out the width of the columns, we have to
        // wait until we have the sheet to get the text extent.
        return;
    }

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock)
    {
        // Before making the cells, find out if we're at a breakpoint
        breakPointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
        CacheDisplayWrapper *wrapper = adapter->ResetWrapper();
        int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
        sheet->GetClientSize(&sheet_width, &sheet_height);

        int cache_row = 0; // part of the cache coordinates and should never start over.
        int nblock = tobj->GetNumBlocks();
        // don't security wrap; used in trusted contexts
        auto flowNode = tdoc->GetFlowNode_no_sem();

        // find out if the input and output parameters are out of context
        bool inOutOfContext = !tobj->InputParamsAreInContext(flowNode);

        // reverse logic used here!
        tdoc->SetInputContext(!inOutOfContext);
        bool outOutOfContext = !tobj->OutputParamsAreInContext(flowNode);

        // reverse logic used here!
        tdoc->SetOutputContext(!outOutOfContext);

        CacheTableWx *cacheTable = GetCacheTablePtr();
        wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width

        // these will pertain to the whole sheet
        wxArrayInt userWidths = GetUserColumnWidths();
        _ColumnWidths = userWidths;
        int max_valid_column = 0; // determines how wide to make the spreadsheet
        adapter->SetWrap(false);

        int min_column_width = adapter->GetMinColBoundary();
        int max_column_width = adapter->GetMaxColBoundary();

        for (int block = 0; block < nblock; block++)
        {
            if (!tobj->ValidBlockIndex(block))
                continue;
            auto uutBlock = tobj->GetBlock(block);
            // This honestly shouldn't happen
            if (uutBlock == nullptr)
                continue;

            int nrows = uutBlock->GetNumCellRows();
            int max_group_column = 0; // tracks the last column in each group's

            int group = -1;
            // the block heading rows will have -1 as their group number
            int last_group = uutBlock->GetParamGroupIndex(0, 0);

            // make this so it is always wide enough and initialize all elements to -1 so
            // we know that the column width has not been calculated
            int max_group_cache_column = uutBlock->GetMaxNumCellCols();

            _ColumnWidths.SetCount(max_group_cache_column, -1); //ensure that the column widths array is at least as large as the block width
            userWidths.SetCount(max_group_cache_column, -1);    //ensure that the user widths array is at least as large as the block width

            // start each block with a display group
            CacheDisplayGroup *pg = new CacheDisplayGroup(last_group, cache_row, false);

            int isBlockWrapped = uutBlock->WrappingIsOn();
            if (isBlockWrapped)
                adapter->SetWrap(true);

            bool isBlockOpen = uutBlock->IsOpen();

            // lambda function for handling duplicate code just in here
            auto processPage = [&pg](CacheDisplayWrapper* wrapper, CacheDisplayGroup* page, bool isBlockWrapped, bool isBlockOpen, int max_group_column, int cache_row) -> void
            {
                page->SetWrapped(isBlockWrapped);          // although we must tell each group, the wrapping is a product of the block
                page->SetState(isBlockOpen);               // although we must tell each group, the open/closed state is a product of the block
                page->SetMaxColumn(max_group_column); ///< indicates the last column handled by this group Used by SSCoordsToCacheCoords
                page->SetEnding(cache_row - 1);       ///< indicates the last cache_row handled by this group. Used by SSCoordsToCacheCoords
                wrapper->AddGroup(pg);              // store the group
            };

            for (int row = 0; row < nrows; row++, cache_row++)
            {
                int cache_col = 0; // restart the cache column index
                int ncols = uutBlock->GetNumCellCols(row);
                group = uutBlock->GetParamGroupIndex(row, 1); // the first row in each block will make group == last_group

                // we need to go to a new group now, so finalize the current group and store it
                if (last_group != group)
                {
                    // optimization - no need to go through the rest of the
                    if (!isBlockOpen)
                        break;

                    if (pg)
                        processPage(wrapper, pg, isBlockWrapped, isBlockOpen, max_group_column, cache_row);

                    last_group = group;                                  // move on to the new group
                    max_group_column = 0;                                // start over
                    pg = new CacheDisplayGroup(group, cache_row, false); // create the new group
                    pg->SetWrapped(isBlockWrapped);                           // although we must tell each group, the wrapping is a product of the block
                    pg->SetState(isBlockOpen);                                // although we must tell each group, the open/closed state is a product of the block
                }

                int cursor = 0; // width in pixels for the spaced used for the columns in this row.
                for (int col = 0; col < ncols; col++, cache_col++)
                {
                    // make and stored the cell representation
                    CacheCellWx *cell = makeCacheCell(uutBlock, row, col, group, inOutOfContext, outOutOfContext);
                    cacheTable->SetCell(cell, cache_row, cache_col);

                    // Set height for each column
                    if (!pg->HasGroupHeight())
                    {
                        wxArrayInt groupHeight; // Keep track of the row heights per column
                        // we need to do this only once per group.
                        for (int cc = 0; cc < ncols; cc++)
                        {
                            if (row == 0)
                            {
                                // If header row and is dummy block (nrows == 1), set row to just a height of 1
                                // else, we know the static height number
                                int height = nrows == 1 ? 1 : UUT_Block::GetStaticNumRows();
                                groupHeight.Add(height);
                            }
                            else
                            {
                                // if not header row
                                int height = uutBlock->GetNumRowsInColForGroup(row, cc);
                                groupHeight.Add(height);
                            }
                        }
                        pg->SetGroupHeight(groupHeight);
                    }
                    // block heading and value rows are not supposed to be wrapped. only need to do
                    // this on the zeroth column cell. The others in the object's row will have the same settings
                    if (col == 0 && (HasA(cell, TestSheetTable::BLOCK_HEADING_ROW) || HasA(cell, TestSheetTable::BLOCK_VALUE_ROW)))
                        pg->SetBlockHeading(true); // which means it's not going to wrap

                    ////////////////////////////////////////////////////////////////////////////////////////////////////////
                    // 1. Adjust the column widths as follows:
                    // 1b.if the currently stored width for the current column is < 0
                    // AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row), then we need to calcualte a new width
                    // 1b.else if the cache_row < 4 AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row),
                    // then we need to recalculte the width and take the max (<4 is somewhat arbitrary,
                    // but works nicely and the stake holders have agreed to it.)
                    // 1c else live with it so no work is needed
                    ////////////////////////////////////////////////////////////////////////////////////////////////////////

                    int stored_col_width = _ColumnWidths[col];
                    if ((stored_col_width < 0 || (cache_row < 4 && userWidths[col] == -1)) && (cursor < sheet_width || !isBlockWrapped || pg->IsBlockHeading()))
                    {
                        int calculated_width = CalculateCellWidth(cell, &dc, min_column_width, max_column_width, stored_col_width);
                        _ColumnWidths[col] = max(calculated_width, stored_col_width);
                    }

                    ////////////////////////////////////////////////////////////////////////////////////////////////////////
                    // 2. Determine if to add column to the group (or will it wrap below)
                    // 2a. If this is a block heading or value, then add it.
                    // 2b. If the block is NOT wrapped, then add it.
                    // 2c. if the currently stored width for the current column is > 0
                    //                AND the cursor + _ColumnWidths[col] < sheet_width, then add it.
                    // 2d. else it will be wrapped below.
                    ////////////////////////////////////////////////////////////////////////////////////////////////////////
                    if (pg->IsBlockHeading() || !isBlockWrapped || col < BLOCK_HEADING_WIDTH || (_ColumnWidths[col] > 0 && _ColumnWidths[col] + cursor < sheet_width))
                    {
                        // this is the global column widths and max column. That is, it is all of the blocks
                        // and will be applied to the spreadsheet as part of its dimensions
                        max_valid_column = (max_valid_column < col) ? col : max_valid_column;

                        // each group  must maintain its own knowledge of what its max column will be since it
                        // is dependent upon the block's wrapping setting and how many columns the group contains
                        max_group_column = (max_group_column < col) ? col : max_group_column;
                    }

                    // adjust the width
                    cursor += _ColumnWidths[col];
                }
            }

            // make sure the final group is added
            if (pg)
            {
                processPage(wrapper, pg, isBlockWrapped, isBlockOpen, max_group_column, cache_row);
                pg = nullptr; // if we cycle through another block, make sure we're using the right group.
            }
        }

        // After we've built the table, set the font.
        // Also, even in a new test group, there will always be a cell at (0, 0)
        SetSheetFont();

        // we will never go beyond this many columns
        wrapper->CalculateDisplay(max_valid_column + 1); // the +1 is to convert from index to count
        // wrapper->DebugDump();

        // build the tree
        adapter->zapTree();
        adapter->fillTree(wrapper);

        UpdateSheetRowsCols(wxSHEET_UpdateAll);
        adapter->makeSpans();

        // If we are stopped at a SureTest breakpoint, make sure to make visible in TestEditor
        if (breakPointHelper)
        {
            if (breakPointHelper->isStopped)
            {
                // coordinates are relative to the block.
                // need to do some minor arithmetic to find the true location
                int searchRow = 0;
                for (int ii = 0; ii < breakPointHelper->blockNumber; ++ii)
                {
                    auto block = tobj->GetBlock(ii);
                    if (block)
                        searchRow += block->GetNumCellRows();
                }
                searchRow += breakPointHelper->stoppedCellLocation.first; // Add final rows based on currently stopped breakpoint
                auto sheetCoords = wxSheetCoords(searchRow, breakPointHelper->stoppedCellLocation.second);
                sheet->MakeCellVisible(sheetCoords);
            }
            breakPointHelper.reset();
        }
    }
}

void TestSheetTable::SetSheetFont()
{
    CacheCellWx *cellFont = GetCacheTablePtr()->GetCell(0, 0);
    if (cellFont)
    {
        SheetTechCell *sheetTech = cellFont->GetSheetTechHandler();
        if (sheetTech)
        {
            wxSheetCellAttr *attr = sheetTech->FetchCellAttrPointer();
            if (attr)
            {
                wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
                dc.SetFont(attr->GetFont());
            }
        }
    }
}

/**
 * Rebuild the default cells, cache, wrapper, tree, and spanning.
 *
 * @param redrawTable if true, then we refresh the sheet at the
 *                    end.
 */
void TestSheetTable::Rebuild(bool redrawTable)
{
  TestSheet *sheet = (TestSheet *)GetView();
  sheet->BeginBatch();

  TestSheetAdapter *adapter = GetTestSheetAdapter();
  if (adapter == NULL)
    return;

  // keep this upt to date with any possible configuration changes
  freeDefaultCell(0);
  freeDefaultCell(1);
  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  // since this is a complete rebuild, dump the cache and the wrapper map
  FlushCache();

  // makes the cachetable contents and the test wrapper map contents
  makeAll();
  adapter->applySpanning();

  ApplyColumnWidths();

  sheet->EndBatch(redrawTable);
  if (redrawTable)
    sheet->Refresh();
}

void TestSheetTable::ReloadTest()
{
  UpdateSettings();
  Rebuild();
}

void TestSheetTable::FlushCache()
{
  CacheTableWx *cacheTable = GetCacheTablePtr();
  if (cacheTable)
  {
    cacheTable->Zap();
  }
}

void TestSheetTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// So, we have to save the temp string in our formula buffer as we don't
// send it to the object until there is an actual enter
void TestSheetTable::SetString(const wxSheetCoords &coords, const wxString &buffer)
{
  m_formula_string = buffer;
  SetEditMode(coords);
}

// if this isn't the edit coordinates, then we want the cached data.
// if we're in the cell under edit, then we want the saved formula string
wxString TestSheetTable::GetString(const wxSheetCoords &coords)
{
  if (m_formula_string.IsEmpty() || !IsEditMode(coords))
  {
    TestSheetAdapter *adapter = GetTestSheetAdapter();
    CacheTableWx *cacheTable = GetCacheTablePtr();
    wxSheet *sheet = GetView();
    wxString buffer = wxEmptyString;

    if (cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
        if (cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return (buffer);
  }
  return (m_formula_string);
}

wxString TestSheetTable::GetValue(const wxSheetCoords &coords)
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  wxSheet *sheet = GetView();

  // for the cell that is in edit mode, get the command line string
  if (IsEditMode(coords))
    return (GetString(coords));

  // MEM 2009-03-17 Fixed the logic here
  if (cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    {
      CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
      if (cell)
      {
        ev_ExprDisplayMode mode = getDisplayMode();
        if (InCopyMode())
        {
          mode = ev_ShowExpr; // override this
        }
        if (mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
        {
          ExprCacheCellWx *exprCell = (ExprCacheCellWx *)cell;
          if (exprCell->FetchCellExprFund() == EXPR_ENUM)
          {
            return (wxString::Format(wxT("%s"), exprCell ? exprCell->FetchCellValueString() : ""));
          }
        }
        return (wxString::Format(wxT("%s"), cell ? cell->FetchCellString((ev_ExprDisplayMode)mode) : ""));
      }
    }
  }
  return ("");
}

bool TestSheetTable::DoAllBlocksWarning(const wxSheetBlock &selection, int side_effect)
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  if (adapter && cacheTable && frame)
  {
    bool auto_make_local_check = frame->GetSettings()->GetBool("/TestEditor/MakeLocalAsk");
    if (auto_make_local_check != false) // we should do the dialog box
    {
      return false;
    }

    for (int sel_row = selection.GetTop(); sel_row <= selection.GetBottom(); sel_row++)
    {
      for (int sel_col = selection.GetLeft(); sel_col <= selection.GetRight(); sel_col++)
      {
        wxSheetCoords coords(sel_row, sel_col);
        int cache_row = 0, cache_col = 0;
        if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
        {
          CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
          if (cell && cell->GetSpare1() & side_effect)
          {
            wxString message = wxT("");
            if (IsAExec(coords) || IsATitle(coords))
                message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");
            else if (HasA(cell, TestSheetTable::ARRAY_OF_GROUP))
                message = wxT("This will make ALL of this Array-of group local. Ok to continue?");
            else if (HasA(cell, TestSheetTable::DEVICE_SETUP_CELL))
                message = wxT("This will make the DeviceSetup local to the test block. Ok to continue?");
            else if (HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL))
                message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");
            else
                message = wxT("This will make ALL of this Array-of group local. Ok to continue?");

            int answer = LtxDontAskDialog(frame, wxT("Warning"), message, wxT("/TestEditor/MakeLocalAsk"));
            if (answer != wxID_OK)
                return true; // don't do it
          }
        }
      }
    }
  }
  return false; // all other cases ok
}

bool TestSheetTable::WarnOutputExpr(UTL_UTest * uTest, const wxSheetCoords& coords)
{
    TestSheetAdapter * adapter = GetTestSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

    if(frame && adapter && cacheTable && wxSheet::IsGridCell(coords))
    {
        int cache_row = 0;
        int cache_col = 0;
        if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
        {
            CacheCellWx * cacheCell = cacheTable->GetCell(cache_row, cache_col);

            int block = cacheCell->GetBlockId();
            int row = EXTRACT_ROW(cacheCell);
            int col = EXTRACT_COL(cacheCell);

            UTL_ToolCellData cell = uTest->GetCellData(block, row, col);
            UTL_ToolCellInfo::CellAttributes cellAttr = cell.GetCellAttributes();
            if (cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE)
            {
                const std::string msg = "Warning: Modifying an output expression of the test could mask test results which can cause test escapes. Are you sure?";
                wxMessageDialog dialog(frame, msg.c_str(), "Warning", wxYES_NO | wxNO_DEFAULT | wxICON_QUESTION);

                int returnCode = dialog.ShowModal();
                if (returnCode == wxID_NO)
                    return false;
            }
        }
    }
    return true; // all other cases ok
}

bool TestSheetTable::DoAllBlocksWarning(const wxSheetCoords &coords, int side_effect)
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  if (adapter && cacheTable && wxSheet::IsGridCell(coords) && frame)
  {
    bool auto_make_local_check = frame->GetSettings()->GetBool("/TestEditor/MakeLocalAsk");
    if (auto_make_local_check != false) // we should do the dialog box
    {
      return false;
    }

    int cache_row = 0, cache_col = 0;
    if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    {
      CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
      if (cell && cell->GetSpare1() & side_effect)
      {
        wxString message = wxT("");
        if (IsAExec(coords) || IsATitle(coords))
            message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");
        else if (HasA(cell, TestSheetTable::ARRAY_OF_GROUP))
            message = wxT("This will make ALL of this Array-of group local. Ok to continue?");
        else if (HasA(cell, TestSheetTable::DEVICE_SETUP_CELL))
            message = wxT("This will make the DeviceSetup local to the test block. Ok to continue?");
        else if (HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL))
            message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");
        else
            message = wxT("This will make ALL of this Array-of group local. Ok to continue?");

        int answer = LtxDontAskDialog(frame, wxT("Warning"), message, wxT("/TestEditor/MakeLocalAsk"));
        if (answer != wxID_OK)
            return true; // don't do it
      }
    }
  }
  return false; // all other cases ok
}

bool TestSheetTable::IsAExec(const wxSheetCoords &coords)
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();

  int cache_row = 0, cache_col = 0;
  if (coords.GetCol() != BLOCK_METHOD_CELL || cacheTable == NULL || adapter == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell == NULL)
  {
    return false;
  }

  return (cell->FetchCellCacheType() == WX_OBJECT_CELL && HasA(cell, TestSheetTable::BLOCK_VALUE_ROW));
}
bool TestSheetTable::IsAArrayOf(const wxSheetCoords &coords)
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();

  int cache_row = 0, cache_col = 0;
  if (coords.GetCol() != BLOCK_METHOD_CELL || cacheTable == NULL || adapter == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell == NULL)
  {
    return false;
  }

  return (HasA(cell, TestSheetTable::ARRAY_OF_GROUP));
}

bool TestSheetTable::IsATitle(const wxSheetCoords &coords)
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();

  int cache_row = 0, cache_col = 0;
  if (coords.GetCol() != BLOCK_TITLE_CELL || cacheTable == NULL || adapter == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell == NULL)
  {
    return false;
  }

  return (cell->FetchCellCacheType() == WX_META_CELL && HasA(cell, TestSheetTable::BLOCK_VALUE_ROW));
}

void TestSheetTable::SetValue(const wxSheetCoords &coords, const wxString &mystr)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  breakPointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
  bool standardChecks = (!tryShmLock || !UnisonCanExecGhost() || UnisonCompileInProcess());

  bool firstCheck = (standardChecks && !breakPointHelper->isStopped);
  std::string errMessage = "";
  if (firstCheck)
    errMessage = "Cannot change values in the test object while the system is busy.";
  else
  {
    TestDocument *tdoc = GetTestDocument();
    TestSheetAdapter *adapter = GetTestSheetAdapter();
    CacheTableWx *cacheTable = GetCacheTablePtr();
    if (!adapter || !cacheTable || !tdoc)
        return;
    PrivacyWrapper<UTL_UTest> uTest = (tdoc ? tdoc->GetUTest_no_sem() : nullptr);
    if (!uTest)
        return;

    int cache_row = 0, cache_col = 0;
    if (!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
        return;
    CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);

    int blockIndex = cell->GetBlockId();
    int row = EXTRACT_ROW(cell);
    int column = EXTRACT_COL(cell);
        
    UUT_Block* block = uTest->GetBlock(blockIndex);
    if (!block)
        return;

    if (breakPointHelper->isStopped && !block->GetIsSureTest())
        errMessage = "Cannot change values of non-SureTest methods while stopped at a breakpoint.";
    else if (breakPointHelper->isStopped && breakPointHelper->blockNumber != block->GetBlockNumber())
        errMessage = "Cannot change values of a different SureTest Test Block while at a breakpoint.";
    else
    {
        int currentSectionIndex = block->GetCurrentSection(row, column);
        bool isBpInCurrentSection = (currentSectionIndex != -1 ? (static_cast<UUT_Block::Section>(currentSectionIndex) == breakPointHelper->section) : false);
        bool sureTestDeviceSetupCheck = (standardChecks && breakPointHelper->isStopped && isBpInCurrentSection && HasA(cell, TestSheetTable::DEVICE_SETUP_CELL));
        bool lastRowStopCheck = (
            standardChecks
            && breakPointHelper->isStopped
            && HasA(cell, TestSheetTable::FAKE_LAST_ROW)
            && (HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL) || HasA(cell, TestSheetTable::ARRAY_OF_GROUP))
        );
        if (sureTestDeviceSetupCheck)
            errMessage = "Cannot change values in the Device Setup section while stopped at the current Device Setup breakpoint section.";
        else if (lastRowStopCheck)
            errMessage = "Cannot modify empty last rows while stopped at a breakpoint.";
    }
  }

  if (!errMessage.empty())
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        frame->UnisonStatusText(wxT(errMessage.c_str()));

    wxLogMessage(wxT(errMessage.c_str()));
    return;
  }

  if (!DoAllBlocksWarning(coords, TestSheetTable::HAS_SIDE_EFFECTS))
  {
    if (wxSheet::IsGridCell(coords))
    {
      TestWindow *parent = GetTestWindow(); // get its parent (x2)
      if (parent)
      {
        TestEditorView *view = (TestEditorView *)parent->GetView(); // get view from parent
        if (view)
        {
          TestDocument *tdoc = (TestDocument *)view->GetDocument();
          if (tdoc && tdoc->GetCommandProcessor())
          {
            auto uTest = tdoc->GetUTest_no_sem();
            if (uTest && WarnOutputExpr(static_cast<UTL_UTest*>(uTest->GetFullyVisibleBasePtr()), coords))
                tdoc->GetCommandProcessor()->Submit( new sheetEnterCommand( tdoc, coords, mystr ) );
          }
        }
      }
    }
    SetString(coords, mystr);
    UnisonSheet *sheet = (UnisonSheet *)GetView();
    if (sheet)
      sheet->DoSelectionChanged(sheet->GetGridCursorCell()); // this will update the formula bar
  }
  breakPointHelper.reset();
}

// Set value for a block of cells, takes an array of strings
void TestSheetTable::SetValue(const wxSheetBlock &coords, const wxArrayString &mystr)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  breakPointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
  bool standardChecks = (!tryShmLock || !UnisonCanExecGhost() || UnisonCompileInProcess());

  bool firstCheck = (standardChecks && !breakPointHelper->isStopped);
  std::string errMessage = "";
  if (firstCheck)
    errMessage = "Cannot change multiple values in the test object while the system is busy.";
  else
  {
    TestDocument *tdoc = GetTestDocument();
    TestSheetAdapter *adapter = GetTestSheetAdapter();
    CacheTableWx *cacheTable = GetCacheTablePtr();
    if (!adapter || !cacheTable || !tdoc)
        return;
    PrivacyWrapper<UTL_UTest> uTest = (tdoc ? tdoc->GetUTest_no_sem() : nullptr);
    if (!uTest)
        return;

    bool containsFakeRow = false;
    bool containsDeviceSetupCell = false;
    bool containsChangeInCurrentSection = false;
    bool containsNonSureTestExec = false;
    bool isDifferentBlock = false;
    for (int sel_row = coords.GetTop(); sel_row <= coords.GetBottom(); sel_row++)
    {
        for (int sel_col = coords.GetLeft(); sel_col <= coords.GetRight(); sel_col++)
        {
            wxSheetCoords coords(sel_row, sel_col);
            int cache_row = 0, cache_col = 0;
            if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
            {
                CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);

                int blockIndex = cell->GetBlockId();
                int row = EXTRACT_ROW(cell);
                int column = EXTRACT_COL(cell);
                    
                UUT_Block* block = uTest->GetBlock(blockIndex);
                if (!block)
                    return;

                if (breakPointHelper->isStopped)
                {
                    if (!block->GetIsSureTest())
                    {
                        containsNonSureTestExec = true;
                        break;
                    }
                    if (breakPointHelper->blockNumber != block->GetBlockNumber())
                    {
                        isDifferentBlock = true;
                        break;
                    }
                }

                if (HasA(cell, TestSheetTable::FAKE_LAST_ROW) && (HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL) || HasA(cell, TestSheetTable::ARRAY_OF_GROUP)))
                    containsFakeRow = true;
                if (HasA(cell, TestSheetTable::DEVICE_SETUP_CELL))
                    containsDeviceSetupCell = true;
                int currentSectionIndex = block->GetCurrentSection(row, column);
                if (currentSectionIndex != -1 && static_cast<UUT_Block::Section>(currentSectionIndex) == breakPointHelper->section)
                    containsChangeInCurrentSection = true;
            }
        }
    }

    if (isDifferentBlock)
        errMessage = "Cannot change values of a different SureTest Test Block while at a breakpoint.";
    else
    {
        bool sureTestDeviceSetupCheck = (standardChecks && breakPointHelper->isStopped && containsChangeInCurrentSection && containsDeviceSetupCell);
        bool lastRowStopCheck (standardChecks && breakPointHelper->isStopped && containsFakeRow);
        if (containsNonSureTestExec)
            errMessage = "Cannot change values of non-SureTest methods while stopped at a breakpoint.";
        if (sureTestDeviceSetupCheck)
            errMessage = "Cannot change values in the Device Setup section while stopped at a Device Setup breakpoint.";
        else if (lastRowStopCheck)
            errMessage = "Cannot modify empty last rows while stopped at a breakpoint.";
    }
  }

  if (!errMessage.empty())
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        frame->UnisonStatusText(wxT(errMessage.c_str()));

    wxLogMessage(wxT(errMessage.c_str()));
    return;
  }

  TestWindow *parent = GetTestWindow(); // get its parent (x2)

  if (parent && !DoAllBlocksWarning(coords, TestSheetTable::HAS_SIDE_EFFECTS))
  {
    TestEditorView *view = (TestEditorView *)parent->GetView(); // get view from parent
    if (view)
    {
      TestDocument *tdoc = (TestDocument *)view->GetDocument();
      if (tdoc && tdoc->GetCommandProcessor() && tdoc->GetUTest_no_sem())
      {
        tdoc->GetCommandProcessor()->Submit(new sheetEnterCommand(tdoc, coords, mystr));
      }
    }
  }
  ResetString();
  UnisonSheet *sheet = (UnisonSheet *)GetView();
  if (sheet)
    sheet->DoSelectionChanged(sheet->GetGridCursorCell()); // this will update the formula bar
  breakPointHelper.reset();
}

wxSheetCellAttr TestSheetTable::GetAttr(const wxSheetCoords &coords, wxSheetAttr_Type kind)
{
  TestSheetAdapter *adapter = GetTestSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode mode = getDisplayMode();

  if (cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx *cell = NULL;

    if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    {
      cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if (cell) // since we're not locking the tool out any more,
        // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if (techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));

        // if the style type is a combobox, add in the string set here
        if (cell->FetchCellStyle() == WX_STY_COMBO_BOX)
        {
          // do nothing ...
          wxSheetCellEditor choiceed = attr.GetEditor(GetView(), coords);
          if (choiceed.Ok())
            choiceed.SetParameters("");
        }
        return (attr);
      }
    }
    else
    {
      CacheCellWx *defaultCell = getDefaultCell(false); // again, is this needed? !UnisonCanAccessSharedMemory());
      if (defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));
        return (attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));
  return (attr);
}

int TestSheetTable::getMarkerEdges(UTL_ToolCellInfo::CellAttributes cellAttr)
{
  int marker_flags = 0;
  if (cellAttr & UTL_ToolCellInfo::HAS_BOTTOM_EDGE)
  {
    marker_flags |= WX_MK2_BOTBAR;
  }
  if (cellAttr & UTL_ToolCellInfo::HAS_TOP_EDGE)
  {
    marker_flags |= WX_MK2_TOPBAR;
  }
  if (cellAttr & UTL_ToolCellInfo::HAS_LEFT_EDGE)
  {
    marker_flags |= WX_MK2_LCHBAR;
  }
  if (cellAttr & UTL_ToolCellInfo::HAS_RIGHT_EDGE)
  {
    marker_flags |= WX_MK2_RCHBAR;
  }
  return (marker_flags);
}

TestDocument *TestSheetTable::GetTestDocument()
{
  BaseTestDocument *doc = GetDocument();
  if (doc && doc->IsKindOf(CLASSINFO(TestDocument)))
  {
    return (TestDocument *)doc;
  }
  return NULL;
}

/// The UTL_ToolCellInfo::CellAttribute have grown beyond their original size. Am decoupling the
/// two enum sets so that the tool and object both have the freedom to do what they need
unsigned int TestSheetTable::UTLCellAttrToTest(UTL_ToolCellInfo::CellAttributes cellAttr)
{
  unsigned int testCellAttr = TestSheetTable::NO_ATTRIBUTES;

  testCellAttr |= (cellAttr & UTL_ToolCellInfo::INPUT_VALUE) ? TestSheetTable::INPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE) ? TestSheetTable::OUTPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::PARAM_GROUP_LABEL) ? TestSheetTable::PARAM_GROUP_LABEL : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::DEVICE_SETUP_CELL) ? TestSheetTable::DEVICE_SETUP_CELL : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::RESULT_PROCESSING_CELL) ? TestSheetTable::RESULT_PROCESSING_CELL : testCellAttr;
  return (testCellAttr);
}

void TestSheetTable::SetBuilderDefaultData()
{
    blockBuilder->SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
    blockBuilder->SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));
    blockBuilder->SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN));

    // Set the default settings for the cell. If we actually find something later,
    // we'll override these w/ appropriate values.
    blockBuilder->SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
    blockBuilder->SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
}

void TestSheetTable::SetBuilderBreakpointState(EVO_FlowNode* flowNode, CellHelperBuildStruct &buildStruct)
{
    // because we ned a flownode to determine the state, we can't just use the
    // display cell string
    if (flowNode)
    {
        const char *breakpoingState = buildStruct.uutBlock->GetBreakpointState();
        blockBuilder->SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(breakpoingState)));
        blockBuilder->SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(breakpoingState)));
        buildStruct.isBreakpointCell = true;
    }

    buildStruct.bitmap = breakpoint_unset;
    buildStruct.testCellAttribute |= TestSheetTable::BREAKPOINT_CELL;
}


void TestSheetTable::SetBuilderLabel(CellHelperBuildStruct &buildStruct)
{
    if (buildStruct.cellAttr & UTL_ToolCellInfo::PARAM_GROUP_LABEL || buildStruct.objRow != 0)
    {
        int style_flags = WX_READ_ONLY;
        if (!buildStruct.uutBlock->GetIsSureTest())
        {
            // If not a SureTest, maintain original functionality
            // alternate the shades of parameter label backgrounds
            int which = buildStruct.groupIndex % 2;
            blockBuilder->SetAttribute(ATTR_BG_COLOR,
                                new ColorAData((which != 0) ? EX_PARAMETER_LIGHT_COLOR : EX_PARAMETER_DARK_COLOR));
        }
        else
        {
            // else, default to the Parameter light colors
            blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_PARAMETER_LIGHT_COLOR));
        }

        buildStruct.testCellAttribute |= TestSheetTable::PARAM_HEADING_ROW; // don't bother to add the array of group

        if (buildStruct.cellAttr & UTL_ToolCellInfo::ARRAY_OF_ELEMENT)
        {
            int marker_flags = getMarkerEdges(buildStruct.cellAttr);
            style_flags |= WX_MARKER_2;
            blockBuilder->SetAttribute(ATTR_MARKER2_DRAW, new IntAData(marker_flags));
            blockBuilder->SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_ARRAY_OF_COLOR));
        }
        blockBuilder->SetAttribute(ATTR_STYLE_FLAGS, new IntAData(style_flags));
    }
    else if (buildStruct.objRow == 0)
    {
        int style_flags = 0;
        if (buildStruct.uutBlock->GetNumCellRows() == 1)
        {
            // if this is the last block heading, then mark it as fake. The
            // context menu will want to know this to shut off capability
            buildStruct.testCellAttribute |= TestSheetTable::FAKE_LAST_ROW;
        }

        else if (buildStruct.uutBlock->WrappingIsOn() && buildStruct.objCol == 0)
        {
            buildStruct.testCellAttribute |= TestSheetTable::BLOCK_WRAPPED;
            style_flags = WX_MARKER_1;
            blockBuilder->SetAttribute(ATTR_MARKER_1_COLOR, new ColorAData(EX_WRAP_COLOR));
            blockBuilder->SetAttribute(ATTR_MARKER_CORNER, new IntAData(WX_MK1_TOPLEFT));
        }
        buildStruct.testCellAttribute |= TestSheetTable::BLOCK_HEADING_ROW;
        blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));
        blockBuilder->SetAttribute(ATTR_STYLE_FLAGS, new IntAData(style_flags | WX_MARKER_2 | WX_READ_ONLY));

        blockBuilder->SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_MK2_TOPBAR));
        blockBuilder->SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_BLACK));
    }
}


void TestSheetTable::SetBuilderString(CellHelperBuildStruct &buildStruct, UTL_ToolCellData& utlCellData)
{
    buildStruct.testCellAttribute |= TestSheetTable::VALUE_STRING;
    if (buildStruct.objRow == 1)
        buildStruct.testCellAttribute |= TestSheetTable::BLOCK_VALUE_ROW;
    else
        buildStruct.testCellAttribute |= TestSheetTable::PARAM_VALUE_ROW;

    if (buildStruct.objCol == 0)
    {
        blockBuilder->SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
        if (buildStruct.uutBlock && buildStruct.uutBlock->GetDerivedPrivacy() == stgcore::Privacy::Private)
            buildStruct.bitmap = buildStruct.uutBlock->IsOpen() ? sheet_tree_private_open : sheet_tree_private_close;
        else
            buildStruct.bitmap = buildStruct.uutBlock->IsOpen() ? sheet_tree_open : sheet_tree_close;

        // color the title as being inherited
        if (buildStruct.cellAttr & UTL_ToolCellInfo::IS_INHERITED)
            buildStruct.isInherited = true;
    }

    if (buildStruct.cellAttr & UTL_ToolCellInfo::ARRAY_OF_ELEMENT)
    {
        int style_flags = 0;
        blockBuilder->GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
        int marker_flags = getMarkerEdges(buildStruct.cellAttr);
        buildStruct.testCellAttribute |= TestSheetTable::ARRAY_OF_GROUP;

        if (marker_flags & WX_MK2_BOTBAR)
            buildStruct.testCellAttribute |= TestSheetTable::FAKE_LAST_ROW;

        // color the tag as being inherited
        if (buildStruct.cellAttr & UTL_ToolCellInfo::IS_INHERITED)
            buildStruct.isInherited = true;

        blockBuilder->SetAttribute(ATTR_STYLE_FLAGS, new IntAData(style_flags | WX_MARKER_2));
        blockBuilder->SetAttribute(ATTR_MARKER2_DRAW, new IntAData(marker_flags));
        blockBuilder->SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_ARRAY_OF_COLOR));
    }

    // color the tag as being inherited
    if (buildStruct.cellAttr & UTL_ToolCellInfo::DEVICE_SETUP_CELL && utlCellData.HasMakeLocalSideEffects())
    {
        buildStruct.testCellAttribute |= TestSheetTable::CELL_HAS_SIDE_EFFECTS;
        buildStruct.isInherited = true;
    }

    if (buildStruct.cellAttr & UTL_ToolCellInfo::RESULT_PROCESSING_CELL && buildStruct.cellAttr & UTL_ToolCellInfo::IS_INHERITED)
        buildStruct.isInherited = true;

    // For UNO_DeviceSetup tasks that contain a recursive UNO_DeviceSetup
    if(buildStruct.cellAttr & UTL_ToolCellInfo::COLLAPSIBLE)
    {
        if(buildStruct.objCol == 1 && buildStruct.cellAttr & UTL_ToolCellInfo::DEVICE_SETUP_CELL)
        {
            blockBuilder->SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
            buildStruct.bitmap = buildStruct.uutBlock->IsDeviceSetupExpanded(buildStruct.objRow, buildStruct.objCol) ? sheet_tree_open : sheet_tree_close;
        }

        buildStruct.testCellAttribute |= TestSheetTable::COLLAPSIBLE;
    }


    if (buildStruct.cellAttr & UTL_ToolCellInfo::SURE_TEST_BREAKPOINT) // Breakpoint is available
    {
        buildStruct.testCellAttribute |= TestSheetTable::SURE_TEST_BREAKPOINT;
        GetSureTestBreakpoint(buildStruct);
    }
}

void TestSheetTable::GetSureTestBreakpoint(CellHelperBuildStruct& buildStruct)
{
    int         currentBlockNumber     = buildStruct.uutBlock->GetBlockNumber();
    int         currentSection         = buildStruct.uutBlock->GetCurrentSection(buildStruct.objRow, buildStruct.objCol);
    std::string currentTestGroupName   = GetTest()->GetDisplayName();
    int         breakpointSectionIndex = -1;

    if (currentSection == -1)
    {
        buildStruct.bitmap = nullptr; // Shouldn't happen but just in case
        return;
    }

    UUT_Block::Section currentSectionEnum = static_cast<UUT_Block::Section>(currentSection);

    {
        if (buildStruct.cellAttr & UTL_ToolCellInfo::DEVICE_SETUP_CELL)
            breakpointSectionIndex = buildStruct.uutBlock->GetDeviceSetupBreakPointBlockIndex(buildStruct.objRow, buildStruct.objCol);
        else
            breakpointSectionIndex = buildStruct.uutBlock->GetCurrentSectionIndex(buildStruct.objRow, buildStruct.objCol);
        if (breakpointSectionIndex == -1)
        {
            buildStruct.bitmap = nullptr; // Shouldn't happen but just in case
            return;
        }
    }

        bool isStoppedAtCurrentCell = false;
        if (
            breakPointHelper->isStopped
            && currentTestGroupName == breakPointHelper->testGroupName
            && currentBlockNumber == breakPointHelper->blockNumber
            && currentSectionEnum == breakPointHelper->section
            && breakpointSectionIndex == breakPointHelper->index)
        {
            // If we hit a breakpoint, then cache the location and make visible after
            // all the cells have been built
            breakPointHelper->stoppedCellLocation = std::pair<int, int>(buildStruct.objRow, buildStruct.objCol);
            isStoppedAtCurrentCell                = true;
        }

        auto bpState = buildStruct.uutBlock->GetBreakpointDisplayState(currentSectionEnum, breakpointSectionIndex);
        switch (bpState)
        {
        case UUT_Block::BreakpointState::Off:
            if (isStoppedAtCurrentCell)
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_disabled_active;
            else
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_disabled;
            break;
        case UUT_Block::BreakpointState::On:
            if (isStoppedAtCurrentCell)
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_enabled_active;
            else
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_enabled;
            break;
        case UUT_Block::BreakpointState::OnDisabled:
            if (isStoppedAtCurrentCell)
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_set_disabled_active;
            else
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_set_disabled;
            break;
        case UUT_Block::BreakpointState::FailOnly:
            if (isStoppedAtCurrentCell)
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_fail_only_active;
            else
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_fail_only;
            break;
        case UUT_Block::BreakpointState::FailOnlyDisabled:
            if (isStoppedAtCurrentCell)
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_set_disabled_active;
            else
                buildStruct.bitmap = SureTestBreakpoints::suretest_bp_set_disabled;
            break;
        default:
            buildStruct.bitmap = nullptr;
            break;
        }
}

void TestSheetTable::SetBuilderExpression(CellHelperBuildStruct &buildStruct, UTL_ToolCellData& utlCellData)
{
    blockBuilder->SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
    blockBuilder->SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));
    blockBuilder->SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
    blockBuilder->SetAttribute(ATTR_EXPR_ATTR, new IntAData(buildStruct.cellAttr));

    if (buildStruct.objRow == 1)
        buildStruct.testCellAttribute |= TestSheetTable::BLOCK_VALUE_ROW;
    else
        buildStruct.testCellAttribute |= TestSheetTable::PARAM_VALUE_ROW;

    int style_flags = 0;
    Expr *ee = utlCellData.GetExpr(); // expression won't always be there (like last row of arrays)
    // if the expression is filled in get exprType of the expression, else
    // get it from the field's exprType
    const ExprType &etype = (ee) ? ee->GetExprType() : utlCellData.GetExprType();
    blockBuilder->FishExpr(ee, etype, getDisplayMode(), getSiteNumber());
    int fund_type = -1;
    blockBuilder->GetIntAttribute(ATTR_EXPR_FUND, &fund_type);
    blockBuilder->GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);

    if (ee)
        buildStruct.isInherited = !(ee->IsValueLocal());

    // For Device Setup Cells, let's override what the expression contains just in case
    if (buildStruct.cellAttr & UTL_ToolCellInfo::DEVICE_SETUP_CELL && utlCellData.HasMakeLocalSideEffects())
    {
        buildStruct.testCellAttribute |= TestSheetTable::CELL_HAS_SIDE_EFFECTS;
        buildStruct.isInherited = true;
    }

    // now that we know the fundamental type, let's figure out if we need
    // an EXPR_STRING
    if (fund_type == EXPR_STRING)
    {
        ExprFinderMetaObject *metaObject = utlCellData.GetExprFinders();
        if (metaObject)
        {
            const IntArray &menuArray = metaObject->GetMenuIndices();
            for (int ii = 0; ii < menuArray.GetSize(); ii++)
            {
                int menu_offset = menuArray[ii];
                int menu_index = 0x1 << menu_offset;

                buildStruct.menuIndices |= menu_index;
            }
        }
    }

    // save this now in case we over write it with the pretty enum
    const char *orig_string = NULL;
    wxString valueString = wxEmptyString;
    if (blockBuilder->GetStringAttribute(ATTR_VALUE_STRING, &orig_string))
        valueString = orig_string;

    if (fund_type == EXPR_OBJECT_REF || fund_type == EXPR_ANY_OBJECT_REF)
    {
        ev_type obj_type = etype.GetObjectGroupType();

        // check if there is something there first.If there is, then
        // figure it out so we can put the icon. This will override the
        // group
        BaseSymbol *what = NULL;
        if (ee)
        {
            if (ee->GetNumFixedTypes() > 1 && valueString.IsEmpty())
                obj_type = EV_NOTHING;
            else
            {
                BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
                what = bs.dref();
                if (what)
                    obj_type = ewObjectType(what);
            }
        }
        else if (obj_type != EV_LIMIT_STRUCT)
        {
            // To maintain legacy functionality and to also update for new development with respect to TESTIP,
            // set object type to EV_NOTHING if obj_type is NOT EV_LIMIT_STRUCT
            obj_type = EV_NOTHING;
        }

        blockBuilder->SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));
        if (what)
        {
            // LimitStructs are odd-balls and you can't get the privacy
            // from the expression basesymbol
            if (obj_type == EV_LIMIT_STRUCT)
            {
                UTL_LimitStruct * ls = UTL_LimitTable::GetLimitStruct(what);
                buildStruct.bitmap = LTXGetObjectBitmapData(obj_type, ls->GetDerivedPrivacy());
            }
            else
                buildStruct.bitmap = LTXGetObjectBitmapData(obj_type, what->GetDerivedPrivacy());
        }
        else
            buildStruct.bitmap = LTXGetObjectBitmapData(obj_type);
    }
    else
        buildStruct.bitmap = LTXGetExprBitmapData((ExprFundementalType)fund_type);

    if (ee && fund_type == EXPR_ENUM)
    {
        // For expr which are EXPR_ENUM, returns a string containing only the value
        // portion of the enum, e.g. if the enum value is tm_rslt:PASS, returns "PASS"
        // For a multi-site display, pass in ev_AllSites.
        // If expr is not an EXPR_ENUM, return NULL.
        const char *prettyValue = ee->GetEnumValueOnly(getSiteNumber());
        blockBuilder->SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(prettyValue)));
    }

    // Arrays require some special handling
    if (buildStruct.cellAttr & UTL_ToolCellInfo::ARRAY_OF_ELEMENT)
    {
        if (buildStruct.uutBlock && !buildStruct.uutBlock->IsArrayOfArgLocal(buildStruct.objRow, buildStruct.objCol))
            buildStruct.testCellAttribute |= TestSheetTable::CELL_HAS_SIDE_EFFECTS;

        buildStruct.testCellAttribute |= TestSheetTable::ARRAY_OF_GROUP;
        // last row has no expression and is there for input purposes only
        int marker_flags = getMarkerEdges(buildStruct.cellAttr);
        if (marker_flags & WX_MK2_BOTBAR)
            buildStruct.testCellAttribute |= TestSheetTable::FAKE_LAST_ROW;
        // draw a box around the array
        blockBuilder->SetAttribute(ATTR_STYLE_FLAGS, new IntAData(style_flags | WX_MARKER_2));
        blockBuilder->SetAttribute(ATTR_MARKER2_DRAW, new IntAData(marker_flags));
        blockBuilder->SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_ARRAY_OF_COLOR));
    }

    // we'll have to go find the colors
    const char *cmd_string = NULL;
    const char *display_string = NULL;

    // should have been filled in by fish
    blockBuilder->GetStringAttribute(ATTR_CMD_STRING, &cmd_string);
    if (cmd_string || !valueString.IsEmpty())
    {
        // compare the display string and the expression string to the fully qualifed
        // results strings:
        int color = resultToColor(valueString.c_str(), cmd_string);
        if (color)
            blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(color));
    }

    // override the color if these in or out parameters and are not in context
    if (buildStruct.cellAttr & UTL_ToolCellInfo::INPUT_VALUE && buildStruct.inOutOfContext)
        blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_IN_OUT_OF_CONTEXT_COLOR));
    if (buildStruct.cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE && buildStruct.outOutOfContext)
        blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_OUT_OUT_OF_CONTEXT_COLOR));
}

void TestSheetTable::SetBuilderObject(CellHelperBuildStruct &buildStruct, UTL_ToolCellData& utlCellData)
{
    blockBuilder->SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER));
    blockBuilder->SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL));

    // color the tag as being inherited
    if (buildStruct.cellAttr & UTL_ToolCellInfo::IS_INHERITED)
        buildStruct.isInherited = true;

    if (buildStruct.cellAttr & UTL_ToolCellInfo::RESULT_PROCESSING_CELL && utlCellData.HasMakeLocalSideEffects())
    {
        buildStruct.testCellAttribute |= TestSheetTable::CELL_HAS_SIDE_EFFECTS;
        buildStruct.isInherited = true;
    }

    if (buildStruct.objRow == 1)
        buildStruct.testCellAttribute |= TestSheetTable::BLOCK_VALUE_ROW;
    else
        buildStruct.testCellAttribute |= TestSheetTable::PARAM_VALUE_ROW;

    blockBuilder->SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
    ev_type obj_type = utlCellData.GetObjectType();
    const BaseSymbol *bs = utlCellData.GetObject();
    blockBuilder->SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL));
    blockBuilder->SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));

    if (bs)
        buildStruct.bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
    else
        buildStruct.bitmap = LTXGetObjectBitmapData(obj_type);
}

int TestSheetTable::SetBuilderGenericData(CellHelperBuildStruct &buildStruct, UTL_ToolCellData& utlCellData)
{
    int rval = 0;
    if (buildStruct.isInherited)
        blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INHERITED_COLOR));
    else if (buildStruct.cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE)
    {
        if (buildStruct.objRow == 0 || buildStruct.testCellAttribute & TestSheetTable::PARAM_HEADING_ROW)
            blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_OUTPUT_ARG_TEXT_COLOR));
        else
        {
            Expr * ee = utlCellData.GetExpr();
            const std::string exprString = (ee ? ee->DisplayCell(ev_ShowExpr) : "");
            if (exprString.find("#") != std::string::npos)
                blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_OUTPUT_ARG_TEXT_COLOR));
            else
                blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_BLACK));
        }
    }

    if (buildStruct.cellAttr & UTL_ToolCellInfo::NOT_EDITABLE)
    {
        buildStruct.testCellAttribute |= TestSheetTable::NOT_EDITABLE;
        blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
    }

    if (buildStruct.cellAttr & UTL_ToolCellInfo::PARAM_CHECK_FAILED)
        // Set background colour of the cell with invalid value to EX_RESULT_PARAM_FAIL_COLOR
        blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_RESULT_PARAM_FAIL_COLOR));

    // If cache cell is not an expression cell, fetch the display string
    if (!buildStruct.isExpression && buildStruct.isBreakpointCell == false)
    {
        // then we need to fill it create the cell contents based on this spec.
        const char *dstr = utlCellData.GetDisplayString();
        blockBuilder->SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));

        dstr = utlCellData.GetDisplayString(ev_ShowValue);
        blockBuilder->SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
    }
    else if(buildStruct.isExpression && buildStruct.uutBlock->GetIsSureTest())
    {
        Expr * ee = utlCellData.GetExpr();
        if (ee)
        {
            bool outputRefCheck = false;
            {
                auto fundRefCheck = ee->GetFundementalType();
                if (fundRefCheck == EXPR_ANY_OUTPUT_REF || fundRefCheck == EXPR_OUTPUT_REF)
                    blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_EXPR_OUTPUT_REF_COLOR));
                else if (ee->IsStatusFlagSet(OUTPUT_EXPR) && ee->IsStatusFlagSet(HAS_VALUE_REF))
                    blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_EXPR_OUTPUT_REF_COLOR));
            }
        }
    }

    bool isSensitive;
    if (buildStruct.objRow == 0 || (buildStruct.objRow == 1 && buildStruct.objCol <= BLOCK_ENABLE_CELL))
        isSensitive = true;
    else
    {
        isSensitive = buildStruct.uutBlock->IsEnabled(getSiteNumber());
        // Block level takes precendence for any enabled UUT_ResultsProcessing cells
        if (isSensitive && buildStruct.cellAttr & UTL_ToolCellInfo::RESULT_PROCESSING_CELL && buildStruct.cellAttr & UTL_ToolCellInfo::DISABLED)
            isSensitive = false;
    }

    if (!isSensitive)
    {
        int styleFlags = 0;

        blockBuilder->GetIntAttribute(ATTR_STYLE_FLAGS, &styleFlags);
        blockBuilder->SetAttribute(ATTR_STYLE_FLAGS, new IntAData(styleFlags | WX_READ_ONLY));

        if (!buildStruct.isInherited)
            blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));

        blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
        buildStruct.testCellAttribute |= TestSheetTable::BLOCK_DISABLED;
    }

    // If layer index is greater than 0, we want to set the text to the nested color
    if (buildStruct.testCellAttribute & TestSheetTable::DEVICE_SETUP_CELL)
    {
        int subObjectIndex = utlCellData.GetSubObjectIndex();
        if (subObjectIndex > 0)
        {
            if (buildStruct.objCol == TAG_CELL_COLUMN)
            {
                int iconOffset = 1;
                if (buildStruct.cellAttr & UTL_ToolCellInfo::COLLAPSIBLE)
                    iconOffset = 0;
                rval = (subObjectIndex + iconOffset) * 20;
            }
            blockBuilder->SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_NESTED_OBJECT_COLOR));
        }
        else if (utlCellData.GetCellType() != UTL_ToolCellInfo::NO_CELL && subObjectIndex == 0 && !(buildStruct.cellAttr & UTL_ToolCellInfo::COLLAPSIBLE) && buildStruct.objCol == TAG_CELL_COLUMN)
            rval = 20;
        if ((buildStruct.cellAttr & UTL_ToolCellInfo::REDUNDANT_DATA))
        {
            // Use "REDUNDANT_DATA" to signify that this cell is the "Fake last row" of a ResultsProcessing object data member
            buildStruct.testCellAttribute |= TestSheetTable::FAKE_LAST_ROW;
        }
    }
    else if ((buildStruct.cellAttr & UTL_ToolCellInfo::RESULT_PROCESSING_CELL) && (buildStruct.cellAttr & UTL_ToolCellInfo::REDUNDANT_DATA))
    {
        // Use "REDUNDANT_DATA" to signify that this cell is the "Fake last row" of a ResultsProcessing object data member
        buildStruct.testCellAttribute |= TestSheetTable::FAKE_LAST_ROW;
    }

    blockBuilder->SetAttribute(ATTR_SPARE_1, new IntAData(buildStruct.testCellAttribute));
    blockBuilder->SetAttribute(ATTR_SPARE_2, new IntAData(buildStruct.menuIndices));
    blockBuilder->SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(buildStruct.objRow, buildStruct.objCol)));
    blockBuilder->SetAttribute(ATTR_SPARE_4, new IntAData(buildStruct.uutBlock->GetBlockNumber()));

    return rval;
}

void TestSheetTable::SetBuilderBitMap(CacheCellWx *cell, CellHelperBuildStruct &buildStruct, int prependOffset)
{
    SheetTechCell *sheetTech = cell->GetSheetTechHandler();
    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    wxSheetCellAttr *attr = sheetTech->FetchCellAttrPointer();

    if (!sheetTech || !renderer || (!attr || !attr->HasRenderer()))
        return;

    if (buildStruct.bitmap != NULL)
    {
        renderer->set_bitmap(buildStruct.bitmap);
        if (buildStruct.bitmap == sheet_tree_private_open || buildStruct.bitmap == sheet_tree_private_close)
            renderer->set_offset(29); // extra for lock
        else
            renderer->set_offset(20);

        if (buildStruct.testCellAttribute & TestSheetTable::SURE_TEST_BREAKPOINT)
        {
            renderer->set_bitmap_offset(0);
            if (prependOffset == 0)
                renderer->set_offset(20); // Minimum of 20 pixel offset
            else
                renderer->set_offset(prependOffset);
        }
        else if (prependOffset > 0) 
            renderer->set_bitmap_offset(prependOffset);
    }
    else if (prependOffset > 0)
            renderer->set_offset(prependOffset);

    attr->SetRenderer(renderer);
    renderer->UnRef();
}


void TestSheetTable::SetBuilderMetaData(CellHelperBuildStruct &buildStruct, UTL_ToolCellData& utlCellData)
{
    if (utlCellData.HasMakeLocalSideEffects())
        buildStruct.testCellAttribute |= TestSheetTable::HAS_SIDE_EFFECTS;

    wxString tipStr = utlCellData.GetTooltipStr();
    if (!tipStr.IsEmpty())
        blockBuilder->SetAttribute(ATTR_SPARE_STRING_1, new StringAData(SHStrDup(tipStr.c_str())));

    wxString descStr = utlCellData.GetDescriptionStr();
    if (!descStr.IsEmpty())
    {
        buildStruct.testCellAttribute |= TestSheetTable::CONTAINS_DESCRIPTION;
        blockBuilder->SetAttribute(ATTR_SPARE_STRING_2, new StringAData(SHStrDup(descStr.c_str())));
    }
}


/**
 * In order to mirror the contents of the blocks' matrices this
 * function builds a single cache cell representing the object's
 * cell The cell has not yet been added to the cache table.
 *
 * @param block   the block index
 * @param obj_row the row to find the object's cell
 * @param obj_col the col to find the object's cell
 *
 * @return returns the created cell or NULL if error. Caller owns any
 *         memory created. and should call delete on it when done.
 */
CacheCellWx *TestSheetTable::makeCacheCell(UUT_Block * uutBlock, int obj_row, int obj_col, int group_index,
                                        bool inOutOfContext, bool outOutOfContext)
{
    CacheCellWx *cell = nullptr;
    TestDocument *tdoc = GetTestDocument();
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
//   if (!UnisonCanAccessSharedMemory() || tdoc == nullptr || tdoc->GetTestGroup() == nullptr || sheet == nullptr || !tryShmLock)
    if (!tryShmLock)
        return nullptr;
        
    blockBuilder = std::unique_ptr<wxSheetCellBuilder>(new wxSheetCellBuilder(GetConfigAccess()));

    // set default attributes for cell builder
    SetBuilderDefaultData();

    UTL_ToolCellData utlCellData = uutBlock->GetCellData(obj_row, obj_col);

    // create struct and consolidate the params that are inputted
    CellHelperBuildStruct buildStruct = CellHelperBuildStruct(uutBlock, obj_row, obj_col, group_index, inOutOfContext, outOutOfContext);
    buildStruct.cellAttr = utlCellData.GetCellAttributes();

    // start filling up the test cell attribute
    buildStruct.testCellAttribute = UTLCellAttrToTest(buildStruct.cellAttr);

    SetBuilderMetaData(buildStruct, utlCellData);

    switch (utlCellData.GetCellType())
    {
        case UTL_ToolCellInfo::NO_CELL:
            blockBuilder->SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
            blockBuilder->SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
            buildStruct.testCellAttribute |= TestSheetTable::NO_CELL;
        break;
        case UTL_ToolCellInfo::BREAKPOINT:
        {
            EVO_FlowNode* flowNode = tdoc->GetFlowNode_no_sem();
            if (!(buildStruct.cellAttr & UTL_ToolCellInfo::SURE_TEST_BREAKPOINT))
                SetBuilderBreakpointState(flowNode, buildStruct);
            else if (buildStruct.objCol == TAG_CELL_COLUMN)
            {
                buildStruct.testCellAttribute |= TestSheetTable::SURE_TEST_BREAKPOINT;
                GetSureTestBreakpoint(buildStruct);
                // Use attribute spare string 1 to distinguish between a SureTest "AfterSetup" and "AfterTest"
                blockBuilder->SetAttribute(ATTR_SPARE_STRING_1, new StringAData(SHStrDup(utlCellData.GetBreakpointState())));
            }
        }
        break;
        case UTL_ToolCellInfo::LABEL:
        {
            SetBuilderLabel(buildStruct);
        }
        break;
        case UTL_ToolCellInfo::STRING:
            SetBuilderString(buildStruct, utlCellData);
        break;
        case UTL_ToolCellInfo::EXPR:
        {
            SetBuilderExpression(buildStruct, utlCellData);
            // For expression cells, we don't want to call utlCellData->GetDisplayString()
            buildStruct.isExpression = true;
        }
        break;
        case UTL_ToolCellInfo::OBJECT:
            SetBuilderObject(buildStruct, utlCellData);
            // if bitmap is still nullptr, default to sheet_object from /vobs/ui/common/idelib_wx/IconSupport.h
            if (buildStruct.bitmap == nullptr)
                buildStruct.bitmap = sheet_object;
        break;
    }

    int prependOffset = SetBuilderGenericData(buildStruct, utlCellData);

    /*
        IMPORTANT:
        When MakeCacheCell is called and a cell is returned, it will clear out all the attributes.
        So, there is no need access the object to manually clear out the attributes for the next cell
    */
    cell = blockBuilder->MakeCacheCell();
    if (cell)
        SetBuilderBitMap(cell, buildStruct, prependOffset);

    blockBuilder.reset(); // free sheet builder
    return cell;
}

//   ####    ####   #    #  #    #    ##    #    #  #####    ####
//  #    #  #    #  ##  ##  ##  ##   #  #   ##   #  #    #  #
//  #       #    #  # ## #  # ## #  #    #  # #  #  #    #   ####
//  #       #    #  #    #  #    #  ######  #  # #  #    #       #
//  #    #  #    #  #    #  #    #  #    #  #   ##  #    #  #    #
//   ####    ####   #    #  #    #  #    #  #    #  #####    ####
/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)

//   TestDocument *m_doc;        // document it resides in
//   int m_col;                  // abs column in sheet
//   int m_row;                  // abs row in sheet
//   wxString m_newname;         // name of entered object
//   wxString m_oldname;         // save old object name

sheetEnterCommand::sheetEnterCommand(TestDocument *ddoc, const wxSheetBlock &selection, const wxArrayString &objname)
    : ewCommand(true, "Edit Text"),
      m_multicellEnter(true),
      m_doc(ddoc),
      m_coords(),
      m_selection(selection),
      m_newname_array(objname),
      m_oldname_array(),
      m_newname(),
      m_oldname()
{
}

sheetEnterCommand::sheetEnterCommand(TestDocument *ddoc, const wxSheetCoords &coords, const wxString &objname)
    : ewCommand(true, "Edit Text"),
      m_multicellEnter(false),
      m_doc(ddoc),
      m_coords(coords),
      m_selection(),
      m_newname_array(),
      m_oldname_array(),
      m_newname(objname),
      m_oldname()
{
}

sheetEnterCommand::~sheetEnterCommand()
{
}

bool sheetEnterCommand::Do()
{
  bool success = true;
  bool update_all_struct = false;

  if (!m_doc)
    return (false);

  // wxLogMessage( wxT("sheetEnterCommand::Do() %d:%d:%d:%s "),
  // m_block, m_row, m_col, m_newname.c_str() );
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock)
  {
    auto fn = m_doc->GetFlowNode_no_sem();
    auto utest = m_doc->GetUTest_no_sem();
    TestSheetTable *table = m_doc->GetTableData();

    if (!table)
      return (false);

    TestSheetAdapter *adapter = table->GetTestSheetAdapter();
    CacheTableWx *cacheTable = table->GetCacheTablePtr();

    if (!utest || !adapter || !cacheTable) // || !UnisonCanExecGhost() )
      return (false);
    if (!m_multicellEnter)
    {
      if (wxSheet::IsGridCell(m_coords))
      {
        int cache_row = 0, cache_col = 0;
        if (adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col))
        {
          CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
          if (cell)
          {
            /// for now, the addressing has been encoded in spare3 and spare4
            int block = cell->GetBlockId();
            int row = EXTRACT_ROW(cell);
            int col = EXTRACT_COL(cell);

            int num_rows_before = utest->GetNumCellRows(block);
            int num_cols_before = utest->GetMaxNumCellCols(block);

            // cache what is there now...

            // added this way to reduce the number of times we get the ErrorTool
            m_oldname = cell->FetchCellCmdStr();

            // value hasn't changed, skip this one
            if (m_oldname.Cmp(m_newname) == 0)
            {
              return (true);
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            success &= utest->SetCellValue(block, row, col, m_newname.c_str(), fn);

            int num_rows_after = utest->GetNumCellRows(block);
            int num_cols_after = utest->GetMaxNumCellCols(block);

            if (num_rows_before != num_rows_after || num_cols_before != num_cols_after)
              update_all_struct = true;
          } // if ( cell ) {
        }   // if(adapter->SSCoords...
      }     // if( table->IsGridCell(coords) )
    }       // if (!m_multicellEnter)
    else
    { // Multicell
      // make sure our input data matches the number of cells to fill
      if (m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount())
        return (false);

      m_oldname_array.Alloc(m_newname_array.GetCount()); // allocate space for old values
      for (int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++)
      {
        for (int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++)
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if (wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)))
          {
            int cache_row = 0, cache_col = 0;
            if (adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col))
            {
              CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
              if (cell)
              {
                /// for now, the addressing has been encoded in spare3 and spare4
                int block = cell->GetBlockId();
                int row = EXTRACT_ROW(cell);
                int col = EXTRACT_COL(cell);

                int num_rows_before = utest->GetNumCellRows(block);
                int num_cols_before = utest->GetMaxNumCellCols(block);

                UTL_ToolCellData now = utest->GetCellData(block, row, col);
                wxString oldString = now.GetDisplayString();

                m_oldname_array.Add(oldString); // store old contents for future undo feature

                // only update if value has changed
                if (oldString.Cmp(m_newname_array[idx]) != 0)
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= utest->SetCellValue(block, row, col, m_newname_array[idx].c_str(), fn);
                  int num_rows_after = utest->GetNumCellRows(block);
                  int num_cols_after = utest->GetMaxNumCellCols(block);

                  if (num_rows_before != num_rows_after || num_cols_before != num_cols_after)
                    update_all_struct = true;
                }
              } // if( cell )
            }   // if(adapter->SSCoords...
          }     // if( table->IsGridCell(coords) )
        }       // for (int sel_col ...
      }         // for (int sel_row ...
    }           // else Multicell

    //       if(m_doc && m_doc->GetDocumentManager() && m_doc->GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_02)
    //       {
    //         wxLogMessage(wxT("sheetEnterCommand::Do about to SetCellValue(%d, %d, %d) = %s"),
    //                      m_block, m_row, m_col, m_newname.IsEmpty()? "" : m_newname.c_str());
    //       }
    // 		  // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if (update_all_struct)
    {
      m_doc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_STRUCT);
    }
    else
    {
      m_doc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_DATA);
    }
    return (success);
  }
  return (false);
}

bool sheetEnterCommand::Undo()
{
  //wxLogMessage( wxT("sheetEnterCommand::Undo() like mike carney...  ") );
  return (false);
}

sheetAddBlockCommand::sheetAddBlockCommand(TestDocument *ddoc, int block)
    : ewCommand(true, "Insert Block"),
      m_doc(ddoc),
      m_block(block)
{
}

sheetAddBlockCommand::~sheetAddBlockCommand()
{
}

bool sheetAddBlockCommand::Do(void)
{
  if (m_doc)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (!UnisonCanExecGhost() || !tryShmLock)
    {
      return (false);
    }
    auto utest = m_doc->GetUTest_no_sem();
    if (utest)
    {
      // it was decided on 4/16/2010 that adding/deleteing blocks while executing the same test object.
      // for U1.0 I suggested we don't check the same object.
      // Delete the given block and squeeze its entry out of the block array.
      utest->InsertBlock(m_block);
      return (true);
    }
  }
  return (false);
}

bool sheetAddBlockCommand::Undo()
{
  //	wxLogMessage( wxT("sheetAddBlockCommand::Undo() like mike carney...  ") );
  return (false);
}

sheetDeleteBlockCommand::sheetDeleteBlockCommand(TestDocument *ddoc, int block)
    : ewCommand(true, "Delete Block"),
      m_doc(ddoc),
      m_block(block)
{
}
sheetDeleteBlockCommand::~sheetDeleteBlockCommand()
{
}

bool sheetDeleteBlockCommand::Do()
{
  if (m_doc)
  {
    // it was decided on 4/16/2010 that adding/deleteing blocks while executing the same test object.
    // for U1.0 I suggested we don't check the same object.
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (!UnisonCanExecGhost() || !tryShmLock)
    {
      return (false);
    }
    auto utest = m_doc->GetUTest_no_sem();
    if (utest)
    {
      // Delete the given block and squeeze its entry out of the block array.
      utest->DeleteBlock(m_block);
      return (true);
    }
  }
  return (false);
}

bool sheetDeleteBlockCommand::Undo()
{
  //	wxLogMessage( wxT("sheetDeleteBlockCommand::Undo() like mike carney...  ") );
  return (false);
}

/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
testEnterCommand::testEnterCommand(const wxString &cmdname,
                                   ewDocument *ddoc,
                                   int rr,
                                   int cc,
                                   const char *str) : ewCommand(true, cmdname),
                                                      doc(ddoc),
                                                      row(rr),
                                                      col(cc),
                                                      deletedText()
{
  //lookup text currently at r,c, put it in deletedText
  // then send str down into r,c
  TestDocument *idoc = (TestDocument *)doc;
  if (idoc)
  {
    TestSheetTable *table = idoc->GetTableData();
    if (table)
    {
      deletedText = table->GetString(wxSheetCoords(row, col)); // capture
      table->SetValue(wxSheetCoords(row, col), str);           // and continue
    }
  }
}

testEnterCommand::~testEnterCommand()
{
}

bool testEnterCommand::Do()
{
  //add the freakin text
  if (doc)
  {
    doc->Modify(true);
    doc->UpdateAllViews();
    return (true);
  }
  return (false);
}

bool testEnterCommand::Undo()
{
  // remove entered text,
  //
  if (doc)
  {
    doc->Modify(true);
    doc->UpdateAllViews();
    return (true);
  }
  return (false);
}


BEGIN_EVENT_TABLE(TestSheet, UnisonSheet)
EVT_SHEET_CELL_LEFT_UP(-1, TestSheet::OnCellLeftUp)
// EVT_SHEET_CELL_LEFT_DOWN(-1, TestSheet::OnCellLeftDown)

// 143787 MEM 2012-10-04 GeneratedFinder support
EVT_MENU_RANGE(IDE_UTEST_STRING_FINDER_0, IDE_UTEST_STRING_FINDER_15, TestSheet::OnStringFinder)
EVT_MENU_RANGE(IDE_UTEST_BLOCK_FIRST, IDE_UTEST_BLOCK_LAST, TestSheet::OnCommand)
EVT_MENU_RANGE(EXPAND_ALL_ID, COLLAPSE_ALL_ID, TestSheet::OnCommand)
EVT_MENU_RANGE(UNDO_MENU_ID, REDO_MENU_ID, TestSheet::OnCommand)
EVT_MENU_RANGE(CUT_MENU_ID, PASTE_MENU_ID, TestSheet::OnCommand)
EVT_MENU(IDE_BREAKPOINT_BUTTON, TestSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN(wxID_ANY, TestSheet::OnCellRightDown)
EVT_TIMER(wxID_ANY, TestSheet::OnTipTimer)
EVT_FIND(wxID_ANY, TestSheet::OnFind)
EVT_FIND_NEXT(wxID_ANY, TestSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, TestSheet::OnFind)
EVT_IDLE(TestSheet::OnIdle)
END_EVENT_TABLE()

IMPLEMENT_CLASS(TestSheet, UnisonSheet)
TestSheet::TestSheet(wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size, signed int style, const wxString &name)
    : UnisonSheet(parent, id, pos, size, style, name)
    , tipper(NULL)
    , m_tip_timer(NULL)
    , m_current_tip(wxEmptyString)
    , m_tip_delay(1000)
    , m_show_tool_tips(true)
    , enableToolTip(true)
    , deviceSetupDialogCallback(false)
    , cachedContextCoords(-1, -1)
{
}

TestSheet::~TestSheet()
{
  killTipTimer();
}

void TestSheet::OnIdle(wxIdleEvent& event)
{
    if (deviceSetupDialogCallback)
    {
        // Quite a bit of finagling but it needs to be done for DeviceSetup Task to Value dialog callback
        deviceSetupDialogCallback = false;
        m_context_coords = cachedContextCoords;
        m_context_coords.SetCol((3 + 1)); // 3 for Value location.  + 1 for additional group column
        AdjustRightMouseSelection(m_context_coords);
        cachedContextCoords = wxSheetCoords(-1, -1);
        wxCommandEvent event;
        event.SetId(IDE_UTEST_FIND);
        OnCommand(event);
    }
}

void TestSheet::UpdateToolTipHandler(wxMouseEvent &event, bool killTimer)
{
    int x, y;
    wxPoint mousePos = event.GetPosition();
    CalcUnscrolledPosition(mousePos.x, mousePos.y, &x, &y);
    wxSheetCoords coords(XYToGridCell(x, y));
    if (killTimer)
    {
        killTipTimer();
    }
    else if (GetShowToolTips())
    {
        static int last_Row = -1, last_Col = -1;
        wxSize cellSize = GetCellSize(coords);
        int eventX = event.GetX();
        int eventY = event.GetY();
        ClientToScreen(&eventX, &eventY);
        wxRect cellRect(eventX, eventY, cellSize.GetHeight(), cellSize.GetWidth());
        TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
        if (ltxTable == NULL)
        {
            return;
        }
        CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
        int row = coords.GetRow();
        int col = coords.GetCol();
        CacheCellWx *cell = cacheTable->GetCell(row, col);
        if (cell == NULL)
            return;
        // no tip here, stop the timer or we get stale data
        if (cell->GetSpareString1() == NULL)
        {
            killTipTimer(); 
            return;
        }
        wxString tip = cell->GetSpareString1();
        // now they move again so pop it up again.
        if (last_Row != coords.GetRow() || last_Col != coords.GetCol() ||
            ((m_tip_timer == NULL || !m_tip_timer->IsRunning()) && tipper == NULL))
        {
            killTipTimer();
            if (!tip.IsEmpty())
            {
                startTipTimer(tip, cellRect);
            }
        }
        last_Row = coords.GetRow();
        last_Col = coords.GetCol();
        // if the tip timer went NULL, then restart it. This happens when we've dismissed the timer for some reason
    }
}
/// convenience function to get this sheet's TestWindow.
TestWindow *TestSheet::GetTestWindow()
{
  UnisonBarPanel *barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return (TestWindow *)barPanel->GetParentBarManager()->GetParent();
}

void TestSheet::OnUpKillTipWindow(wxKeyEvent& event)
{
    killTipTimer();
    event.Skip(false);
}

void TestSheet::OnTipTimer(wxTimerEvent &WXUNUSED(event))
{
  if (!enableToolTip)
  {
    return;
  }

  if (tipper)
  {
    tipper->SetTipWindowPtr(NULL);
    tipper->Close();
  }
    tipper = NULL;

  if (IsCellEditControlCreated() || IsCellEditControlShown())
  {
    return;
  }
  tipper = new wxTipWindow(this, m_current_tip, 100, &tipper, &m_current_rect);
  tipper->Connect(wxEVT_KEY_UP, wxKeyEventHandler(TestSheet::OnUpKillTipWindow), NULL, this);
}
void TestSheet::killTipTimer()
{
  if (tipper)
  {
    tipper->SetTipWindowPtr(NULL);
    tipper->Close();
  }
    tipper = NULL;

  if (m_tip_timer)
  {
    if (m_tip_timer->IsRunning())
      m_tip_timer->Stop();

    delete m_tip_timer;
    m_tip_timer = NULL;
  }
}

void TestSheet::startTipTimer(const wxString &tip, wxRect &cellRect)
{
  m_current_tip = tip;
  m_current_rect = cellRect;

  if (!m_tip_timer)
    m_tip_timer = new wxTimer(this, wxID_ANY);

  if (!m_tip_timer->IsRunning())
    m_tip_timer->Start(m_tip_delay, true); // one shot
}

void TestSheet::OnCellRightDown(wxSheetEvent &ev)
{
  wxPoint point = ev.GetPosition();
  // If from keyboard
  if (point.x == -1 && point.y == -1)
  {
    wxSize size = GetSize();
    point.x = size.x / 2;
    point.y = size.y / 2;
  }
  else
  {
    point = ScreenToClient(point);
  }
  enableToolTip = false;
  ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
  enableToolTip = true;
}

void TestSheet::DoSheetDoubleClickEvent(wxSheetEvent &event)
{
  //fprintf(stderr, "TestSheet::DoSheetDoubleClickEvent called\n");
  if (!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
  if (ltxTable == NULL)
  {
    return;
  }

  CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
  TestSheetAdapter *adapter = ltxTable->GetTestSheetAdapter();
  auto tobj = ltxTable->GetTest();
  if (tobj == NULL || adapter == NULL)
  {
    return;
  }

  int cache_row = 0, cache_col = 0;
  if (!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
  {
    return;
  }

  // get the cell and see what's in it
  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell == NULL)
  {
    return;
  }

  if (!UnisonCanAccessSharedMemory())
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
      frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  TestDocument *tdoc = ltxTable->GetTestDocument();
  if (!tdoc)
  {
    return;
  }
  auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));

  // now, figure out what's in the cell to look at
  const BaseSymbol *what = NULL;
  //ev_type what_type = EV_NOTHING;
  const char *cell_value = cell->FetchCellString(ev_ShowValue);
  const char *cell_expr = cell->FetchCellString(ev_ShowExpr);

  // need to get the object's name from the expresion, then get the object
  int block = cell->GetBlockId();
  int row = EXTRACT_ROW(cell);
  int col = EXTRACT_COL(cell);

  Expr *ee = NULL;
  // why is the semaphore handling so complex in this function? b/c we must not
  // keep the semaphore while we have a dialog up!
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock)
  {
    UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
    ee = foo.GetExpr();
    what = TR_FindSymbol(cell_value);
    /*if(what)
    {
      what_type = what->GetType();
    }*/
  }

  // if boolean expression then check the string and toggle if no user setting
  ExprCacheCellWx *exprCell = (ExprCacheCellWx *)cell;
  if (cell->FetchCellCacheType() == WX_EXPR_CELL && exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
  {

    if (UnisonCompileInProcess())
    {
      UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
      return;
    }

    const char *expr_str = (cell_expr && *cell_expr) ? cell_expr : cell_value;

    if (tryShmLock) // is the semaphore avaliable?
    {
      if (expr_str)
      {
        // the same code is repeated in all spreadsheet based editors that can have booleans.
        // at some point we should move this to a common method call
        // if there is an existing expression
        if (ee)
        {
          //  if the expression is an output expression
          if (ee->IsStatusFlagSet(OUTPUT_EXPR))
          {
            if (frame)
              frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that defined as output expression."));
          }
          else
          {
            if ((strcmp(expr_str, "") == 0) || (strcasecmp(expr_str, "FALSE") == 0))
            { // if empty or false then set it to true
              ltxTable->SetValue(event.GetCoords(), "TRUE");
            }
            else if (strcasecmp(expr_str, "TRUE") == 0)
            { // if currently True then set to False
              ltxTable->SetValue(event.GetCoords(), "FALSE");
            }
            else
            {
              if (frame)
                frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that have user changes."));
            }
          }
        }
        else
        {
          // no expression defined yet, default it to TRUE
          ltxTable->SetValue(event.GetCoords(), "TRUE");
        }
      }
      else
      {
        if (frame)
          frame->UnisonStatusText(wxT("Cannot toggle empty boolean expressions."));
      }
    }
  }
  else if (cell->FetchCellCacheType() == WX_META_CELL && ltxTable->HasA(cell, TestSheetTable::BREAKPOINT_CELL))
  {
    if (UnisonCompileInProcess())
    {
      UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
      return;
    }

    wxArrayString choices;
    wxArrayInt selected;
    wxString newBP = wxEmptyString;
    int answer = wxID_OK;

    UTL_BreakpointList bpList;
    // PrivacyWrapper<EVO_FlowNode> fn = NULL;
    if (tryShmLock)
    {
      // auto fn = tdoc->GetFlowNode_no_sem();
      bpList = tobj->GetBlockBreakpointList(block);
      parseBreakpointInfo(bpList, choices, selected);
    }
    if (LtxEditBreakpointsDialog(this, choices, selected, newBP) == wxID_OK)
    {
      setBreakpointInfo(bpList, choices, selected);

      if (tryShmLock)
      {
        tobj->SetBlockBreakpointList(block, bpList);
        if (!newBP.IsEmpty())
        {
          tobj->AddNewBlockBreakpoint(block, newBP.c_str());
        }
        tdoc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_DATA);
      }
    }
  }
  else if (cell->FetchCellCacheType() == WX_EXPR_CELL && exprCell->FetchCellExprFund() == EXPR_ENUM)
  {
    Expr *ee = NULL;
    wxArrayString EnumItems;
    int enum_index = -1;
    int seed = 0;
    wxString seedString = exprCell->FetchCellDisplayStr();

    if (UnisonCompileInProcess())
    {
      UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
      return;
    }
    if (tryShmLock)
    {
      UTL_ToolCellData foo = tobj->GetCellData(block, row, col); // 152550 add back in this line
      ee = foo.GetExpr();                                        // and this line...
      const ExprType &etype = (ee) ? ee->GetExprType() : foo.GetExprType();

      // if this is an enum, show the single selection finder
      enum_index = etype.GetEnumIndex();
      int num_enums = 0;
      num_enums = ev_EnumNumberOfElements(enum_index);
      if (num_enums < 1)
      {
        return;
      }
      for (int ii = 0; ii < num_enums; ii++)
      {
        const char *str = ev_EnumGetFullElement(enum_index, ii);
        if (str && *str)
        {
          EnumItems.Add(str);
          if (!seedString.IsEmpty() && seedString.IsSameAs(str))
          {
            seed = ii;
          }
        }
      }
    }
    wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Argument Enumeration"), EnumItems);
    dlog.SetSelection(seed);

    int returnCode = wxID_ANY;
    {
      SharedMemory::reverse_lock reverseShmLock;
      returnCode = dlog.ShowModal();
    }
    if (returnCode == wxID_OK && tryShmLock)
    {
      wxString usersChoice = dlog.GetStringSelection();
      EnumStringToSelection(enum_index, usersChoice);
    }
  }
  else if (cell->FetchCellCacheType() == WX_EXPR_CELL && exprCell->FetchCellExprFund() == EXPR_PIN && tryShmLock) // is the semaphore avaliable?
  {
    if (UnisonCompileInProcess())
    {
      UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
      return;
    }

    Loadboard *lb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
    ExamineObject(lb, NULL);
  }
  else if
  (
        cell->FetchCellCacheType() == WX_OBJECT_CELL &&
        (
            (ltxTable->HasA(cell, TestSheetTable::BLOCK_VALUE_ROW) && event.GetCoords().GetCol() == BLOCK_METHOD_CELL) ||
            (ltxTable->HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL) && event.GetCoords().GetCol() == RESULT_PROCESSING_METHOD_CELL)
        ) &&
        what != NULL && (what->GetType() == EV_MID_TM_FAMILY || what->GetType() == EV_MID_FUNC_DESCRIPTOR)
  )
  {
        wxString filename = GetExecFilename(cell_value, what);
        if (!filename.IsEmpty())
        {
            // If method is a sure test and is not from the Unison release, allow access to source file
            if (CheckIsSureTest(what) && !fs::exists(fs::path(filename.c_str())))
                UnisonSetStatusText(wxT("SureTests are not examinable."), USTATUS_LONG);
            else
            {
                TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                if (editor && editor->GetView() && editor->GetView()->GetDocumentManager())
                {
                    ewContext context(cell_value); // needed to seek this function in the file. 125883
                    editor->GetView()->GetDocumentManager()->CreateDocument(filename, &context, wxDOC_SILENT, 0);
                    wxLogMessage(wxT("attempting to open %s to %s"), filename.c_str(), cell_value ? cell_value : "NULL");
                }
            }
        }
        else
        {
            wxLogMessage(wxT("Could not locate a file for the execution object named %s"), cell_value);
        }
  }
  else if (cell->FetchCellCacheType() == WX_EXPR_CELL && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF) && tryShmLock)
  {
    if (ee)
    {
      BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
      what = bs.dref();
      if (what && what->GetType() == EV_SERMAP)
      {
        ewContext context(what->GetName());
        what = EV_CURTP->GetActiveLoadboard();
        ExamineObject(what, &context);
      }
      else
      {
        ewContext context(static_cast<UNO_TestGroup*>(tgroup->GetBasePointer()), EV_TESTGROUP); // 143787 MEM 2012-10-04 GeneratedFinder support
        ExamineObject(what, &context);
      }
    }
  }
  else if (cell->FetchCellCacheType() == WX_META_CELL && ltxTable->HasA(cell, TestSheetTable::BLOCK_VALUE_ROW) && event.GetCoords().GetCol() == BLOCK_TITLE_CELL && tryShmLock)
  {
    if (UnisonCompileInProcess())
    {
      UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
      return;
    }

    bool isOpen = tobj->IsOpen(block);
    if (isOpen)
      tobj->Close(block);
    else
      tobj->Open(block);
  }

  // if we didn't handle this after all the checking, then lets
}

bool TestSheet::DoAllBlocksWarning(bool isInherited, const wxString &message)
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

  if (isInherited) // only do the checking if inherited
  {
    if (frame)
    {
      bool auto_make_local_check = frame->GetSettings()->GetBool("/TestEditor/MakeLocalAsk");
      if (auto_make_local_check != false) // we should do the dialog box
      {
        return false;
      }
      int answer = LtxDontAskDialog(frame, wxT("Warning"), message, wxT("/TestEditor/MakeLocalAsk"));
      if (answer != wxID_OK)
      {
        return true; // don't do it
      }
      return false; // only show the dialog once
    }
  }
  return false; // all other cases ok
}

bool TestSheet::GetSelectedTestBlocks(wxArrayInt &blockArray)
{
  TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
  if (ltxTable == NULL)
  {
    return (false);
  }

  auto tobj = ltxTable->GetTest();
  CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
  TestSheetAdapter *adapter = ltxTable->GetTestSheetAdapter();
  if (cacheTable == NULL || adapter == NULL || tobj == NULL)
  {
    return (false);
  }

  // get selected blocks
  wxSheetSelection sel = GetEffectiveSelection(); // includes the cursor cell coordinates
  if (sel.GetCount() != 1)
  {
    return (false);
  }

  wxSheetSelectionIterator selIter(sel);
  wxSheetCoords selectedCellCoords;
  int lastRow = -1;
  int lastBlock = -1;
  while (selIter.GetNext(selectedCellCoords) != wxSHEET_SELITER_GET_END)
  {
    if (lastRow != selectedCellCoords.GetRow()) // only hit each row once for performance
    {
      int cache_row = 0, cache_col = 0;
      if (adapter->SSCoordsToCacheCoords(selectedCellCoords.GetRow(), selectedCellCoords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx *selcell = cacheTable->GetCell(cache_row, cache_col);
        if (selcell != NULL)
        {

          int selBlock = selcell->GetBlockId();
          if (selBlock != lastBlock)
          {
            blockArray.Add(selBlock);
            lastBlock = selBlock;
          }
        }
      }
      lastRow = selectedCellCoords.GetRow();
    }
  }
  return (blockArray.GetCount() > 0);
}

void TestSheet::OnFind(wxFindDialogEvent &event) // find event handlers
{
  event.Skip();

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog *dlg = (TTFindReplaceDialog *)event.GetDialog();

  wxString strInfo = "";
  bool bGoodInfo = FindHelper::OnFindReplaceInSheet(event, this, strInfo);
  if (frame)
    frame->UnisonStatusText(strInfo);

  if (!bGoodInfo)
  {
    dlg->SetInfoString(strInfo);
  }
}

void TestSheet::IncludeAllObjectTypes(ExprCacheCellWx *exprCell, ev_type &eType, wxArrayInt &inttypes, wxArrayString &arrytypes)
{
  const ev_type *allowedTypes = BaseSymbol::GetAllowedObjectTypes(exprCell->FetchCellExprFund(), eType);
  while (allowedTypes && *allowedTypes != EV_NOTHING)
  {
    if (ewIsEvtypeSupported(*allowedTypes))
    {
      inttypes.Add(*allowedTypes);
      wxString eTypeName = ewObjectTypeName(*allowedTypes);
      arrytypes.Add(eTypeName);
    }

    allowedTypes++;
  }
}

// 143787 MEM 2012-10-04 GeneratedFinder support
void TestSheet::OnStringFinder(wxCommandEvent &event)
{
  TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
  if (ltxTable == NULL)
  {
    return;
  }

  auto tobj = ltxTable->GetTest();
  CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
  TestSheetAdapter *adapter = ltxTable->GetTestSheetAdapter();
  if (cacheTable == NULL || adapter == NULL || tobj == NULL)
  {
    return;
  }
  if (m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }
  int cache_row = 0, cache_col = 0;
  if (!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell == NULL)
  {
    return;
  }
  ewDocManager *docmanager = NULL;
  TestWindow *twin = GetTestWindow();
  TestDocument *tdoc = NULL;
  if (twin)
  {
    TestEditorView *view = (TestEditorView *)twin->GetView();
    if (view && view->GetDocument())
    {
      tdoc = (TestDocument *)view->GetDocument();
      docmanager = tdoc->GetDocumentManager();
      if (docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
      {
        wxLogMessage(wxT("TestSheet::OnStringFinder m_context_point(%d,%d) m_context_coords(%d,%d)"),
                     m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
      }
    }
  }

    int block = cell->GetBlockId();
    int row = EXTRACT_ROW(cell);
    int col = EXTRACT_COL(cell);

  // determine which finder was selected by the user
  int which_finder = event.GetId() - IDE_UTEST_STRING_FINDER_0;
  if (which_finder < 0 || which_finder > IDE_UTEST_STRING_FINDER_LAST_DEFINED)
  {
    return;
  }

  // create the interface to the finder context
  TestFinderContext *finderContext = new TestFinderContext(tobj, which_finder, block, row, col);

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (finderContext && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    ExprFinderMetaObject *metaObject = NULL;
    UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
    metaObject = foo.GetExprFinders();
    if (metaObject)
    {
      // actually connect it up
      finderContext->SetMetaData(metaObject->GetFinder((ExprFinderMetaData::FinderType)which_finder));
    }
  }

  // let go of the semaphore here
  // if the above failed, we don't do any of this
  if (finderContext && finderContext->IsValid())
  {
    GeneratedFinder dlog(this, wxID_ANY, finderContext);
    if (dlog.IsValid()) // will not be valid if ShowsRequiresTestObject returned true
    {
      int answer = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        answer = dlog.ShowModal();
      }

      if (answer == wxID_OK)
      {
        wxArrayInt inttypes;
        wxString finderSelection = dlog.ConvertForInput();

        ExprFundStringToSelection(EXPR_STRING, finderSelection, inttypes);
      }
    }
  }
  if (finderContext)
  {
    delete finderContext;
  }
}

void TestSheet::OnCommand(wxCommandEvent &event)
{
  TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
  if (ltxTable == NULL)
  {
    return;
  }

  TestDocument *tdoc = ltxTable->GetTestDocument();
  if (tdoc)
  {
    tdoc->SetIgnoreNotify(true); // 157178 MEM 2015-06-02 we don't want the test editor to redraw the spreadsheet
                                 // while user is making changes. So, we tell the test editor to briefly
                                 // ignore any notifications in its clientmessage handler.

    exVIEW_REASON update_hint = doOnCommand(event);

    tdoc->SetIgnoreNotify(false); // 157178 MEM 2015-06-02 turn off ignore before we leave

    // now, update the view if we need to.
    if (update_hint != exVIEW_REASON_NO)
    {
      tdoc->UpdateAllViews(NULL, (wxObject *)update_hint);
    }
  }
}

exVIEW_REASON TestSheet::doOnCommand(wxCommandEvent &event)
{
  wxString objname;
  signed int item = -1;
  exVIEW_REASON needs_update = exVIEW_REASON_NO;

  TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
  if (ltxTable == NULL)
  {
    return needs_update;
  }
  auto tgroup = PrivacyWrapper<UNO_TestGroup>(NULL);
  TestDocument *tdoc = ltxTable->GetTestDocument();
  if (tdoc)
  {
    tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));
  }

  auto tobj = ltxTable->GetTest();
  CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
  TestSheetAdapter *adapter = ltxTable->GetTestSheetAdapter();
  if (cacheTable == NULL || adapter == NULL || tobj == NULL)
  {
    return needs_update;
  }
  bool isInherited = false;
  TestWindow *twin = GetTestWindow();
  if (tdoc)
  {
    isInherited = tdoc->IsBlocksInherited(true);
  }

  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID);
  bool editPopupEvent = (event.GetId() == IDE_UTEST_CUT) || (event.GetId() == IDE_UTEST_COPY) || (event.GetId() == IDE_UTEST_PASTE) || (event.GetId() == IDE_UTEST_BLOCK_COPY);

  if (m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }

  if (!editMenuEvent && !editPopupEvent)
  {
    int cache_row = 0, cache_col = 0;
    if (!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return needs_update;
    }
    CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell == NULL)
    {
      return needs_update;
    }
    ewDocManager *docmanager = NULL;
    if (tdoc)
      docmanager = tdoc->GetDocumentManager();
    if (docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT("TestSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                   m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
    }

    if (!UnisonCanAccessSharedMemory())
    {
      return needs_update;
    }

    int block = cell->GetBlockId();
    int row = EXTRACT_ROW(cell);
    int col = EXTRACT_COL(cell);

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    switch (event.GetId())
    {
    case EXPAND_ALL_ID:
    case COLLAPSE_ALL_ID:
      if (tryShmLock)
      {
        int num_blocks = tobj->GetNumBlocks();
        for (int block = 0; block < num_blocks; block++)
        {
          if (event.GetId() == COLLAPSE_ALL_ID)
            tobj->Close(block);
          else
            tobj->Open(block);

          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
      break;
    case UNDO_MENU_ID:
      if (tryShmLock)
      {
        if (tdoc && tdoc->GetCommandProcessor() && tobj)
        {
          tdoc->GetCommandProcessor()->Undo();
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
      break;
    case REDO_MENU_ID:
      if (tryShmLock)
      {
        if (tdoc && tdoc->GetCommandProcessor() && tobj)
        {
          tdoc->GetCommandProcessor()->Redo();
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
      break;
    case IDE_UTEST_EXPR:
      if (tryShmLock)
      {
        Expr *ee = NULL;
        UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
        ee = foo.GetExpr();
        ExamineExpr(ee);
      }
      break;
    case IDE_UTEST_VALUE_DISPLAY:
    {
            UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
            Expr* expr = foo.GetExpr();
            wxString caption = (expr ? wxString(expr->GetName()) : "Display Value");
            UTL::StringS rval = tobj->CellDisplayValue(block, row, col);
            const char* displayValueStr = nullptr;
            try {
                 displayValueStr = static_cast<const char*>(rval);
            }
            catch (std::exception&) {
                displayValueStr = "Failed to get Display Value";
            }

            // create a dialog with an html window and an OK button
            wxDialog dlog(this, wxID_ANY, caption, wxDefaultPosition, wxSize(400, 300),
                        wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);
            wxBoxSizer *dlogSizer = new wxBoxSizer(wxVERTICAL);
            wxHtmlWindow htmlWin(&dlog); // html display widget
            dlogSizer->Add(&htmlWin, wxSizerFlags().Expand().Border().Proportion(1));
            wxStaticLine line(&dlog);
            dlogSizer->Add(&line, wxSizerFlags().Expand().Border());
            wxButton okButton(&dlog, wxID_OK);
            dlogSizer->Add(&okButton, wxSizerFlags().Center().Border().Proportion(0));
            htmlWin.SetPage(displayValueStr); // put our HTML code into the widget
            dlog.SetSizer(dlogSizer);
            {
                SharedMemory::reverse_lock reverseShmLock;
                dlog.ShowModal();
            }
    }
    break;
    case IDE_UTEST_DS_ROW_INSERT:
    case IDE_UTEST_DS_ROW_APPEND:
    {
        try
        {
            if (!ltxTable->DoAllBlocksWarning(m_context_coords, TestSheetTable::CELL_HAS_SIDE_EFFECTS))
            {
                if (UnisonCanAccessSharedMemory() && tryShmLock)
                {
                    bool appendRow = (event.GetId() == IDE_UTEST_DS_ROW_APPEND ? true : false);
                    tobj->AddDeviceSetupRow(block, row, col, appendRow);
                    TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                    if (editor && editor->GetView() && editor->GetView()->GetDocument())
                        needs_update = exVIEW_REASON_TEST_STRUCT;
                }
            }
        }
        catch (std::exception&) {}
    }
    break;
    case IDE_UTEST_DS_ROW_DELETE:
    {
        try
        {
            if (!ltxTable->DoAllBlocksWarning(m_context_coords, TestSheetTable::CELL_HAS_SIDE_EFFECTS))
            {
                int answer = wxOK;
                if (!isInherited) // don't show this message if we are inheritied. We may have already shown a message
                {
                    wxString message = wxT("Ok to delete Device Setup row? It cannot be undone.");
                    answer = wxMessageBox(message, _T("Confirm"), wxOK | wxCANCEL);
                }
                if (answer == wxOK && UnisonCanAccessSharedMemory() && tryShmLock)
                {
                    tobj->DeleteDeviceSetupRow(block, row, col);
                    TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                    if (editor && editor->GetView() && editor->GetView()->GetDocument())
                        needs_update = exVIEW_REASON_TEST_STRUCT;
                }
            }
        }
        catch (std::exception&) {}
    }
    break;
    case IDE_UTEST_RP_ROW_INSERT:
    case IDE_UTEST_RP_ROW_APPEND:
    {
        wxArrayString arrytypes;
        arrytypes.Add("UTLFunction");
        wxArrayString objectList;
        wxString message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");

        // invoke the object finder in single selection and non creation modes
        bool selectionOk = (!DoAllBlocksWarning(isInherited, message) && UnisonCanExecGhost() &&
                            ewFindObjectName2(this, arrytypes, objectList, wxEmptyString, UnisonCanExecGhost(), false) > 0);

        if (selectionOk && UnisonCanExecGhost() && tryShmLock)
        {
            bool appendRow = (event.GetId() == IDE_UTEST_RP_ROW_APPEND ? true : false);
            bool succeeded = tobj->AddResultsProcessingRow(block, row, col, appendRow, objectList[0].c_str());
            if (succeeded)
                needs_update = exVIEW_REASON_TEST_STRUCT;
        }
    }
    break;
    case IDE_UTEST_RP_ROW_DELETE:
    {
        try
        {
            wxString message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");
            bool selectionOk = (!DoAllBlocksWarning(isInherited, message) && UnisonCanExecGhost());

            int answer = wxOK;
            if (!isInherited) // don't show this message if we are inheritied. We may have already shown a message
            {
                wxString message = wxT("Ok to delete Results row? It cannot be undone.");
                answer = wxMessageBox(message, _T("Confirm"), wxOK | wxCANCEL);
            }

            if (selectionOk && answer == wxOK && UnisonCanExecGhost() && tryShmLock)
            {
                tobj->DeleteResultsProcessingRow(block, row, col);
                TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                if (editor && editor->GetView() && editor->GetView()->GetDocument())
                    needs_update = exVIEW_REASON_TEST_STRUCT;
            }
        }
        catch (std::exception&) {}
    }
    break;
    case IDE_UTEST_ROW_INSERT:
    {
      if (!ltxTable->DoAllBlocksWarning(m_context_coords, TestSheetTable::CELL_HAS_SIDE_EFFECTS))
      {
        if (UnisonCanExecGhost() && tryShmLock)
        {
          auto fn = tdoc->GetFlowNode_no_sem();
          tobj->InsertArrayOfElem(block, row, col, fn);
          TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
          if (editor && editor->GetView() && editor->GetView()->GetDocument())
          {
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
        }
      }
    }
    break;
    case IDE_UTEST_ROW_APPEND:
      if (!ltxTable->DoAllBlocksWarning(m_context_coords, TestSheetTable::CELL_HAS_SIDE_EFFECTS))
      {
        if (UnisonCanExecGhost() && tryShmLock)
        {
          auto fn = tdoc->GetFlowNode_no_sem();
          tobj->AppendArrayOfElem(block, row, col, fn);
          TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
          if (editor && editor->GetView() && editor->GetView()->GetDocument())
          {
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
        }
      }
      break;
    case IDE_UTEST_ROW_DELETE:
    {
      wxString message = wxT("This will make any of this ArrayOf\\'s remaining rows local. Ok to continue?");

      if (UnisonCanExecGhost() && !ltxTable->DoAllBlocksWarning(m_context_coords, TestSheetTable::CELL_HAS_SIDE_EFFECTS))
      {

        int answer = wxOK;

        if (!isInherited) // don't show this message if we are inheritied. We may have already shown a message
        {
          wxString message = wxT("Ok to delete array of row? It cannot be undone.");
          answer = wxMessageBox(message, _T("Confirm"), wxOK | wxCANCEL);
        }

        if (answer == wxOK && UnisonCanExecGhost() && tryShmLock)
        {
          auto fn = tdoc->GetFlowNode_no_sem();
          tobj->DeleteArrayOfElem(block, row, col, fn);
          TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
          if (editor && editor->GetView() && editor->GetView()->GetDocument())
          {
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
        }
      }
    }
    break;
    case IDE_UTEST_DS_EXECUTE:
    {
        try
        {
            if (tryShmLock && UnisonCanAccessSharedMemory())
            {
                tobj->CellExecuteSetup(block, row, col);
                TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                if (editor && editor->GetView() && editor->GetView()->GetDocument())
                    needs_update = exVIEW_REASON_TEST_STRUCT;
            }
        }
        catch (std::exception&) { }
    }
    break;
    case IDE_UTEST_ROW_DEBUG:
    case IDE_UTEST_ROW_DEBUG_EXECUTE:
    {
        try
        {
            if (tryShmLock && UnisonCanAccessSharedMemory())
            {
                bool debugAndExecute = (event.GetId() == IDE_UTEST_ROW_DEBUG_EXECUTE ? true : false);
                tobj->CellDebugExecuteRow(block, row, col, debugAndExecute);
                TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                if (editor && editor->GetView() && editor->GetView()->GetDocument())
                    needs_update = exVIEW_REASON_TEST_STRUCT;
            }
        }
        catch (std::exception&) { }
    }
    break;
    case IDE_UTEST_ROW_EXECUTE:
    case IDE_UTEST_RP_EXECUTE:
    {
        try
        {
            if (tryShmLock && UnisonCanAccessSharedMemory())
            {
                tobj->CellExecuteRow(block, row, col);
                TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                if (editor && editor->GetView() && editor->GetView()->GetDocument())
                    needs_update = exVIEW_REASON_TEST_STRUCT;
            }
        }
        catch (std::exception&) { }
    }
    break;
    case IDE_BREAKPOINT_BUTTON:
    {
      if (ltxTable->HasA(cell, TestSheetTable::BREAKPOINT_CELL))
      {
        wxArrayString choices;
        wxArrayInt selected;
        wxString newBP = wxEmptyString;
        int answer = wxID_OK;
        // EVO_FlowNode *fn = NULL;
        UTL_BreakpointList bpList;
        if (tdoc && UnisonCanAccessSharedMemory() && tryShmLock)
        {
          auto fn = tdoc->GetFlowNode_no_sem();
          if (fn == NULL)
          {
            break;
          }
          bpList = tobj->GetBlockBreakpointList(block);
          parseBreakpointInfo(bpList, choices, selected);
        }
        if (LtxEditBreakpointsDialog(this, choices, selected, newBP) == wxID_OK)
        {
          setBreakpointInfo(bpList, choices, selected);

          if (UnisonCanAccessSharedMemory() && tryShmLock)
          {
            tobj->SetBlockBreakpointList(block, bpList);
            if (!newBP.IsEmpty())
            {
              tobj->AddNewBlockBreakpoint(block, newBP.c_str());
            }
            TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
            if (editor && editor->GetView() && editor->GetView()->GetDocument())
            {
              needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
            }
          }
        }
      }
    }
    break;
    case IDE_UTEST_FAILONLY_TOGGLE_BP:
    {
        UUT_Block* uutBlockObject = tobj->GetBlock(block);
        if (uutBlockObject && UnisonCanAccessSharedMemory() && tryShmLock)
            uutBlockObject->ToggleSureTestBreakpoint(row, col, true);
    }
    break;
    case IDE_UTEST_REXECUTE_BLOCK:
    {
        if (tobj && UnisonCanAccessSharedMemory() && tryShmLock)
        {
            if (tobj->CallReExecuteBlock(block)) // Do re-execution
                needs_update = exVIEW_REASON_TEST_STRUCT;
        }
    }
    break;
    case IDE_UTEST_EXAMINE:
    {
      const char *name = cell->FetchCellString(ev_ShowValue);
      ExprCacheCellWx *exprCell = (ExprCacheCellWx *)cell; // may not be valid so check it first
      if (name == NULL)
      {
        return needs_update;
      }

      const BaseSymbol *what = NULL;
      ev_type what_type = EV_NOTHING;
      if (UnisonCanAccessSharedMemory() && tryShmLock)
      {
        what = TR_FindSymbol(name);
        if (what)
        {
          what_type = what->GetType();
        }
      }

      if
      (
        cell->FetchCellCacheType() == WX_OBJECT_CELL &&
        (
            (ltxTable->HasA(cell, TestSheetTable::BLOCK_VALUE_ROW) && cache_col == BLOCK_METHOD_CELL) ||
            (ltxTable->HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL) && cache_col == RESULT_PROCESSING_METHOD_CELL)
        ) &&
        what != NULL && (what->GetType() == EV_MID_TM_FAMILY || what->GetType() == EV_MID_FUNC_DESCRIPTOR)
      )
      {
            wxString filename = GetExecFilename(name, what);
            if (!filename.IsEmpty())
            {
                // If method is a sure test and is not from the Unison release, allow access to source file
                if (CheckIsSureTest(what) && !fs::exists(fs::path(filename.c_str())))
                    UnisonSetStatusText(wxT("SureTests are not examinable."), USTATUS_LONG);
                else
                {
                    TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
                    if (editor && editor->GetView() && editor->GetView()->GetDocumentManager())
                    {
                        ewContext context(name); // needed to seek this function in the file. 125883
                        editor->GetView()->GetDocumentManager()->CreateDocument(filename, &context, wxDOC_SILENT, 0);
                        wxLogMessage(wxT("attempting to open %s to %s"), filename.c_str(), name ? name : "NULL");
                    }
                }
            }
            else
            {
                wxLogMessage(wxT("Could not locate a file for the execution object named %s"), name);
            }
      }
      else if (cell->FetchCellCacheType() == WX_EXPR_CELL && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF) && UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
      {
        // need to get the object's name from the expresion, then get the object
        UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
        Expr *ee = foo.GetExpr();
        if (ee)
        {
          BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
          what = bs.dref();
          if (what && what->GetType() == EV_FLOWNODE)
          {
            what = ((EVO_FlowNode *)what)->GetSharedFlowNode();
          }
          if (what && what->GetType() == EV_SERMAP)
          {
            ewContext context(what->GetName());
            what = EV_CURTP->GetActiveLoadboard();
            ExamineObject(what, &context);
          }
          else
          {
            ewContext context(static_cast<UNO_TestGroup*>(tgroup->GetBasePointer()), EV_TESTGROUP);
            ExamineObject(what, &context); // 143787 MEM 2012-10-04 GeneratedFinder support
          }
        }
      }
      if (cell->FetchCellCacheType() == WX_OBJECT_CELL && ltxTable->HasA(cell, TestSheetTable::BLOCK_VALUE_ROW) && cache_col == BLOCK_METHOD_CELL && what != NULL && (what_type == EV_LIMIT_STRUCT))
      {

        wxMessageBox("We need to show the limittable editor here");
      }
    }
    break;

    case IDE_UTEST_FIND_LS_BY_NAME:
    {
      // show list of Limitstructs by name
      if (UnisonCanAccessSharedMemory() && tryShmLock)
      {
        UTL_LimitTable *limTab = (UTL_LimitTable *)EV_CURTP->GetActiveLimitTable();
        UTL_LimitTable::LimitNames names;
        if (limTab == NULL)
        {
          wxMessageBox("Active LimitTable not set");
          break;
        }
        limTab->GetUniqueLimitNames(names);
        TestWindow *editor = ltxTable->GetTestWindow();
        wxString str = ShowFinder(twin, names);
        if (str.Length() > 0)
        {

          ltxTable->SetValue(m_context_coords, str);
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table

          // massive changes. should cause a message to go round -- update now. We're not listening any more
        }
        //wxMessageBox (str);
      }
    }
    break;
    case IDE_UTEST_FIND_LS_BY_TESTNUM:
      if (UnisonCanAccessSharedMemory() && tryShmLock)
      {
        UTL_LimitTable *limTab = (UTL_LimitTable *)EV_CURTP->GetActiveLimitTable();
        UTL_LimitTable::TestNumbers tests;
        if (limTab == NULL)
        {
          SharedMemory::reverse_lock reverseShmLock;
          wxMessageBox("Active LimitTable not set.");

          break;
        }
        limTab->GetUniqueTestNumbers(tests);
        TestWindow *editor = ltxTable->GetTestWindow();
        wxString str = ShowFinder(twin, tests);
        if (str.Length() > 0)
        {
          ltxTable->SetValue(m_context_coords, str);
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
      break;
    case IDE_UTEST_FIND:
    case IDE_UTEST_RP_FIND:
    {
      ExprCacheCellWx *exprCell = (ExprCacheCellWx *)cell;
      if (cell->FetchCellCacheType() == WX_EXPR_CELL && (exprCell->FetchCellExprFund() != EXPR_OBJECT_REF &&
                                                         exprCell->FetchCellExprFund() != EXPR_ANY_OBJECT_REF))
      {
        if (exprCell->FetchCellExprFund() == EXPR_ENUM)
        {
          wxArrayString EnumItems;
          int enum_index = -1;
          int seed = 0;
          wxString seedString = exprCell->FetchCellDisplayStr();
          if (UnisonCanAccessSharedMemory() && tryShmLock)
          {
            UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
            Expr *ee = foo.GetExpr();
            ExprType etype = (ee) ? ee->GetExprType() : foo.GetExprType();

            // if this is an enum, show the single selection finder
            enum_index = etype.GetEnumIndex();
            int num_enums = ev_EnumNumberOfElements(enum_index);
            if (num_enums < 1)
            {
              return needs_update;
            }

            for (int ii = 0; ii < num_enums; ii++)
            {
              const char *str = ev_EnumGetFullElement(enum_index, ii);
              if (str && *str)
              {
                EnumItems.Add(str);
                if (!seedString.IsEmpty() && seedString.IsSameAs(str))
                {
                  seed = ii;
                }
              }
            }
          }
          wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Argument Enumeration"), EnumItems);
          dlog.SetSelection(seed);
          int returnCode = wxID_ANY;
          {
            SharedMemory::reverse_lock reverseShmLock;
            returnCode = dlog.ShowModal();
          }
          if (returnCode == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
          {
            wxString usersChoice = dlog.GetStringSelection();
            EnumStringToSelection(enum_index, usersChoice);
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
        }
        else if (exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
        {

          // bool will need to be updated appropriately (TRUE, FALSE)
          wxArrayString EnumItems;
          EnumItems.Add("TRUE");
          EnumItems.Add("FALSE");
          wxString seedString = exprCell->FetchCellDisplayStr();
          int seed = seedString.IsEmpty() || seedString.IsSameAs(wxT("TRUE"), false) ? 0 : 1;

          wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Argument Enumeration"), EnumItems);
          dlog.SetSelection(seed);
          int returnCode = wxID_ANY;
          {
            SharedMemory::reverse_lock reverseShmLock;
            returnCode = dlog.ShowModal();
          }
          if (returnCode == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
          {
            wxArrayInt inttypes;
            wxString usersChoice = dlog.GetStringSelection();
            ExprFundStringToSelection(EXPR_BOOLEAN, usersChoice, inttypes);
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
        }
        else if (exprCell->FetchCellExprFund() == EXPR_PIN)
        {
          Expr *ee = NULL;
          if (UnisonCanAccessSharedMemory() && tryShmLock)
          {
            UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
            ee = foo.GetExpr();
          }

          wxString pin_expr_string;

          // create the dialog from UnisonPinFinder subclass
          if (ewPinFinder(this, ee, pin_expr_string) == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
          {
            wxArrayInt inttypes;
            ExprFundStringToSelection(EXPR_PIN, pin_expr_string, inttypes);
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
        }
        else
        { // find spec expr
          Expr *ee = NULL;
          ExprType expr_type = 0;

          if (!UnisonCanAccessSharedMemory() || !tryShmLock) // is the semaphore avaliable?
          {
            return needs_update;
          }
          const ExprTypeArray *pArrTypes = NULL;
          // moved here because CLEARLY you cannot access DisplayCell without the semaphore ????
          // which is what was happening before I moved it.
          wxString expr_str = "";
          wxString value_str = "";
          // scope this
          {
            UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
            ee = foo.GetExpr();
            // get the exprType from the cell, not from the expression in the cell
            expr_type = foo.GetExprType();
            pArrTypes = foo.GetExprTypes();

            // moved here because CLEARLY you cannot access DisplayCell without the semaphore ????
            expr_str = (ee) ? ee->DisplayCell(ev_ShowExpr) : "";
            value_str = (ee) ? ee->DisplayCell(ev_ShowValue) : "";
          }

          wxString paramValueStr;
          // Create dialog from UnisonSpecFinder class - to select a spec parameter
          int answer = ewSpecFinder(this, expr_str, value_str, pArrTypes, expr_type, paramValueStr);
          if ((answer == wxID_OK) || (answer == wxID_APPLY) && UnisonCanAccessSharedMemory() && tryShmLock)
          {
            wxArrayInt inttypes;
            ExprFundStringToSelection(exprCell->FetchCellExprFund(), paramValueStr, inttypes);
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table

            //ltxTable->SetValue(m_context_coords, paramValueStr);
          }
        }
      }
      else if (cell->FetchCellCacheType() == WX_OBJECT_CELL || (cell->FetchCellCacheType() == WX_EXPR_CELL && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF ||
                                                                                                               exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)))
      {
        wxArrayString arrytypes;
        wxArrayInt inttypes;
        bool creationAllow = true;
        wxString seed = wxEmptyString;

        ObjectCacheCellWx *objCell = (ObjectCacheCellWx *)cell;
        bool needsAmperstand = false;

        if (cell->FetchCellCacheType() == WX_OBJECT_CELL && ltxTable->HasA(cell, TestSheetTable::BLOCK_VALUE_ROW) && cache_col == BLOCK_METHOD_CELL)
        {
          if (!UnisonCanExecGhost()) // must be READY to set a test method
          {
            event.Skip(false); // handle enough for wx purposes

            // WARNING!!! I really want to know AtSourceBreakpoint in this case to
            // provide a more accurate message as to why nothing happens here.
            wxLogMessage(wxT("Changing test values while at %s is not allowed."),
                         AtBreakpoint() ? wxT("a source breakpoint") : wxT("in this state"));
            return needs_update;
          }

          // if this is the exec cell, show the Object Finder w/ func descriptors and Methods
          arrytypes.Add("UTLFunction"); // updated names 2008-09-25 MEM
          arrytypes.Add("UTLTestMethod");
          arrytypes.Add(GetSureTestString().c_str());
          seed = cell->FetchCellDisplayStr();
        }
        else if (cell->FetchCellCacheType() == WX_OBJECT_CELL)
        {
          ev_type eType = (ev_type)objCell->FetchEvObjType();
          if (eType == EV_SERMAP)
            creationAllow = false;
          wxString eTypeName = ewObjectTypeName(eType);
          arrytypes.Add(eTypeName);
          seed = cell->FetchCellDisplayStr();
        }
        else if (cell->FetchCellCacheType() == WX_EXPR_CELL && UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
        {
          ev_type eType = (ev_type)exprCell->FetchEvObjType();
          if (eType == EV_SERMAP)
            creationAllow = false;
          needsAmperstand = true;

          // scope the sem lock
          {
            UTL_ToolCellData foo = tobj->GetCellData(block, row, col);
            // see if it is an array of restricted types
            const ExprTypeArray *pArrTypes = foo.GetExprTypes();
            Expr *ee = foo.GetExpr();

            if (ee != NULL)
            {
              // Not an Array, but may have restricted types.
              int nCount = ee->GetNumFixedTypes();

              if (nCount > 1)
              {
                // we have a restricted type -
                // we need to clear the existing set of types (just in case)
                // and create a names array that contains only the allowed types.
                // Assumption: the Object takes care of duplicates

                arrytypes.clear();
                // get the list of restricted types
                const ExprTypeArray &typArr(ee->GetFixedTypes());
                for (int n = 0; n < nCount; n++)
                {
                  // get each type, in order specified
                  // and add it to the list
                  //
                  const ExprType *exprType = ee->GetArrayType(n);
                  if (exprType != NULL)
                  {
                    // Add to list of allowed types
                    ev_type allowedType = exprType->GetObjectGroupType();
                    inttypes.Add(allowedType);
                    wxString eTypeName = ewObjectTypeName(allowedType);
                    arrytypes.Add(eTypeName);
                  }
                }
              }
              else
              {
                IncludeAllObjectTypes(exprCell, eType, inttypes, arrytypes);
              }

              // get the current value so we can seed the dialog.

              BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
              const BaseSymbol *what = bs.dref();
              if (what)
              {
                seed = what->GetName();
              }

            } // ee != NULL
            else if (pArrTypes != NULL)
            {

              // we have a restricted type -
              // we need to clear the existing set of types (just in case)
              // and create a names array that contains only the allowed types.
              // Assumption: the Object takes care of duplicates
              int nSize = pArrTypes->LargestDefined() + 1;

              arrytypes.clear();
              if (nSize > 1)
              {
                // get the list of restricted types
                BaseSharedShmP<ExprType> *pExprArr = pArrTypes->GetArray();

                for (int n = 0; n < nSize; n++)
                {
                  // get each type, in order specified
                  // and add it to the list
                  const ExprType *exprType = dynamic_cast<ExprType *>(pExprArr[n].dref());
                  if (exprType != NULL)
                  {
                    // Add to list of allowed types
                    ev_type allowedType = exprType->GetObjectGroupType();
                    inttypes.Add(allowedType);
                    wxString eTypeName = ewObjectTypeName(allowedType);
                    arrytypes.Add(eTypeName);
                  }
                }
              }
              else
              {
                // either no restrictions
                // this is repeated in ee!= NULL too - we have to have a better way
                // of keeping common code together.
                IncludeAllObjectTypes(exprCell, eType, inttypes, arrytypes);
              } // nSize <= 1
            }   // pArrTypes != NULL

          } // done with sem lock
        }
        wxArrayString objectList;

        int num_obj = 0;
        if (event.GetId() == IDE_UTEST_RP_FIND)
            num_obj = ewFindObjectName2(this, arrytypes, objectList, seed, creationAllow, false, true); // in ewObjectFinder.cpp
        else
            num_obj = ewFindObjectName2(this, arrytypes, objectList, seed, creationAllow, false); // in ewObjectFinder.cpp

        // invoke the object finder in single selection and non creation modes
        if (num_obj > 0 && UnisonCanAccessSharedMemory() && tryShmLock)
        {
          wxString objectName = objectList[0];

          // @prefix is reserved for limitStructs - no need to add & before these
          if (objectName.Mid(0, 1).Contains("@"))
            needsAmperstand = false;

          if (needsAmperstand && !objectName.IsEmpty())
          {
            objectName.sprintf(wxT("&%s"), objectList[0].c_str());
            ExprFundStringToSelection(exprCell->FetchCellExprFund(), objectName, inttypes);
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
          else
          {
            ltxTable->SetValue(m_context_coords, objectName);
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
          // massive changetoolCellData.GetObject()->GetNameSafe()s. should cause a message to go round
        }
      }
        else if (ltxTable->HasA(cell, TestSheetTable::DEVICE_SETUP_CELL) && m_context_coords.GetCol() == DEVICE_TASK_CELL)
        {
            wxArrayString TaskItems;
            for (auto & taskName : DeviceSetupLookup::getTaskNames())
                TaskItems.Add(taskName);
            wxString seedString = cell->FetchCellDisplayStr();
            int seed = 0;
            if (!seedString.IsEmpty())
            {
                int foundIdx = TaskItems.Index(seedString);
                if (foundIdx != wxNOT_FOUND)
                    seed = foundIdx;
            }
            wxSingleChoiceDialog dlog(this, wxT("Items:"), wxT("Task List"), TaskItems);
            dlog.SetSelection(seed);

            // create checkbox button and set value from IdeFrame
            // wxBoxSizer *boxSizer = (wxBoxSizer *)dlog.CreateTextSizer("");
            // wxCheckBox* checkboxButton = new wxCheckBox(&dlog, wxID_ANY, wxT("Auto Finder"));
            // boxSizer->Add(checkboxButton);
            // boxSizer->SetOrientation(wxHORIZONTAL);
            // boxSizer->SetDimension(15, 290, 50, 20);
            // IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
            // if (frame)
            //     checkboxButton->SetValue(frame->GetDeviceSetupAutoFinder());

            int answer = wxID_CANCEL;
            {
                SharedMemory::reverse_lock reverseShmLock;
                answer = dlog.ShowModal();
            }
            if (answer == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
            {
                wxString           usersChoice = dlog.GetStringSelection();
                ltxTable->SetValue(m_context_coords, usersChoice);
                needs_update = exVIEW_REASON_TEST_STRUCT;
            }
            // bool isChecked = (checkboxButton ? checkboxButton->GetValue() : false);
            // auto breakpointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
            // if (isChecked && answer == wxID_OK && !breakpointHelper->isStopped)
            // {
            //     deviceSetupDialogCallback = true;
            //     cachedContextCoords = m_context_coords;
            // }

            // if (frame)
            //     frame->SetDeviceSetupAutoFinder(isChecked);
        }
    }
    break;
    case IDE_UTEST_BLOCK_INSERT:
    {
      // if this an object cell, show the Object Finder
      wxArrayString arrytypes;
      arrytypes.Add("UTLFunction"); // updated names 2008-09-25 MEM
      arrytypes.Add("UTLTestMethod");
      arrytypes.Add(GetSureTestString().c_str());
      wxArrayString objectList;
      wxString message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");

      // invoke the object finder in single selection and non creation modes
      bool selectionOk = (!DoAllBlocksWarning(isInherited, message) && UnisonCanExecGhost() &&
                          ewFindObjectName2(this, arrytypes, objectList, wxEmptyString, UnisonCanExecGhost(), false) > 0);

      if (selectionOk && UnisonCanAccessSharedMemory() && tryShmLock)
      {
        bool succeeded = false;
        UUT_Block *blockRow = tobj->InsertBlock(block);
        if (blockRow)
        {
          succeeded = blockRow->PutExecObject(objectList[0].c_str());
        }
        if (succeeded)
        {
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
    }
    break;
    case IDE_UTEST_BLOCK_APPEND:
    {
      // if this an object cell, show the Object Finder
      wxArrayString arrytypes;
      arrytypes.Add("UTLFunction"); // updated names 2008-09-25 MEM
      arrytypes.Add("UTLTestMethod");
      arrytypes.Add(GetSureTestString().c_str());
      wxArrayString objectList;
      wxString message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");

      // invoke the object finder in single selection and non creation modes
      bool selectionOk = (!DoAllBlocksWarning(isInherited, message) && UnisonCanExecGhost() &&
                          ewFindObjectName2(this, arrytypes, objectList, wxEmptyString, UnisonCanExecGhost(), false) > 0);

      if (selectionOk && UnisonCanAccessSharedMemory() && tryShmLock)
      {
        bool succeeded = false;
        UUT_Block *blockRow = NULL;
        if (block + 1 < tobj->GetNumBlocks() - 1)
          blockRow = tobj->InsertBlock(block + 1);
        else
          blockRow = tobj->AppendBlock();

        if (blockRow)
        {
          succeeded = blockRow->PutExecObject(objectList[0].c_str());
        }
        if (succeeded)
        {
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
    }
    break;

      // 144853 MEM 2012-09-27
    case IDE_UTEST_BLOCK_MAKE_LOCAL:
    {
      wxString message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");
      if (!DoAllBlocksWarning(isInherited, message) && UnisonCanExecGhost() && tryShmLock)
      {
        // block Make local is an all or nothing operation

        TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
        if (editor && editor->GetView() && editor->GetView()->GetDocument())
        {
          ClearSelection(false);

          TestDocument *tdoc = (TestDocument *)editor->GetView()->GetDocument();
          auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));

          if (tgroup)
          {
            tgroup->MakeAllBlocksLocal();
          }
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
    }
    break;

    case IDE_UTEST_BLOCK_DELETE:
    {
      wxString message = wxT("This will make any of the TestGroup\\'s remaining blocks local. Ok to continue?");
      if (UnisonCanExecGhost() &&
          tryShmLock) // is the semaphore avaliable?)
      {
        wxArrayInt blockArray;

        if (GetSelectedTestBlocks(blockArray) && blockArray.GetCount() > 0) // is the semaphore avaliable?)
        {

          int answer = wxOK;

          if (!isInherited) // don't show this message if we are inheritied. We may have already shown a message
          {
            wxString message = blockArray.GetCount() > 1 ? wxT("Ok to delete the selected blocks? It cannot be undone")
                                                         : wxT("Ok to delete the block? It cannot be undone.");
            answer = wxMessageBox(message, _T("Confirm"), wxOK | wxCANCEL);
          }
          if (answer == wxOK && tryShmLock)
          {
            // for the delete, I want to go backwards so the indexing will remain the same
            for (int ii = blockArray.GetCount() - 1; ii >= 0; ii--)
            {
              tobj->DeleteBlock(blockArray[ii]);
            }

            TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
            if (editor && editor->GetView() && editor->GetView()->GetDocument())
            {
              ClearSelection(false);

              needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
            }
          }
        }
      }
    }
    break;

    case IDE_UTEST_HELP:
    {
      if (cell->GetSpareString2() != NULL)
      {
        wxString name = cell->FetchCellDisplayStr();
        wxString caption = wxString::Format(wxT("Test Args: %s"), name.c_str());
        wxString value = cell->GetSpareString2();
        //
        // create a dialog with an html window and an OK button
        wxDialog dlog(this, wxID_ANY, caption, wxDefaultPosition, wxSize(400, 300),
                      wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER);
        wxBoxSizer *dlogSizer = new wxBoxSizer(wxVERTICAL);
        wxHtmlWindow htmlWin(&dlog); // html display widget
        dlogSizer->Add(&htmlWin, wxSizerFlags().Expand().Border().Proportion(1));
        wxStaticLine line(&dlog);
        dlogSizer->Add(&line, wxSizerFlags().Expand().Border());
        wxButton okButton(&dlog, wxID_OK);
        dlogSizer->Add(&okButton, wxSizerFlags().Center().Border().Proportion(0));
        htmlWin.SetPage(value); // put our HTML code into the widget
        dlog.SetSizer(dlogSizer);
        SharedMemory::reverse_lock reverseShmLock;
        dlog.ShowModal();
      }
    }
    break;

    case IDE_UTEST_BLOCK_CLEAR:
    case IDE_UTEST_ENABLE:
    case IDE_UTEST_DISABLE:
    case IDE_UTEST_BLOCK_ENABLEALL:
    case IDE_UTEST_BLOCK_DISABLEALL:
    case IDE_UTEST_BLOCK_ALLCONTINUE_TRUE:
    case IDE_UTEST_BLOCK_ALLCONTINUE_FALSE:

      break;
    case IDE_UTEST_BLOCK_COPYTOALL:
    {
      UUT_Block *blockRow = NULL;
      {
        blockRow = tobj->GetBlock(block);
      }
      if (blockRow != NULL)
      {
        CopyToAllDataSource *src = new CopyToAllDataSource();
        if (src != NULL)
        {
          src->AddEntry("Enable", "Block Parameter", IDE_UTEST_BLOCK_COPY_ENABLE);
          src->AddEntry("Continue on Fail", "Block Parameter", IDE_UTEST_BLOCK_COPY_CONTINUEONFAIL);
          src->AddEntry("Wrap", "Display Attribute", IDE_UTEST_BLOCK_COPY_WRAP);
        }
        //dlg.SetDataProvider(src);
        CopyToAllDialog dlg(this, -1, src);
        dlg.SetSourceBlockName(blockRow->GetTitle());

        int returnCode = wxID_ANY;
        {
          SharedMemory::reverse_lock reverseShmLock;
          returnCode = dlg.ShowModal();
        }
        if (returnCode != wxID_CANCEL)
        {
          int nRetCode = dlg.GetReturnCode();
          if ((nRetCode != wxID_CANCEL) && (nRetCode > 0))
          {
            BlockProperties props;

            props = src->GetResults();

            // do processing here
            // we know how many "parameters" we passed in.
            // so we should know the sizoe of the props array
            // we iterate thru these items and select the entries chosen
            // to copy to other blocks in the test.

            if (props.empty() != true)
            {
              HandleCopyToAll(tobj, blockRow, props);
              needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
            }
          }
        }
        // deletion of src should delete other internal structures
        delete src;
      }

      //wxMessageBox ("Not Yet Implemented");
      // 1. Identify the block and Test -
      // 2. Identify the Wrap, COF and Enable properties of the block
      // 3. Copy the values and expressions into a temporary buffer
      // 4. Store a memento to reflect the current state/properties
      // 5. Launch the Widget that lets the user select the items to be copied
      //    (It needs to have access to the test (and the source block) objects
      // 6. In the handler for the "Copy to All" button in the widget,
      //    foreach (block in current test)
      //    	copy the selected value and/or expression(s)
      // 6.
      break;
    }
    case IDE_UTEST_BLOCK_WRAP:
      if (tryShmLock)
      {
        if (tobj->WrappingIsOn(block))
        {
          tobj->TurnWrappingOff(block);
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
        else
        {
          tobj->TurnWrappingOn(block);
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
      break;
    case IDE_UTEST_BLOCK_PARAMCHECK:
      if (tdoc && UnisonCanExecGhost() && tryShmLock)
      {
        auto fn = tdoc->GetFlowNode_no_sem();
        UUT_Block *blockRow = tobj->GetBlock(block);
        tobj->DoParamCheck(fn, blockRow);
        needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
      }
      break;
    case IDE_UTEST_BLOCK_INITIALIZE:
      if (tdoc && UnisonCanExecGhost() && tryShmLock)
      {
        auto fn = tdoc->GetFlowNode_no_sem();
        UUT_Block *blockRow = tobj->GetBlock(block);
        tobj->DoInitialize(fn, blockRow);
        needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
      }
      break;
    case IDE_UTEST_BLOCK_EXECUTE:
      if (tdoc && UnisonCanExecGhost() && tryShmLock)
      {
        auto fn = tdoc->GetFlowNode_no_sem();
        UUT_Block *blockRow = tobj->GetBlock(block);
        tobj->DoExecute(fn, blockRow);
      }
      break;

    case IDE_UTEST_BLOCK_PASTEINSERT:
    {
      wxString message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");
      if (!DoAllBlocksWarning(isInherited, message) && UnisonCanExecGhost() && tryShmLock)
      {
        UTL_UTestBlockClipboard::Paste(static_cast<UTL_UTest*>(tobj->GetFullyVisibleBasePtr()), block);

        TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
        if (editor && editor->GetView() && editor->GetView()->GetDocument())
        {
          ClearSelection(false);

          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
    }
    break;
    case IDE_UTEST_BLOCK_PASTEAPPEND:
    {
      wxString message = wxT("This will make ALL of the TestGroup\\'s blocks local. Ok to continue?");

      if (!DoAllBlocksWarning(isInherited, message) && UnisonCanExecGhost() && tryShmLock)
      {
        int blockRow = block + 1;

        if (blockRow > tobj->GetNumBlocks(false))
          blockRow = tobj->GetNumBlocks(false);

        UTL_UTestBlockClipboard::Paste(static_cast<UTL_UTest*>(tobj->GetFullyVisibleBasePtr()), blockRow);

        TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
        if (editor && editor->GetView() && editor->GetView()->GetDocument())
        {
          ClearSelection(false);

          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
    }
    break;
    case IDE_UTEST_BLOCK_CUT:
    {
      wxArrayInt blockArray;

      wxString message = wxT("This will make any of the TestGroup\\'s remaining blocks local. Ok to continue?");
      if (!DoAllBlocksWarning(isInherited, message) && GetSelectedTestBlocks(blockArray) && blockArray.GetCount() > 0) // is the semaphore avaliable?)
      {
        if (tryShmLock)
        {
          UTL_UTestBlockClipboard::Clear();

          // copy them all first
          for (int ii = 0; ii < blockArray.GetCount(); ii++)
          {
            UUT_Block *srcBlock = tobj->GetBlockIfFullyVisibleTest(blockArray[ii]);
            if (srcBlock)
            {
              UTL_UTestBlockClipboard::Copy(srcBlock);
            }
          }

          // for the delete, I want to go backwards so the indexing will remain the same
          for (int ii = blockArray.GetCount() - 1; ii >= 0; ii--)
          {
            tobj->DeleteBlock(blockArray[ii]);
          }

          TestWindow *editor = ltxTable->GetTestWindow(); // get its parent (x2)
          if (editor && editor->GetView() && editor->GetView()->GetDocument())
          {
            ClearSelection(false);
            needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
          }
        }
      }
    }
    break;
    case IDE_UTEST_ROWS_COPY:
        // For copying, we want the sheet row index.  Not the block row index.
        CopyCellRows(m_context_coords.GetRow());
    break;
    case IDE_UTEST_INSERT_COPIED_ROWS:
    {
        if (!ltxTable->DoAllBlocksWarning(m_context_coords, TestSheetTable::CELL_HAS_SIDE_EFFECTS))
        {
            if (UnisonCanAccessSharedMemory() && tryShmLock)
            {
                InsertCopiedCells(cell, block, row, col);
                needs_update = exVIEW_REASON_TEST_STRUCT;
            }
        }
    }
    break;
    }
  }
  else if (UnisonCanAccessSharedMemory())
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    switch (event.GetId())
    {
    case IDE_UTEST_CUT:
    case CUT_MENU_ID:
      if (tryShmLock)
      {
        CutCells();
        needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
      }
      break;
    case IDE_UTEST_COPY:
    case COPY_PRIMARY_MENU_ID:
      CopyCells();
      needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
      break;
    case IDE_UTEST_PASTE:
    case PASTE_MENU_ID:
      if (tryShmLock)
      {
        needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table

        int cache_row = 0, cache_col = 0;
        if (!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
            return needs_update;
        CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
        if (cell == nullptr)
            return needs_update;
        bool ignoreEmptyCells = false;
        if (ltxTable->HasA(cell, TestSheetTable::DEVICE_SETUP_CELL))
            ignoreEmptyCells = true;

        PasteCells(ignoreEmptyCells);
      }
      break;
    case IDE_UTEST_BLOCK_COPY:
    {
      wxArrayInt blockArray;
      if (GetSelectedTestBlocks(blockArray) && blockArray.GetCount() > 0) // is the semaphore avaliable?)
      {
        if (tryShmLock)
        {
          UTL_UTestBlockClipboard::Clear();

          // copy them all first
          for (int ii = 0; ii < blockArray.GetCount(); ii++)
          {
            UUT_Block *srcBlock = tobj->GetBlockIfFullyVisibleTest(blockArray[ii]);
            if (srcBlock)
            {
              UTL_UTestBlockClipboard::Copy(srcBlock);
            }
          }
          needs_update = exVIEW_REASON_TEST_STRUCT; // 157178 MEM 2015-06-11 rebuild setup table
        }
      }
    }
    break;
    }
  }

  // instruct event processing that we have dealt with this event
  // and to go away and never darken our doors again.
  event.Skip(false);
  return needs_update;
}

void TestSheet::InsertCopiedCells(CacheCellWx *cell, int block, int row, int col)
{
    TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
    if (ltxTable == nullptr || cell == nullptr)
        return;
    auto tobj = ltxTable->GetTest();
    LTXSheetCacheTable* ltxCacheTable = GetCacheTable();
    if (ltxCacheTable == nullptr || tobj == nullptr)
        return;

    // make sure data on the clipboard is text data
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (wxTheClipboard->Open() && tryShmLock)
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            // send command to paste data into cell, use the command processor for undo capability
            LTXTextDataObject clipData;
            if (wxTheClipboard->GetData(clipData))
            {
                bool isDeviceSetupData = ltxTable->HasA(cell, TestSheetTable::DEVICE_SETUP_CELL);
                int               nRows = 0, nCols = 0;
                wxArrayString     cellValues;
                wxString          clipString = clipData.GetText();
                wxStringTokenizer clipRowTokenizer(clipString, _T("\n"), wxTOKEN_RET_EMPTY_ALL);
                while (clipRowTokenizer.HasMoreTokens())
                {
                    nCols = 0;
                    wxStringTokenizer clipCellTokenizer(clipRowTokenizer.GetNextToken(), _T("\t"), wxTOKEN_RET_EMPTY_ALL);
                    while (clipCellTokenizer.HasMoreTokens())
                    {
                        cellValues.Add(clipCellTokenizer.GetNextToken());
                        ++nCols;
                    }
                    if (nCols > 0)
                    {
                        ++nRows;
                    }
                }
                if (isDeviceSetupData)
                {
                    bool changed = false;
                    if (tobj && nRows > 0)
                    {
                        changed = true;
                        for (int ii = 0; ii < nRows; ++ii)
                        {
                            // Recreate cell matrix once we are on the last row to be inserted
                            bool suppressCellMatrix = ((nRows - 1) != ii);
                            // AddDeviceSetupRow generates the unique tag name for us
                            tobj->AddDeviceSetupRow(block, row, col, false, suppressCellMatrix);
                        }
                    }
                    if (changed)
                    {
                        TestDocument *tdoc = ltxTable->GetTestDocument();
                        // Update everything so that things align
                        if (tdoc)
                            tdoc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_STRUCT);
                        wxSheetSelection sel;
                        // start sheet block column at 2 since group columns are at index 0 and tags are at index 1
                        wxSheetBlock     sheetBlock = wxSheetBlock(m_context_coords.GetRow(), 2, nRows, nCols);
                        sel.SelectBlock(sheetBlock);
                        ltxCacheTable->SetValue(sheetBlock, cellValues);
                    }
                }
            }
        }
        wxTheClipboard->Close();
    }
}

void TestSheet::HandleCopyToAll(PrivacyWrapper<UTL_UTest> tobj, UUT_Block *srcBlock, BlockProperties props)
{
  if (tobj == NULL)
  {
    return;
  }
  if (srcBlock == NULL)
  {
    return;
  }

  int srcBlockNum = srcBlock->GetBlockNumber();
  bool bWrapOn = tobj->WrappingIsOn(srcBlockNum);

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (tryShmLock)
  {
    int nTotBlocks = tobj->GetNumBlocks(false);

    for (int nBlk = 0; nBlk < nTotBlocks; nBlk++) // each block in Test
    {
      UUT_Block *block = tobj->GetBlock(nBlk);
      if (block == NULL)
        continue;
      if (block == srcBlock)
        continue;

      const char *strCOF = srcBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL);
      const char *strEnable = srcBlock->GetBuiltInArgExprStr(UUTB_BuiltInArgInfo::ENABLE);
      ///////////
      int nCount = props.size();

      // we could do away with this loop,
      // if we could get a map of selected
      for (int nprop = 0; nprop < nCount; nprop++)
      {
        if (props[nprop] == NULL)
          continue;
        if (((BlockProperty *)props[nprop])->bSelected == true)
        {
          switch (props[nprop]->nIndex)
          {
          case IDE_UTEST_BLOCK_COPY_WRAP:
            if (bWrapOn == true)
              tobj->TurnWrappingOn(nBlk);
            else
              tobj->TurnWrappingOff(nBlk);
            break;

          case IDE_UTEST_BLOCK_COPY_CONTINUEONFAIL:
            block->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::CONTINUE_ON_FAIL, strCOF);
            break;

          case IDE_UTEST_BLOCK_COPY_ENABLE:
            block->ChangeBuiltInArgExpr(UUTB_BuiltInArgInfo::ENABLE, strEnable);
            break;
          default:
            break;
          } // switch
        }
      }
      //////////

    } // for each block
  }   // if semaphore avail
}

// 143787 MEM 2012-10-04 GeneratedFinder support
wxArrayInt TestSheet::decodeMenuIndices(int encodedMenus)
{
  wxArrayInt decodedMenus;
  for (int ii = 0; ii < 32; ii++)
  {
    int which = 0x1 << ii;
    if (encodedMenus & which)
    {
      decodedMenus.Add(ii);
    }
  }
  return decodedMenus;
}

void TestSheet::ShowContextMenu(wxWindow *eventWindow, const wxPoint &pos, const wxSheetCoords &coords)
{
    bool hasContext = false;
    bool canMakeLocal = false;

    TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
    if (ltxTable == NULL || eventWindow == NULL)
        return;

    CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
    TestSheetAdapter *adapter = ltxTable->GetTestSheetAdapter();

    if (cacheTable == NULL || adapter == NULL)
        return;

    int cache_row = 0, cache_col = 0;
    if (!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
        return;

    CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell == NULL)
        return;

    TestEditorView *view = NULL;
    TestDocument *tdoc = NULL;
    TestWindow *twin = GetTestWindow();
    if (twin)
    {
        view = (TestEditorView *)twin->GetView();
        if (view)
        {
            tdoc = (TestDocument *)view->GetDocument();
            hasContext = (tdoc && tdoc->GetTestGroup() != NULL);
            canMakeLocal = (tdoc && tdoc->IsBlocksInherited(true));
        }
    }

    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
    bool canExecGhost = UnisonCanExecGhost(); // must be READY
    bool compileInProgress = UnisonCompileInProcess();

    bool isLast = ltxTable->HasA(cell, TestSheetTable::FAKE_LAST_ROW);

    // set up the sheet context prior to causing the menu event
    m_context_point = pos;     // point where the context menu was popped.
    m_context_coords = coords; // coords where the context menu was popped.

    bool isSelecting = AdjustRightMouseSelection(m_context_coords);
    wxMenu menu;
    wxMenuItem *item = nullptr;
    if (ltxTable->HasA(cell, TestSheetTable::BLOCK_HEADING_ROW))
    {
        menu.SetTitle(_T("Block Operations"));
        item = menu.Append(IDE_UTEST_BLOCK_INSERT, _T("Insert Before..."));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !isSelecting);

        item = menu.Append(IDE_UTEST_BLOCK_APPEND, _T("Insert After..."));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !isSelecting);

        item = menu.Append(IDE_UTEST_BLOCK_DELETE, _T("Delete..."));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !isLast);

        // 144853 MEM 2012-09-27
        item = menu.Append(IDE_UTEST_BLOCK_MAKE_LOCAL, _T("Make All Blocks Local"));
        menu.Enable(item->GetId(), canMakeLocal && canExecGhost && !compileInProgress && !isLast);

        bool hasTestClipboard = false;
        {
            SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
            if (tryShmLock)
                hasTestClipboard = !UTL_UTestBlockClipboard::IsEmpty();
        }

        menu.AppendSeparator();
        item = menu.Append(IDE_UTEST_BLOCK_CUT, _T("Block Cut"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isSelecting && !isLast);
        item = menu.Append(IDE_UTEST_BLOCK_COPY, _T("Block Copy"));
        menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && !isLast);
        item = menu.Append(IDE_UTEST_BLOCK_PASTEINSERT, _T("Block Paste (Before)"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && hasTestClipboard);
        item = menu.Append(IDE_UTEST_BLOCK_PASTEAPPEND, _T("Block Paste (After)"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && hasTestClipboard);

        menu.AppendSeparator();
        item = menu.Append(IDE_UTEST_BLOCK_PARAMCHECK, _T("ParamCheck"));
        menu.Enable(item->GetId(), hasContext && canExecGhost && !compileInProgress && !isLast && !isSelecting);
        item = menu.Append(IDE_UTEST_BLOCK_INITIALIZE, _T("Initialize"));
        menu.Enable(item->GetId(), hasContext && canExecGhost && !compileInProgress && !isLast && !isSelecting);
        item = menu.Append(IDE_UTEST_BLOCK_EXECUTE, _T("Execute"));
        menu.Enable(item->GetId(), hasContext && canExecGhost && !compileInProgress && !isLast && !isSelecting);

        menu.AppendSeparator();
        item = menu.AppendCheckItem(IDE_UTEST_BLOCK_WRAP, _T("Wrap"));
        menu.Enable(item->GetId(), !isLast && coords.GetCol() == BLOCK_TITLE_CELL && canAccessSharedMemory);
        if (menu.IsEnabled(item->GetId()))
            menu.Check(item->GetId(), ltxTable->HasA(cell, TestSheetTable::BLOCK_WRAPPED));

        item = menu.AppendCheckItem(IDE_UTEST_BLOCK_COPYTOALL, _T("Copy To All ..."));
        menu.Enable(item->GetId(), !isLast && coords.GetCol() == BLOCK_TITLE_CELL && canAccessSharedMemory);
    }
    else if (ltxTable->HasA(cell, TestSheetTable::BREAKPOINT_CELL))
    {
        menu.SetTitle(_T("Block Breakpoint"));
        item = menu.Append(IDE_BREAKPOINT_BUTTON, _T("Breakpoint..."));
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && hasContext);
    }
    else if (cell->FetchCellCacheType() == WX_EXPR_CELL)
    {
        ExprCacheCellWx *exprCell = (ExprCacheCellWx *)cell;
        menu.SetTitle(_T("Block Expression"));

        if (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)
        {
            item = menu.Append(IDE_UTEST_EXAMINE, _T("Examine..."));
            menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists() && !isSelecting);
        }

        if (view && ltxTable->HasAStringFinder(exprCell->FetchCellExprFund()))
        {
            wxArrayInt menuIndices = decodeMenuIndices(exprCell->GetSpare2());

            for (int ii = 0; ii < menuIndices.GetCount(); ii++)
            {
                int menu_id = IDE_UTEST_STRING_FINDER_0 + menuIndices[ii];
                wxString menuString = view->GetContextMenu(menuIndices[ii]);
                if (!menuString.IsEmpty())
                {
                    item = menu.Append(menu_id, menuString);
                    menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));
                }
            }
        }
        else if (!(exprCell->FetchExprAttribute() & UTL_ToolCellInfo::OUTPUT_VALUE))
        {
            if (exprCell->FetchEvObjType() == EV_LIMIT_STRUCT)
            {
                item = menu.Append(IDE_UTEST_FIND_LS_BY_NAME, _T("Find by Name..."));
                menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));
                item = menu.Append(IDE_UTEST_FIND_LS_BY_TESTNUM, _T("Find by Test Number..."));
                menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));
            }
            else
            {
                // find must be of enum type
                bool isEnabled = (!compileInProgress && canAccessSharedMemory && !ltxTable->HasA(cell, TestSheetTable::NOT_EDITABLE) && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));
                item = menu.Append(IDE_UTEST_FIND, _T("Find..."));
                menu.Enable(item->GetId(), isEnabled);
            }
        }

        {
            bool isEnabled = (canAccessSharedMemory && exprCell->FetchCellExprExists() && !isSelecting && !ltxTable->HasA(cell, TestSheetTable::NOT_EDITABLE));
            item = menu.Append(IDE_UTEST_EXPR, _T("Expr..."));
            menu.Enable(item->GetId(), isEnabled);   
        }

        DoGroupMenuItems(&menu, cell);

        // to cut or copy, you must have something there.
        menu.AppendSeparator();
        item = menu.Append(IDE_UTEST_CUT, _T("Cut"));
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && exprCell->FetchCellExprExists());
        item = menu.Append(IDE_UTEST_COPY, _T("Copy"));
        menu.Enable(item->GetId(), canAccessSharedMemory && exprCell->FetchCellExprExists());
        item = menu.Append(IDE_UTEST_PASTE, _T("Paste"));
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && wxTheClipboard->IsSupported(wxDF_TEXT));

        if (ltxTable->HasA(cell, TestSheetTable::CONTAINS_DESCRIPTION))
        {
            menu.AppendSeparator();
            item = menu.Append(IDE_UTEST_HELP, _T("Parameter Comments..."));
            menu.Enable(item->GetId(), !compileInProgress && !isSelecting);
        }
    }
    else if (cell->FetchCellCacheType() == WX_OBJECT_CELL)
    {
            ObjectCacheCellWx *objCell = (ObjectCacheCellWx *)cell;
            // For now, just do the DUSetup checks
            auto objType = objCell->FetchEvObjType();
            if (objType == EV_DEVICE_SETUP)
                menu.SetTitle(_T("Device Setup"));
            else
                menu.SetTitle(_T("Block Method"));

            item = menu.Append(IDE_UTEST_EXAMINE, _T("Examine Source..."));
            menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && objCell->FetchObjectExists());

            if (ltxTable->HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL))
            {
                item = menu.Append(IDE_UTEST_RP_FIND, _T("Find..."));
                menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
                AppendResultsProcessingOptions(&menu, cell);
            }
            else
            {
                item = menu.Append(IDE_UTEST_FIND, _T("Find..."));
                menu.Enable(item->GetId(), canExecGhost && !compileInProgress);
            }

            // to cut or copy, you must have something there.
            menu.AppendSeparator();
            item = menu.Append(IDE_UTEST_CUT, _T("Cut")); // can't cut the method while running
            menu.Enable(item->GetId(), !compileInProgress && canExecGhost && objCell->FetchObjectExists());
            item = menu.Append(IDE_UTEST_COPY, _T("Copy"));
            menu.Enable(item->GetId(), canAccessSharedMemory && objCell->FetchObjectExists());
            item = menu.Append(IDE_UTEST_PASTE, _T("Paste"));
            menu.Enable(item->GetId(), !compileInProgress && canExecGhost && wxTheClipboard->IsSupported(wxDF_TEXT));
    }
    else if (ltxTable->HasA(cell, TestSheetTable::PARAM_HEADING_ROW) && ltxTable->HasA(cell, TestSheetTable::CONTAINS_DESCRIPTION))
    {
        menu.SetTitle(_T("Parameters"));
        item = menu.Append(IDE_UTEST_HELP, _T("Parameter Comments..."));
        menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && !isSelecting);
    }
    else if (ltxTable->HasA(cell, TestSheetTable::BLOCK_VALUE_ROW) && coords.GetCol() == BLOCK_TITLE_CELL)
    {
        menu.SetTitle(_T("Block Title"));
        item = menu.Append(IDE_UTEST_BLOCK_CLEAR, _T("Clear"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
        menu.Enable(item->GetId(), false);

        menu.AppendSeparator();
        item = menu.Append(IDE_UTEST_BLOCK_INSERT, _T("Insert Before..."));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isSelecting);
        item = menu.Append(IDE_UTEST_BLOCK_APPEND, _T("Insert After..."));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isSelecting);

        item = menu.Append(IDE_UTEST_BLOCK_DELETE, _T("Delete..."));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isLast);

        item = menu.Append(IDE_UTEST_BLOCK_MAKE_LOCAL, _T("Make All Blocks Local"));
        menu.Enable(item->GetId(), canMakeLocal && canExecGhost && !compileInProgress && !isLast);

        menu.AppendSeparator();
        item = menu.Append(IDE_UTEST_BLOCK_CUT, _T("Block Cut"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isSelecting && !isLast);
        item = menu.Append(IDE_UTEST_BLOCK_COPY, _T("Block Copy"));
        menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && !isLast);
        item = menu.Append(IDE_UTEST_BLOCK_PASTEINSERT, _T("Block Paste (Before)"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isSelecting);
        item = menu.Append(IDE_UTEST_BLOCK_PASTEAPPEND, _T("Block Paste (After)"));
        menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isSelecting);

        menu.AppendSeparator();
        item = menu.Append(IDE_UTEST_BLOCK_PARAMCHECK, _T("ParamCheck"));
        menu.Enable(item->GetId(), hasContext && canExecGhost && !compileInProgress && !isSelecting && !isLast && !isSelecting);
        item = menu.Append(IDE_UTEST_BLOCK_INITIALIZE, _T("Initialize"));
        menu.Enable(item->GetId(), hasContext && !isSelecting && !compileInProgress && canExecGhost && !isLast && !isSelecting);
        item = menu.Append(IDE_UTEST_BLOCK_EXECUTE, _T("Execute"));
        menu.Enable(item->GetId(), hasContext && !isSelecting && !compileInProgress && canExecGhost && !isLast && !isSelecting);
    }
    else if (ltxTable->HasA(cell, TestSheetTable::DEVICE_SETUP_CELL) && ltxTable->HasA(cell, TestSheetTable::VALUE_STRING))
    {
            menu.SetTitle(_T("Cell operations"));

            if (coords.GetCol() == DEVICE_TASK_CELL)
            {
                item = menu.Append(IDE_UTEST_FIND, _T("Find..."));
                menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting);
            }

            DoGroupMenuItems(&menu, cell);

            bool bSpecialFlag = strlen(cell->FetchCellDisplayStr());
            menu.AppendSeparator();
            item = menu.Append(CUT_MENU_ID, _T("Cut"));
            menu.Enable(item->GetId(), canAccessSharedMemory && bSpecialFlag);
            item = menu.Append(COPY_PRIMARY_MENU_ID, _T("Copy"));
            menu.Enable(item->GetId(), canAccessSharedMemory && bSpecialFlag);
            item = menu.Append(PASTE_MENU_ID, _T("Paste"));
            menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && wxTheClipboard->IsSupported(wxDF_TEXT));
    }
    else if (ltxTable->HasA(cell, TestSheetTable::PARAM_VALUE_ROW) && ltxTable->HasA(cell, TestSheetTable::VALUE_STRING))
    {
        menu.SetTitle(_T("Block String"));

        DoGroupMenuItems(&menu, cell);

        // to cut or copy, you must have something there.
        menu.AppendSeparator();
        item = menu.Append(IDE_UTEST_CUT, _T("Cut"));
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && strlen(cell->FetchCellDisplayStr()));
        item = menu.Append(IDE_UTEST_COPY, _T("Copy"));
        menu.Enable(item->GetId(), canAccessSharedMemory && strlen(cell->FetchCellDisplayStr()));
        item = menu.Append(IDE_UTEST_PASTE, _T("Paste"));
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && wxTheClipboard->IsSupported(wxDF_TEXT));

    }
    else if (ltxTable->HasA(cell, TestSheetTable::SURE_TEST_BREAKPOINT))
        DoGroupMenuItems(&menu, cell);

    AddReExecuteMenus(&menu, cell);
    // Only display menu if we actually have items in it
    if (menu.GetMenuItemCount() > 0)
        eventWindow->PopupMenu(&menu, pos.x, pos.y);

    m_context_point = wxPoint(-1, -1);                                // point where the context menu was popped.
    m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}

void TestSheet::AddReExecuteMenus(wxMenu* menu, CacheCellWx* cell)
{
    TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
    // If we right clicked on a header cell, don't add execute buttons to context menu
    if (!ltxTable || ltxTable->HasA(cell, TestSheetTable::PARAM_HEADING_ROW))
        return;

    TestDocument *tdoc = ltxTable->GetTestDocument();
    PrivacyWrapper<UTL_UTest> uTest = (tdoc ? tdoc->GetUTest_no_sem() : nullptr);
    if (!tdoc || !uTest)
        return;

    int blockIndex = cell->GetBlockId();
    int row = EXTRACT_ROW(cell);
    int column = EXTRACT_COL(cell);
    
    UUT_Block* block = uTest->GetBlock(blockIndex);
    if (!block || !block->GetIsSureTest())
        return;

    auto breakpointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
    // bool canExecGhost = UnisonCanExecGhost();
    bool compileInProgress = UnisonCompileInProcess();
    // The cell HasA's should be mutually exclusive
    bool isArrayOfCell = ltxTable->HasA(cell, TestSheetTable::ARRAY_OF_GROUP);
    bool isDeviceSetupCell = ltxTable->HasA(cell, TestSheetTable::DEVICE_SETUP_CELL);
    bool isEntryDeviceSetupCell = (static_cast<UUT_Block::Section>(block->GetCurrentSection(row, column)) == UUT_Block::Section::Setup);
    bool isResultsProcessingCell = ltxTable->HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL);
    bool isSureTestBreakpoint = ltxTable->HasA(cell, TestSheetTable::SURE_TEST_BREAKPOINT);

    bool isEntryDeviceSetupStop = (breakpointHelper->section == UUT_Block::Section::Setup);
    bool isExecStop = (breakpointHelper->section == UUT_Block::Section::Exec);
    bool isResultsProcessingStop = (breakpointHelper->section == UUT_Block::Section::ResultsProcessing);
    bool isExitDeviceSetupStop = (breakpointHelper->section == UUT_Block::Section::ExitSetup);
    bool isAfterTestStop = (breakpointHelper->section == UUT_Block::Section::AfterTest);
    bool threeWayStop = (isExecStop || isResultsProcessingStop || isAfterTestStop);
    bool isSameBlock = (breakpointHelper->blockNumber == block->GetBlockNumber());

    wxMenuItem *item = nullptr;
    bool isLast = ltxTable->HasA(cell, TestSheetTable::FAKE_LAST_ROW);
    if (isDeviceSetupCell && isEntryDeviceSetupCell && !isLast)
    {
        bool isEnabled = (breakpointHelper->isStopped && !isEntryDeviceSetupStop && !isExitDeviceSetupStop && isSameBlock);
        menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_DS_EXECUTE, _T("Execute DeviceSetup"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && isEnabled);
    }
    else if (isArrayOfCell && !isLast)
    {
        bool isEnabled = (breakpointHelper->isStopped && threeWayStop && isSameBlock);
        if (cell->FetchCellCacheType() == WX_EXPR_CELL && !isLast && block && block->GetIsSureTest())
        {
            menu->AppendSeparator();
            item = menu->Append(IDE_UTEST_VALUE_DISPLAY, _T("Display Value..."));
            menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
        }

        menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_ROW_EXECUTE, _T("Execute Row"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && isEnabled);

        menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_ROW_DEBUG, _T("Debug"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && isEnabled);
        item = menu->Append(IDE_UTEST_ROW_DEBUG_EXECUTE, _T("Debug And Execute Row"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && isEnabled);
    }
    else if (isResultsProcessingCell && !isLast)
    {
        bool isEnabled = (breakpointHelper->isStopped && threeWayStop && isSameBlock);
        menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_RP_EXECUTE, _T("Execute Row"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && isEnabled);
    }
    else if (isSureTestBreakpoint && cell->GetSpareString1() && strcmp(cell->GetSpareString1(), "AfterTest") == 0)
    {
        bool isEnabled = (breakpointHelper->isStopped && isAfterTestStop && isSameBlock);
        menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_REXECUTE_BLOCK, _T("Execute Block"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && isEnabled);
    }
}

void TestSheet::DoGroupMenuItems(wxMenu* menu, CacheCellWx* cell)
{
    TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProgress = UnisonCompileInProcess();
    auto breakpointHelper = std::unique_ptr<ActiveBreakPointHelper>(new ActiveBreakPointHelper());
    TestDocument *tdoc = ltxTable->GetTestDocument();
    PrivacyWrapper<UTL_UTest> uTest = (tdoc ? tdoc->GetUTest_no_sem() : nullptr);
    if (!tdoc || !uTest)
        return;

    int blockIndex = cell->GetBlockId();
    int row = EXTRACT_ROW(cell);
    int column = EXTRACT_COL(cell);
    
    UUT_Block* block = uTest->GetBlock(blockIndex);
    if (!block)
        return;

    wxMenuItem *item = nullptr;
    // The cell HasA's should be mutually exclusive
    bool isArrayOfCell = ltxTable->HasA(cell, TestSheetTable::ARRAY_OF_GROUP);
    bool isDeviceSetupCell = ltxTable->HasA(cell, TestSheetTable::DEVICE_SETUP_CELL);
    bool isResultsProcessingCell = ltxTable->HasA(cell, TestSheetTable::RESULT_PROCESSING_CELL);
    bool isSureTestBreakpoint = ltxTable->HasA(cell, TestSheetTable::SURE_TEST_BREAKPOINT);
    bool isLast = ltxTable->HasA(cell, TestSheetTable::FAKE_LAST_ROW);
    bool isSameBlock = (breakpointHelper->blockNumber == block->GetBlockNumber());

    bool menuContainsItems = (menu->GetMenuItemCount() > 0);
    if (isArrayOfCell)
    {
        if (menuContainsItems)
            menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_ROW_INSERT, _T("Insert Row"));
        menu->Enable(item->GetId(), canExecGhost && !compileInProgress);
        item = menu->Append(IDE_UTEST_ROW_APPEND, _T("Append Row"));
        menu->Enable(item->GetId(), canExecGhost && !compileInProgress);
        item = menu->Append(IDE_UTEST_ROW_DELETE, _T("Delete Row"));
        menu->Enable(item->GetId(), canExecGhost && !compileInProgress && !isLast);

        if (isSureTestBreakpoint)
        {
            menu->AppendSeparator();
            item = menu->Append(IDE_UTEST_FAILONLY_TOGGLE_BP, _T("Toggle Fail Only Breakpoint"));
        }
    }
    else if (isDeviceSetupCell)
    {
        bool additionalCheck = (breakpointHelper->isStopped && (breakpointHelper->section == UUT_Block::Section::Setup || !isSameBlock) ? false : true);
        if (menuContainsItems)
            menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_DS_ROW_INSERT, _T("Insert Row"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && additionalCheck);
        item = menu->Append(IDE_UTEST_DS_ROW_APPEND, _T("Append Row"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && additionalCheck);
        item = menu->Append(IDE_UTEST_DS_ROW_DELETE, _T("Delete Row"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && additionalCheck);

        menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_ROWS_COPY, _T("Copy Row(s)"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && additionalCheck);
        item = menu->Append(IDE_UTEST_INSERT_COPIED_ROWS, _T("Insert Copied Row(s)"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress && additionalCheck);
    }
    else if (isResultsProcessingCell)
        AppendResultsProcessingOptions(menu, cell);
    else if(isSureTestBreakpoint && cell->GetSpareString1() && strcmp(cell->GetSpareString1(), "AfterTest") == 0)
    {
        if (menuContainsItems)
            menu->AppendSeparator();
        bool isAfterTestSectionStop = (breakpointHelper->isStopped && breakpointHelper->section == UUT_Block::Section::AfterTest);
        item = menu->Append(IDE_UTEST_FAILONLY_TOGGLE_BP, _T("Toggle Fail Only Breakpoint"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
    }
}

void TestSheet::OnCellLeftUp(wxSheetEvent &ev)
{
  if (HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    // Block +/- handler
    TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
    if (ltxTable == NULL)
    {
      return;
    }

    auto tobj = ltxTable->GetTest();
    CacheTableWx *cacheTable = ltxTable->GetCacheTablePtr();
    TestSheetAdapter *adapter = ltxTable->GetTestSheetAdapter();
    if (cacheTable == NULL || adapter == NULL || tobj == NULL)
    {
      return;
    }

    m_context_coords = GetGridCursorCell();
    int cache_row = 0, cache_col = 0;
    if (!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    m_context_coords = ev.GetCoords();
    if (!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell == NULL)
    {
      return;
    }
    int blockId = cell->GetBlockId();
    int row = EXTRACT_ROW(cell);
    int col = EXTRACT_COL(cell);

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (cell->FetchCellCacheType() == WX_META_CELL && ltxTable->HasA(cell, TestSheetTable::BLOCK_VALUE_ROW) && ev.GetCoords().GetCol() == BLOCK_TITLE_CELL && tryShmLock)
    {

      if (UnisonCompileInProcess())
      {
        UnisonSetStatusText(wxT("Please wait for the compilation to finish"), USTATUS_LONG);
        return;
      }

      bool isOpen = tobj->IsOpen(blockId);
      if (isOpen)
        tobj->Close(blockId);
      else
        tobj->Open(blockId);
    }
    else if (cell->FetchCellCacheType() == WX_META_CELL && ltxTable->HasA(cell, TestSheetTable::DEVICE_SETUP_CELL) && ltxTable->HasA(cell, TestSheetTable::COLLAPSIBLE) && ev.GetCoords().GetCol() == TAG_CELL_COLUMN && tryShmLock)
    {
        UUT_Block* block = tobj->GetBlock(blockId);
        if (block)
        {
            bool isOpen = block->IsDeviceSetupExpanded(row, col);
            if (isOpen)
                block->CloseDeviceSetup(row, col);
            else
                block->OpenDeviceSetup(row, col);
        }
    }
    else if (cell->FetchCellCacheType() == WX_META_CELL && ltxTable->HasA(cell, TestSheetTable::SURE_TEST_BREAKPOINT) && ev.GetCoords().GetCol() == TAG_CELL_COLUMN && tryShmLock)
    {
        UUT_Block* block = tobj->GetBlock(blockId);
        if (block)
            block->ToggleSureTestBreakpoint(row, col, ev.ControlDown()); // If ctrl is down, then we're toggling for a fail only breakpoint
    }
  }
}

void TestSheet::AppendResultsProcessingOptions(wxMenu* menu, CacheCellWx* cell)
{
    wxMenuItem* item = nullptr;
    TestSheetTable *ltxTable = (TestSheetTable *)GetTable();
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProgress = UnisonCompileInProcess();

    if (menu->GetMenuItemCount() > 0)
        menu->AppendSeparator();
    item = menu->Append(IDE_UTEST_RP_ROW_INSERT, _T("Insert Row"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress);
    item = menu->Append(IDE_UTEST_RP_ROW_APPEND, _T("Append Row"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress);
    item = menu->Append(IDE_UTEST_RP_ROW_DELETE, _T("Delete Row"));
    menu->Enable(item->GetId(), canExecGhost && !compileInProgress);

    if (ltxTable->HasA(cell, TestSheetTable::SURE_TEST_BREAKPOINT))
    {
        menu->AppendSeparator();
        item = menu->Append(IDE_UTEST_FAILONLY_TOGGLE_BP, _T("Toggle Fail Only Breakpoint"));
        menu->Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
    }
}
///////////////////////  TestFinderContext ///////////////////////////////////////////////

TestFinderContext::TestFinderContext(PrivacyWrapper<UTL_UTest> tobj, int which_finder, int block, int row, int col)
    : FinderContext(tobj->GetFullyVisibleBasePtr(), which_finder), _block(block), _row(row), _col(col)
{
}

// get the cell's expression from the test object
Expr *TestFinderContext::GetCellExpr()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (_bs && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if (_bs->GetType() == EV_UTEST)
    {
      PrivacyWrapper<UTL_UTest> tobj = (UTL_UTest *)_bs;
      UTL_ToolCellData foo = tobj->GetCellData(_block, _row, _col);
      return foo.GetExpr();
    }
  }
  return NULL;
}

// get the evo test object so we get the right thing for functioncall (needs to be able to deal with cctest) -
// just so it doesn't choke on it NOT that it has to support it.
PrivacyWrapper<EVO_Test> TestFinderContext::GetTestObject()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (_bs && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if (_bs->GetType() == EV_UTEST)
    {
      return PrivacyWrapper<EVO_Test>(static_cast<EVO_Test *>(_bs));
    }
  }
  return NULL;
}

// returns the caption string from the object
wxString TestFinderContext::GetCaption()
{
  if (_finderMetaData)
  {
    auto tobj = GetTestObject();
    return _finderMetaData->GetCaption((EVO_Test *)tobj->GetFullyVisibleBasePtr());
  }
  return wxEmptyString;
}

// checks if we need a test object in order to run this finder.
bool TestFinderContext::ShowsRequiresTestObject()
{
  if (_finderMetaData)
  {
    auto tobj = GetTestObject();
    if (tobj != NULL)
    {
      return false; // we don't even need to check if this requires a test object since we already have one.
    }

    int numberOfLists = GetNumberOfLists();
    for (int ii = 0; ii < numberOfLists; ii++)
    {
      if (_finderMetaData->FinderRequiresTestObject(ii, true))
        return true;
    }
  }
  return false;
}

// gets an array of strings from the object that are the contents of the list indexed by which
ExprFinderListEntryArray *TestFinderContext::GetListEntries(int which, Expr *expr)
{
  if (_finderMetaData)
  {
    auto tobj = GetTestObject();
    return _finderMetaData->GetListEntries(which, expr, (EVO_Test *)tobj->GetFullyVisibleBasePtr());
  }
  return NULL;
}

//================================================================================================
// 145634 vsargsya 2013_11_07

BEGIN_EVENT_TABLE(TestSetupSheet, BaseSetupSheet)
EVT_MENU_RANGE(IDE_POPUP_TESTLIST_FIRST, IDE_POPUP_TESTLIST_LAST, TestSetupSheet::OnCommand)
EVT_MENU_RANGE(CUT_MENU_ID, PASTE_MENU_ID, TestSetupSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN(wxID_ANY, TestSetupSheet::OnCellRightDown)
END_EVENT_TABLE()

IMPLEMENT_CLASS(TestSetupSheet, BaseSetupSheet)
TestSetupSheet::TestSetupSheet(wxWindow *parent, wxWindowID id, const wxPoint &pos,
                               const wxSize &size, signed int style, const wxString &name)
    : BaseSetupSheet(parent, id, pos, size, style, name)
{
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord);
}

TestSetupSheet::~TestSetupSheet()
{
}

TestWindow *TestSetupSheet::GetTestWindow()
{
  UnisonBarPanel *barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return (TestWindow *)barPanel->GetParentBarManager()->GetParent();
}

void TestSetupSheet::DoSheetDoubleClickEvent(wxSheetEvent &event)
{
  if (!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if (frame == NULL)
    return;

  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)GetTable();
  if (setupTable == NULL)
    return;

  wxSheetSelection sel = GetEffectiveSelection();

  if (sel.GetCount() != 1)
  {
    UnisonSetStatusText(wxString::Format("Non-contiguous block operations is not supported"));
    return;
  }

  wxSheetBlock block = sel.GetBlock(0);

  if (block.GetWidth() != 1)
  {
    UnisonSetStatusText(wxString::Format("Multi-type operations is not supported"));
    return;
  }

  CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();
  TestSetupSheetAdapter *adapter = (TestSetupSheetAdapter *)setupTable->GetSetupSheetAdapter();

  int cache_row = 0, cache_col = 0;
  wxSheetCoords coords = event.GetCoords();
  if (!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    return;

  m_context_coords = coords; // coords where the context menu was popped.

  // get the cell and see what's in it
  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell == NULL)
    return;

  if (!UnisonCanAccessSharedMemory())
  {
    frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  TestDocument *tdoc = (TestDocument *)setupTable->GetDocument();
  if (!tdoc)
    return;

  auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));

  if (cell->FetchCellCacheType() == WX_OBJECT_CELL)
  {
    if (cache_col == TEST_SETUP_MISC_VALUE)
    {
      if (cache_row == TEST_SETUP_MISC_RESULT_EXP)
      {
        GetTestWindow()->DoGlobalResultDialog();
        tdoc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);
      }
      else if (cache_row == TEST_SETUP_MISC_INHERIT)
      {
        auto inheritsFrom = tgroup->GetInheritsFrom();
        if (inheritsFrom)
          ExamineObject(static_cast<UNO_TestGroup*>(inheritsFrom->GetBasePointer()), NULL);
        else
          InheritTestGroup(m_context_coords);
      }
      return;
    }

    const SetupListDataArray &setupArray = setupTable->GetSetupData();
    SetupListData *setupListData = NULL;

    if (cache_row > 0 && cache_col <= TEST_SETUP_EXIT_OBJECT)
    {
      int index = adapter->ColToObj(cache_col);
      if (index != -1)
        setupListData = setupArray[index];
    }

    if (setupListData)
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (tryShmLock)
      {
        const BaseSymbol *baseSymbol = setupListData->GetObject(adapter->RowToObj(cache_row));

        if (baseSymbol)
        {
          if (tgroup && tgroup->GetType() == EV_TESTGROUP)
          {
            ewContext context(static_cast<UNO_TestGroup*>(tgroup->GetBasePointer()), EV_TESTGROUP); // 143787 MEM 2012-10-04 GeneratedFinder support
            ExamineObject(baseSymbol, &context);     // examine a basesymbol
          }
          else
            ExamineObject(baseSymbol, NULL); // examine a basesymbol
        }
        else
          FindSetupObj(tdoc, setupListData, block);
      }
    }
    else if (cache_col == TEST_SETUP_SPEC_NAME)
    {
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if (tdoc && tryShmLock)
      {
        const BaseSymbol *specObj = tdoc->GetSpecObject(cache_row - 1);

        if (specObj == NULL)
          return;

        if (tgroup && tgroup->GetType() == EV_TESTGROUP)
        {
          ewContext context(static_cast<UNO_TestGroup*>(tgroup->GetBasePointer()), EV_TESTGROUP); // 143787 MEM 2012-10-04 GeneratedFinder support
          ExamineObject(specObj, &context);        // examine a basesymbol
        }
        else
        {
          ExamineObject(specObj, NULL); // examine a basesymbol
        }
      }
    }
    else if (cache_col == TEST_SETUP_SPEC_CATEGORY)
    {
      SelectCategory(m_context_coords);
    }
  }
}

void TestSetupSheet::ShowContextMenu(wxWindow *eventWindow, const wxPoint &pos, const wxSheetCoords &coords)
{
  wxSheetSelection sel = GetEffectiveSelection();

  if (sel.GetCount() != 1)
  {
    UnisonSetStatusText(wxString::Format("Non-contiguous block operations is not supported"));
    return;
  }

  wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block

  if (block.GetWidth() != 1)
  {
    UnisonSetStatusText(wxString::Format("Multi-type operations is not supported"));
    return;
  }

  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canChangeSetup = CanChangeSetup();

  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)GetTable();
  if (setupTable == NULL || eventWindow == NULL)
    return;

  TestDocument *tdoc = (TestDocument *)setupTable->GetDocument();
  if (tdoc == NULL)
    return;

  auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));
  if (tgroup == NULL)
    return;

  CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();
  TestSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();

  if (cacheTable == NULL || adapter == NULL)
  {
    return;
  }

  int cache_row = 0, cache_col = 0;
  if (!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell == NULL)
    return;

  const char *cellStr = cell->FetchCellCmdStr();

  if ((cache_row == 0 && cache_col <= TEST_SETUP_MISC_NAME) || (cache_row == 1 && cache_col == TEST_SETUP_MISC_NAME))
    return;

  // set up the sheet context prior to causing the menu event
  m_context_point = pos;     // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.
  bool isSelecting = AdjustRightMouseSelection(m_context_coords);

  signed int item = -1;
  // for examine, make sure valid object is selected
  bool canExamine = false;
  bool canInsert = false;
  bool canDelete = false;
  bool canPaste = false;
  const SetupListDataArray &setupArray = setupTable->GetSetupData();

  wxMenuItem *menuItem = NULL;
  wxMenu menu;

  wxTextDataObject clipData("");
  if (wxTheClipboard->Open())
  {
    if (wxTheClipboard->GetData(clipData))
    {
      wxString clipDataStr = clipData.GetText();
      canPaste = (wxTheClipboard->IsSupported(wxDF_TEXT) && (clipDataStr.Length() > 0));
    }
    wxTheClipboard->Close();
  }

  switch (cache_col)
  {
  case TEST_SETUP_SPEC_MASK:
  case TEST_SETUP_ENTRY_OBJECT:
  case TEST_SETUP_EXIT_OBJECT:
  {
    int numObjs = 0;
    int index = adapter->ColToObj(cache_col);

    if (index != -1)
    {
      numObjs = setupArray[index]->GetNumOfObjectRows();
      item = cache_row - 1;
    }

    if (cache_row - 1 <= numObjs)
    {
      const static char *setupNames[] = {
          "Spec Mask",
          "Entry Object",
          "Entry Object"};

      bool canMakeLocal = setupArray[index]->IsSetupInherited(true);
      bool canMoveUp = item > 0 && item < numObjs;
      bool canMoveDown = item < numObjs - 1;

      wxSheetSelection sel = GetEffectiveSelection(true);
      wxSheetSelectionIterator selIter(sel);
      wxSheetCoords cellCoord;
      while (selIter.GetNext(cellCoord) != wxSHEET_SELITER_GET_END)
      {
        if (cellCoord.m_col == cache_col)
        {
          if (cellCoord.m_row <= 1)
            canMoveUp = false;
          if (cellCoord.m_row >= numObjs)
            canMoveDown = false;
        }
      }

      menu.SetTitle(_T("Spec Mask Cell Operations"));
      menuItem = menu.Append(IDE_POPUP_TESTLIST_EXAMINE, _T("Examine..."));
      menu.Enable(menuItem->GetId(), block.GetHeight() == 1 && item >= 0 && item < numObjs && canAccessSharedMemory);
      menuItem = menu.Append(IDE_POPUP_TESTLIST_FINDOBJECTS, _T("Find..."));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && canChangeSetup);

      if (tdoc->GetType() != EV_CTESTGROUP)
      {
        menuItem = menu.Append(IDE_POPUP_TESTLIST_MAKE_LOCAL, wxString::Format("Make %ss Local", setupNames[index]));
        menu.Enable(menuItem->GetId(), canMakeLocal && canAccessSharedMemory && canChangeSetup);
      }

      menu.AppendSeparator();
      menuItem = menu.Append(IDE_POPUP_TESTLIST_MOVEUP, _T("Move Up"));
      menu.Enable(menuItem->GetId(), canMoveUp && canAccessSharedMemory && canChangeSetup);

      menuItem = menu.Append(IDE_POPUP_TESTLIST_MOVEDOWN, _T("Move Down"));
      menu.Enable(menuItem->GetId(), canMoveDown && canAccessSharedMemory && canChangeSetup);

      menu.AppendSeparator();
      menuItem = menu.Append(IDE_POPUP_TESTLIST_INSERTROW, _T("Insert Row(s)"));
      menu.Enable(menuItem->GetId(), block.GetHeight() == 1 && canAccessSharedMemory && canChangeSetup);

      menuItem = menu.Append(IDE_POPUP_TESTLIST_DELETEROW, _T("Delete Row(s)"));
      menu.Enable(menuItem->GetId(), block.GetHeight() != 1 || (item >= 0 && item < numObjs && canAccessSharedMemory && canChangeSetup));
      menu.AppendSeparator();

      menuItem = menu.Append(IDE_POPUP_TESTLIST_CUT, _T("Cut"));
      menu.Enable(menuItem->GetId(), block.GetHeight() != 1 || (item >= 0 && item < numObjs && canAccessSharedMemory && canChangeSetup));
      menuItem = menu.Append(IDE_POPUP_TESTLIST_COPY, _T("Copy"));
      menu.Enable(menuItem->GetId(), block.GetHeight() != 1 || (item >= 0 && item < numObjs));
      menuItem = menu.Append(IDE_POPUP_TESTLIST_PASTE, _T("Paste"));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && canChangeSetup && canPaste);
    }
  }
  break;
  case TEST_SETUP_SPEC_NAME:
  {
    SharedMemory::lock shmLock;
    int row = adapter->RowToObj(cache_row);
    if (adapter->RowToObj(cache_row) < tdoc->GetNumOfSpecObjects())
    {
      menu.SetTitle(_T("Spec Name Cell Operations"));
      menuItem = menu.Append(IDE_POPUP_TESTLIST_EXAMINE, _T("Examine..."));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory);

      menu.AppendSeparator();
      menuItem = menu.Append(IDE_POPUP_TESTLIST_COPY, _T("Copy"));
    }
  }
  break;
  case TEST_SETUP_SPEC_CATEGORY:
  {
    SharedMemory::lock shmLock;
    if (adapter->RowToObj(cache_row) < tdoc->GetNumOfSpecObjects())
    {
      menu.SetTitle(_T("Spec Name/Category Cell Operations"));
      menuItem = menu.Append(IDE_POPUP_TESTLIST_FINDOBJECTS, _T("Find..."));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && block.GetHeight() == 1);

      menuItem = menu.Append(IDE_POPUP_TESTLIST_EXPR, _T("Expr..."));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && cellStr && *cellStr);
      menu.AppendSeparator();

      menuItem = menu.Append(IDE_POPUP_TESTLIST_CUT, _T("Cut"));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && cellStr && *cellStr && canChangeSetup);
      menuItem = menu.Append(IDE_POPUP_TESTLIST_COPY, _T("Copy"));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && cellStr && *cellStr);
      menuItem = menu.Append(IDE_POPUP_TESTLIST_PASTE, _T("Paste"));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && canChangeSetup && canPaste && block.GetHeight() == 1);
    }
  }
  break;
  case TEST_SETUP_MISC_VALUE:
    if (cache_row < TEST_SETUP_MISCS)
    {
      if (cache_row == TEST_SETUP_MISC_RESULT_EXP)
      {
        int index = adapter->ColToObj(cache_col);
        // 157174 MEM canMakeLocal if the globabl expression is inherited OR there is no expression
        bool canMakeLocal = setupArray[index]->IsSetupInherited(true);
        menu.SetTitle(_T("Result Exp Operations"));
        menuItem = menu.Append(IDE_POPUP_TESTLIST_EXAMINE, _T("Set Global Result..."));
        menu.Enable(menuItem->GetId(), canAccessSharedMemory && block.GetHeight() == 1);
        menuItem = menu.Append(IDE_POPUP_TESTLIST_MAKE_LOCAL, _T("Make Result Expression Local")); //Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014
        menu.Enable(menuItem->GetId(), canMakeLocal && canAccessSharedMemory && canChangeSetup);
      }
      else if (cache_row == TEST_SETUP_MISC_INHERIT)
      {
        canExamine = !!tgroup->GetInheritsFrom();
        menu.SetTitle(_T("Inherit Operations"));
        menuItem = menu.Append(IDE_POPUP_TESTLIST_EXAMINE, _T("Examine..."));
        menu.Enable(menuItem->GetId(), canAccessSharedMemory && canExamine && block.GetHeight() == 1);
        menuItem = menu.Append(IDE_POPUP_TESTLIST_FINDOBJECTS, _T("Find..."));
        menu.Enable(menuItem->GetId(), ((item == -1) || canInsert) && canAccessSharedMemory && canChangeSetup && block.GetHeight() == 1);
      }

      menu.AppendSeparator();

      menuItem = menu.Append(IDE_POPUP_TESTLIST_CUT, _T("Cut"));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && canChangeSetup && cellStr && *cellStr);
      menuItem = menu.Append(IDE_POPUP_TESTLIST_COPY, _T("Copy"));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && cellStr && *cellStr);
      menuItem = menu.Append(IDE_POPUP_TESTLIST_PASTE, _T("Paste"));
      menu.Enable(menuItem->GetId(), canAccessSharedMemory && canChangeSetup && canPaste && block.GetHeight() == 1);
      break;
    }
  default:
    break;
  }
  eventWindow->PopupMenu(&menu, pos.x, pos.y);

  m_context_point = wxPoint(-1, -1);        // point where the context menu was popped.
  m_context_coords = wxSheetCoords(-1, -1); // coords where the context menu was popped.
}

void TestSetupSheet::InheritTestGroup(const wxSheetCoords &coords)
{
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)GetTable();
  if (setupTable == NULL)
    return;

  TestDocument *tdoc = (TestDocument *)setupTable->GetDocument();
  if (tdoc == NULL)
    return;

  auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));
  if (tgroup == NULL)
    return;

  static wxSize lastSize(300, 310);

  wxArrayString choices;
  ewGetInheritableChoices(static_cast<UNO_TestGroup*>(tgroup->GetBasePointer()), choices);

  // ewGetArrayOfNames(EV_TESTGROUP, choices); // internally gets the semaphore
  choices.Sort();

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() // 127942
      && tryShmLock)                // is the semaphore avaliable?
  {
    wxString caption = wxString::Format(wxT("%s"), wxT("TestGroups"));

    wxString seed;
    if (tgroup->IsInherited())
    {
      auto inheritsFrom = tgroup->GetInheritsFrom();
      if (inheritsFrom)
      {
        seed = inheritsFrom->GetDisplayName();
      }
    }

    wxString msg = wxString::Format(wxT("H{\'Selected TestGroup:\' <spc>+}.l+"));
    wxArrayInt selected;

    UnisonSelectionDlog dlog(this, caption, msg, choices, selected, seed, wxLC_SINGLE_SEL, lastSize);
    bool done = false;

    do
    {
      int returncode = wxID_ANY;
      {
        SharedMemory::reverse_lock reverseShmLock;
        returncode = dlog.ShowModal(); // show dialog and capture results
      }
      if (returncode == wxID_OK) // OK button handling
      {
        // yes we check again
        if (UnisonCanAccessSharedMemory() // 127942
            && tryShmLock)                // is the semaphore avaliable?
        {
          // read selected items from dialog and set selected list
          wxString selectedString = dlog.GetSelectionString();

          if (!selectedString.IsEmpty())
          {
            UNO_TestGroup *fromTestGroup = ewGetTestGroupFromName(selectedString);
            if (fromTestGroup == NULL)
            {
              wxString message = wxString::Format(wxT("\'%s\' is not a TestGroup"), selectedString.c_str());
              int answer = wxMessageBox(message, wxT("Invalid TestGroup Name"), wxOK | wxICON_ERROR, this);
              continue;
            }
            else if (fromTestGroup == tgroup)
            {
              wxString message = wxString::Format(wxT("Cannot inherit from itself."));
              int answer = wxMessageBox(message, wxT("Illegal TestGroup Name"), wxOK | wxICON_ERROR, this);
              continue;
            }

            if (tdoc->GetCommandProcessor())
              tdoc->GetCommandProcessor()->Submit(new TestSetupEnterCommand(tdoc, coords, selectedString));

            done = true;
          }
          else
          {
            // quietly exit
            done = true;
          }
        }
      }
      else
      {
        // quietly exit
        done = true;
      }

    } while (!done);
    lastSize = dlog.GetSize();
  }
}

void TestSetupSheet::SelectCategory(const wxSheetCoords &coords)
{
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)GetTable();
  if (setupTable == NULL)
    return;

  TestDocument *tdoc = (TestDocument *)setupTable->GetDocument();

  if (tdoc == NULL)
    return;

  static wxSize lastSize(300, 310);

  wxArrayString choices;
  EVO_Spec *specObj;
  int row = coords.GetRow();

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
  {
    wxString caption("Categories");
    wxString seed;
    const char *oldCat = NULL;
    {
      specObj = (EVO_Spec *)tdoc->GetSpecObject(row - 1);
      int cats = specObj->NumberOfCategories();
      for (int i = 0; i < cats; i++)
      {
        const char *categoryName = specObj->GetCategoryName(i);
        if (categoryName)
          choices.Add(categoryName);
      }

      auto fn = tdoc->GetFlowNode_no_sem();
      int cat_number = fn->GetCatNum(specObj);
      seed = oldCat = specObj->GetCategoryName(cat_number);
    }

    wxString msg = wxString::Format(wxT("H{\'Selected Category:\' <spc>+}.l+"));
    wxArrayInt selected;

    UnisonSelectionDlog dlog(this, caption, msg, choices, selected, seed, wxLC_SINGLE_SEL, lastSize);
    bool done = false;

    int returncode = wxID_ANY;
    {
      SharedMemory::reverse_lock reverseShmLock;
      returncode = dlog.ShowModal(); // show dialog and capture results
    }
    if (returncode == wxID_OK) // OK button handling
    {
      // yes we check again
      if (UnisonCanAccessSharedMemory() // 127942
          && tryShmLock)                // is the semaphore avaliable?
      {
        // read selected items from dialog and set selected list
        wxString selectedString = dlog.GetSelectionString();

        if (selectedString != oldCat && tdoc->GetCommandProcessor())
        {
          tdoc->GetCommandProcessor()->Submit(
              new TestSetupEnterCommand(tdoc,
                                        coords.GetCol() == TEST_SETUP_SPEC_NAME ? wxSheetCoords(coords.GetRow(), coords.GetCol() + 1) : coords,
                                        selectedString));
        }
      }
    }
    lastSize = dlog.GetSize();
  }
}
void TestSetupSheet::OnCommand(wxCommandEvent &event)
{
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)GetTable();
  if (setupTable == NULL)
    return;

  TestDocument *tdoc = (TestDocument *)setupTable->GetDocument();

  if (tdoc == NULL)
    return;

  tdoc->SetIgnoreNotify(true); // 157178 MEM 2015-06-11 we don't want the test editor to redraw the spreadsheet
                               // while user is making changes. So, we tell the test editor to briefly
                               // ignore any notifications in its clientmessage handler.
  exVIEW_REASON update_hint = doOnCommand(event);

  tdoc->SetIgnoreNotify(false); // 157178 MEM 2015-06-11 turn off ignore before we leave

  // now, update the view if we need to.
  if (update_hint != exVIEW_REASON_NO)
  {
    tdoc->UpdateAllViews(NULL, (wxObject *)update_hint);
  }
}

exVIEW_REASON TestSetupSheet::doOnCommand(wxCommandEvent &event)
{
  // Undo /Redo menus will be enabled only for TestGroup which has flownode
  // see TestEditorView::UpdateMenus()
  // 	// add the test execution menus as appropriate
  //	bool hasContext = tdoc->GetTestGroup() != NULL && tdoc->HasSubFlowParent(); // 143919 MEM 2012-08-08

  exVIEW_REASON needs_update = exVIEW_REASON_NO;
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)GetTable();
  if (setupTable == NULL)
    return needs_update;

  TestDocument *tdoc = (TestDocument *)setupTable->GetDocument();

  if (tdoc == NULL)
    return needs_update;

  wxString objname;
  // clear the status bar
  UnisonSetStatusText(wxT(""), USTATUS_LONG);

  TestSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();

  const SetupListDataArray &setupArray = setupTable->GetSetupData();

  wxSheetSelection sel = GetEffectiveSelection();

  if (sel.GetCount() != 1)
  {
    UnisonSetStatusText(wxString::Format("Non-contiguous block operations is not supported"));
    return needs_update;
  }

  wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block

  if (block.GetWidth() != 1)
  {
    UnisonSetStatusText(wxString::Format("Multi-type operations is not supported"));
    return needs_update;
  }

  if (m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }

  int row = m_context_coords.GetRow();
  int col = m_context_coords.GetCol();
  SetupListData *setupListData = NULL;
  int item = -1;

  if (row > 0 && col <= TEST_SETUP_MISC_VALUE) //Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014
  {
    int index = adapter->ColToObj(col);
    if (index != -1)
    {
      setupListData = setupArray[index];
      item = row - 1;
    }
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  switch (event.GetId())
  {
  case IDE_POPUP_TESTLIST_EXAMINE:
  {
    if (col == TEST_SETUP_SPEC_NAME)
    {
      if (tryShmLock)
      {
        const BaseSymbol *specObj = tdoc->GetSpecObject(row - 1);
        if (specObj)
        {
          BaseSymbol *obj = tdoc->GetTestGroup();
          if (obj && obj->GetType() == EV_TESTGROUP)
          {
            ewContext context(obj, EV_TESTGROUP); // 143787 MEM 2012-10-04 GeneratedFinder support
            ExamineObject(specObj, &context);     // examine a basesymbol
          }
          else
          {
            ExamineObject(specObj, NULL); // examine a basesymbol
          }
        }
      }
    }
    else if (col == TEST_SETUP_MISC_VALUE)
    {
      if (row == TEST_SETUP_MISC_RESULT_EXP)
      {
        GetTestWindow()->DoGlobalResultDialog();
      }
      else if (row == TEST_SETUP_MISC_INHERIT)
      {
        auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(tdoc->GetTestGroup()));
        if (tgroup)
        {
          auto inheritsFrom = tgroup->GetInheritsFrom();
          if (inheritsFrom)
            ExamineObject(static_cast<UNO_TestGroup*>(inheritsFrom->GetBasePointer()), NULL);
        }
      }
    }
    else if (setupListData)
    {
      if (setupListData && tdoc && tryShmLock)
      {
        BaseSymbol *obj = tdoc->GetTestGroup();
        if (obj && obj->GetType() == EV_TESTGROUP)
        {
          ewContext context(obj, EV_TESTGROUP);                       // 143787 MEM 2012-10-04 GeneratedFinder support
          ExamineObject(setupListData->GetObject(row - 1), &context); // examine a basesymbol
        }
        else
        {
          ExamineObject(setupListData->GetObject(row - 1), NULL); // examine a basesymbol
        }
      }
    }
  }
  break;

  case IDE_POPUP_TESTLIST_MAKE_LOCAL:
  {
    if (tdoc && setupListData)
    {
      tdoc->MakeListLocal(setupListData->GetSectionType());
      setupListData->IsSetupInherited(false);

      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
  }
  break;
  case IDE_POPUP_TESTLIST_FINDOBJECTS:
  {
    if (col == TEST_SETUP_MISC_VALUE)
    {
      if (row == TEST_SETUP_MISC_INHERIT)
      {
        InheritTestGroup(m_context_coords);
        needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
      }
    }
    else if (col == TEST_SETUP_SPEC_CATEGORY)
    {
      SelectCategory(m_context_coords);
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
    else
    {
      FindSetupObj(tdoc, setupListData, block);
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
  }
  break;
  case IDE_POPUP_TESTLIST_EXPR:
    if (col == TEST_SETUP_SPEC_CATEGORY)
    {
      if (tryShmLock)
      {
        EVO_Spec *specObj = (EVO_Spec *)tdoc->GetSpecObject(row - 1);
        if (specObj)
        {
          auto fn = tdoc->GetFlowNode_no_sem();
          Expr *catExpr = fn->GetCatNumExpr(specObj);
          if (catExpr)
            ExamineExpr(catExpr);
        }
      }
    }
    break;
  case IDE_POPUP_TESTLIST_MOVEUP:
    if (item >= 0 && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
    {
      if (tdoc->GetCommandProcessor())
        tdoc->GetCommandProcessor()->Submit(
            new SetupMoveCommand(tdoc, setupListData, setupListData->GetSectionType(),
                                 SetupMoveCommand::MOVE_UP, adapter->RowToObj(block.GetTop()), block.GetHeight()));
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
    break;
  case IDE_POPUP_TESTLIST_MOVEDOWN:
    if (item >= 0 && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
    {
      if (tdoc->GetCommandProcessor())
        tdoc->GetCommandProcessor()->Submit(
            new SetupMoveCommand(tdoc, setupListData, setupListData->GetSectionType(),
                                 SetupMoveCommand::MOVE_DOWN, adapter->RowToObj(block.GetTop()), block.GetHeight()));
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
    break;
  case IDE_POPUP_TESTLIST_INSERTROW:
    if (item >= 0 && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
    {
      wxArrayString arrytypes;
      arrytypes = setupListData->GetAllowedTypes();
      wxString seed = setupListData->GetName(item);
      wxArrayString objectList;

      int num_obj = ewFindObjectName2(this, arrytypes, objectList, seed, UnisonCanExecGhost(), // must be READY
                                      true);                                                   // in ewObjectFinder.cpp

      if (objectList.GetCount() <= 0)
        UnisonSetStatusText(wxT("No object was selected"), USTATUS_LONG);
      else if (tdoc->GetCommandProcessor())
      {
        tdoc->GetCommandProcessor()->Submit(new SetupInsertCommand(tdoc, setupListData, setupListData->GetSectionType(), item, objectList));
        needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
      }
    }
    break;
  case IDE_POPUP_TESTLIST_DELETEROW:
    if (UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
    {
      DeleteCells();
      ClearSelection();
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
    break;
  case IDE_POPUP_TESTLIST_CUT:
  case CUT_MENU_ID:
    if (/*selRows.GetCount() && */ UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
    {
      CutCells();
      ClearSelection();
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
    break;

  case IDE_POPUP_TESTLIST_COPY:
  case COPY_PRIMARY_MENU_ID:
    if (UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
    {
      CopyCells();
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
    break;
  case IDE_POPUP_TESTLIST_PASTE:
  case PASTE_MENU_ID:
    if (UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
    {
      PasteCells();
      needs_update = exVIEW_REASON_SETUP_NEEDS_REFRESH; // 157178 MEM 2015-06-11 rebuild setup table
    }
    break;
  default:
    event.Skip(); // let the docmanager handle this event
    break;
  }

  return needs_update;
}

void TestSetupSheet::DeleteCellsImpl(int col, int startRow, int delCount, bool bCut)
{
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)GetTable();
  if (setupTable == NULL)
    return;

  BaseTestDocument *tdoc = setupTable->GetDocument();
  if (tdoc == NULL || !tdoc->GetCommandProcessor())
    return;

  tdoc->GetCommandProcessor()->Submit(new TestSetupDelCommand(tdoc, col, startRow, delCount, bCut));
}

BaseSetupEnterCommand *TestSetupSheet::CreateSetupEnterCommand(BaseTestDocument *doc, const wxSheetBlock &selection, const wxArrayString &objname)
{
  return new TestSetupEnterCommand(doc, selection, objname);
}

//================================================================================================
// 145634 vsargsya 2013_11_07

int TestSetupSheetAdapter::ColToObj(int cache_col)
{
  switch (cache_col)
  {
  case TEST_SETUP_SPEC_MASK:
    return 0;
  case TEST_SETUP_ENTRY_OBJECT:
    return 1;
  case TEST_SETUP_EXIT_OBJECT:
    return 2;
  case TEST_SETUP_MISC_VALUE: //Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014
    return 3;
  default:
    return -1;
  }
  return -1;
}

int TestSetupSheetAdapter::ObjToCol(setup_object_type type)
{
  switch (type)
  {
  case EVT_MASK:
    return TEST_SETUP_SPEC_MASK;
  case SETUP_ON_ENTRY:
    return TEST_SETUP_ENTRY_OBJECT;
  case SETUP_ON_EXIT:
    return TEST_SETUP_EXIT_OBJECT;
  default:
    return TEST_SETUP_COLUMN_MAX;
  }
  return TEST_SETUP_COLUMN_MAX;
}

//================================================================================================
// 145634 vsargsya 2013_11_07

TestSetupEnterCommand::TestSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetBlock &selection, const wxArrayString &objname)
    : BaseSetupEnterCommand(ddoc, selection, objname)
{
}

TestSetupEnterCommand::TestSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetCoords &coords, const wxString &objname)
    : BaseSetupEnterCommand(ddoc, coords, objname)
{
}

TestSetupEnterCommand::~TestSetupEnterCommand()
{
}

bool TestSetupEnterCommand::DoImpl(int cache_row, int cache_col, const wxString &newname, wxString &oldname, bool first)
{
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)m_doc->GetSetupTable();

  if (!setupTable)
    return false;

  BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
  CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

  if (!adapter || !cacheTable)
    return false;

  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell)
    // added this way to reduce the number of times we get the ErrorTool
    oldname = cell->FetchCellCmdStr();

  if (oldname.IsEmpty() && newname.IsEmpty())
    return true;

  // value hasn't changed, skip this one
  if (oldname.Cmp(newname) == 0)
    return false;

  // and write new data
  cacheTable->ZapCell(cache_row, cache_col);

  const SetupListDataArray &setupArray = m_doc->GetSetupTable()->GetSetupData();
  SetupListData *setupListData = NULL;

  if (cache_row > 0 && cache_col <= TEST_SETUP_EXIT_OBJECT)
  {
    int index = adapter->ColToObj(cache_col);
    if (index != -1)
      setupListData = setupArray[index];
  }

  int row = adapter->RowToObj(cache_row);
  if (setupListData)
  {
    if (first && setupListData->DoSetupWarning())
      return false;

    if (newname.IsEmpty())
    {
      wxArrayInt deletedIndex;
      deletedIndex.Add(row);

      setupListData->DeleteObject(row, oldname);
    }
    else
    {
      if (setupListData->GetSectionType() != SETUP_ON_GLOBAL_RESULT)
      {
        setupListData->EnterObject(row, newname, oldname);
      }
    }
    setupListData->IsSetupInherited(false);
  }
  else if (cache_col == TEST_SETUP_SPEC_CATEGORY)
  {
    SharedMemory::lock shmLock;

    EVO_Spec *specObj = (EVO_Spec *)((TestDocument *)m_doc)->GetSpecObject(row);
    if (specObj)
    {
      auto fn = m_doc->GetFlowNode_no_sem();
      if (newname.IsEmpty())
        fn->DeleteSpecPair(specObj);
      else if (specObj->LookupCategory(newname.c_str()) >= 0)
      {
        wxString specCat(specObj->GetDisplayName());
        specCat += "." + newname;
        fn->AddSpecPair(specObj, specCat.c_str());
      }
      else
      {
        fn->AddSpecPair(specObj, newname.c_str());
      }
      fn->ExecSpec();

      auto exec_obj = PrivacyWrapper<EVO_Test>(static_cast<EVO_Test*>(fn->GetExecuteObj()));
      if (exec_obj && EVT_OBJ_IS_TEST(exec_obj))
        exec_obj->ExecMasks();
      ((TestDocument *)m_doc)->UpdateSetupData(); // stuff is redrawn on the client message.
    }
  }
  else if (cache_col == TEST_SETUP_MISC_VALUE)
  {
    SharedMemory::lock shmLock;

    if (cache_row == TEST_SETUP_MISC_RESULT_EXP)
    {
      //Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014
      int index = adapter->ColToObj(cache_col);
      if (index != -1)
        setupListData = setupArray[index];

      if (setupListData)
      {
        if (m_doc->UsesGlobalResult())
        {
          m_doc->ChangeGlobalResultExpr(!newname.IsEmpty() ? newname.c_str() : wxEmptyString);
        }
      }
    }
    else if (cache_row == TEST_SETUP_MISC_INHERIT)
    {
      ((TestDocument *)m_doc)->Inherit(&newname);
      ((TestDocument *)m_doc)->UpdateSetupData(); // stuff is redrawn on the client message.
    }
  }
  return true;
}
//======================================================================================================
// 145634 vsargsya 2013_11_07

TestSetupDelCommand::TestSetupDelCommand(BaseTestDocument *ddoc, int col, int startRow, int delCount, bool bCut)
    : BaseSetupDelCommand(ddoc, col, startRow, delCount, bCut)
{
}

TestSetupDelCommand::~TestSetupDelCommand()
{
}

bool TestSetupDelCommand::DoImpl(int cache_row, int cache_col, wxString &oldname, bool first)
{
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)m_doc->GetSetupTable();

  if (!setupTable)
    return false;

  BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
  CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

  if (!adapter || !cacheTable)
    return false;

  CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
  if (cell)
    // added this way to reduce the number of times we get the ErrorTool
    oldname = cell->FetchCellCmdStr();

  // and write new data
  cacheTable->ZapCell(cache_row, cache_col);

  const SetupListDataArray &setupArray = m_doc->GetSetupTable()->GetSetupData();
  SetupListData *setupListData = NULL;

  if (cache_row > 0 && cache_col <= TEST_SETUP_EXIT_OBJECT)
  {
    int index = adapter->ColToObj(cache_col);
    if (index != -1)
      setupListData = setupArray[index];
  }

  int row = adapter->RowToObj(cache_row);

  if (setupListData)
  {
    if (first && setupListData->DoSetupWarning())
      return false;

    setupListData->DeleteObject(row, oldname);
    setupListData->IsSetupInherited(false);
  }
  else if (cache_col == TEST_SETUP_SPEC_CATEGORY)
  {
    SharedMemory::lock shmLock;

    EVO_Spec *specObj = (EVO_Spec *)((TestDocument *)m_doc)->GetSpecObject(row);
    if (specObj)
    {
      auto fn = m_doc->GetFlowNode_no_sem();
      fn->DeleteSpecPair(specObj);
      fn->ExecSpec();

      auto exec_obj = PrivacyWrapper<EVO_Test>(static_cast<EVO_Test*>(fn->GetExecuteObj()));
      if (exec_obj && EVT_OBJ_IS_TEST(exec_obj))
        exec_obj->ExecMasks();
    }
  }
  else if (cache_col == TEST_SETUP_MISC_VALUE)
  {
    if (cache_row == TEST_SETUP_MISC_RESULT_EXP)
    {
      if (!m_doc->UsesGlobalResult())
        return false;

      ((TestDocument *)m_doc)->ChangeGlobalResultExprImpl("");
    }
    else if (cache_row == TEST_SETUP_MISC_INHERIT)
    {
      ((TestDocument *)m_doc)->Inherit();
    }
  }
  return true;
}

bool TestSetupDelCommand::UnDoImpl(int cache_row, int cache_col, const wxString &oldname)
{
  TestSetupSheetTable *setupTable = (TestSetupSheetTable *)m_doc->GetSetupTable();

  if (!setupTable)
    return false;

  BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
  CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

  if (!adapter || !cacheTable)
    return false;

  // and write new data
  cacheTable->ZapCell(cache_row, cache_col);

  const SetupListDataArray &setupArray = m_doc->GetSetupTable()->GetSetupData();
  SetupListData *setupListData = NULL;

  if (cache_row > 0 && cache_col <= TEST_SETUP_EXIT_OBJECT)
  {
    int index = adapter->ColToObj(cache_col);
    if (index != -1)
      setupListData = setupArray[index];
  }

  int row = adapter->RowToObj(cache_row);

  if (setupListData)
  {
    setupListData->InsertObject(row, oldname);
    setupListData->IsSetupInherited(false);
  }
  else if (cache_col == TEST_SETUP_SPEC_CATEGORY)
  {
    SharedMemory::lock shmLock;

    EVO_Spec *specObj = (EVO_Spec *)((TestDocument *)m_doc)->GetSpecObject(row);
    if (specObj)
    {
      auto fn = m_doc->GetFlowNode_no_sem();
      if (specObj->LookupCategory(oldname.c_str()) >= 0)
      {
        wxString specCat(specObj->GetDisplayName());
        specCat += "." + oldname;
        fn->AddSpecPair(specObj, specCat.c_str());
      }
      fn->ExecSpec();

      auto exec_obj = PrivacyWrapper<EVO_Test>(static_cast<EVO_Test*>(fn->GetExecuteObj()));
      if (exec_obj && EVT_OBJ_IS_TEST(exec_obj))
        exec_obj->ExecMasks();
    }
  }
  else if (cache_col == TEST_SETUP_MISC_VALUE)
  {
    if (cache_row == TEST_SETUP_MISC_RESULT_EXP)
    {
      if (!m_doc->UsesGlobalResult())
        return false;

      ((TestDocument *)m_doc)->ChangeGlobalResultExprImpl(oldname);
    }
    else if (cache_row == TEST_SETUP_MISC_INHERIT)
    {
      ((TestDocument *)m_doc)->Inherit(&oldname);
      if (!oldname.IsEmpty())
        m_doc->GetCommandProcessor()->ClearCommands();
    }
  }
  return true;
}
//================================================================================================
// 145634 vsargsya 2013_11_07

TestSetupSheetTable::TestSetupSheetTable(BaseTestDocument *parent, LTXConfigAccess *access, SetupListDataArray &setupArray)
    : BaseSetupSheetTable(parent, access, setupArray)
{
  TestSetupSheetAdapter *adapter = new TestSetupSheetAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);
}

TestSetupSheetTable::~TestSetupSheetTable()
{
    TestSetupSheetAdapter *adapter = GetSetupSheetAdapter();
    if (adapter != nullptr)
    {
      delete adapter;
      adapter = nullptr;
    }
}

#define HEADER_ROW 1
#define EMPTY_ROW 1

int TestSetupSheetTable::GetNumberRows()
{
  int maxRow = TEST_SETUP_MISCS;
  for (int i = 0; i < TEST_SETUP_MISC_NAME; i++)
  {
    int iObjs = 0;
    switch (i)
    {
    case TEST_SETUP_SPEC_MASK:
      iObjs = GetNumberOfObjs(SLD_SPEC_MASK) + HEADER_ROW + EMPTY_ROW;
      break;
    case TEST_SETUP_SPEC_NAME:
      iObjs = ((TestDocument *)m_document)->GetNumOfSpecObjects() + HEADER_ROW;
      break;
    case TEST_SETUP_ENTRY_OBJECT:
      iObjs = GetNumberOfObjs(SLD_ENTRY_OBJ) + HEADER_ROW + EMPTY_ROW;
      break;
    case TEST_SETUP_EXIT_OBJECT:
      iObjs = GetNumberOfObjs(SLD_EXIT_OBJ) + HEADER_ROW + EMPTY_ROW;
      break;
    }
    if (iObjs > maxRow)
      maxRow = iObjs;
  }
  return maxRow;
}

int TestSetupSheetTable::GetNumberCols()
{
  return TEST_SETUP_COLUMN_MAX;
}

CacheCellWx *TestSetupSheetTable::makeCacheCell(int grid_row, int grid_col, bool readOnlyRow)
{
  CacheCellWx *cell = NULL;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!(UnisonCanAccessSharedMemory() && tryShmLock)) // is the semaphore avaliable?)
    return NULL;

  int style_flags = 0;
  wxString display_string, cmd_string; // display string and expression string
  //bool top_bar = false;    // black bar along top of cell
  //bool read_only = false;  // read only cell
  const char **bitmap = NULL; // pointer to icon data if used

  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER), true);
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL), true);

  builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN));

  // Set the default settings for the cell. If we actually find something later,
  // we'll override these w/ appropriate values.
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

  if (grid_row == 0) // headers
  {
    switch (grid_col)
    {
    case TEST_SETUP_SPEC_MASK:
      display_string = cmd_string = "Spec Masks";
      break;
    case TEST_SETUP_SPEC_NAME:
      display_string = cmd_string = "Spec Name";
      break;
    case TEST_SETUP_SPEC_CATEGORY:
      display_string = cmd_string = "Category";
      break;
    case TEST_SETUP_ENTRY_OBJECT:
      display_string = cmd_string = "Entry Objects";
      break;
    case TEST_SETUP_EXIT_OBJECT:
      display_string = cmd_string = "Exit Objects";
      break;
    case TEST_SETUP_MISC_NAME:
      display_string = cmd_string = "Attributes and Controls";
      break;
    }
    //top_bar = true;
    //read_only = true;
    style_flags |= WX_READ_ONLY;
    style_flags |= WX_MARKER_2;
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));
    builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_MK2_TOPBAR));
    builder.SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_BLACK));
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));

    if (grid_col == TEST_SETUP_SPEC_NAME ||
        grid_col == TEST_SETUP_ENTRY_OBJECT ||
        grid_col == TEST_SETUP_MISC_NAME)
    {
      style_flags |= WX_MARKER_2;
      builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_MK2_TOPBAR | WX_MK2_LCHBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_BLACK));
    }

    if (grid_col == TEST_SETUP_MISC_NAME)
    {
      builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(2)); //wxALIGN_CENTER

      const wxSheetBlock block(grid_row, grid_col, 1, 2);
      SetCellSpan(block); // and span this
    }
  }
  else // data
  {
    if (grid_col < TEST_SETUP_MISC_NAME) // Mask, enty, exit
    {
      if (grid_col == TEST_SETUP_SPEC_NAME)
      {
        style_flags |= WX_READ_ONLY;
        if (grid_row <= ((TestDocument *)m_document)->GetNumOfSpecObjects())
        {
          builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER), true);
          builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL), true);
          builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN), true);
          builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE), true);

          const BaseSymbol *specObj = ((TestDocument *)m_document)->GetSpecObject(grid_row - 1);
          if (specObj)
          {
            display_string = cmd_string = specObj->GetDisplayName();
            builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(specObj != NULL), true);
            builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(EV_SPEC), true);

            bitmap = LTXGetObjectBitmapData(EV_SPEC, specObj->GetDerivedPrivacy());
          }
        }
        style_flags |= WX_MARKER_2;
        builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_MK2_LCHBAR));
        builder.SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_BLACK));
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
      }
      else if (grid_col == TEST_SETUP_SPEC_CATEGORY)
      {
        if (grid_row > ((TestDocument *)m_document)->GetNumOfSpecObjects())
        {
          style_flags |= WX_READ_ONLY;
          builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
        }
        else
        {
          builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
          builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));

          EVO_Spec *specObj = (EVO_Spec *)((TestDocument *)m_document)->GetSpecObject(grid_row - 1);
          if (specObj)
          {
            auto fn = m_document->GetFlowNode_no_sem();
            Expr *catExpr = fn->GetCatNumExpr(specObj);
            if (catExpr)
            {
              cmd_string = catExpr->DisplayCell();
              display_string = specObj->GetCategoryName(fn->GetCatNum(specObj));
              if (display_string.IsEmpty())
                display_string = catExpr->DisplayCell(getDisplayMode());
              ;
            }
          }
          bitmap = sheet_object;
        }
      }
      else //Mask, Entry, Exit
      {
        TestSetupSheetAdapter *adapter = GetSetupSheetAdapter();
        if (adapter)
        {
          int index = adapter->ColToObj(grid_col);
          if (index != -1)
          {
            SetupListData *setupListData = m_setupArray[index];

            builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER), true);
            builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL), true);
            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN), true);
            builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE), true);

            if (grid_row - 1 < setupListData->GetNumOfDisplayRows())
            {
              display_string = cmd_string = setupListData->GetName(grid_row - 1);
            }

            if (display_string.IsEmpty() && (grid_row - 1) >= setupListData->GetNumOfDisplayRows())
              style_flags |= WX_READ_ONLY;
            else if (!display_string.IsEmpty())
            {
              ev_type obj_type = setupListData->GetType(grid_row - 1);
              const BaseSymbol *bs = setupListData->GetObject(grid_row - 1);
              builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL), true);
              builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type), true);

              if (setupListData->IsSetupInherited(true))
                builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INHERITED_COLOR)); // Green

              if (bs)
                bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
              else
                bitmap = LTXGetObjectBitmapData(obj_type);
            }
            else if (grid_col == TEST_SETUP_SPEC_MASK)
            {
              bitmap = LTXGetObjectBitmapData(EV_MASK); // no object, just empty spec row
            }
            else
              bitmap = sheet_object;

            if (grid_col == TEST_SETUP_ENTRY_OBJECT)
            {
              style_flags |= WX_MARKER_2;
              builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_MK2_LCHBAR));
              builder.SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_BLACK));
            }
          }
        }
      }
    }
    else
    {
      if (grid_col == TEST_SETUP_MISC_NAME)
      {
        style_flags |= WX_MARKER_2;
        builder.SetAttribute(ATTR_MARKER2_DRAW, new IntAData(WX_MK2_LCHBAR));
        builder.SetAttribute(ATTR_MARKER_2_COLOR, new ColorAData(EX_BLACK));
      }

      if (grid_row < TEST_SETUP_MISCS) //
      {
        if (grid_col == TEST_SETUP_MISC_NAME)
        {
          style_flags |= WX_READ_ONLY;
          switch (grid_row)
          {
          case TEST_SETUP_MISC_RESULT_EXP:
            display_string = cmd_string = "Result Exp: ";
            break;
          case TEST_SETUP_MISC_INHERIT:
            display_string = cmd_string = "Inherit: ";
            break;
          }
          builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
          builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));
          builder.SetAttribute(ATTR_JUSTIFYCATION, new IntAData(1)); //wxALIGN_RIGHT
          builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_PARAMETER_DARK_COLOR));
        }
        else //TEST_SETUP_MISC_VALUE
        {
          if (grid_row == TEST_SETUP_MISC_RESULT_EXP)
          {
            //Result Expression changes color from black to green and vice versa SPR155340 Lidia  12.11.2014
            TestSetupSheetAdapter *adapter = GetSetupSheetAdapter();
            if (adapter)
            {
              int index = adapter->ColToObj(grid_col);
              if (index != -1)
              {
                SetupListData *setupListData = m_setupArray[index];
                if (setupListData->IsSetupInherited(true))
                  builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INHERITED_COLOR)); // Green
              }
            }
            GlobalResultExpr(cmd_string, display_string);
            bitmap = open_dialog_xpm;
          }
          else // TEST_SETUP_MISC_INHERIT
          {
            wxString inheritsFromName;
            auto tgroup = PrivacyWrapper<UNO_TestGroup>(static_cast<UNO_TestGroup *>(m_document->GetTestGroup()));
            if (tgroup)
            {
              auto inheritedFrom = tgroup->GetInheritsFrom();
              if (inheritedFrom)
              {
                inheritsFromName = inheritedFrom->GetName();
                display_string = cmd_string = inheritsFromName;
              }
              bitmap = LTXGetObjectBitmapData(EV_TESTGROUP, tgroup->GetDerivedPrivacy());
            }
            else
              bitmap = LTXGetObjectBitmapData(EV_TESTGROUP);
            if (inheritsFromName.IsEmpty() || bitmap == NULL)
              bitmap = open_dialog_xpm;
          }
        }
      }
      else // N/A
      {
        style_flags |= WX_READ_ONLY;
        builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));
      }
    }
  }

  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string.c_str())));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string.c_str())));
  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(style_flags));
  cell = builder.MakeCacheCell();

  if (cell && bitmap != NULL)
  {
    SheetTechCell *sheetTech = cell->GetSheetTechHandler();
    if (sheetTech == NULL)
      return (cell); /*we're done here*/

    wxSheetCellAttr *attr = sheetTech->FetchCellAttrPointer();
    if (attr == NULL || !attr->HasRenderer())
      return (cell); /*we're done here*/

    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    if (renderer)
    {
      renderer->set_bitmap(bitmap);
      renderer->set_offset(20);
      attr->SetRenderer(renderer);
    }
  }
  return (cell);
}

wxSheetCellAttr TestSetupSheetTable::GetAttr(const wxSheetCoords &coords, wxSheetAttr_Type kind)
{
  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));
  attr.SetOverflow(false);

  CacheTableWx *cacheTable = GetCacheTablePtr();
  SheetAdapterWx *adapter = GetSheetAdapter();

  if (cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx *cell = NULL;

    if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    {
      cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if (cell) // since we're not locking the tool out any more,
              // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if (techHandler)
      {
        attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr(GetView()->GetDefaultAttr(wxSheetCoords(0, 0)));
      }
    }
  }
  return (attr);
}
wxString TestSetupSheetTable::GetString(const wxSheetCoords &coords)
{
  if (m_formula_string.IsEmpty() || !IsEditMode(coords))
  {
    SheetAdapterWx *adapter = GetSheetAdapter();
    CacheTableWx *cacheTable = GetCacheTablePtr();
    wxSheet *sheet = GetView();
    wxString buffer = wxEmptyString;

    if (cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
        if (cell)
          buffer = cell->FetchCellCmdStr();
      }
    }
    return buffer;
  }
  return m_formula_string;
}

/// Sets the stored cmd string
void TestSetupSheetTable::SetString(const wxSheetCoords &coords, const wxString &buffer)
{
  m_formula_string = buffer;
  SetEditMode(coords);
}

void TestSetupSheetTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

void TestSetupSheetTable::SetValue(const wxSheetCoords &coords, const wxString &mystr)
{
  SheetAdapterWx *adapter = GetSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();

  if (!UnisonCanExecGhost())
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
      frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }

  wxString currentString = GetString(coords);
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCanAccessSharedMemory() || !tryShmLock)
  {
    return;
  }

  BaseTestDocument *tdoc = GetDocument();
  if (tdoc && tdoc->GetCommandProcessor())
  {
    tdoc->GetCommandProcessor()->Submit(new TestSetupEnterCommand(tdoc, coords, mystr));
  }
  ResetString();
  UnisonSheet *sheet = (UnisonSheet *)GetView();
  if (sheet)
    sheet->DoSelectionChanged(sheet->GetGridCursorCell()); // this will update the formula bar
}

// Set value for a block of cells, takes an array of strings
void TestSetupSheetTable::SetValue(const wxSheetBlock &coords, const wxArrayString &mystr)
{
  if (!UnisonCanExecGhost())
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
      frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }

  BaseTestDocument *tdoc = GetDocument();
  if (tdoc && tdoc->GetCommandProcessor())
  {
    tdoc->GetCommandProcessor()->Submit(new TestSetupEnterCommand(tdoc, coords, mystr));
  }

  ResetString();
  UnisonSheet *sheet = (UnisonSheet *)GetView();
  if (sheet)
    sheet->DoSelectionChanged(sheet->GetGridCursorCell()); // this will update the formula bar
}

wxString TestSetupSheetTable::GetValue(const wxSheetCoords &coords)
{
  SheetAdapterWx *adapter = GetSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  wxSheet *sheet = GetView();

  if (sheet->IsCellEditControlShown() || IsEditMode(coords))
    return (GetString(coords));

  if (cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    {
      CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
      if (cell)
      {
        ev_ExprDisplayMode mode = getDisplayMode();
        if (InCopyMode())
        {
          mode = ev_ShowExpr; // override this
        }

        if (mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
        {
          ExprCacheCellWx *exprCell = (ExprCacheCellWx *)cell;
          if (exprCell->FetchCellExprFund() == EXPR_ENUM)
          {
            return (wxString::Format(wxT("%s"), exprCell ? exprCell->FetchCellValueString() : ""));
          }
        }
        return (wxString::Format(wxT("%s"), cell ? cell->FetchCellString((ev_ExprDisplayMode)mode) : ""));
      }
    }
  }
  return ("");
}

void TestSetupSheetTable::GlobalResultExpr(wxString &exp, wxString &value)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if (!UnisonCanAccessSharedMemory() || !tryShmLock) // 127942 MEM 04-19-2010
  {
    return;
  }

  const Expr *expr_ptr = NULL;
  bool isInherited = false;

  if (m_document->UsesGlobalResult())
    expr_ptr = (const Expr *)m_document->GetGlobalResultExpr();

  if (expr_ptr == NULL)
  {
    exp = wxEmptyString;
    value = wxEmptyString;
  }
  else
  {
    exp = expr_ptr->DisplayCell(ev_ShowExpr);
    value = expr_ptr->DisplayCell(ev_ShowValue);
  }
}
