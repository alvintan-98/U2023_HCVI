/////////////////////////////////////////////////////////////////////////////
// Name:        CTestEditor.cpp
// Purpose:     Concurrent Test editor
// Author:      Mylene Marquez
// Licence:	    2011  LTX-Credence Proprietary Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef CTEST_EDITOR_H
#include "CTestEditor.h"
#endif
#ifndef IDEFRAME_H
#include "IdeFrame.h"
#endif
#ifndef SUPPORT_DLOGS_H
#include <SupportDlogs.h>
#endif
#ifndef ENVISIONSUPPORTH
#include <enVisionSupport.h>
#endif

#ifndef ENCODE_COL
#define ENCODE_COL(c) (c)
#endif 
#ifndef ENCODE_ROW
#define ENCODE_ROW(r) ( r << 16)
#endif 
#ifndef MAKE_ADDR_RC
#define MAKE_ADDR_RC(r,c) (ENCODE_ROW(r) | ENCODE_COL(c))
#endif
#ifndef COL_MASK
#define COL_MASK 	0x0000FFFF
#endif 
#ifndef      ROW_MASK
#define ROW_MASK 	0xFFFF0000
#endif 
 
#ifndef     EXTRACT_COL
#define EXTRACT_COL(addr) (COL_MASK & addr)
#endif
#ifndef EXTRACT_ROW
#define EXTRACT_ROW(addr) ((ROW_MASK & addr) >> 16)
#endif

using namespace stgcore;

enum CTEST_TOOL_TIPS
{
// 145634 vsargsya 2013_11_07
  CTEST_ENABLE_TIP,
  CTEST_MAJOR_ID_TIP,
  CTEST_BREAKPOINT_BUTTON_TIP,
  CTEST_GLOBAL_RESULT_TIP,
  CTEST_RESULT_TIP,
  AUTO_COMPUTE_TIP,
  FREQUENCY_RADIO_TIP,
  PERIOD_RADIO_TIP,
  RESYNC_BUTTON_TIP,
  METICS_OPTION_TIP,
  AUTO_SORT_TIP,
  SERIAL_OPION_TIP
};


// CTest ToolTip static strings
const char * CTestToolTips[] =
{
// 145634 vsargsya 2013_11_07
//  CTEST_ENABLE_TIP,
"Enable expression for this Concurrent TestGroup",
// CTEST_MAJOR_ID_TIP
"Major ID for this Concurrent TestGroup",
// CTEST_BREAKPOINT_BUTTON_TIP
"Select the breakpoints in the contained TestGroups.",
// CTEST_GLOBAL_RESULT_TIP
"Global Result Expression",
// CTEST_RESULT_TIP
"Concurrent Test Result",
// AUTO_COMPUTE_TIP
"Automatically compute the base period based on refrenced periods.", 
// FREQUENCY_RADIO_TIP
"Display the Actual and Error fields as frequency.",
// PERIOD_RADIO_TIP
"Display the Actual and Error fields as periods.",
// RESYNC_BUTTON_TIP
"Resync the execution information to the TestGroup objects.",
// METICS_OPTION_TIP
"Select the collection of metrics during execution.",
// AUTO_SORT_TIP
"Automatically sort the execution information for the best utilization of Free time.",
// SERIAL_OPION_TIP
"Select the order of execution of the TestGroups in this ConcurrentTest.",
};


UnisonRowArray::UnisonRowArray()
{
}

UnisonRowArray::~UnisonRowArray()
{
  _data.Empty(); 
}

void UnisonRowArray::ClearFromVector(vector<UnisonRowArray*>& data)
{
  int num_rows = data.size();
  for(int ii = 0; ii < num_rows; ii++)
  {
    UnisonRowArray * row = data.back(); // no need to addvance
    if(row)
    {
      delete row;
    }
    data.pop_back();
  }
}

// this simply moves the group of rows up by one or down by one as defined by the moveUp flag
execMoveCommand::execMoveCommand( CTestDocument *cdoc, CExecSheet *sheet, 
                                  MoveAction action, int startrow, int numrows, int torow )
: ewCommand(true, "Move Row(s)"),
m_doc(cdoc),
m_sheet(sheet),
m_action(action),
m_startRow(startrow),
m_numRows(numrows),
m_toRow(torow)
{

}
execMoveCommand::~execMoveCommand() 
{
}

bool execMoveCommand::Do()
{
  bool status = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( m_doc->GetTestGroup() != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto test = m_doc->GetCTest_no_sem();
    if (test) 
    {
        switch (m_action) {
        case MOVE_UP: status = test->MoveUpExecCellRows(m_startRow, m_numRows );
            break;
        case MOVE_DOWN: status = test->MoveDownExecCellRows ( m_startRow, m_numRows );
            break;
        case MOVE_BEFORE: status = test->MoveBeforeExecCellRows ( m_startRow, m_numRows, m_toRow );
            break;
        case MOVE_AFTER: status = test->MoveAfterExecCellRows( m_startRow, m_numRows, m_toRow );
            break;
        }

        if(m_sheet && (status == true))
        {
            m_doc->GetExecTable()->ReloadTest();
            int newtop, newbot;
            switch (m_action) {
            case MOVE_UP:
                newtop = m_startRow - 1;
                newbot = newtop + m_numRows - 1;
                break;
            case MOVE_DOWN:
                newtop = m_startRow + 1;
                newbot = newtop + m_numRows - 1;
                break;
            case MOVE_BEFORE:
                newtop = m_toRow;
                newbot = newtop + m_numRows - 1;
                break;
            case MOVE_AFTER:
                newtop = m_toRow - m_numRows + 1;
                newbot = newtop + m_numRows - 1;
                break;
            }
            m_sheet->SelectRows(newtop, newbot);
        }
    }
  }
  return status;
}

bool execMoveCommand::Undo()
{
  bool status = false;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( m_doc->GetTestGroup() != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto test = m_doc->GetCTest_no_sem();
    if (test) 
    {
        // Reverse the Do action
        switch (m_action) {
        case MOVE_UP: status = test->MoveDownExecCellRows(m_startRow - 1, m_numRows );
            break;
        case MOVE_DOWN: status = test->MoveUpExecCellRows ( m_startRow + 1, m_numRows );
            break;
        case MOVE_BEFORE: status = test->MoveAfterExecCellRows ( m_toRow, m_numRows, m_startRow + m_numRows - 1);
            break;
        case MOVE_AFTER: status = test->MoveBeforeExecCellRows(m_toRow - m_numRows + 1, m_numRows, m_startRow);
            break;
        }

        if(m_sheet && (status == true))
        {
            if(m_sheet && (status == true))
            {
                m_doc->GetExecTable()->ReloadTest();
                int newtop, newbot;
                switch (m_action) {
                case MOVE_UP:
                case MOVE_DOWN:
                    newtop = m_startRow;
                    newbot = newtop + m_numRows - 1;
                    break;
                case MOVE_BEFORE:
                case MOVE_AFTER:
                    newtop = m_startRow;
                    newbot = newtop + m_numRows - 1;
                    break;
                }
                m_sheet->SelectRows(newtop, newbot);
            }
        }
     }
  }
  return status;
}

// this simply moves the group of rows up by one or down by one as defined by the moveUp flag
execActionCommand::execActionCommand( CTestDocument *cdoc, Action newAct, wxArrayInt &colArr )
: ewCommand(true, "Move Row(s)"),
m_doc(cdoc),
m_newAction(newAct),
m_colArray(colArr),
m_oldAction()
{
}
execActionCommand::~execActionCommand() 
{
}

bool execActionCommand::Do()
{
  bool status = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( m_doc->GetTestGroup() != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto ctest = m_doc->GetCTest_no_sem();
    if (ctest) 
    {
        switch (m_newAction) {
        case METRIC_OFF: 
        case METRIC_ON: 
        case METRIC_AVERAGE: 
            m_oldAction = (Action)(ctest->GetMetricsMode());
            ctest->SetMetricsMode((EVO_CTest::Metrics)m_newAction);
            break;
        case SERIAL_ON: 
        case SERIAL_OFF: 
            m_oldAction = ((ctest->SerialEnabled()) ? SERIAL_ON : SERIAL_OFF);
            ctest->SetSerialEnable((m_newAction == SERIAL_ON) ? true : false);
            break;
        case SECTION_ENABLE:
        case SECTION_DISABLE:
            m_oldAction = ((ctest->IsSectionEnabled(m_colArray[0]/2)) ? SECTION_ENABLE : SECTION_DISABLE);
            for (int ii = 0; ii < m_colArray.GetCount(); ii++) 
               ctest->SetExecCellSectionEnable(m_colArray[ii], (m_newAction == SECTION_ENABLE) ? true : false);
            break;
        }
    }
  }
  return status;
}

bool execActionCommand::Undo()
{
  bool status = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( m_doc->GetTestGroup() != NULL && UnisonCanAccessSharedMemory() && tryShmLock)
  {
      auto ctest = m_doc->GetCTest_no_sem();
      if (ctest) 
      {
          switch (m_oldAction) {
          case METRIC_OFF: 
          case METRIC_ON: 
          case METRIC_AVERAGE: 
              ctest->SetMetricsMode((EVO_CTest::Metrics)m_oldAction);
              break;
          case SERIAL_ON: 
          case SERIAL_OFF: 
              ctest->SetSerialEnable((m_oldAction == SERIAL_ON) ? true : false);
              break;
          case SECTION_ENABLE:
          case SECTION_DISABLE:
              for (int ii = 0; ii < m_colArray.GetCount(); ii++) 
                 ctest->SetExecCellSectionEnable(m_colArray[ii], (m_oldAction == SECTION_ENABLE) ? true : false);
              break;
          }
      }
  }
  return status;
}





////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Exec Sheet           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

BEGIN_EVENT_TABLE ( CExecSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_EXEC_FIRST, IDE_EXEC_LAST, CExecSheet::OnCommand )
EVT_MENU_RANGE(   UNDO_MENU_ID, REDO_MENU_ID, CExecSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, CExecSheet::OnCellRightDown )
EVT_SHEET_CELL_LEFT_DOWN ( wxID_ANY, CExecSheet::OnCellLeftDown )
EVT_SHEET_LABEL_RIGHT_DOWN(-1, CExecSheet::OnRowLabelRightDown)
EVT_FIND( wxID_ANY, CExecSheet::OnFind)
EVT_FIND_NEXT( wxID_ANY, CExecSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, CExecSheet::OnFind)
EVT_MOTION( CExecSheet::mouseMoved) // pseudo dnd support 139715, VG
EVT_MIDDLE_DOWN ( CExecSheet::mouseDown ) // pseudo dnd support 139715, VG
EVT_MIDDLE_UP ( CExecSheet::mouseReleased ) // pseudo dnd support 139715, VG
END_EVENT_TABLE ()


IMPLEMENT_CLASS( CExecSheet, UnisonSheet )
CExecSheet::CExecSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
			const wxSize& size,signed int style,const wxString& name )
  : UnisonSheet( parent,id,pos, size, style, name ),
    parentWindow(NULL),
    m_drag_feedback(false),
    m_block()
{
  parentWindow = (CTestWindow *)parentWindow;
//  SetSelectionMode ( wxSHEET_SelectRows );
  SetDefaultColWidth(60);
}

CExecSheet::~CExecSheet() 
{
}
/** GetColRangeBestWidth
 *  returns the best column width for the designated rows
 *  (to_row is inclusive)
 *  we ignore the group rows, so pass back 0 if this is a
 *  group row we will replace with the default value
*/
int CExecSheet::GetColRangeBestWidth(int col, int from_row, int to_row) const
{
    CExecTable* table = (CExecTable*)GetTable();
    if(table == NULL)
    {
      return 0;
    }
    wxClientDC dc(m_gridWin);
    int bestWidth = 0;
    const int numRows = GetNumberRows();
    wxSheetCoords coords(from_row, col);
    for ( coords.m_row = from_row; coords.m_row <= to_row && coords.m_row < numRows; coords.m_row++ )
    {
      // ignore the group rows, we'll use default values over columns widths calculated from
      // group row headings
      if (table->GetSpannedBlocks() != NULL && table->GetSpannedBlocks()->Index(coords) !=  wxNOT_FOUND )
      {
        continue; // see if the next row has something
      }
      int width = GetCellBestSize(coords, &dc).GetWidth();

      if ( width > bestWidth )
          bestWidth = width;
    }
    return bestWidth;
}

/** AutoSizeColRange
 * Sizes the column based upon the best column width for
 * the designated rows.(to_row is inclusive)
 * 
 *  @returns the true if the column was resized
*/
bool CExecSheet::AutoSizeColRange(int col, int from_row, int to_row)
{
    bool uses_bestWidth = false;
    int bestWidth = GetColRangeBestWidth(col, from_row, to_row);

    if ( bestWidth == 0 )
    {
      // replace with the default value
      CExecTable* table = (CExecTable*)GetTable();
      if(table)
      {
        bestWidth = table->GetDefaultColWidth(col);
        if(bestWidth < 0)
        {
          bestWidth = wxSheet::GetDefaultColWidth();
        }
      }
    }
    else
    {
       bestWidth += 10; // leave some space around text
    }

    bestWidth = (bestWidth > 200) ? 200 : bestWidth;

    if (GetColWidth(col) != bestWidth)
    {
      SetColWidth(col, bestWidth);
    }
    return uses_bestWidth;
}


void CExecSheet::OnCellLeftDown( wxSheetEvent& ev )
{
    if (ev.GetCoords().GetRow() == 0)
        SetSelectionMode( wxSHEET_SelectCols );
    else 
        SetSelectionMode ( wxSHEET_SelectRows );
    ev.Skip(true);
}

void CExecSheet::OnCellRightDown(wxSheetEvent &ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if(point.x == -1 && point.y == -1) {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
    else {
      point = ScreenToClient(point);
    }
    ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}

void CExecSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  //fprintf(stderr, "CExecSheet::DoSheetDoubleClickEvent called\n");
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }
  
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  // is the semaphore available?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    auto tobj = GetCTest_no_sem();

    CExecTable * ltxTable = (CExecTable*)GetTable();
    if( !tobj || !ltxTable ) return;
  
    CExecSheetAdapter * adapter = ltxTable->GetCExecSheetAdapter();
    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  
    if( !adapter || !cacheTable)
      return;
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
    {
      return;
    }
 
    // get the cell and see what's in it
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell && (cell->FetchCellCacheType() == WX_OBJECT_CELL))
    {
        const char * name = cell->FetchCellString(ev_ShowValue);
        if (name == NULL) return;
        std::string nameStr = name;
        size_t dotpos = nameStr.find(".");
        std::string block("");
        if (dotpos!=string::npos)
            block = nameStr.substr(dotpos+1); 
       
        std::string testName = nameStr.substr(0, dotpos);
        const BaseSymbol* what  = TR_FindSymbol( testName.c_str() );
        if (what) {
            if (block.empty())
                ExamineObject(what, NULL);
            else {
                ewContext context(block.c_str());
                ExamineObject(what, &context);
            }
        }
    }
  }
}

void CExecSheet::ShowLabelContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
	CExecTable* ltxTable = (CExecTable*)GetTable();
	if(ltxTable == NULL || eventWindow == NULL ){
	  return;
	}
	CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
	CExecSheetAdapter * adapter = (CExecSheetAdapter*)ltxTable->GetSheetAdapter();
	if(cacheTable == NULL || adapter == NULL) return;
	int cache_row = 0, cache_col = 0;
	if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	  return;
	CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
	if(cell == NULL) 
      if (!IsRowLabelCell(coords)) 
	   	return;
    else if (!IsRowLabelCell(coords)) 
        return;

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return;

      int numRows = tobj->GetNumExecCellRows();
      wxMenu menu;
      wxMenuItem* item ;
	  menu.SetTitle (_T("Row Operations"));

	  item = menu.Append( IDE_EXEC_MOVEUP,  "Move Up");
	  menu.Enable(item->GetId(),  (cache_row > 1));
	  item = menu.Append( IDE_EXEC_MOVEDOWN, _T("Move Down"));
	  menu.Enable(item->GetId(), (cache_row < numRows-1) );
      eventWindow->PopupMenu(&menu, pos.x, pos.y);
    }
}

void CExecSheet::OnRowLabelRightDown( wxSheetEvent& ev )
{
 	wxPoint point = ev.GetPosition();
 	// If from keyboard
 	if(point.x == -1 && point.y == -1) {
 		wxSize size = GetSize();
 		point.x = size.x / 2;
 		point.y = size.y / 2;
 	}
 	else {
 		point = ScreenToClient(point);
 	}
	ShowLabelContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}


CTestDocument * CExecSheet::GetCDocument()
{
  CExecTable * ltxTable = (CExecTable*)GetTable();
  if(ltxTable)
  {
    return ltxTable->GetCTestDocument();
  }
  return NULL;
}


CTestWindow *CExecSheet::GetCTestWindow()
{
  UnisonBarPanel * barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return(CTestWindow*)barPanel->GetParentBarManager()->GetParent();
}

PrivacyWrapper<EVO_CTest> CExecSheet::GetCTest_no_sem()
{
  CTestDocument * doc = GetCDocument();
  if(doc)
  {
    return doc->GetCTest_no_sem();
  }
  return NULL;
}


void CExecSheet::OnCommand(wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  CExecTable *ltxTable = (CExecTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  CExecSheetAdapter * adapter = ltxTable->GetCExecSheetAdapter();
  if(cacheTable == NULL || adapter == NULL){
    return;
  }
  CTestDocument *tdoc = ltxTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;
  ewDocManager * docmanager = NULL;
  wxArrayInt selArray;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  switch( event.GetId() )
  {
    case IDE_EXEC_MOVEUP:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        if (GetSelectedRows(selArray))
        {
            if( tdoc && tdoc->GetCommandProcessor() )
                tdoc->GetCommandProcessor()->Submit( new execMoveCommand( tdoc, this, execMoveCommand::MOVE_UP, selArray[0], selArray.GetCount()) );
        }
      }
      break;
    case IDE_EXEC_MOVEDOWN:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        if (GetSelectedRows(selArray))
        {
          if( tdoc && tdoc->GetCommandProcessor() )
              tdoc->GetCommandProcessor()->Submit( new execMoveCommand( tdoc, this, execMoveCommand::MOVE_DOWN, selArray[0], selArray.GetCount()) );
        }
      }
      break;
    case IDE_EXEC_DISABLE:
    {
      if( tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;

        if (GetSelectedColumns(selArray))
        {
          if( tdoc && tdoc->GetCommandProcessor() ) {
             tdoc->GetCommandProcessor()->Submit( new execActionCommand( tdoc, execActionCommand::SECTION_DISABLE, selArray) );
          }
        }
      }
      break;
    }
    case IDE_EXEC_ENABLE:
    {
      if( tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;

        if (GetSelectedColumns(selArray))
        {
            if( tdoc && tdoc->GetCommandProcessor() ) {
               tdoc->GetCommandProcessor()->Submit( new execActionCommand( tdoc, execActionCommand::SECTION_ENABLE, selArray) );
            }
        }
      }
      break;
    }
    case IDE_EXEC_RESULT:
    {
      if( tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        int cache_row = 0, cache_col = 0;
        if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
        {
          return;
        }
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell == NULL){
          return;
        }
        int spare3 = cell->GetSpare3();
        int row = EXTRACT_ROW(spare3);
        int col = EXTRACT_COL(spare3);

        UTL_ToolCellData foo = tobj->GetExecCellData( row, col );
        Expr * ee = foo.GetExpr();
        ExamineExpr(ee);
      }
      break;
    }
    case UNDO_MENU_ID :
      if (tryShmLock ) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Undo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      
    case REDO_MENU_ID :
      if ( tryShmLock ) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Redo();
	      tdoc->UpdateTest();
	    }
	}
      break;
    default:
      break;
  }
  // instruct event processing that we have dealt with this event 
  // and to go away and never darken our doors again.
  event.Skip(false);
}


void CExecSheet::OnFind(wxFindDialogEvent& event)
{
  event.Skip();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  wxString search_string = event.GetFindString();
  if(search_string.IsEmpty())
  {
    if( frame )frame->UnisonStatusText(wxT("No search string provided."));
    return;
  }

  wxEventType type = event.GetEventType();
  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    if (event.GetFlags() & wxFR_DOWN) // find next
    {
      wxSheetCoords coords = GetGridCursorCell();
      seek_row=coords.GetRow();    // current locus
      seek_col=coords.GetCol();    // current locus
      seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
      if(!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, false))
      {
        wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
      }
      else
      {
        wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
      }
    }
  }
  else // find previous
  {
    if (!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, true))
    {
      wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
    }
    else
    {
      wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
    }
  }
}


bool CExecSheet::GetSelectedRows(wxArrayInt& rowArray)
{
  CExecTable* ltxTable = (CExecTable*)GetTable();
  if (ltxTable == NULL){
    return(false);
  }

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  CExecSheetAdapter * adapter = ltxTable->GetCExecSheetAdapter();
  if (cacheTable == NULL || adapter == NULL){
    return(false);
  }

  wxSheetSelection * sel = GetSelection();
  if(sel && sel->HasSelection())
  {
      wxSheetBlock block = sel->GetBoundingBlock() ;
      int ht = block.GetHeight();
      if (ht < 1) return false;

      wxSheetSelectionIterator selIter(*sel);
      wxSheetCoords selectedCellCoords;
      int lastRow = -1;
      while(selIter.GetNext(selectedCellCoords) != wxSHEET_SELITER_GET_END)
      {
          if(lastRow != selectedCellCoords.GetRow()) // only hit each row once for performance
          {
              int cache_row = 0, cache_col = 0;
              if(adapter->SSCoordsToCacheCoords(selectedCellCoords.GetRow(), selectedCellCoords.GetCol(), cache_row, cache_col))
              {
                  CacheCellWx * selcell = cacheTable->GetCell(cache_row, cache_col);
                  if(selcell != NULL)
                      rowArray.Add(cache_row);
              }
              lastRow = selectedCellCoords.GetRow();
          }
      }
  }
  return(rowArray.GetCount() > 0);
}


bool CExecSheet::GetSelectedColumns(wxArrayInt& columnArray)
{
  CExecTable* ltxTable = (CExecTable*)GetTable();
  if (ltxTable == NULL){
    return(false);
  }

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  CExecSheetAdapter * adapter = ltxTable->GetCExecSheetAdapter();
  if (cacheTable == NULL || adapter == NULL){
    return(false);
  }

  wxSheetSelection sel = GetEffectiveSelection(); // includes the cursor cell coordinates
  if (sel.GetCount() != 1 )
  {
    return(false);
  }

  wxSheetSelectionIterator selIter(sel);
  wxSheetCoords selectedCellCoords;
  int lastRow = -1;
  int lastSection = -1;
  // only care about the section row
  bool rowChange = false;
  if (selIter.GetNext(selectedCellCoords) !=  wxSHEET_SELITER_GET_END)
    lastRow = selectedCellCoords.GetRow();
  do
  {
    if (lastRow != selectedCellCoords.GetRow()) break;
    int cache_row = 0, cache_col = 0;
    if (adapter->SSCoordsToCacheCoords(selectedCellCoords.GetRow(), selectedCellCoords.GetCol(), cache_row, cache_col))
    {
      CacheCellWx * selcell = cacheTable->GetCell(cache_row, cache_col);
      if(selcell != NULL){

        int selSection = cache_col / 2;
        if(selSection != lastSection)
        {
          columnArray.Add(cache_col);
          lastSection = selSection;
        }
      }
    }
  } while (selIter.GetNext(selectedCellCoords) != wxSHEET_SELITER_GET_END);
  return(columnArray.GetCount() > 0);
}




void CExecSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  bool hasContext = false;
  CExecTable* ltxTable = (CExecTable*)GetTable();
  if(ltxTable == NULL || eventWindow == NULL ){
    return;
  }
  int numCols = ltxTable->GetNumberCols();
  int numRows = ltxTable->GetNumberRows();

  int cache_row = 0, cache_col = 0;
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  CExecSheetAdapter * adapter =ltxTable->GetCExecSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ){
    return;
  }
  CTestDocument *tdoc = ltxTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;

  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost();   // must be READY
  bool compileInProgress = UnisonCompileInProcess();


  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);
  if (IsRowLabelCell(coords))
  {
    wxMenu menu;
    wxMenuItem* item ;
    menu.SetTitle (_T("Row Operations"));

    item = menu.Append( IDE_EXEC_MOVEUP,  "Move Up");
    menu.Enable(item->GetId(),  (cache_row > 1) && canAccessSharedMemory && canExecGhost );
    item = menu.Append( IDE_EXEC_MOVEDOWN, _T("Move Down"));
    menu.Enable(item->GetId(), (cache_row < numRows-1) && canAccessSharedMemory && canExecGhost );
    eventWindow->PopupMenu(&menu, pos.x, pos.y);
  } 
  else if(ltxTable->HasA(cell, BaseTestCacheTable::EXEC_HEADING_ROW))
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (tryShmLock ) // is the semaphore avaliable?
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return;
      int numSecCols = tobj->GetNumExecCellSectionCols();
	  wxMenu menu;
	  menu.SetTitle (_T("Column Operations"));
	  wxMenuItem* item = menu.Append( IDE_EXEC_DISABLE, _T("Disable Section"));
      menu.Enable(item->GetId(), (cache_col < numSecCols) && !compileInProgress && canExecGhost);
      item = menu.Append( IDE_EXEC_ENABLE, _T("Enable Section"));
      menu.Enable(item->GetId(), (cache_col < numSecCols) && !compileInProgress && canExecGhost);   
      eventWindow->PopupMenu(&menu, pos.x, pos.y);
    }
  }
  else if( ltxTable->HasA(cell, BaseTestCacheTable::OUTPUT_VALUE) )
  {
     wxMenu menu;
     menu.SetTitle (_T("Result Operations")); 
     wxMenuItem* item = NULL;
     item = menu.Append( IDE_EXEC_RESULT, _T("Expr..."));
     menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && strlen(cell->FetchCellDisplayStr()));
     eventWindow->PopupMenu(&menu, pos.x, pos.y);
  } else if (cache_row != 0) {
     wxMenu menu;
     wxMenuItem* item ;
     menu.SetTitle (_T("Row Operations"));
     item = menu.Append( IDE_EXEC_MOVEUP,  "Move Up");
     menu.Enable(item->GetId(),  (cache_row > 1) && canAccessSharedMemory && canExecGhost );
     item = menu.Append( IDE_EXEC_MOVEDOWN, _T("Move Down"));
     menu.Enable(item->GetId(), (cache_row < numRows-1) && canAccessSharedMemory && canExecGhost );
     eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }

  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}


// instigate a row move operation 139715 VG 
void CExecSheet::mouseDown( wxMouseEvent& event)
{
  bool do_skip = true; // the default=true
  wxPoint pos( event.GetPosition() );
  if ( event.MiddleIsDown() )  // we have qualification 1 for DND
    {
      int x1 = -1, y1 = -1; // give feedback.
      if ( !GetDragging() ) // we are not dragging, we can instigate the operation
	{
	  wxSheetSelection *my_selection = GetSelection ();
	  if ( my_selection && my_selection->HasSelection())
	    {
	      // find out what sheet row(s) are selected, even if that is not where we are dragging from...
	      wxSheetBlock block0 = my_selection->GetBlock (0); // hack dat, we usually only have one selection block...
	      int trow = block0.GetTop();      // get top spreadsheet row 
	      int brow = block0.GetBottom();   // get bottom spreadsheet row
	      CalcUnscrolledPosition( event.GetPosition().x, event.GetPosition().y, &x1, &y1 ); // dont be fooled
	      wxSheetCoords atnow ( XYToGridCell( x1, y1 )); // get r,c 
	      int grlw = GetRowLabelWidth (true); // stupid XYToGridCell wont tell you if you are in the labels.
 	   //   fprintf ( stderr, "CExecDropTarget::mouseDown (%d,%d) at (row %d,%d) %d vs grlw=%d\n",
 		//	x1, y1, atnow.GetRow(), atnow.GetCol(), event.GetPosition().x, grlw );
	      if (atnow.GetRow() >= trow      // are we in the selection range?
		  && atnow.GetRow() <= brow   // are we in the selection range?
		  && x1 < grlw )              // are we in the row label 
		{
		  // find the bottom pixel for coords.GetRow() and draw the 1st time
		  wxRect foo = CellToRect ( atnow );
		  DrawRowColResizingMarker( foo.GetBottom() );  // our hacked method
		  StartDragging(block0); // set a flag for enhanced feedback and capture selection range
		  do_skip = false; // no more event processing
		} 
	    }
	}
    }
  event.Skip(do_skip);
}

// row(s) moving operation 139715 VG 
void CExecSheet::mouseMoved( wxMouseEvent& event)  
{
  bool do_skip = true; // the default=true
  if ( event.MiddleIsDown() ) // only do middle mouse button
    {
      if ( GetDragging() ) // we are in the middle of the drag...
	{
	  int x1 = -1, y1 = -1; // give feedback.
	  CalcUnscrolledPosition( event.GetPosition().x, event.GetPosition().y, &x1, &y1 ); // dont be fooled
	  wxSheetCoords coords( XYToGridCell( x1, y1 )); // get r,c 
	  wxRect foo = CellToRect ( coords );  // find the bottom pixel for coords.GetRow()
	  DrawRowColResizingMarker( foo.GetBottom() );  // our repurposed method of drawing
	  do_skip = false; // no more event processing
	}
    }
  event.Skip(do_skip);
}


// complete a row move operation 139715 VG 
void CExecSheet::mouseReleased(wxMouseEvent& event)
{
  bool do_skip = true; // the default=true

  CExecTable *ltxTable = (CExecTable*)GetTable();
  if (!ltxTable) return;
  CTestDocument *tdoc = ltxTable->GetCTestDocument();
  if (!tdoc)  return;
  if ( event.MiddleUp() ) 
    {
      if ( GetDragging() )
	{ 
 	  int x1 = -1, y1 = -1;
	  CalcUnscrolledPosition( event.GetPosition().x, event.GetPosition().y, &x1, &y1 ); 
	  wxSheetCoords coords( XYToGridCell( x1, y1 )); // get r,c 
 	  
 	//  fprintf ( stderr, "CExecDropTarget::mouseReleased (%d,%d) at (row %d,%d)\n",
 	//	    x1, y1, coords.GetRow(), coords.GetCol() );
	  
	  StopDragging(); // unset a flag for enhanced feedback
	  
	  int trow = m_block.GetTop();      // get top spreadsheet row 
	  int brow = m_block.GetBottom();   // get bottom spreadsheet row 
	  int nrows = m_block.GetHeight();  // get total number of rows
	  bool status = false;
      bool moveUp = false;
	//  fprintf ( stderr, "Move Rows, drop at row %d, source block = %d..%d, Total:%d\n ", coords.GetRow(), trow, brow, nrows ); 
      SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        if( tdoc && tdoc->GetCommandProcessor() ) {
            if (coords.GetRow() > trow)
                tdoc->GetCommandProcessor()->Submit( new execMoveCommand( tdoc, this, execMoveCommand::MOVE_AFTER, trow, nrows, coords.GetRow()) );
            else if (coords.GetRow() < trow) 
                tdoc->GetCommandProcessor()->Submit( new execMoveCommand( tdoc, this, execMoveCommand::MOVE_BEFORE, trow, nrows, coords.GetRow() + 1) );
        }        
      }
	  Refresh(); // clear out all the bad drawing...
	  
	  do_skip = false; // no more event processing
	}
    }
  event.Skip(do_skip);
}

#define TRIS 7  // triangle size

void CExecSheet::DrawRowColResizingMarker( int newDragPos )
{
  if( !GetDragging() ) // for custom row move feedback
    if ( !HasMouseCursorMode(WXSHEET_CURSOR_RESIZING) ||
         ((m_dragLastPos == -1) && (newDragPos == -1)) )
         return;
 
    wxClientDC dc( m_gridWin );
    PrepareGridDC( dc );

    int left = 0, top = 0;
    CalcUnscrolledPosition( 0, 0, &left, &top );

    int right = GetColRight(GetNumberCols()-1);
    int bottom = GetRowBottom(GetNumberRows()-1);
    int cw = 0, ch = 0;
    m_gridWin->GetClientSize( &cw, &ch );
    right = wxMin(left+cw, right);
    bottom = wxMin(top+ch, bottom);

    /* const */ bool resizingRow = HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW);
    if (GetDragging())    // this is our custom  row move mode... VG
      resizingRow = true; // and  we only "drag" rows

  if( !GetDragging() ) // this is our custom  row move mode... VG
    if (GridLinesEnabled())
    {
        dc.SetPen(wxPen(GetGridLineColour(), 3, wxSOLID));

        // Draw the anchor marker so you know what row/col you're resizing
        if (resizingRow)
        {
            int anchor = GetRowTop(m_dragRowOrCol);
            dc.DrawLine( left, anchor, right, anchor );
        }
        else // resizing col
        {
            int anchor = GetColLeft(m_dragRowOrCol);
            dc.DrawLine( anchor, top, anchor, bottom );
        }
    }

    int log_fn = dc.GetLogicalFunction();
    dc.SetLogicalFunction(wxINVERT);


    if (GetDragging())  // pseudo dnd VG
      dc.SetPen(wxPen(GetGridLineColour(), 1, wxDOT ));

    if (m_dragLastPos >= 0)
    {
        if (resizingRow)
	  {
            dc.DrawLine( left, m_dragLastPos, right, m_dragLastPos );
	    if (GetDragging())  // pseudo dnd VG
	      {
		dc.DrawLine( left, m_dragLastPos, left+TRIS, m_dragLastPos );
		dc.SetPen(wxPen(GetGridLineColour(), 1, wxSOLID ));
		wxPoint tri[3];
		tri[0].x = left;
		tri[0].y = m_dragLastPos-TRIS;
		tri[1].x = left;
		tri[1].y = m_dragLastPos+TRIS;
		tri[2].x = left+TRIS;
		tri[2].y = m_dragLastPos;
		dc.DrawPolygon(3,tri);
 	      }
	  }
        else // resizing col
            dc.DrawLine( m_dragLastPos, top, m_dragLastPos, bottom );
    }

    if (GetDragging())  // pseudo dnd VG
      dc.SetPen(wxPen(GetGridLineColour(), 1, wxDOT ));

    if (newDragPos >= 0)
    {
        m_dragLastPos = newDragPos;

        if (resizingRow)
	  {
            dc.DrawLine( left, m_dragLastPos, right, m_dragLastPos );
	    if (GetDragging())  // pseudo dnd VG
	      {
		dc.DrawLine( left, m_dragLastPos, left+TRIS, m_dragLastPos );
		dc.SetPen(wxPen(GetGridLineColour(), 1, wxSOLID ));
		wxPoint tri[3];
		tri[0].x = left;
		tri[0].y = m_dragLastPos-TRIS;
		tri[1].x = left;
		tri[1].y = m_dragLastPos+TRIS;
		tri[2].x = left+TRIS;
		tri[2].y = m_dragLastPos;
		dc.DrawPolygon(3,tri);
 	      }
	  }
        else // resizing col
            dc.DrawLine( m_dragLastPos, top, m_dragLastPos, bottom );
    }

    dc.SetLogicalFunction(log_fn); // set it back since nobody else wants invert
}

void CExecSheet::StartDragging( const wxSheetBlock &blockx ) 
{
  m_block = blockx;
  m_drag_feedback = true;
  static wxCursor handCursor( wxCURSOR_HAND );
  wxSetCursor( handCursor );
//  Refresh();
}

void CExecSheet::StopDragging()
{
  m_drag_feedback = false;
  wxSetCursor( *wxSTANDARD_CURSOR );
}

 

////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////            C Exec Sheet Adapter          ////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

CExecSheetAdapter::CExecSheetAdapter() 
: m_min_col_width(20), m_max_col_width(150)
{
}

CExecSheetAdapter::~CExecSheetAdapter()
{
}

/// convenience function to get the test window from the wxsheet
CTestWindow * CExecSheetAdapter::GetCTestWindow()
{
  CExecTable * sheetTable = GetCExecTable();
  return(sheetTable->GetCTestWindow());
}


/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void CExecSheetAdapter::Rebuild()
{
  int cache_row = 0;// part of the cache coordinates and should never start over.
  CExecTable * ltxTable = GetCExecTable();
  if (!ltxTable) return;
  wxSheet * sheet = ltxTable->GetView();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if (!sheet || !cacheTable )
    return;
  
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);
  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths =  ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = userWidths;

  int num_rows = ltxTable->GetNumberRows();
  int num_cols = ltxTable->GetNumberCols();
  columnWidths.SetCount(num_cols, -1);
  userWidths.SetCount(num_cols, -1);
  for(int row = 0; row < num_rows; row++, cache_row++)
  {
    for(int col = 0; col < num_cols; col++)
    {
      CacheCellWx * cell = cacheTable->GetCell(cache_row, col);

      // we should only need to go through this once to ge a proper dc
      if(cell && attr == NULL)
      {
        SheetTechCell * sheetTech = cell->GetSheetTechHandler();
        if(sheetTech)
        {
          attr = sheetTech->FetchCellAttrPointer();
          if(attr)
            dc.SetFont(attr->GetFont());
        }
      }
      int stored_col_width = columnWidths[col];        
      int calculated_width = CalculateCellWidth(cell, &dc, min_column_width, max_column_width, stored_col_width);
      columnWidths[col] = max(calculated_width, stored_col_width);
    }
  }
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);
}


bool CExecSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
    if (ss_row >= 0 && ss_col >= -1)
    {
        cache_row = SSRowToCache(ss_row);
        cache_col = SSColToCache(ss_col);
        return true;
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Exec  Table           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


CExecTable::CExecTable (CTestDocument * doc, IdeConfigAccess * access)
:BaseTestCacheTable(doc, access), m_num_columns(2), m_num_rows(40)
{
    CExecSheetAdapter *adapter = new CExecSheetAdapter();
    adapter->SetSheetTable(this);
    SetCExecSheetAdapter(adapter);

    _ColumnWidths.Empty();
    _defaultWidths.Empty();

    m_default_cell = makeDefaultCell(0);
    m_insensitive_default_cell = makeDefaultCell(1);

}
CExecTable::~CExecTable()
{
}

int CExecTable::GetDefaultColWidth(int col)
{
  if(col >= 0 && col < _defaultWidths.GetCount())
  {
    return _defaultWidths[col];
  }
  return -1;
}
CTestDocument* CExecTable::GetCTestDocument() 
{ 
  BaseTestDocument* doc = GetDocument();
  if(doc && doc->IsKindOf(CLASSINFO(CTestDocument)))
  {
    return (CTestDocument*)doc;
  }
  return NULL;
}

/// helper function to get access to this test window
CTestWindow * CExecTable::GetCTestWindow()
{
  CExecSheet *sheet = (CExecSheet *)GetView(); // get wxsheet we use ..
  // once upon a time, the testwindow was the grandparent. With the addition of
  // the UnisonBar, we have to fish a bit more
  // sheet - content panel -- bar panel --- bar tender ---- test window
  if (!sheet) {
      return NULL;
  }
  return(sheet->GetCTestWindow());
}




wxSheetCellAttr CExecTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  CExecSheetAdapter * adapter = GetCExecSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode  mode = getDisplayMode();

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;
           
    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell == NULL)
    {
      cell = makeCacheCell(cache_row, cache_col);
      cacheTable->SetCell(cell, cache_row, cache_col);
    }
    if(cell ) // since we're not locking the tool out any more,
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false); // again, is this needed? !UnisonCanAccessSharedMemory());
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


void CExecTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();  

  CExecSheetAdapter* adapter = GetCExecSheetAdapter();
  // uncomment
  if(adapter && settings)
  {
    adapter->SetColumnBoundaries(settings->GetLong("/CTestEditor/ColumnWidth/Minimum"),
                             settings->GetLong("/CTestEditor/ColumnWidth/Maximum"));
  }
}


/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void CExecTable::doViewRebuild()
{
  CExecSheetAdapter* adapter = GetCExecSheetAdapter();
  if(adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
	adapter->Rebuild();
    // now update the actual column widths.
    ApplyColumnWidths();
  }
}


void CExecTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update 
  // the view, but not the cache.
  doViewRebuild();
}

// find the best column width for the columns currently visible on screen.
void CExecTable::ApplyColumnWidths()
{
  CExecSheet *sheet = dynamic_cast<CExecSheet*>(GetView());
  if(sheet)
  {
    wxSheetBlock visible_block = sheet->GetVisibleGridCellsBlock(false);
    sheet->BeginBatch();

    int num_cols = GetNumberCols();
    wxArrayInt& colWidths = GetUserColumnWidths();
    colWidths.SetCount(num_cols, -1);

    // we only autosize what is visible on the screen
    for(int col = 0 ; col < num_cols; col++)
    {
      // now figure out what to do about it.
      if(colWidths[col] > 0) 
        sheet->SetColWidth(col, colWidths[col]);
      else if(col % 2 && col < num_cols - NON_SECTION_COLUMNS) 
      {
        // must be a Ph column
        sheet->SetColWidth(col, 26);
      }
      else
      {
        sheet->AutoSizeColRange(col, visible_block.GetTop(), visible_block.GetBottom());
      }
    }
    sheet->EndBatch();
  }
}



void CExecTable::Rebuild(bool redrawTable)
{
  CExecSheet * sheet = (CExecSheet*)GetView();
  CExecSheetAdapter * adapter = GetCExecSheetAdapter();
  if (!adapter || !sheet) 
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

 
  ApplyColumnWidths();
}


int CExecTable::GetNumberRows()
{
  return m_num_rows < 2 ? 2 : m_num_rows;
}


int CExecTable::GetNumberCols()
{
  return m_num_columns < MIN_EXEC_COLS ? MIN_EXEC_COLS : m_num_columns;
}

void CExecTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// Sets the stored cmd string
void CExecTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString CExecTable::GetString(const wxSheetCoords &coords )  
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {  
    CExecSheetAdapter * adapter = GetCExecSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return buffer;
  }
  return m_formula_string;
}


wxString CExecTable::GetValue( const wxSheetCoords& coords )
{
    CExecSheetAdapter * adapter = GetCExecSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    // for the cell that is in edit mode, get the command line string
    if(IsEditMode(coords))
      return(GetString(coords));

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell == NULL)
        {
          cell = makeCacheCell(cache_row, cache_col);
          cacheTable->SetCell(cell, cache_row, cache_col);
        }

        if(cell)
        {
          ev_ExprDisplayMode  mode = getDisplayMode();
          if(InCopyMode())
          {
            mode = ev_ShowExpr; // override this
          }
          if(mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
          {
            ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
            if(exprCell->FetchCellExprFund() == EXPR_ENUM)
            {
              return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
            }
          }
          return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
        }
      }
    }
    return("");
}


CacheCellWx * CExecTable::makeCacheCell(int obj_row, int obj_col)
{
  CacheCellWx *cell = NULL;
  CExecSheet *sheet = dynamic_cast<CExecSheet*>(GetView());
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int execCellAttribute = BaseTestCacheTable::NO_ATTRIBUTES; // start with no
  bool doFakeRow = true;          // This is the last row and we need to note this
  bool isSensitive = true;        // do we make the cell enabled?
  bool bNeedsDisplayCell = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || sheet == NULL || !tryShmLock )
    return(NULL);

  auto m_cTest = sheet->GetCTest_no_sem();
  if (!m_cTest) return cell;
  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
  UTL_ToolCellData foo = m_cTest->GetExecCellData( obj_row, obj_col );
  UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
  UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();

  // Set default empty string
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

  // start filling up the test cell attribute
  execCellAttribute = UTLCellAttrToTest(cellAttr); 
  if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE){ 
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
  }

  int style_flags = 0;
  builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
  switch( celltype )
  {
      case UTL_ToolCellInfo::NO_CELL:
      {
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
      }
      break;
      case UTL_ToolCellInfo::LABEL:
      {
        style_flags |= WX_MARKER_2;
        execCellAttribute |= BaseTestCacheTable::EXEC_HEADING_ROW;
	   	builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));   
	   	builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
		builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
		builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
      }
      break;
      case UTL_ToolCellInfo::EXPR:
      {
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));  
        builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
        bNeedsDisplayCell = false; // don't overwrite whatever we've got
        int style_flags = 0;
        Expr * ee = foo.GetExpr(); 
        const ExprType &etype = (ee) ? ee->GetExprType() : foo.GetExprType();
        int fund_type = -1;
        builder.FishExpr(ee, etype, getDisplayMode(), getSiteNumber());
        builder.GetIntAttribute(ATTR_EXPR_FUND, &fund_type);

        // save this now in case we over write it with the pretty enum
        const char * orig_string = NULL;
        wxString valueString = wxEmptyString;
        if ( builder.GetStringAttribute( ATTR_VALUE_STRING, &orig_string))
          valueString = orig_string;
        if (ee && fund_type == EXPR_ENUM)
        {
          const char*prettyValue = ee->GetEnumValueOnly(getSiteNumber());
          builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(prettyValue)));
        }
        // we'll have to go find the colors
        const char * cmd_string = NULL;

        // should have been filled in by fish
        builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
        if ( cmd_string || !valueString.IsEmpty())
        {    
          // compare the display string and the expression string to the fully qualifed
          // results strings:
          int color = resultToColor( valueString.c_str(), cmd_string);                        
          if ( color )
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(color));  
          builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_OUTPUT_ARG_TEXT_COLOR));
        }                                                           
      }
      break;
      case UTL_ToolCellInfo::STRING:
      {
        execCellAttribute |= BaseTestCacheTable::VALUE_STRING;
        int style_flags = 0;
        builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
      }
      break;
      case UTL_ToolCellInfo::OBJECT_SUBOBJECT:
      {
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER));
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL));  
        execCellAttribute |= BaseTestCacheTable::NOT_EDITABLE;
        builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
        ev_type obj_type = foo.GetObjectType();
        const BaseSymbol* bs = foo.GetObject();
        builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL));
        builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));  
        builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
        builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
        builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
        if (bs) {
          bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
          if(bitmap == NULL) bitmap = sheet_object;
        }
      }
      break;
  }
  if(bNeedsDisplayCell)
  {
    // then we need to fill it create the cell contents based on this spec.  
    const char *dstr = foo.GetDisplayString(getDisplayMode());
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));

    dstr = foo.GetDisplayString();
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
  }

  if (cellAttr & UTL_ToolCellInfo::DISABLED) {
    builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));
  }

  builder.SetAttribute(ATTR_SPARE_1, new IntAData(execCellAttribute));
  builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)));
  cell = builder.MakeCacheCell();

  if(cell && bitmap != NULL)
  {
    SheetTechCell * sheetTech = cell->GetSheetTechHandler();
    if(sheetTech == NULL)
      return(cell); /*we're done here*/

    wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();
    if(attr == NULL || !attr->HasRenderer())
        return(cell); /*we're done here*/

    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    if(renderer)
    {
      renderer->set_bitmap(bitmap);
      renderer->set_offset(20);
      attr->SetRenderer( renderer);
    }
  }

  return(cell);
}



void CExecTable::makeAll()
{
  CExecSheet * sheet = dynamic_cast<CExecSheet*>(GetView());
  CExecSheetAdapter* adapter = GetCExecSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(sheet == NULL || adapter == NULL || cacheTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }

  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
  {
    auto cobj = sheet->GetCTest_no_sem();
    if (!cobj) return;
    sheet->GetClientSize(&sheet_width, &sheet_height);

    int cache_row = 0;// part of the cache coordinates and should never start over.
    wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
    wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

    // these will pertain to the whole sheet
    wxArrayInt& userWidths =  GetUserColumnWidths();

    // max row in sheet: go throught all sections and find out the max row need
    int nrows = cobj->GetNumExecCellRows();
    SetNumberRows(nrows);
    // max columns in sheet: total number of section * 2 including two empty column for fake section
    int ncolumns = cobj->GetMaxNumExecCellCols();
    SetNumberCols(ncolumns);
    userWidths.SetCount(ncolumns, -1); //ensure that the user widths array is at least as large as the section width


    cacheTable->set_grow_size(nrows); // now that we know how many rows there are.
    UpdateSheetRowsCols(wxSHEET_UpdateAll);
  }
}


void CExecTable::ReloadTest()
{
  Rebuild();
}



////////////////////////////////////////////////////////////////////////////////////////
///////////////////  cCheckEnterCommand & cRadioEnterCommand   /////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

cCheckEnterCommand::cCheckEnterCommand( CTestDocument *cdoc, const bool nstate )
  : ewCommand( true, "Auto compute base" ),
    m_doc(cdoc),
    m_newstate(nstate),
    m_oldstate(nstate)
{
}

cCheckEnterCommand::~cCheckEnterCommand() { }

bool cCheckEnterCommand::Do()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
    {
      if (m_doc )
	{
	  auto ctest = m_doc->GetCTest_no_sem();
	  if (ctest) 
	    {
	      m_oldstate = !m_newstate; // this is a guess, really, since we dont truely know.
	      ctest->SetAutoComputeBase( m_newstate );
        m_doc->updateResourcePage(); // set could fail due to privacy, so refresh to correct it
	      return true;
	    }
	}
    }
  return false;
}


bool cCheckEnterCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
    {
      if (m_doc )
	{
	  auto ctest = m_doc ->GetCTest_no_sem();
	  if (ctest) 
	    {
	      ctest->SetAutoComputeBase( m_oldstate );
	      return true;
 	    }
	}
    }
  return false;
}

 
cRadioEnterCommand::cRadioEnterCommand( CTestDocument *cdoc,
					const bool nstate )
  : ewCommand( true, "FrequencyPeriod" ),
    m_doc(cdoc),
    m_newstate(nstate),
    m_oldstate(nstate)
{
}

cRadioEnterCommand::~cRadioEnterCommand()
{
}

bool cRadioEnterCommand::Do()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
    {
      if (m_doc )
	{
	  auto ctest = m_doc->GetCTest_no_sem();
	  if (ctest) 
	    {
	      m_oldstate = !m_newstate;  // this is a guess, really, since we dont truely know.
	      ctest->SetDisplayPeriod( m_newstate );
	      return true;
	    }
	}
    }  
  return false;
}

bool cRadioEnterCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
    {
      if (m_doc )
	{
	  auto ctest = m_doc ->GetCTest_no_sem();
	  if (ctest) 
	    {
	      ctest->SetDisplayPeriod ( m_oldstate );
	      return true;
 	    }
	}
    }
  return false;
}


////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////          DigitalEnterCommand           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)

cDigitalEnterCommand::cDigitalEnterCommand(CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
: ewCommand( true, "Edit Text block" ),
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

cDigitalEnterCommand::cDigitalEnterCommand(CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Edit Text " + objname ),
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

cDigitalEnterCommand::~cDigitalEnterCommand()
{
}

bool cDigitalEnterCommand::Do()
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
    bool update_values = false;  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CDigitalTable * table = m_doc->GetDigitalTable();
    if( !table ) return(false);
    CDigitalSheet * sheet = (CDigitalSheet *) table->GetView();//143275
  
    CDigitalSheetAdapter * adapter = table->GetCDigitalSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);

    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);
            update_values = ctest->IsUserValDigitalCell(obj_col);
            int num_rows_before = ctest->GetNumDigitalCellRows();
            int num_cols_before = ctest->GetMaxNumDigitalCellCols();

            // cache what is there now...

            // added this way to reduce the number of times we get the ErrorTool
            m_oldname = cell->FetchCellCmdStr();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }

            success &= ctest->SetDigitalCellValue(obj_row, obj_col, m_newname.c_str());
            if (success == false)  // something is false, skip
                return success;
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            int num_rows_after = ctest->GetNumDigitalCellRows();
            int num_cols_after = ctest->GetMaxNumDigitalCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
            else if(sheet)// 143275
            {
              sheet->RefreshCell(m_coords);
            }
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // make sure our input data matches the number of cells to fill
      if( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
        return(false);

      m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
      for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);
                update_values |= ctest->IsUserValDigitalCell(obj_col);
                int num_rows_before = ctest->GetNumDigitalCellRows();
                int num_cols_before = ctest->GetMaxNumDigitalCellCols();

                UTL_ToolCellData now = ctest->GetDigitalCellData(obj_row, obj_col );
                wxString oldString = now.GetDisplayString();

                m_oldname_array.Add(oldString); // store old contents for future undo feature

                // only update if value has changed
                if( oldString.Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= ctest->SetDigitalCellValue(obj_row, obj_col, m_newname_array[idx].c_str()); 
                  int num_rows_after = ctest->GetNumDigitalCellRows();
                  int num_cols_after = ctest->GetMaxNumDigitalCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanning, mapping, and redraw everything. This can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else if (update_values) 
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  } 
  return(false);
}

bool cDigitalEnterCommand::Undo() 
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
    bool update_values = false;  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CDigitalTable * table = m_doc->GetDigitalTable();
    if( !table ) return(false);
  
    CDigitalSheetAdapter * adapter = table->GetCDigitalSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
    if( !ctest || !adapter || !cacheTable)
      return(false);

    if( !m_multicellEnter )  // single cell undo, just program the "old" value.
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);
            update_values = ctest->IsUserValDigitalCell(obj_col);
            int num_rows_before = ctest->GetNumDigitalCellRows();
            int num_cols_before = ctest->GetMaxNumDigitalCellCols();

            // value hasn't changed, skip this one
	    if( m_oldname.Cmp(m_newname) == 0 ){  
              return(true);
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            success &= ctest->SetDigitalCellValue(obj_row, obj_col, m_oldname.c_str()); 
            int num_rows_after = ctest->GetNumDigitalCellRows();
            int num_cols_after = ctest->GetMaxNumDigitalCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // put back the m_selection + m_oldname_array 
       for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); 
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);
                update_values |= ctest->IsUserValDigitalCell(obj_col);
                int num_rows_before = ctest->GetNumDigitalCellRows();
                int num_cols_before = ctest->GetMaxNumDigitalCellCols();

                // only update if value has changed
                if( m_oldname_array[idx].Cmp(m_newname_array[idx]) != 0 ) 
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write old data
                  success &= ctest->SetDigitalCellValue(obj_row, obj_col, m_oldname_array[idx].c_str());  
                  int num_rows_after = ctest->GetNumDigitalCellRows();
                  int num_cols_after = ctest->GetMaxNumDigitalCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanning, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else if (update_values) 
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  }   
  return(false);
}
////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Resource Sheet           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

BEGIN_EVENT_TABLE ( CDigitalSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_RESOURCE_FIRST, IDE_RESOURCE_LAST, CDigitalSheet::OnCommand )
EVT_MENU_RANGE(   CUT_MENU_ID, PASTE_MENU_ID, CDigitalSheet::OnCommand)
EVT_MENU_RANGE(   UNDO_MENU_ID, REDO_MENU_ID, CDigitalSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, CDigitalSheet::OnCellRightDown )
EVT_FIND( wxID_ANY, CDigitalSheet::OnFind)
EVT_FIND_NEXT( wxID_ANY, CDigitalSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, CDigitalSheet::OnFind)

END_EVENT_TABLE ()


IMPLEMENT_CLASS( CDigitalSheet, UnisonSheet )
CDigitalSheet::CDigitalSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
					const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name )
{
}
CDigitalSheet::~CDigitalSheet() 
{
}


void CDigitalSheet::OnCellRightDown(wxSheetEvent &ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if(point.x == -1 && point.y == -1) {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
    else {
      point = ScreenToClient(point);
    }
    ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());

}

CTestDocument * CDigitalSheet::GetCDocument()
{
  CDigitalTable * ltxTable = (CDigitalTable*)GetTable();
  if(ltxTable)
  {
    return ltxTable->GetCTestDocument();
  }
  return NULL;
}


CTestWindow *CDigitalSheet::GetCTestWindow()
{
  UnisonBarPanel * barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return(CTestWindow*)barPanel->GetParentBarManager()->GetParent();
}


PrivacyWrapper<EVO_CTest> CDigitalSheet::GetCTest_no_sem()
{
  CTestDocument * doc = GetCDocument();
  if(doc)
  {
    return doc->GetCTest_no_sem();
  }
  return NULL;
}


void CDigitalSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  // fprintf(stderr, "CDigitalSheet::DoSheetDoubleClickEvent called\n");
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }
  
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  // is the semaphore available?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    auto tobj = GetCTest_no_sem();

    CDigitalTable * ltxTable = (CDigitalTable*)GetTable();
    if( !tobj || !ltxTable ) return;
  
    CDigitalSheetAdapter * adapter = ltxTable->GetCDigitalSheetAdapter();
    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  
    if( !adapter || !cacheTable)
      return;
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
    {
      return;
    }
 
    // get the cell and see what's in it
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell && (cell->FetchCellCacheType() == WX_OBJECT_CELL))
    {
      const char * name = cell->FetchCellString(ev_ShowValue);
      if (name == NULL) return;
      const BaseSymbol *what = TR_FindSymbol( name );
      if (what) {
          if (what->GetType() == EV_PAT_SETUP)
          {
              ewContext context("Timing");
              ExamineObject(what, &context);
          } else if (what->GetType() == EV_PAT_SEQ) {
              ewContext context("WaveformTables");
              ExamineObject(what, &context);
          } else
              ExamineObject(what, NULL);
      }
    }
  }
}


void CDigitalSheet::OnCommand(wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  CDigitalTable * secTable = (CDigitalTable*)GetTable();
  if(secTable == NULL){
    return;
  }

  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CDigitalSheetAdapter * adapter = secTable->GetCDigitalSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;
  ewDocManager * docmanager = NULL;
  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID); 
  bool editPopupEvent = (event.GetId() == IDE_RESOURCE_CUT_CELL  ) || (event.GetId() == IDE_RESOURCE_COPY_CELL  ) || (event.GetId() == IDE_RESOURCE_PASTE_CELL);

  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!editMenuEvent && !editPopupEvent)
  {
    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if(cell == NULL){
      return;
    }
    docmanager = tdoc->GetDocumentManager();
    if(docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT("CDigitalSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                   m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
    }

    int spare3 = cell->GetSpare3();
    int row = EXTRACT_ROW(spare3);
    int col = EXTRACT_COL(spare3);
    switch( event.GetId() )
    {
      case IDE_RESOURCE_SETALL:
        if( UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          tobj->SetAllDigitalPrimary(true);
        }
        break;

      case IDE_RESOURCE_CLEARALL:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          tobj->SetAllDigitalPrimary(false);
        }
        break;
      case IDE_RESOURCE_SET:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;

	//replace with command:  tobj->SetDigitalCellValue(cache_row, cache_col, "on");
	if( tdoc && tdoc->GetCommandProcessor() )
	  {
	    wxSheetCoords mycoords ( cache_row, cache_col );
	    tdoc->GetCommandProcessor()->Submit( new cDigitalEnterCommand( tdoc, mycoords, "on" ) );
	  }
      }
      break;

      case IDE_RESOURCE_CLEAR:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;

        //replace with command: tobj->SetDigitalCellValue(cache_row, cache_col, "off");
	if( tdoc && tdoc->GetCommandProcessor() )
	  {
	    wxSheetCoords mycoords ( cache_row, cache_col );
	    tdoc->GetCommandProcessor()->Submit( new cDigitalEnterCommand( tdoc, mycoords, "off" ) );
	  }
      }
      break;

      case IDE_RESOURCE_USER_VALUE:
      if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
      {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        UTL_ToolCellData foo = tobj->GetDigitalCellData( row, col );
        Expr * ee = foo.GetExpr();
        ExamineExpr(ee);
      }
      break;

      case IDE_RESOURCE_EXAMINE:
      {
        if(tryShmLock) // is the semaphore avaliable?
        {
          const char * name = cell->FetchCellString(ev_ShowValue);
          if (name == NULL) return;
          const BaseSymbol *what = TR_FindSymbol( name );
          if (what) {
              if (what->GetType() == EV_PAT_SETUP)
              {
                  ewContext context("Timing");
                  ExamineObject(what, &context);
              } else if (what->GetType() == EV_PAT_SEQ) {
                  ewContext context("WaveformTables");
                  ExamineObject(what, &context);
              } else
                  ExamineObject(what, NULL);
          }
        }
        break;
      }   
      case CUT_MENU_ID:
      case IDE_RESOURCE_CUT_CELL:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_RESOURCE_COPY_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_RESOURCE_PASTE_CELL:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;

    case UNDO_MENU_ID :
      if (tryShmLock) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Undo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      
    case REDO_MENU_ID :
      if (tryShmLock) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Redo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      
      default:
        break;
    }
  }
  else if( UnisonCanAccessSharedMemory() )
  {
    switch(event.GetId())
    {
      case CUT_MENU_ID:
      case IDE_RESOURCE_CUT_CELL:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_RESOURCE_COPY_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_RESOURCE_PASTE_CELL:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;
    }
  }
  // instruct event processing that we have dealt with this event 
  // and to go away and never darken our doors again.
  event.Skip(false);
}


void CDigitalSheet::OnFind(wxFindDialogEvent& event)
{
  event.Skip();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  wxString search_string = event.GetFindString();
  if(search_string.IsEmpty())
  {
    if( frame )frame->UnisonStatusText(wxT("No search string provided."));
    return;
  }

  wxEventType type = event.GetEventType();
  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    if (event.GetFlags() & wxFR_DOWN) // find next
    {
      wxSheetCoords coords = GetGridCursorCell();
      seek_row=coords.GetRow();    // current locus
      seek_col=coords.GetCol();    // current locus
      seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
      if(!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, false))
      {
        wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
      }
      else
      {
        wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
      }
    }
  }
  else // find previous
  {
    if (!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, true))
    {
      wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
    }
    else
    {
      wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
    }
  }
}


void CDigitalSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  bool hasContext = false;
  CDigitalTable* secTable = (CDigitalTable*)GetTable();
  if(secTable == NULL || eventWindow == NULL ){
    return;
  }
  int cache_row = 0, cache_col = 0;
  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CDigitalSheetAdapter * adapter = secTable->GetCDigitalSheetAdapter();
  if(cacheTable == NULL || adapter == NULL){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;

  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost();   // must be READY
  bool compileInProgress = UnisonCompileInProcess();

  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);
  
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(secTable->HasA(cell, BaseTestCacheTable::BLOCK_HEADING_ROW))
  {
    if(UnisonCanAccessSharedMemory() && tryShmLock)
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return;
      if (tobj->IsPrimaryDigitalCell(cache_col))
      {
	    wxMenu menu;
	    menu.SetTitle (_T("Primary Column Operations"));
	    wxMenuItem* item = menu.Append( IDE_RESOURCE_SETALL, _T("Set All"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
        item = menu.Append( IDE_RESOURCE_CLEARALL, _T("Clear All"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        eventWindow->PopupMenu(&menu, pos.x, pos.y);
      } else if (tobj->IsUserValDigitalCell(cache_col)) {
        wxMenu menu;
        menu.SetTitle (_T("User Value Column Operations"));
        wxMenuItem* item = menu.Append( IDE_RESOURCE_CUT_CELL, _T("Cut Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
        item = menu.Append( IDE_RESOURCE_COPY_CELL, _T("Copy Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        item = menu.Append( IDE_RESOURCE_PASTE_CELL, _T("Paste Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        eventWindow->PopupMenu(&menu, pos.x, pos.y);
      }
    }
  }
  else if( cell->FetchCellCacheType() == WX_OBJECT_CELL )
  {
     wxMenu menu;
     ObjectCacheCellWx *objCell = (ObjectCacheCellWx*)cell;
     menu.SetTitle (_T("Object Operation")); 
     wxMenuItem* item = menu.Append( IDE_RESOURCE_EXAMINE, _T("Examine..."));
     if(item != NULL && (!objCell->FetchObjectExists()|| !canAccessSharedMemory))
       menu.Enable(item->GetId(), false);
     eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }
  else {
     if(UnisonCanAccessSharedMemory() && tryShmLock)
     {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        if ( tobj->IsPrimaryDigitalCell(cache_col) ) {
           wxMenu menu;
           menu.SetTitle (_T("Primary Operation"));
           wxMenuItem* item = menu.Append( IDE_RESOURCE_SET, _T("Set"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           item = menu.Append( IDE_RESOURCE_CLEAR, _T("Clear"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           eventWindow->PopupMenu(&menu, pos.x, pos.y);
        } else if (tobj->IsUserValDigitalCell(cache_col) ) {
           wxMenu menu;
           menu.SetTitle (_T("User Value Operation"));
           wxMenuItem* item = menu.Append( IDE_RESOURCE_USER_VALUE, _T("Expr..."));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           menu.AppendSeparator();
           menu.Append( IDE_RESOURCE_CUT_CELL, _T("Cut"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           item = menu.Append( IDE_RESOURCE_COPY_CELL, _T("Copy"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           item = menu.Append( IDE_RESOURCE_PASTE_CELL, _T("Paste"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           eventWindow->PopupMenu(&menu, pos.x, pos.y);
        }
     }
  }
  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}


////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////         C Digital  Adapter          /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

CDigitalSheetAdapter::CDigitalSheetAdapter() 
: m_spannedCells(NULL), m_min_col_width(20), m_max_col_width(150)
{
}

CDigitalSheetAdapter::~CDigitalSheetAdapter()
{
  if(m_spannedCells) delete m_spannedCells;
  m_spannedCells = NULL;
}

/// convenience function to get the test window from the wxsheet
CTestWindow * CDigitalSheetAdapter::GetCTestWindow()
{
  CDigitalTable * sheetTable = GetCDigitalTable();
  return(sheetTable->GetCTestWindow());
}


/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void CDigitalSheetAdapter::Rebuild()
{
  int cache_row = 0;// part of the cache coordinates and should never start over.
  CDigitalTable * ltxTable = GetCDigitalTable();
  if (!ltxTable) return;
  wxSheet * sheet = ltxTable->GetView();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if (!sheet || !cacheTable )
    return;
  
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);
  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt& userWidths =  ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = userWidths;

  int num_rows = ltxTable->GetNumberRows();
  int num_cols = ltxTable->GetNumberCols();
  columnWidths.SetCount(num_cols, -1);
  userWidths.SetCount(num_cols, -1);
  for(int row = 0; row < num_rows; row++, cache_row++)
  {
    for(int col = 0; col < num_cols; col++)
    {
      CacheCellWx * cell = cacheTable->GetCell(cache_row, col);
      ltxTable->UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, columnWidths);
    }
  }
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);
  makeSpans();
}


bool CDigitalSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
    if (ss_row >= 0 && ss_col >= 0)
    {
        cache_row = SSRowToCache(ss_row);
        cache_col = SSColToCache(ss_col);
        return true;
    }
    return false;
}


/// Clears the spanned blocks and applies the newly defined span blocks
void CDigitalSheetAdapter::applySpanning()
{
  wxSheetSelection* sel = GetSpanSelection();
  CDigitalTable * ltxTable = GetCDigitalTable();

  if(ltxTable && ltxTable->HasSpannedCells())
  {
    ltxTable->clearSpans();
  }
  if(sel && ltxTable)
  {
    ltxTable->GetView()->SetDefaultColWidth(m_max_col_width);
    ltxTable->UpdateSheetRowsCols();
    int max_sel = sel->GetCount();
    for(int index = 0; index < max_sel; index++)
    {
      const wxSheetBlock& block = sel->GetBlock(index);
	  ltxTable->SetCellSpan(block);
	}
  }
}

/// <summary>
/// Based upon the contents of the tree and wrapper, create the spanned blocks for
/// the sheet
/// </summary>
void CDigitalSheetAdapter::makeSpans()
{
  if(m_spannedCells != NULL)
  {
      delete m_spannedCells;
      m_spannedCells = NULL;
  }

  CDigitalTable * ltxTable = GetCDigitalTable();
  if (!ltxTable) return;
  wxSheet * sheet = ltxTable->GetView();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if (!sheet || !cacheTable )
    return;
  int num_display_rows = ltxTable->GetNumberRows();
  const char *groupie = NULL;  // fix spanning 148933
  int origin_row = 0;
  int span_to = 0;
  int col = 0;
  for (int row = 1;  row < num_display_rows;  row++ )
    {
      CacheCellWx * bell = cacheTable->GetCell(  row, col );
      if (bell)
	{
	  groupie = bell->FetchCellString(ev_ShowValue);
	  if (groupie && *groupie != '\0' ) // has string
	    {
	      
	      if ( origin_row < row && span_to > 0 ) // take care of old spanner, if the span_to > 0
		{
		  if(m_spannedCells == NULL) m_spannedCells = new wxSheetSelection();
		  //-----------------------------          start_row, start_column, row count, column count
		  m_spannedCells->SelectBlock(wxSheetBlock(origin_row, 0, (span_to-origin_row)+1, 1), false);
		  m_spannedCells->SelectBlock(wxSheetBlock(origin_row, 1, (span_to-origin_row)+1, 1), false);
		  m_spannedCells->SelectBlock(wxSheetBlock(origin_row, 2, (span_to-origin_row)+1, 1), false);
		}
 	      origin_row = row; // start new spanner
	      span_to = 0;
	    }
	  else if ( groupie && *groupie == '\0')  // empty string
	    span_to = row;  // count as span region
	  else
	    span_to = row; // count as span region
	}
    }
  if (span_to > 0 ) // get the last one, if necessary
    {
      if(m_spannedCells == NULL) m_spannedCells = new wxSheetSelection();
      //-----------------------------          start_row, start_column, row count, column count
      m_spannedCells->SelectBlock(wxSheetBlock(origin_row, 0, (span_to-origin_row)+1, 1), false);
      m_spannedCells->SelectBlock(wxSheetBlock(origin_row, 1, (span_to-origin_row)+1, 1), false);
      m_spannedCells->SelectBlock(wxSheetBlock(origin_row, 2, (span_to-origin_row)+1, 1), false);
    } 
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Section Table           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


CDigitalTable::CDigitalTable (CTestDocument * doc, IdeConfigAccess * access)
:BaseTestCacheTable(doc, access)
{
    CDigitalSheetAdapter *adapter = new CDigitalSheetAdapter();
    adapter->SetSheetTable(this);
    SetCDigitalSheetAdapter(adapter);

    _ColumnWidths.Empty();

    m_default_cell = makeDefaultCell(0);
    m_insensitive_default_cell = makeDefaultCell(1);

}
CDigitalTable::~CDigitalTable()
{
}


void CDigitalTable::clearSpans()
{
  // clear selection
  if(m_spannedCells)
  {
    m_spannedCells->Clear();
  }
}

CTestDocument* CDigitalTable::GetCTestDocument() 
{ 
  BaseTestDocument* doc = GetDocument();
  if(doc && doc->IsKindOf(CLASSINFO(CTestDocument)))
  {
    return (CTestDocument*)doc;
  }
  return NULL;
}

/// helper function to get access to this test window
CTestWindow * CDigitalTable::GetCTestWindow()
{
  CDigitalSheet *sheet = (CDigitalSheet *)GetView(); // get wxsheet we use ..
  // once upon a time, the testwindow was the grandparent. With the addition of
  // the UnisonBar, we have to fish a bit more
  // sheet - content panel -- bar panel --- bar tender ---- test window
  if (!sheet) {
      return NULL;
  }
  return(sheet->GetCTestWindow());
}




wxSheetCellAttr CDigitalTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  CDigitalSheetAdapter * adapter = GetCDigitalSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode  mode = getDisplayMode();

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;
           
    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell == NULL) //143275
    {
      cell = makeCacheCell(cache_row, cache_col);
      cacheTable->SetCell(cell, cache_row, cache_col);
    }
    if(cell ) // since we're not locking the tool out any more,
      // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false); // again, is this needed? !UnisonCanAccessSharedMemory());
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


void CDigitalTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();  

  CDigitalSheetAdapter* adapter = GetCDigitalSheetAdapter();
  // uncomment
  if(adapter && settings)
  {
    adapter->SetColumnBoundaries(settings->GetLong("/CTestEditor/ColumnWidth/Minimum"),
                             settings->GetLong("/CTestEditor/ColumnWidth/Maximum"));
  }
}


/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void CDigitalTable::doViewRebuild()
{
  CDigitalSheetAdapter* adapter = GetCDigitalSheetAdapter();
  if(adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
	adapter->Rebuild();
    adapter->applySpanning();

    // now update the actual column widths.
    ApplyColumnWidths();
  }
}


void CDigitalTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update 
  // the view, but not the cache.
  doViewRebuild();
}

void CDigitalTable::ApplyColumnWidths()
{
  CDigitalSheet * sheet = (CDigitalSheet *)GetView();
  if(sheet == NULL){
    return;
  }
  int num_cols = GetNumberCols();
  _ColumnWidths.SetCount(num_cols, -1);
  wxArrayInt userWidths = GetUserColumnWidths();
  userWidths.SetCount(num_cols, -1);

  int col = 0;
  sheet->BeginBatch();
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols; col++)
  {
    // first copy the value into the combined column widths list
    if(userWidths[col] > -1)
    {
      _ColumnWidths[col] = userWidths[col];
    }

    // now figure out what to do about it.
    if(_ColumnWidths[col] > -1) sheet->SetColWidth(col, _ColumnWidths[col]);
    else sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}

void CDigitalTable::Rebuild(bool redrawTable)
{
  CDigitalSheet * sheet = (CDigitalSheet*)GetView();
  CDigitalSheetAdapter * adapter = GetCDigitalSheetAdapter();
  if (!adapter || !sheet) 
    return;
  sheet->BeginBatch();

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

  sheet->EndBatch();

  if(redrawTable) sheet->Refresh();
}

bool CDigitalTable::IsAExec(const wxSheetCoords& coords)
{
  CDigitalSheetAdapter * adapter = GetCDigitalSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  int cache_row = 0, cache_col = 0;
  if(adapter == NULL || cacheTable == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL) { return false; }

  return (cell->FetchCellCacheType() == WX_OBJECT_CELL);
}

int CDigitalTable::GetNumberRows()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
  {
    CDigitalSheet * sheet = dynamic_cast<CDigitalSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetNumDigitalCellRows());
    }
  }
  return 2;
}


int CDigitalTable::GetNumberCols()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
  {
    CDigitalSheet * sheet = dynamic_cast<CDigitalSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetMaxNumDigitalCellCols());
    }
  }
  return 2;
}

void CDigitalTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// Sets the stored cmd string
void CDigitalTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString CDigitalTable::GetString(const wxSheetCoords &coords )  
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {  
    CDigitalSheetAdapter * adapter = GetCDigitalSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return buffer;
  }
  return m_formula_string;
}



// Set value for a block of cells, takes an array of strings
void CDigitalTable::SetValue( const wxSheetCoords& coords, const wxString &mystr )
{ 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if((IsAExec(coords) && !UnisonCanExecGhost()) || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxString msg = wxT("Cannot change multiple values in the test object while the system is busy.");
    if(IsAExec(coords) )
    {
      msg = wxT("Cannot change the execution object while the system is busy.");
    }

    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }
  if (HasA(coords, BaseTestCacheTable::NOT_EDITABLE))
    return;

  //140839 barnicle for sheet checkbox  
  // it will do 2 SetValues for each state change,
  // the first will be the same as the current value,
  // and the second will be the changed value.
  if ( mystr.Cmp("on") == 0 ||  mystr.Cmp("off") == 0 ) // minimize exposure
    {
      wxString currentstr = GetString( coords ); // what is the current value?
      if ( mystr.Cmp(currentstr) == 0 )          // is it the same?
	{
	  // fprintf ( stderr, "CDigitalTable::SetValue(%s) same as current value %s, rejected.\n", 
	  //            mystr.c_str(), currentstr.c_str() );
	  return;
	}
    }

  if( wxSheet::IsGridCell(coords) ) {
    CTestDocument *tdoc = GetCTestDocument();
    if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
    {
      tdoc->GetCommandProcessor()->Submit( new cDigitalEnterCommand( tdoc, coords, mystr ) );
    }
  }
  SetString(coords, mystr);
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


void CDigitalTable::SetValue( const wxSheetBlock& coords, const wxArrayString& mystr ) 
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (!UnisonCanExecGhost() || UnisonCompileInProcess() || !tryShmLock)
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

      wxString msg = wxT("Cannot change values in the test object while the system is busy.");
      if( frame )frame->UnisonStatusText(msg);
      wxLogMessage(msg);   
      return;
    }
//    if (HasA(coords, BaseTestCacheTable::NOT_EDITABLE)) 
//      return;

    CTestDocument *tdoc = GetCTestDocument();
    if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
    {
      tdoc->GetCommandProcessor()->Submit( new cDigitalEnterCommand( tdoc, coords, mystr ) );
    }
    ResetString();
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if( sheet )
      sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}

wxString CDigitalTable::GetValue( const wxSheetCoords& coords )
{
    CDigitalSheetAdapter * adapter = GetCDigitalSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    // for the cell that is in edit mode, get the command line string
    if(IsEditMode(coords))
      return(GetString(coords));

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell == NULL) //143275
        {
          cell = makeCacheCell(cache_row, cache_col);
          cacheTable->SetCell(cell, cache_row, cache_col);
        }
        if(cell)
        {
          ev_ExprDisplayMode  mode = getDisplayMode();
          if(InCopyMode())
          {
            mode = ev_ShowExpr; // override this
          }
          if(mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
          {
            ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
            if(exprCell->FetchCellExprFund() == EXPR_ENUM)
            {
              return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
            }
          }
          return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
        }
      }
    }
    return("");
}

CacheCellWx * CDigitalTable::makeCacheCell(int obj_row, int obj_col)
{
  CacheCellWx *cell = NULL;
  CDigitalSheet *sheet = dynamic_cast<CDigitalSheet*>(GetView());
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int digitalCellAttribute = BaseTestCacheTable::NO_ATTRIBUTES; // start with no
  bool doFakeRow = true;          // This is the last row and we need to note this
  bool isSensitive = true;        // do we make the cell enabled?
  bool bNeedsDisplayCell = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || sheet == NULL || !tryShmLock )
  {
    // don't need a message here.
    return(NULL);
  }

  auto m_cTest = sheet->GetCTest_no_sem();
  if (!m_cTest) return cell;
  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
  UTL_ToolCellData foo = m_cTest->GetDigitalCellData( obj_row, obj_col );
  UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
  UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();

  // Set the default settings for the cell. If we actually find something later,
  // we'll override these w/ appropriate values.
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

  // start filling up the test cell attribute
  digitalCellAttribute = UTLCellAttrToTest(cellAttr); 
  if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE){ 
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
  }

  int style_flags = 0;
  builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
  switch( celltype )
  {
    case UTL_ToolCellInfo::NO_CELL:
    {
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::LABEL:
    {
      style_flags |= WX_MARKER_2;
      digitalCellAttribute |= BaseTestCacheTable::BLOCK_HEADING_ROW;
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));   
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::EXPR:
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));  
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));

      digitalCellAttribute |=  BaseTestCacheTable::PARAM_VALUE_ROW;
      if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE) {
         const char *dstr = foo.GetDisplayString(ev_ShowValue);
         builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));
         //dstr = foo.GetDisplayString();
         builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
         bNeedsDisplayCell = false;
      }
    }
    break;
    case UTL_ToolCellInfo::OBJECT:
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL));  
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
      ev_type obj_type = foo.GetObjectType();
      const BaseSymbol* bs = foo.GetObject();
      builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL));
      builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));  
      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
      builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(1));   // aligned top
      if (bs) {
        bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
        if(bitmap == NULL) bitmap = sheet_object;
      }
    }
    break;
    case UTL_ToolCellInfo::STRING:
    {
      digitalCellAttribute |= BaseTestCacheTable::VALUE_STRING;
      builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
      if (obj_col == 0) // the session col
         builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(1));   // aligned top
    }
    break;
    case UTL_ToolCellInfo::BOOL:
    {
      builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_TOGGLE_BUTTON));
      builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(wxALIGN_CENTER));
    }
    break;

    default:
      break;
  }

  if(bNeedsDisplayCell)
  {
    // then we need to fill it create the cell contents based on this spec.  
    const char *dstr = foo.GetDisplayString(getDisplayMode());
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));

    dstr = foo.GetDisplayString();
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
  }
  builder.SetAttribute(ATTR_SPARE_1, new IntAData(digitalCellAttribute));
  builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)));
  cell = builder.MakeCacheCell();

  if(cell && bitmap != NULL)
  {
    SheetTechCell * sheetTech = cell->GetSheetTechHandler();
    if(sheetTech == NULL)
      return(cell); /*we're done here*/
                                                                                                  
    wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();
    if(attr == NULL || !attr->HasRenderer())
        return(cell); /*we're done here*/

    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    if(renderer)
    {
      renderer->set_bitmap(bitmap);
      renderer->set_offset(20);
      attr->SetRenderer( renderer);
    }
  }
  return(cell);
}


void CDigitalTable::UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                                    int &min_col_width, int &max_col_width, wxArrayInt &columnWidths)
{
    // we should only need to go through this once to ge a proper dc
    if(cell && attr == NULL)
    {
      SheetTechCell * sheetTech = cell->GetSheetTechHandler();
      if(sheetTech)
      {
        attr = sheetTech->FetchCellAttrPointer();
        if(attr)
          dc.SetFont(attr->GetFont());
      }
    }

    int stored_col_width = columnWidths[col];        
    int calculated_width = CalculateCellWidth(cell, &dc, min_col_width, max_col_width, stored_col_width);
    if (cell->FetchCellCacheType() == WX_OBJECT_CELL) {
       calculated_width += 16;
    }
    columnWidths[col] = max(calculated_width, stored_col_width);
}

void CDigitalTable::makeAll()
{
  CDigitalSheet * sheet = dynamic_cast<CDigitalSheet*>(GetView());
  CDigitalSheetAdapter* adapter = GetCDigitalSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(sheet == NULL || adapter == NULL || cacheTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }

  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {
    auto cobj = sheet->GetCTest_no_sem();
    if(cobj == NULL)
    {
      return;
    }
    // max row in sheet: go throught all sections and find out the max row need
    int nrows = cobj->GetNumDigitalCellRows();
    // max columns in sheet: total number of section * 2 including two empty column for fake section
    int ncolumns = cobj->GetMaxNumDigitalCellCols();

    sheet->GetClientSize(&sheet_width, &sheet_height);

    int cache_row = 0;// part of the cache coordinates and should never start over.
    wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
    wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

    // these will pertain to the whole sheet
    wxArrayInt userWidths =  GetUserColumnWidths();
    _ColumnWidths = userWidths;
    int min_column_width = adapter->GetMinColBoundary();
    int max_column_width = adapter->GetMaxColBoundary();

    _ColumnWidths.SetCount(ncolumns, -1);//ensure that the column widths array is at least as large as the section width
    userWidths.SetCount(ncolumns, -1); //ensure that the user widths array is at least as large as the section width

    for(int row = 0; row < nrows; row++, cache_row++)
    {
      int cache_col = 0; // restart the cache column index
      for(int col = 0; col < ncolumns; col++, cache_col++ )
      { 
        // make and stored the cell representation
        CacheCellWx *cell = makeCacheCell(row, col);
        cacheTable->SetCell(cell, cache_row, cache_col);
        UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, _ColumnWidths);

      }
    }
    ApplyColumnWidths();
    UpdateSheetRowsCols(wxSHEET_UpdateAll);
    adapter->makeSpans();
  }
}






////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////      InstrumentEnterCommand           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)

cInstrumentEnterCommand::cInstrumentEnterCommand(CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
: ewCommand( true, "Edit Text Block" ),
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

cInstrumentEnterCommand::cInstrumentEnterCommand(CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Edit Text " + objname ),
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

cInstrumentEnterCommand::~cInstrumentEnterCommand()
{
}

bool cInstrumentEnterCommand::Do()
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
    bool update_values = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CInstrumentTable * table = m_doc->GetInstrumentTable();
  
    if( !table ) return(false);
  
    CInstrumentSheetAdapter * adapter = table->GetCInstrumentSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);


    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);
            update_values = ctest->IsUserValInstrCell(obj_col);

            int num_rows_before = ctest->GetNumInstrCellRows();
            int num_cols_before = ctest->GetMaxNumInstrCellCols();

            // cache what is there now...

            // added this way to reduce the number of times we get the ErrorTool
            m_oldname = cell->FetchCellCmdStr();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            success &= ctest->SetInstrCellValue(obj_row, obj_col, m_newname.c_str());
            if (success == false)  // something is false, skip
                return success;
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            
            int num_rows_after = ctest->GetNumInstrCellRows();
            int num_cols_after = ctest->GetMaxNumInstrCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // make sure our input data matches the number of cells to fill
      if( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
        return(false);

      m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
      for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);
                update_values |= ctest->IsUserValInstrCell(obj_col);

                int num_rows_before = ctest->GetNumInstrCellRows();
                int num_cols_before = ctest->GetMaxNumInstrCellCols();

                UTL_ToolCellData now = ctest->GetInstrCellData(obj_row, obj_col );
                wxString oldString = now.GetDisplayString();

                m_oldname_array.Add(oldString); // store old contents for future undo feature

                // only update if value has changed
                if( oldString.Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= ctest->SetInstrCellValue(obj_row, obj_col, m_newname_array[idx].c_str()); 
                  int num_rows_after = ctest->GetNumInstrCellRows();
                  int num_cols_after = ctest->GetMaxNumInstrCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else if (update_values)
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  } 
  return(false);
}

bool cInstrumentEnterCommand::Undo() 
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
    bool update_values = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CInstrumentTable * table = m_doc->GetInstrumentTable();
  
    if( !table ) return(false);
  
    CInstrumentSheetAdapter * adapter = table->GetCInstrumentSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);


    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);
            update_values = ctest->IsUserValInstrCell(obj_col);

            int num_rows_before = ctest->GetNumInstrCellRows();
            int num_cols_before = ctest->GetMaxNumInstrCellCols();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            success &= ctest->SetInstrCellValue(obj_row, obj_col, m_oldname.c_str());

            int num_rows_after = ctest->GetNumInstrCellRows();
            int num_cols_after = ctest->GetMaxNumInstrCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // reverse old,new arrays
      
       for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);
                update_values |= ctest->IsUserValInstrCell(obj_col);

                int num_rows_before = ctest->GetNumInstrCellRows();
                int num_cols_before = ctest->GetMaxNumInstrCellCols();

                 // only update if value has changed
                if( m_oldname_array[idx].Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);
                  // and write new data
                  success &= ctest->SetInstrCellValue(obj_row, obj_col, m_oldname_array[idx].c_str()); 
                  int num_rows_after = ctest->GetNumInstrCellRows();
                  int num_cols_after = ctest->GetMaxNumInstrCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else if (update_values)
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  } 
  return(false);
}
////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Resource Sheet           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

BEGIN_EVENT_TABLE ( CInstrumentSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_RESOURCE_FIRST, IDE_RESOURCE_LAST, CInstrumentSheet::OnCommand )
EVT_MENU_RANGE(   UNDO_MENU_ID, REDO_MENU_ID, CInstrumentSheet::OnCommand)
EVT_MENU_RANGE(   CUT_MENU_ID, PASTE_MENU_ID, CInstrumentSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, CInstrumentSheet::OnCellRightDown )
EVT_FIND( wxID_ANY, CInstrumentSheet::OnFind)
EVT_FIND_NEXT( wxID_ANY, CInstrumentSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, CInstrumentSheet::OnFind)
END_EVENT_TABLE ()


IMPLEMENT_CLASS( CInstrumentSheet, UnisonSheet )
CInstrumentSheet::CInstrumentSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
					const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name )
{
}
CInstrumentSheet::~CInstrumentSheet() 
{
}

void CInstrumentSheet::OnCellRightDown(wxSheetEvent &ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if(point.x == -1 && point.y == -1) {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
    else {
      point = ScreenToClient(point);
    }
    ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());

}

CTestDocument * CInstrumentSheet::GetCDocument()
{
  CInstrumentTable * ltxTable = (CInstrumentTable*)GetTable();
  if(ltxTable)
  {
    return ltxTable->GetCTestDocument();
  }
  return NULL;
}



CTestWindow *CInstrumentSheet::GetCTestWindow()
{
  UnisonBarPanel * barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return(CTestWindow*)barPanel->GetParentBarManager()->GetParent();
}


PrivacyWrapper<EVO_CTest> CInstrumentSheet::GetCTest_no_sem()
{
  CTestDocument * doc = GetCDocument();
  if(doc)
  {
    return doc->GetCTest_no_sem();
  }
  return NULL;
}


void CInstrumentSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  //  fprintf(stderr, "CInstrumentSheet::DoSheetDoubleClickEvent called\n");
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }
  
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  // is the semaphore available?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    auto tobj = GetCTest_no_sem();

    CInstrumentTable * ltxTable = (CInstrumentTable*)GetTable();
    if( !tobj || !ltxTable ) return;
  
    CInstrumentSheetAdapter * adapter = ltxTable->GetCInstrumentSheetAdapter();
    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  
    if( !adapter || !cacheTable)
      return;
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
    {
      return;
    }
 
    // get the cell and see what's in it
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell && (cell->FetchCellCacheType() == WX_OBJECT_CELL))
    {
      const char * name = cell->FetchCellString(ev_ShowValue);
      if (name == NULL) return;
      const BaseSymbol *what = TR_FindSymbol( name );
      if (what) 
      {
          // Launche with context
          if (what->GetType() == EV_PAT_SETUP)
          {
              ewContext context("Timing");
              ExamineObject(what, &context);
          } else if (what->GetType() == EV_PAT_SEQ) {
              ewContext context("WaveformTables");
              ExamineObject(what, &context);
          } else
              ExamineObject(what, NULL);
      }
    }
  }
}


void CInstrumentSheet::OnCommand(wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  CInstrumentTable * secTable = (CInstrumentTable*)GetTable();
  if(secTable == NULL){
    return;
  }

  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CInstrumentSheetAdapter * adapter = secTable->GetCInstrumentSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;
  ewDocManager * docmanager = NULL;
  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID); 
  bool editPopupEvent = (event.GetId() == IDE_RESOURCE_CUT_CELL  ) || (event.GetId() == IDE_RESOURCE_COPY_CELL  ) || (event.GetId() == IDE_RESOURCE_PASTE_CELL);

  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!editMenuEvent && !editPopupEvent)
  {
    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if(cell == NULL){
      return;
    }
    docmanager = tdoc->GetDocumentManager();
    if(docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT("CInstrumentSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                   m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
    }

    if( !UnisonCanAccessSharedMemory() )
    {
      return;
    }

    int spare3 = cell->GetSpare3();
    int row = EXTRACT_ROW(spare3);
    int col = EXTRACT_COL(spare3);
    switch( event.GetId() )
    {
      case IDE_RESOURCE_SETALL:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          tobj->SetAllInstrPrimary(true);
        }
        break;

      case IDE_RESOURCE_CLEARALL:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          tobj->SetAllInstrPrimary(false);
        }
        break;
      case IDE_RESOURCE_SET:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
	  //replace with command:  tobj->SetInstrCellValue(cache_row, cache_col, "on");
	  if( tdoc && tdoc->GetCommandProcessor() )
	    {
	      wxSheetCoords mycoords ( cache_row, cache_col );
	      tdoc->GetCommandProcessor()->Submit( new cInstrumentEnterCommand( tdoc, mycoords, "on" ) );
	    }

        }
        break;

      case IDE_RESOURCE_CLEAR:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          //replace with command:    tobj->SetInstrCellValue(cache_row, cache_col, "off");
	  if( tdoc && tdoc->GetCommandProcessor() )
	    {
	      wxSheetCoords mycoords ( cache_row, cache_col );
	      tdoc->GetCommandProcessor()->Submit( new cInstrumentEnterCommand( tdoc, mycoords, "off" ) );
	    }
        }
        break;

      case IDE_RESOURCE_USER_VALUE:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          UTL_ToolCellData foo = tobj->GetInstrCellData( row, col );
          Expr * ee = foo.GetExpr();
          ExamineExpr(ee);
        }
        break;
      case IDE_RESOURCE_EXAMINE:
      {
        if(tryShmLock) // is the semaphore avaliable?
        {
          const char * name = cell->FetchCellString(ev_ShowValue);
          if (name == NULL) return;
          const BaseSymbol *what = TR_FindSymbol( name );
          if (what) 
          {
              // Launche with context
              if (what->GetType() == EV_PAT_SETUP)
              {
                   ewContext context("Timing");
                   ExamineObject(what, &context);
              } else if (what->GetType() == EV_PAT_SEQ) {
                   ewContext context("WaveformTables");
                   ExamineObject(what, &context);
              } else
                   ExamineObject(what, NULL);
          }
        }
        break;
      }   
      case CUT_MENU_ID:
      case IDE_RESOURCE_CUT_CELL:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_RESOURCE_COPY_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_RESOURCE_PASTE_CELL:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;

    case UNDO_MENU_ID :
      if (tryShmLock) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Undo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      
    case REDO_MENU_ID :
      if ( tryShmLock ) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Redo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      

      default:
        break;
    }
  }
  else if( UnisonCanAccessSharedMemory() )
  {
    switch(event.GetId())
    {
      case CUT_MENU_ID:
      case IDE_RESOURCE_CUT_CELL:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_RESOURCE_COPY_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_RESOURCE_PASTE_CELL:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;
    }
  }
  // instruct event processing that we have dealt with this event 
  // and to go away and never darken our doors again.
  event.Skip(false);
}


void CInstrumentSheet::OnFind(wxFindDialogEvent& event)
{
  event.Skip();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  wxString search_string = event.GetFindString();
  if(search_string.IsEmpty())
  {
    if( frame )frame->UnisonStatusText(wxT("No search string provided."));
    return;
  }

  wxEventType type = event.GetEventType();
  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    if (event.GetFlags() & wxFR_DOWN) // find next
    {
      wxSheetCoords coords = GetGridCursorCell();
      seek_row=coords.GetRow();    // current locus
      seek_col=coords.GetCol();    // current locus
      seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
      if(!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, false))
      {
        wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
      }
      else
      {
        wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
      }
    }
  }
  else // find previous
  {
    if (!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, true))
    {
      wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
    }
    else
    {
      wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
    }
  }
}


void CInstrumentSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  bool hasContext = false;
  CInstrumentTable* secTable = (CInstrumentTable*)GetTable();
  if(secTable == NULL || eventWindow == NULL ){
    return;
  }
  int cache_row = 0, cache_col = 0;
  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CInstrumentSheetAdapter * adapter = secTable->GetCInstrumentSheetAdapter();
  if(cacheTable == NULL || adapter == NULL){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;

  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost();   // must be READY
  bool compileInProgress = UnisonCompileInProcess();

  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);
  
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(secTable->HasA(cell, BaseTestCacheTable::BLOCK_HEADING_ROW))
  {
    if(UnisonCanAccessSharedMemory() && tryShmLock )
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return;
      if (tobj->IsPrimaryInstrCell(cache_col))
      {
	    wxMenu menu;
	    menu.SetTitle (_T("Primary Column Operations"));
	    wxMenuItem* item = menu.Append( IDE_RESOURCE_SETALL, _T("Set All"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
        item = menu.Append( IDE_RESOURCE_CLEARALL, _T("Clear All"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        eventWindow->PopupMenu(&menu, pos.x, pos.y);
      } else if (tobj->IsUserValInstrCell(cache_col)) {
        wxMenu menu;
        menu.SetTitle (_T("User Value Column Operations"));
        wxMenuItem* item = menu.Append( IDE_RESOURCE_CUT_CELL, _T("Cut Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
        item = menu.Append( IDE_RESOURCE_COPY_CELL, _T("Copy Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        item = menu.Append( IDE_RESOURCE_PASTE_CELL, _T("Paste Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        eventWindow->PopupMenu(&menu, pos.x, pos.y);
      }
    }
  }
  else if( cell->FetchCellCacheType() == WX_OBJECT_CELL )
  {
     wxMenu menu;
     ObjectCacheCellWx *objCell = (ObjectCacheCellWx*)cell;
     menu.SetTitle (_T("Objects Operations")); 
     wxMenuItem* item = menu.Append( IDE_RESOURCE_EXAMINE, _T("Examine..."));
     if(item != NULL && (!objCell->FetchObjectExists()|| !canAccessSharedMemory))
       menu.Enable(item->GetId(), false);
     eventWindow->PopupMenu(&menu, pos.x, pos.y);
  } else {
     if(UnisonCanAccessSharedMemory() && tryShmLock )
     {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        if ( tobj->IsPrimaryInstrCell(cache_col) ) {
           wxMenu menu;
           menu.SetTitle (_T("Primary Operation"));
           wxMenuItem* item = menu.Append( IDE_RESOURCE_SET, _T("Set"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           item = menu.Append( IDE_RESOURCE_CLEAR, _T("Clear"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           eventWindow->PopupMenu(&menu, pos.x, pos.y);
        } else if (tobj->IsUserValInstrCell(cache_col) ) {
           wxMenu menu;
           menu.SetTitle (_T("User Value Operation"));
           wxMenuItem* item = menu.Append( IDE_RESOURCE_USER_VALUE, _T("Expr..."));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           menu.AppendSeparator();
           menu.Append( IDE_RESOURCE_CUT_CELL, _T("Cut"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           item = menu.Append( IDE_RESOURCE_COPY_CELL, _T("Copy"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           item = menu.Append( IDE_RESOURCE_PASTE_CELL, _T("Paste"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           eventWindow->PopupMenu(&menu, pos.x, pos.y);
        }
     }
  }

  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}


////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////            C Instrument Adapter          /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

CInstrumentSheetAdapter::CInstrumentSheetAdapter() 
: m_min_col_width(20), m_max_col_width(150)
{
}

CInstrumentSheetAdapter::~CInstrumentSheetAdapter()
{
}

/// convenience function to get the test window from the wxsheet
CTestWindow * CInstrumentSheetAdapter::GetCTestWindow()
{
  CInstrumentTable * sheetTable = GetCInstrumentTable();
  return(sheetTable->GetCTestWindow());
}


/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void CInstrumentSheetAdapter::Rebuild()
{
  int cache_row = 0;// part of the cache coordinates and should never start over.
  CInstrumentTable * ltxTable = GetCInstrumentTable();
  if (!ltxTable) return;
  wxSheet * sheet = ltxTable->GetView();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if (!sheet || !cacheTable )
    return;
  
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);
  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths =  ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = userWidths;

  int num_rows = ltxTable->GetNumberRows();
  int num_cols = ltxTable->GetNumberCols();
  columnWidths.SetCount(num_cols, -1);
  userWidths.SetCount(num_cols, -1);
  for(int row = 0; row < num_rows; row++, cache_row++)
  {
    for(int col = 0; col < num_cols; col++)
    {
      CacheCellWx * cell = cacheTable->GetCell(cache_row, col);
      ltxTable->UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, columnWidths);
    }
  }
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);
}


bool CInstrumentSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
    if (ss_row >= 0 && ss_col >= 0)
    {
        cache_row = SSRowToCache(ss_row);
        cache_col = SSColToCache(ss_col);
        return true;
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Section Table           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


CInstrumentTable::CInstrumentTable (CTestDocument * doc, IdeConfigAccess * access)
:BaseTestCacheTable(doc, access)
{
    CInstrumentSheetAdapter *adapter = new CInstrumentSheetAdapter();
    adapter->SetSheetTable(this);
    SetCInstrumentSheetAdapter(adapter);

    _ColumnWidths.Empty();

    m_default_cell = makeDefaultCell(0);
    m_insensitive_default_cell = makeDefaultCell(1);

}
CInstrumentTable::~CInstrumentTable()
{
}


CTestDocument* CInstrumentTable::GetCTestDocument() 
{ 
  BaseTestDocument* doc = GetDocument();
  if(doc && doc->IsKindOf(CLASSINFO(CTestDocument)))
  {
    return (CTestDocument*)doc;
  }
  return NULL;
}

/// helper function to get access to this test window
CTestWindow * CInstrumentTable::GetCTestWindow()
{
  CInstrumentSheet *sheet = (CInstrumentSheet *)GetView(); // get wxsheet we use ..
  // once upon a time, the testwindow was the grandparent. With the addition of
  // the UnisonBar, we have to fish a bit more
  // sheet - content panel -- bar panel --- bar tender ---- test window
  if (!sheet) {
      return NULL;
  }
  return(sheet->GetCTestWindow());
}




wxSheetCellAttr CInstrumentTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  CInstrumentSheetAdapter * adapter = GetCInstrumentSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode  mode = getDisplayMode();

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;
           
    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell == NULL) //143275
    {
      cell = makeCacheCell(cache_row, cache_col);
      cacheTable->SetCell(cell, cache_row, cache_col);
    }
    if(cell ) // since we're not locking the tool out any more,
      // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false); // again, is this needed? !UnisonCanAccessSharedMemory());
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


void CInstrumentTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();  

  CInstrumentSheetAdapter* adapter = GetCInstrumentSheetAdapter();
  // uncomment
  if(adapter && settings)
  {
    adapter->SetColumnBoundaries(settings->GetLong("/CTestEditor/ColumnWidth/Minimum"),
                             settings->GetLong("/CTestEditor/ColumnWidth/Maximum"));
  }
}


/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void CInstrumentTable::doViewRebuild()
{
  CInstrumentSheetAdapter* adapter = GetCInstrumentSheetAdapter();
  if(adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
	adapter->Rebuild();

    // now update the actual column widths.
    ApplyColumnWidths();
  }
}


void CInstrumentTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update 
  // the view, but not the cache.
  doViewRebuild();
}

void CInstrumentTable::ApplyColumnWidths()
{
  CInstrumentSheet * sheet = (CInstrumentSheet *)GetView();
  if(sheet == NULL){
    return;
  }
  int num_cols = GetNumberCols();
  _ColumnWidths.SetCount(num_cols, -1);
  wxArrayInt userWidths = GetUserColumnWidths();
  userWidths.SetCount(num_cols, -1);

  int col = 0;
  sheet->BeginBatch();
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols; col++)
  {
    // first copy the value into the combined column widths list
    if(userWidths[col] > 0)
    {
      _ColumnWidths[col] = userWidths[col];
    }

    // now figure out what to do about it.
    if(_ColumnWidths[col] > 0) sheet->SetColWidth(col, _ColumnWidths[col]);
    else sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}

void CInstrumentTable::Rebuild(bool redrawTable)
{
  CInstrumentSheet * sheet = (CInstrumentSheet*)GetView();
  CInstrumentSheetAdapter * adapter = GetCInstrumentSheetAdapter();
  if (!adapter || !sheet) 
    return;
  sheet->BeginBatch();

  // keep this upt to date with any possible configuration changes
  freeDefaultCell(0);
  freeDefaultCell(1);
  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  // since this is a complete rebuild, dump the cache and the wrapper map
  FlushCache();

  // makes the cachetable contents and the test wrapper map contents
  makeAll();

  ApplyColumnWidths();

  sheet->EndBatch();

  if(redrawTable) sheet->Refresh();
}

bool CInstrumentTable::IsAExec(const wxSheetCoords& coords)
{
  CInstrumentSheetAdapter * adapter = GetCInstrumentSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  int cache_row = 0, cache_col = 0;
  if(adapter == NULL || cacheTable == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL) { return false; }

  return (cell->FetchCellCacheType() == WX_OBJECT_CELL);
}

int CInstrumentTable::GetNumberRows()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
  {
    CInstrumentSheet * sheet = dynamic_cast<CInstrumentSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetNumInstrCellRows());
    }
  }
  return 2;
}


int CInstrumentTable::GetNumberCols()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
  {
    CInstrumentSheet * sheet = dynamic_cast<CInstrumentSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetMaxNumInstrCellCols());
    }
  }
  return 2;
}

void CInstrumentTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// Sets the stored cmd string
void CInstrumentTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString CInstrumentTable::GetString(const wxSheetCoords &coords )  
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {  
    CInstrumentSheetAdapter * adapter = GetCInstrumentSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return buffer;
  }
  return m_formula_string;
}

void CInstrumentTable::SetValue( const wxSheetCoords& coords, const wxString& mystr ) 
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if((IsAExec(coords) && !UnisonCanExecGhost()) || UnisonCompileInProcess() || !tryShmLock)
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

      wxString msg = wxT("Cannot change values in the test object while the system is busy.");
      if(IsAExec(coords) )
      {
        msg = wxT("Cannot change the execution object while the system is busy.");
      }
      if( frame )frame->UnisonStatusText(msg);
      wxLogMessage(msg);   
      return;
    }
    if (HasA(coords, BaseTestCacheTable::NOT_EDITABLE))
      return;

    //140839 barnicle for sheet checkbox  
    // it will do 2 SetValues for each state change,
    // the first will be the same as the current value,
    // and the second will be the changed value.
    if ( mystr.Cmp("on") == 0 ||  mystr.Cmp("off") == 0 ) // minimize exposure
      {
	wxString currentstr = GetString( coords ); // what is the current value?
	if ( mystr.Cmp(currentstr) == 0 )          // is it the same?
	  {
	    return;
	  }
      }
    
    if( wxSheet::IsGridCell(coords) ) {
      CTestDocument *tdoc = GetCTestDocument();
      if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
      {
        tdoc->GetCommandProcessor()->Submit( new cInstrumentEnterCommand( tdoc, coords, mystr ) );
      }
    }

    SetString(coords, mystr);
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if( sheet )
      sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


// Set value for a block of cells, takes an array of strings
void CInstrumentTable::SetValue( const wxSheetBlock& coords, const wxArrayString &mystr )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanExecGhost() || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxString msg = wxT("Cannot change multiple values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  CTestDocument *tdoc = GetCTestDocument();
  if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
  {
    tdoc->GetCommandProcessor()->Submit( new cInstrumentEnterCommand( tdoc, coords, mystr ) );
  }
  ResetString();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


wxString CInstrumentTable::GetValue( const wxSheetCoords& coords )
{
    CInstrumentSheetAdapter * adapter = GetCInstrumentSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    // for the cell that is in edit mode, get the command line string
    if(IsEditMode(coords))
      return(GetString(coords));

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell == NULL) //143275
        {
          cell = makeCacheCell(cache_row, cache_col);
          cacheTable->SetCell(cell, cache_row, cache_col);
        }
        if(cell)
        {
          ev_ExprDisplayMode  mode = getDisplayMode();
          if(InCopyMode())
          {
            mode = ev_ShowExpr; // override this
          }
          if(mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
          {
            ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
            if(exprCell->FetchCellExprFund() == EXPR_ENUM)
            {
              return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
            }
          }
          return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
        }
      }
    }
    return("");
}

CacheCellWx * CInstrumentTable::makeCacheCell(int obj_row, int obj_col)
{
  CacheCellWx *cell = NULL;
  CInstrumentSheet *sheet = dynamic_cast<CInstrumentSheet*>(GetView());
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int instrCellAttribute = BaseTestCacheTable::NO_ATTRIBUTES; // start with no
  bool doFakeRow = true;          // This is the last row and we need to note this
  bool isSensitive = true;        // do we make the cell enabled?
  bool bNeedsDisplayCell = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || sheet == NULL || !tryShmLock )
  {
    // don't need a message here.
    return(NULL);
  }

  auto m_cTest = sheet->GetCTest_no_sem();
  if (!m_cTest) return cell;
  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
  UTL_ToolCellData foo = m_cTest->GetInstrCellData( obj_row, obj_col );
  UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
  UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
  // start filling up the test cell attribute
  instrCellAttribute = UTLCellAttrToTest(cellAttr); 
  if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE){ 
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
  }

  int style_flags = 0;
  builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
  switch( celltype )
  {
    case UTL_ToolCellInfo::NO_CELL:
    {
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::LABEL:
    {
      style_flags |= WX_MARKER_2;
      instrCellAttribute |= BaseTestCacheTable::BLOCK_HEADING_ROW;
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));   
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
//      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::EXPR:
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));  
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
      instrCellAttribute |=  BaseTestCacheTable::PARAM_VALUE_ROW;
      if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE) {
         const char *dstr = foo.GetDisplayString(ev_ShowValue);
         builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));
         //dstr = foo.GetDisplayString();
         builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
         bNeedsDisplayCell = false;
      }
    }
    break;
    case UTL_ToolCellInfo::OBJECT:
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL));  
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
      ev_type obj_type = foo.GetObjectType();
      const BaseSymbol* bs = foo.GetObject();
      builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL));
      builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));  
      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
      if (bs) {
        bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
        if(bitmap == NULL) bitmap = sheet_object;
      }
    }
    break;
    case UTL_ToolCellInfo::STRING:
    {
      instrCellAttribute |= BaseTestCacheTable::VALUE_STRING;
      int style_flags = 0;
      builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
    }
    break;
    case UTL_ToolCellInfo::BOOL:
    {
      builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_TOGGLE_BUTTON));
      builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(wxALIGN_CENTER));
    }
    break;

    default:
      break;
  }
  if(bNeedsDisplayCell)
  {
    // then we need to fill it create the cell contents based on this spec.  
    const char *dstr = foo.GetDisplayString(getDisplayMode());
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));

    dstr = foo.GetDisplayString();
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
  }

  builder.SetAttribute(ATTR_SPARE_1, new IntAData(instrCellAttribute));
  builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)));
  cell = builder.MakeCacheCell();

  if(cell && bitmap != NULL)
  {
    SheetTechCell * sheetTech = cell->GetSheetTechHandler();
    if(sheetTech == NULL)
      return(cell); /*we're done here*/

    wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();
    if(attr == NULL || !attr->HasRenderer())
        return(cell); /*we're done here*/

    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    if(renderer)
    {
      renderer->set_bitmap(bitmap);
      renderer->set_offset(20);
      attr->SetRenderer( renderer);
    }
  }
  return(cell);
}


void CInstrumentTable::UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                                    int &min_col_width, int &max_col_width, wxArrayInt &columnWidths)
{
    // we should only need to go through this once to ge a proper dc

    if(cell && attr == NULL)
    {
      SheetTechCell * sheetTech = cell->GetSheetTechHandler();
      if(sheetTech)
      {
        attr = sheetTech->FetchCellAttrPointer();
        if(attr)
          dc.SetFont(attr->GetFont());
      }
    }

    int stored_col_width = columnWidths[col];        
    int calculated_width = CalculateCellWidth(cell, &dc, min_col_width, max_col_width, stored_col_width);
    if (cell->FetchCellCacheType() == WX_OBJECT_CELL) {
       calculated_width += 16;
    }
    columnWidths[col] = max(calculated_width, stored_col_width);
}

void CInstrumentTable::makeAll()
{
  CInstrumentSheet * sheet = dynamic_cast<CInstrumentSheet*>(GetView());
  CInstrumentSheetAdapter* adapter = GetCInstrumentSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(sheet == NULL || adapter == NULL || cacheTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }

  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
  {
    auto cobj = sheet->GetCTest_no_sem();
    if(cobj == NULL)
    {
      return;
    }
    // max row in sheet: go throught all sections and find out the max row need
    int nrows = cobj->GetNumInstrCellRows();
    // max columns in sheet: total number of section * 2 including two empty column for fake section
    int ncolumns = cobj->GetMaxNumInstrCellCols();

    sheet->GetClientSize(&sheet_width, &sheet_height);

    int cache_row = 0;// part of the cache coordinates and should never start over.
    wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
    wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

    // these will pertain to the whole sheet
    wxArrayInt userWidths =  GetUserColumnWidths();
    _ColumnWidths = userWidths;
    int min_column_width = adapter->GetMinColBoundary();
    int max_column_width = adapter->GetMaxColBoundary();

    _ColumnWidths.SetCount(ncolumns, -1);//ensure that the column widths array is at least as large as the section width
    userWidths.SetCount(ncolumns, -1); //ensure that the user widths array is at least as large as the section width

    for(int row = 0; row < nrows; row++, cache_row++)
    {
      int cache_col = 0; // restart the cache column index
      for(int col = 0; col < ncolumns; col++, cache_col++ )
      { 
        // make and stored the cell representation
        CacheCellWx *cell = makeCacheCell(row, col);
        cacheTable->SetCell(cell, cache_row, cache_col);
        UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, _ColumnWidths);
      }
    }

    UpdateSheetRowsCols(wxSHEET_UpdateAll);
  }
}






////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////         SyncRefEnterCommand           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)

cSyncRefEnterCommand::cSyncRefEnterCommand(CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
: ewCommand( true, "Edit Text Block" ),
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

cSyncRefEnterCommand::cSyncRefEnterCommand(CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Edit Text " + objname ),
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

cSyncRefEnterCommand::~cSyncRefEnterCommand()
{
}

bool cSyncRefEnterCommand::Do()
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
    bool update_values = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CSyncRefTable * table = m_doc->GetSyncRefTable();
  
    if( !table ) return(false);
  
    CSyncRefSheetAdapter * adapter = table->GetCSyncRefSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);


    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);
            update_values = ctest->IsUserValSyncCell(obj_col);

            int num_rows_before = ctest->GetNumSyncCellRows();
            int num_cols_before = ctest->GetMaxNumSyncCellCols();

            // cache what is there now...

            // added this way to reduce the number of times we get the ErrorTool
            m_oldname = cell->FetchCellCmdStr();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }

            success &= ctest->SetSyncCellValue(obj_row, obj_col, m_newname.c_str());
            if (success == false)  // something is false, skip
                return success;

            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            int num_rows_after = ctest->GetNumSyncCellRows();
            int num_cols_after = ctest->GetMaxNumSyncCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // make sure our input data matches the number of cells to fill
      if( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
        return(false);

      m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
      for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);
                update_values |= ctest->IsUserValSyncCell(obj_col);

                int num_rows_before = ctest->GetNumSyncCellRows();
                int num_cols_before = ctest->GetMaxNumSyncCellCols();

                UTL_ToolCellData now = ctest->GetSyncCellData(obj_row, obj_col );
                wxString oldString = now.GetDisplayString();

                m_oldname_array.Add(oldString); // store old contents for future undo feature

                // only update if value has changed
                if( oldString.Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= ctest->SetSyncCellValue(obj_row, obj_col, m_newname_array[idx].c_str()); 
                  int num_rows_after = ctest->GetNumSyncCellRows();
                  int num_cols_after = ctest->GetMaxNumSyncCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else if (update_values)
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  } 
  return(false);
}

bool cSyncRefEnterCommand::Undo() 
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
    bool update_values = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CSyncRefTable * table = m_doc->GetSyncRefTable();
  
    if( !table ) return(false);
  
    CSyncRefSheetAdapter * adapter = table->GetCSyncRefSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);


    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);
            update_values = ctest->IsUserValSyncCell(obj_col);

            int num_rows_before = ctest->GetNumSyncCellRows();
            int num_cols_before = ctest->GetMaxNumSyncCellCols();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            success &= ctest->SetSyncCellValue(obj_row, obj_col, m_oldname.c_str());

            int num_rows_after = ctest->GetNumSyncCellRows();
            int num_cols_after = ctest->GetMaxNumSyncCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
       for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); 
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);
                update_values |= ctest->IsUserValSyncCell(obj_col);

                int num_rows_before = ctest->GetNumSyncCellRows();
                int num_cols_before = ctest->GetMaxNumSyncCellCols();

                 // only update if value has changed
                if( m_oldname_array[idx].Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= ctest->SetSyncCellValue(obj_row, obj_col, m_oldname_array[idx].c_str()); 
                  int num_rows_after = ctest->GetNumSyncCellRows();
                  int num_cols_after = ctest->GetMaxNumSyncCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else if (update_values)
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  }
  return(false);
}
////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Resource Sheet           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

BEGIN_EVENT_TABLE ( CSyncRefSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_RESOURCE_FIRST, IDE_RESOURCE_LAST, CSyncRefSheet::OnCommand )
EVT_MENU_RANGE(   CUT_MENU_ID, PASTE_MENU_ID, CSyncRefSheet::OnCommand)
EVT_MENU_RANGE( UNDO_MENU_ID, REDO_MENU_ID, CSyncRefSheet::OnCommand) //140839
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, CSyncRefSheet::OnCellRightDown )
EVT_FIND( wxID_ANY, CSyncRefSheet::OnFind)
EVT_FIND_NEXT( wxID_ANY, CSyncRefSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, CSyncRefSheet::OnFind)

END_EVENT_TABLE ()


IMPLEMENT_CLASS( CSyncRefSheet, UnisonSheet )
CSyncRefSheet::CSyncRefSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
					const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name )
{
}
CSyncRefSheet::~CSyncRefSheet() 
{
}

void CSyncRefSheet::OnCellRightDown(wxSheetEvent &ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if(point.x == -1 && point.y == -1) {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
    else {
      point = ScreenToClient(point);
    }
    ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());

}

CTestDocument * CSyncRefSheet::GetCDocument()
{
  CSyncRefTable * ltxTable = (CSyncRefTable*)GetTable();
  if(ltxTable)
  {
    return ltxTable->GetCTestDocument();
  }
  return NULL;
}


CTestWindow *CSyncRefSheet::GetCTestWindow()
{
  UnisonBarPanel * barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return(CTestWindow*)barPanel->GetParentBarManager()->GetParent();
}

PrivacyWrapper<EVO_CTest> CSyncRefSheet::GetCTest_no_sem()
{
  CTestDocument * doc = GetCDocument();
  if(doc)
  {
    return doc->GetCTest_no_sem();
  }
  return NULL;
}


void CSyncRefSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  //fprintf(stderr, "CSyncRefSheet::DoSheetDoubleClickEvent called\n");
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }
  
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  // is the semaphore available?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    auto tobj = GetCTest_no_sem();

    CSyncRefTable * ltxTable = (CSyncRefTable*)GetTable();
    if( !tobj || !ltxTable ) return;
  
    CSyncRefSheetAdapter * adapter = ltxTable->GetCSyncRefSheetAdapter();
    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  
    if( !adapter || !cacheTable)
      return;
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
    {
      return;
    }
 
    // get the cell and see what's in it
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell && (cell->FetchCellCacheType() == WX_OBJECT_CELL))
    {
      const char * name = cell->FetchCellString(ev_ShowValue);
      if (name == NULL) return;
      const BaseSymbol *what = TR_FindSymbol( name );

      if (what) {
          if (what->GetType() == EV_PAT_SETUP)
          {
              ewContext context("Timing");
              ExamineObject(what, &context);
          } else if (what->GetType() == EV_PAT_SEQ) {
              ewContext context("WaveformTables");
              ExamineObject(what, &context);
          } else
              ExamineObject(what, NULL);
      }
    }
  }
}


void CSyncRefSheet::OnCommand(wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  CSyncRefTable * secTable = (CSyncRefTable*)GetTable();
  if(secTable == NULL){
    return;
  }

  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CSyncRefSheetAdapter * adapter = secTable->GetCSyncRefSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;
  ewDocManager * docmanager = NULL;
  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID); 
  bool editPopupEvent = (event.GetId() == IDE_RESOURCE_CUT_CELL  ) || (event.GetId() == IDE_RESOURCE_COPY_CELL  ) || (event.GetId() == IDE_RESOURCE_PASTE_CELL);

  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!editMenuEvent && !editPopupEvent)
  {
    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if(cell == NULL){
      return;
    }
    docmanager = tdoc->GetDocumentManager();
    if(docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT("CSyncRefSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                   m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
    }

    if( !UnisonCanAccessSharedMemory() )
    {
      return;
    }

    int spare3 = cell->GetSpare3();
    int row = EXTRACT_ROW(spare3);
    int col = EXTRACT_COL(spare3);
    switch( event.GetId() )
    {
      case IDE_RESOURCE_SETALL:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          tobj->SetAllSyncPrimary(true);
        }
        break;

      case IDE_RESOURCE_CLEARALL:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          tobj->SetAllSyncPrimary(false);
        }
        break;

      case IDE_RESOURCE_SET:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
	  //replace with command: tobj->SetSyncCellValue(cache_row, cache_col, "on");
	  if( tdoc && tdoc->GetCommandProcessor() )
	    {
	      wxSheetCoords mycoords ( cache_row, cache_col );
	      tdoc->GetCommandProcessor()->Submit( new cSyncRefEnterCommand( tdoc, mycoords, "on" ) );
	    }
        }
        break;

      case IDE_RESOURCE_CLEAR:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
	  //replace with command:  tobj->SetSyncCellValue(cache_row, cache_col, "off");
	  if( tdoc && tdoc->GetCommandProcessor() )
	    {
	      wxSheetCoords mycoords ( cache_row, cache_col );
	      tdoc->GetCommandProcessor()->Submit( new cSyncRefEnterCommand( tdoc, mycoords, "off" ) );
	    }
        }
        break;

      case IDE_RESOURCE_USER_VALUE:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          UTL_ToolCellData foo = tobj->GetSyncCellData( row, col );
          Expr * ee = foo.GetExpr();
          ExamineExpr(ee);
        }
        break;
      case IDE_RESOURCE_EXAMINE:
      {
        if(tryShmLock) // is the semaphore avaliable?
        {
          const char * name = cell->FetchCellString(ev_ShowValue);
          if (name == NULL) return;
          const BaseSymbol *what = TR_FindSymbol( name );
          if (what) {
              if (what->GetType() == EV_PAT_SETUP)
              {
                  ewContext context("Timing");
                  ExamineObject(what, &context);
              } else if (what->GetType() == EV_PAT_SEQ) {
                  ewContext context("WaveformTables");
                  ExamineObject(what, &context);
              } else
                  ExamineObject(what, NULL);
          }
        }
        break;
      }   
      case CUT_MENU_ID:
      case IDE_RESOURCE_CUT_CELL:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_RESOURCE_COPY_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_RESOURCE_PASTE_CELL:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;
    case UNDO_MENU_ID :
      if (tryShmLock) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Undo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      
    case REDO_MENU_ID :
      if (tryShmLock) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Redo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      default:
        break;
    }
  }
  else if( UnisonCanAccessSharedMemory() )
  {
    switch(event.GetId())
    {
      case CUT_MENU_ID:
      case IDE_RESOURCE_CUT_CELL:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_RESOURCE_COPY_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_RESOURCE_PASTE_CELL:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;
    }
  }
  // instruct event processing that we have dealt with this event 
  // and to go away and never darken our doors again.
  event.Skip(false);
}


void CSyncRefSheet::OnFind(wxFindDialogEvent& event)
{
  event.Skip();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  wxString search_string = event.GetFindString();
  if(search_string.IsEmpty())
  {
    if( frame )frame->UnisonStatusText(wxT("No search string provided."));
    return;
  }

  wxEventType type = event.GetEventType();
  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    if (event.GetFlags() & wxFR_DOWN) // find next
    {
      wxSheetCoords coords = GetGridCursorCell();
      seek_row=coords.GetRow();    // current locus
      seek_col=coords.GetCol();    // current locus
      seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
      if(!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, false))
      {
        wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
      }
      else
      {
        wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
      }
    }
  }
  else // find previous
  {
    if (!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, true))
    {
      wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
    }
    else
    {
      wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
    }
  }
}


void CSyncRefSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  bool hasContext = false;
  CSyncRefTable* secTable = (CSyncRefTable*)GetTable();
  if(secTable == NULL || eventWindow == NULL ){
    return;
  }
  int cache_row = 0, cache_col = 0;
  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CSyncRefSheetAdapter * adapter = secTable->GetCSyncRefSheetAdapter();
  if(cacheTable == NULL || adapter == NULL){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;

  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost();   // must be READY
  bool compileInProgress = UnisonCompileInProcess();

  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(secTable->HasA(cell, BaseTestCacheTable::BLOCK_HEADING_ROW))
  {
    if(UnisonCanAccessSharedMemory() && tryShmLock)
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return;
      if (tobj->IsPrimarySyncCell(cache_col))
      {
	    wxMenu menu;
	    menu.SetTitle (_T("Primary Column Operations"));
	    wxMenuItem* item = menu.Append( IDE_RESOURCE_SETALL, _T("Set All"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
        item = menu.Append( IDE_RESOURCE_CLEARALL, _T("Clear All"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        eventWindow->PopupMenu(&menu, pos.x, pos.y);
      } else if (tobj->IsUserValSyncCell(cache_col)) {
        wxMenu menu;
        menu.SetTitle (_T("User Value Column Operations"));
        wxMenuItem* item = menu.Append( IDE_RESOURCE_CUT_CELL, _T("Cut Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
        item = menu.Append( IDE_RESOURCE_COPY_CELL, _T("Copy Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        item = menu.Append( IDE_RESOURCE_PASTE_CELL, _T("Paste Column"));
        menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
        eventWindow->PopupMenu(&menu, pos.x, pos.y);
      }
    }
  }
  else if( cell->FetchCellCacheType() == WX_OBJECT_CELL )
  {
     wxMenu menu;
     ObjectCacheCellWx *objCell = (ObjectCacheCellWx*)cell;
     menu.SetTitle (_T("Object Operations")); 
     wxMenuItem* item = menu.Append( IDE_RESOURCE_EXAMINE, _T("Examine..."));
     if(item != NULL && (!objCell->FetchObjectExists()|| !canAccessSharedMemory))
       menu.Enable(item->GetId(), false);
     eventWindow->PopupMenu(&menu, pos.x, pos.y);
  } else {
     if(UnisonCanAccessSharedMemory() && tryShmLock)
     {
        auto tobj = GetCTest_no_sem();
        if (!tobj) return;
        if ( tobj->IsPrimarySyncCell(cache_col) ) {
           wxMenu menu;
           menu.SetTitle (_T("Primary Operation"));
           wxMenuItem* item = menu.Append( IDE_RESOURCE_SET, _T("Set"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           item = menu.Append( IDE_RESOURCE_CLEAR, _T("Clear"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           eventWindow->PopupMenu(&menu, pos.x, pos.y);
        } else if (tobj->IsUserValSyncCell(cache_col) ) {
           wxMenu menu;
           menu.SetTitle (_T("User Value Operation"));
           wxMenuItem* item = menu.Append( IDE_RESOURCE_USER_VALUE, _T("Expr..."));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           menu.AppendSeparator();
           menu.Append( IDE_RESOURCE_CUT_CELL, _T("Cut"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);
           item = menu.Append( IDE_RESOURCE_COPY_CELL, _T("Copy"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           item = menu.Append( IDE_RESOURCE_PASTE_CELL, _T("Paste"));
           menu.Enable(item->GetId(), !compileInProgress && canExecGhost);   
           eventWindow->PopupMenu(&menu, pos.x, pos.y);
        }
     }
  }

  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}


////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////         C SyncRef  Adapter          /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

CSyncRefSheetAdapter::CSyncRefSheetAdapter() 
: m_min_col_width(20), m_max_col_width(150)
{
}

CSyncRefSheetAdapter::~CSyncRefSheetAdapter()
{
}

/// convenience function to get the test window from the wxsheet
CTestWindow * CSyncRefSheetAdapter::GetCTestWindow()
{
  CSyncRefTable * sheetTable = GetCSyncRefTable();
  return(sheetTable->GetCTestWindow());
}


/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void CSyncRefSheetAdapter::Rebuild()
{
  int cache_row = 0;// part of the cache coordinates and should never start over.
  CSyncRefTable * ltxTable = GetCSyncRefTable();
  if (!ltxTable) return;
  wxSheet * sheet = ltxTable->GetView();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if (!sheet || !cacheTable )
    return;
  
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);
  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths =  ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = userWidths;

  int num_rows = ltxTable->GetNumberRows();
  int num_cols = ltxTable->GetNumberCols();
  columnWidths.SetCount(num_cols, -1);
  userWidths.SetCount(num_cols, -1);
  for(int row = 0; row < num_rows; row++, cache_row++)
  {
    for(int col = 0; col < num_cols; col++)
    {
      CacheCellWx * cell = cacheTable->GetCell(cache_row, col);
      ltxTable->UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, columnWidths);
    }
  }
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);
}


bool CSyncRefSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
    if (ss_row >= 0 && ss_col >= 0)
    {
        cache_row = SSRowToCache(ss_row);
        cache_col = SSColToCache(ss_col);
        return true;
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Section Table           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


CSyncRefTable::CSyncRefTable (CTestDocument * doc, IdeConfigAccess * access)
:BaseTestCacheTable(doc, access)
{
    CSyncRefSheetAdapter *adapter = new CSyncRefSheetAdapter();
    adapter->SetSheetTable(this);
    SetCSyncRefSheetAdapter(adapter);

    _ColumnWidths.Empty();

    m_default_cell = makeDefaultCell(0);
    m_insensitive_default_cell = makeDefaultCell(1);

}
CSyncRefTable::~CSyncRefTable()
{
}


CTestDocument* CSyncRefTable::GetCTestDocument() 
{ 
  BaseTestDocument* doc = GetDocument();
  if(doc && doc->IsKindOf(CLASSINFO(CTestDocument)))
  {
    return (CTestDocument*)doc;
  }
  return NULL;
}

/// helper function to get access to this test window
CTestWindow * CSyncRefTable::GetCTestWindow()
{
  CSyncRefSheet *sheet = (CSyncRefSheet *)GetView(); // get wxsheet we use ..
  // once upon a time, the testwindow was the grandparent. With the addition of
  // the UnisonBar, we have to fish a bit more
  // sheet - content panel -- bar panel --- bar tender ---- test window
  if (!sheet) {
      return NULL;
  }
  return(sheet->GetCTestWindow());
}




wxSheetCellAttr CSyncRefTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  CSyncRefSheetAdapter * adapter = GetCSyncRefSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode  mode = getDisplayMode();

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;
           
    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell == NULL) //143275
    {
      cell = makeCacheCell(cache_row, cache_col);
      cacheTable->SetCell(cell, cache_row, cache_col);
    }
    if(cell ) // since we're not locking the tool out any more,
      // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false); // again, is this needed? !UnisonCanAccessSharedMemory());
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


void CSyncRefTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();  

  CSyncRefSheetAdapter* adapter = GetCSyncRefSheetAdapter();
  // uncomment
  if(adapter && settings)
  {
    adapter->SetColumnBoundaries(settings->GetLong("/CTestEditor/ColumnWidth/Minimum"),
                             settings->GetLong("/CTestEditor/ColumnWidth/Maximum"));
  }
}


/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void CSyncRefTable::doViewRebuild()
{
  CSyncRefSheetAdapter* adapter = GetCSyncRefSheetAdapter();
  if(adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
	adapter->Rebuild();

    // now update the actual column widths.
    ApplyColumnWidths();
  }
}


void CSyncRefTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update 
  // the view, but not the cache.
  doViewRebuild();
}

void CSyncRefTable::ApplyColumnWidths()
{
  CSyncRefSheet * sheet = (CSyncRefSheet *)GetView();
  if(sheet == NULL){
    return;
  }
  int num_cols = GetNumberCols();
  _ColumnWidths.SetCount(num_cols, -1);
  wxArrayInt userWidths = GetUserColumnWidths();
  userWidths.SetCount(num_cols, -1);

  int col = 0;
  sheet->BeginBatch();
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols; col++)
  {
    // first copy the value into the combined column widths list
    if(userWidths[col] > 0)
    {
      _ColumnWidths[col] = userWidths[col];
    }

    // now figure out what to do about it.
    if(_ColumnWidths[col] > 0) sheet->SetColWidth(col, _ColumnWidths[col]);
    else sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}

void CSyncRefTable::Rebuild(bool redrawTable)
{
  CSyncRefSheet * sheet = (CSyncRefSheet*)GetView();
  CSyncRefSheetAdapter * adapter = GetCSyncRefSheetAdapter();
  if (!adapter || !sheet) 
    return;
  sheet->BeginBatch();

  // keep this upt to date with any possible configuration changes
  freeDefaultCell(0);
  freeDefaultCell(1);
  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  // since this is a complete rebuild, dump the cache and the wrapper map
  FlushCache();

  // makes the cachetable contents and the test wrapper map contents
  makeAll();

  ApplyColumnWidths();

  sheet->EndBatch();

  if(redrawTable) sheet->Refresh();
}

bool CSyncRefTable::IsAExec(const wxSheetCoords& coords)
{
  CSyncRefSheetAdapter * adapter = GetCSyncRefSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  int cache_row = 0, cache_col = 0;
  if(adapter == NULL || cacheTable == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL) { return false; }

  return (cell->FetchCellCacheType() == WX_OBJECT_CELL);
}

int CSyncRefTable::GetNumberRows()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    CSyncRefSheet * sheet = dynamic_cast<CSyncRefSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetNumSyncCellRows());
    }
  }
  return 2;
}


int CSyncRefTable::GetNumberCols()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    CSyncRefSheet * sheet = dynamic_cast<CSyncRefSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetMaxNumSyncCellCols());
    }
  }
  return 2;
}

void CSyncRefTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// Sets the stored cmd string
void CSyncRefTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString CSyncRefTable::GetString(const wxSheetCoords &coords )  
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {  
    CSyncRefSheetAdapter * adapter = GetCSyncRefSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return buffer;
  }
  return m_formula_string;
}

void CSyncRefTable::SetValue( const wxSheetCoords& coords, const wxString& mystr ) 
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if((IsAExec(coords) && !UnisonCanExecGhost()) || UnisonCompileInProcess() || !tryShmLock)
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

      wxString msg = wxT("Cannot change values in the test object while the system is busy.");
      if(IsAExec(coords) )
      {
        msg = wxT("Cannot change the execution object while the system is busy.");
      }
      if( frame )frame->UnisonStatusText(msg);
      wxLogMessage(msg);   
      return;
    }

    if (HasA(coords, BaseTestCacheTable::NOT_EDITABLE))
      return;

    //140839 barnicle for sheet checkbox  
    // it will do 2 SetValues for each state change,
    // the first will be the same as the current value,
    // and the second will be the changed value.
    if ( mystr.Cmp("on") == 0 ||  mystr.Cmp("off") == 0 ) // minimize exposure
      {
	wxString currentstr = GetString( coords ); // what is the current value?
	if ( mystr.Cmp(currentstr) == 0 )          // is it the same?
	  {
	    return;
	  }
      }

    if( wxSheet::IsGridCell(coords) ) {
      CTestDocument *tdoc = GetCTestDocument();
      if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
      {
        tdoc->GetCommandProcessor()->Submit( new cSyncRefEnterCommand( tdoc, coords, mystr ) );
      }
    }

    SetString(coords, mystr);
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if( sheet )
      sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar


}


// Set value for a block of cells, takes an array of strings
void CSyncRefTable::SetValue( const wxSheetBlock& coords, const wxArrayString &mystr )
{ 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanExecGhost() || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxString msg = wxT("Cannot change multiple values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  CTestDocument *tdoc = GetCTestDocument();
  if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
  {
    tdoc->GetCommandProcessor()->Submit( new cSyncRefEnterCommand( tdoc, coords, mystr ) );
  }
  ResetString();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


wxString CSyncRefTable::GetValue( const wxSheetCoords& coords )
{
    CSyncRefSheetAdapter * adapter = GetCSyncRefSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    // for the cell that is in edit mode, get the command line string
    if(IsEditMode(coords))
      return(GetString(coords));

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell == NULL) //143275
        {
          cell = makeCacheCell(cache_row, cache_col);
          cacheTable->SetCell(cell, cache_row, cache_col);
        }
        if(cell)
        {
          ev_ExprDisplayMode  mode = getDisplayMode();
          if(InCopyMode())
          {
            mode = ev_ShowExpr; // override this
          }
          if(mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
          {
            ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
            if(exprCell->FetchCellExprFund() == EXPR_ENUM)
            {
              return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
            }
          }
          return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
        }
      }
    }
    return("");
}

CacheCellWx * CSyncRefTable::makeCacheCell(int obj_row, int obj_col)
{
  CacheCellWx *cell = NULL;
  CSyncRefSheet *sheet = dynamic_cast<CSyncRefSheet*>(GetView());
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int syncRefCellAttribute = BaseTestCacheTable::NO_ATTRIBUTES; // start with no
  bool doFakeRow = true;          // This is the last row and we need to note this
  bool isSensitive = true;        // do we make the cell enabled?
  bool bNeedsDisplayCell = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || sheet == NULL || !tryShmLock)
  {
    // don't need a message here.
    return(NULL);
  }

  auto m_cTest = sheet->GetCTest_no_sem();
  if (!m_cTest) return cell;
  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
  UTL_ToolCellData foo = m_cTest->GetSyncCellData( obj_row, obj_col );
  UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
  UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
  // start filling up the test cell attribute
  syncRefCellAttribute = UTLCellAttrToTest(cellAttr); 
  if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE){ 
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
  }

  int style_flags = 0;
  builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
  switch( celltype )
  {
    case UTL_ToolCellInfo::NO_CELL:
    {
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::LABEL:
    {
      style_flags |= WX_MARKER_2;
      syncRefCellAttribute |= BaseTestCacheTable::BLOCK_HEADING_ROW;
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));   
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::EXPR:
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));  
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
      syncRefCellAttribute |=  BaseTestCacheTable::PARAM_VALUE_ROW;
      if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE) {
         const char *dstr = foo.GetDisplayString(ev_ShowValue);
         builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));
         //dstr = foo.GetDisplayString();
         builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
         bNeedsDisplayCell = false;
      }
    }
    break;
    case UTL_ToolCellInfo::OBJECT:
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL));  
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
      ev_type obj_type = foo.GetObjectType();
      const BaseSymbol* bs = foo.GetObject();
      builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL));
      builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));  
      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
      if (bs) {
        bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
        if(bitmap == NULL) bitmap = sheet_object;
      }
    }
    break;
    case UTL_ToolCellInfo::STRING:
    {
      syncRefCellAttribute |= BaseTestCacheTable::VALUE_STRING;
      int style_flags = 0;
      builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
    }
    break;
    case UTL_ToolCellInfo::BOOL:
    {
      builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_TOGGLE_BUTTON));
      builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(wxALIGN_CENTER));
    }
    break;

    default:
      break;
  }
  if(bNeedsDisplayCell)
  {
    // then we need to fill it create the cell contents based on this spec.  
    const char *dstr = foo.GetDisplayString(getDisplayMode());
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));

    dstr = foo.GetDisplayString();
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
  }

  builder.SetAttribute(ATTR_SPARE_1, new IntAData(syncRefCellAttribute));
  builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)));
  cell = builder.MakeCacheCell();

  if(cell && bitmap != NULL)
  {
    SheetTechCell * sheetTech = cell->GetSheetTechHandler();
    if(sheetTech == NULL)
      return(cell); /*we're done here*/

    wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();
    if(attr == NULL || !attr->HasRenderer())
        return(cell); /*we're done here*/

    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    if(renderer)
    {
      renderer->set_bitmap(bitmap);
      renderer->set_offset(20);
      attr->SetRenderer( renderer);
    }
  }
  return(cell);
}


void CSyncRefTable::UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                                    int &min_col_width, int &max_col_width, wxArrayInt &columnWidths)
{
    // we should only need to go through this once to ge a proper dc
    if(cell && attr == NULL)
    {
      SheetTechCell * sheetTech = cell->GetSheetTechHandler();
      if(sheetTech)
      {
        attr = sheetTech->FetchCellAttrPointer();
        if(attr)
          dc.SetFont(attr->GetFont());
      }
    }

    int stored_col_width = columnWidths[col];        
    int calculated_width = CalculateCellWidth(cell, &dc, min_col_width, max_col_width, stored_col_width);
    if (cell->FetchCellCacheType() == WX_OBJECT_CELL) {
       calculated_width += 16;
    }
    columnWidths[col] = max(calculated_width, stored_col_width);
}

void CSyncRefTable::makeAll()
{
  CSyncRefSheet * sheet = dynamic_cast<CSyncRefSheet*>(GetView());
  CSyncRefSheetAdapter* adapter = GetCSyncRefSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(sheet == NULL || adapter == NULL || cacheTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  if(UnisonCanAccessSharedMemory() && tryShmLock) // is the semaphore avaliable?)
  {
    auto cobj = sheet->GetCTest_no_sem();
    if(cobj == NULL)
    {
      return;
    }
    // max row in sheet: go throught all sections and find out the max row need
    int nrows = cobj->GetNumSyncCellRows();
    // max columns in sheet: total number of section * 2 including two empty column for fake section
    int ncolumns = cobj->GetMaxNumSyncCellCols();

    sheet->GetClientSize(&sheet_width, &sheet_height);

    int cache_row = 0;// part of the cache coordinates and should never start over.
    wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
    wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

    // these will pertain to the whole sheet
    wxArrayInt userWidths =  GetUserColumnWidths();
    _ColumnWidths = userWidths;
    int min_column_width = adapter->GetMinColBoundary();
    int max_column_width = adapter->GetMaxColBoundary();

    _ColumnWidths.SetCount(ncolumns, -1);//ensure that the column widths array is at least as large as the section width
    userWidths.SetCount(ncolumns, -1); //ensure that the user widths array is at least as large as the section width

    for(int row = 0; row < nrows; row++, cache_row++)
    {
      int cache_col = 0; // restart the cache column index
      for(int col = 0; col < ncolumns; col++, cache_col++ )
      { 
        // make and stored the cell representation
        CacheCellWx *cell = makeCacheCell(row, col);
        cacheTable->SetCell(cell, cache_row, cache_col);
        UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, _ColumnWidths);
      }
    }

    UpdateSheetRowsCols(wxSHEET_UpdateAll);
  }
}






////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////          cSectionPasteCommand           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


/// Undo type for undoing spreadsheet multi-cell cut and paste

cSectionPasteCommand::cSectionPasteCommand( CTestDocument *ddoc, const wxSheetBlock& block, vector<UnisonRowArray*>& clipboard_data, wxString& title )
: ewCommand( true, title ),
m_doc(ddoc),
m_block(block),
m_newNames(clipboard_data),
m_oldNames()
{

}

cSectionPasteCommand::~cSectionPasteCommand()
{
  UnisonRowArray::ClearFromVector(m_newNames);
  UnisonRowArray::ClearFromVector(m_oldNames);
}

bool cSectionPasteCommand::Do()
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;

    // clear the old names as we'll collect "new" old names. This allows us to not have to 
    // take precautions in case this is a Redo instead of a Do.
    UnisonRowArray::ClearFromVector(m_oldNames);

    if( !m_doc ) return(false);

    auto ctest = m_doc->GetCTest_no_sem();
    CSectionTable * table = m_doc->GetSectionTable();

    if( !table ) return(false);

    CSectionSheetAdapter * adapter = table->GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();

    if( !ctest || !adapter || !cacheTable)
      return(false);

    wxSheetCoords anchorCell(m_block.GetLeftTop());

    // the way the multicell works is that it is based upon the fist coord in the 
    // block.
    int obj_row = anchorCell.m_row;
    int obj_col = anchorCell.m_col;

    int num_rows_before = ctest->GetNumSectionCellRows();
    int num_cols_before = ctest->GetMaxNumSectionCellCols();

    UnisonRowArray *new_row = NULL;
    UnisonRowArray *old_row = NULL;

    // We'll do 2 passes. 
    // 1) The first is done to capture all of the current data
    // 2) To delete any cells that need deleting

    // first pass
    for( int row_offset = 0; row_offset < m_newNames.size(); row_offset++)
    {
      new_row = m_newNames[row_offset];

      // create the row to hold the current contents
      old_row = new UnisonRowArray;
      m_oldNames.push_back(old_row);

      for(int col_offset = 0; col_offset < new_row->_data.GetCount(); col_offset++)
      {
        // save the cell's current content in the oldNames vector
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col+col_offset );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();

        wxString oldString = now.GetDisplayString(); // default is expression string
        old_row->_data.Add(oldString);

        // if it's coming in empty, then we assume this is a delete or a not editable which will be ignored entirely.
        if(new_row->_data[col_offset].IsEmpty() || cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL)
        {
          // ignore the empty string input for now as this will change the indices in the
          // middle of things
        }
        else
        {
          // and write new data
          success &= ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col+col_offset, 
                                                new_row->_data[col_offset].c_str());
        }
      } 
    }

    // pass 2 is done in reverse 
    for( int row_offset = m_newNames.size() -1; row_offset >= 0 ; row_offset--)
    {
      new_row = m_newNames[row_offset];

      for(int col_offset = 0; col_offset < new_row->_data.GetCount(); col_offset++)
      {
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col+col_offset );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();

        // if it's coming in empty, then we assume this is a delete
        if(new_row->_data[col_offset].IsEmpty()
           &&  !(cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL ))

        {
          // and write new data
          ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col+col_offset, 
                                                new_row->_data[col_offset].c_str());
        }
      } 
    }

    int num_rows_after = ctest->GetNumSectionCellRows();
    int num_cols_after = ctest->GetMaxNumSectionCellCols();

    if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
      update_all_struct = true;

    // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    return(success);
  }
  return(false);
}

bool cSectionPasteCommand::Undo() 
{
   // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;

    if( !m_doc ) return(false);

    auto ctest = m_doc->GetCTest_no_sem();
    CSectionTable * table = m_doc->GetSectionTable();

    if( !table ) return(false);

    CSectionSheetAdapter * adapter = table->GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();

    if( !ctest || !adapter || !cacheTable)
      return(false);

    wxSheetCoords anchorCell(m_block.GetLeftTop());

    // the way the multicell works is that it is based upon the fist coord in the 
    // block.
    int obj_row = anchorCell.m_row;
    int obj_col = anchorCell.m_col;

    int num_rows_before = ctest->GetNumSectionCellRows();
    int num_cols_before = ctest->GetMaxNumSectionCellCols();

    UnisonRowArray *old_row = NULL;

    // We'll do 2 passes. 
    // 1) The first is done to capture all of the current data
    // 2) To delete any cells that need deleting

    // first pass
    for( int row_offset = 0; row_offset < m_oldNames.size(); row_offset++)
    {
      old_row = m_oldNames[row_offset];

      for(int col_offset = 0; col_offset < old_row->_data.GetCount(); col_offset++)
      {
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col+col_offset );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();

        // if it's coming in empty, then we assume this is a delete and the blank cells
        if(old_row->_data[col_offset].IsEmpty() 
           &&  !(cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL ))
        {
          // ignore the empty string input for now as this will change the indices in the
          // middle of things
        }
        else
        {
          // and write new data
          success &= ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col+col_offset, 
                                                old_row->_data[col_offset].c_str());
        }
      } 
    }

    // pass 2 is done in reverse 
    for( int row_offset = m_oldNames.size() -1; row_offset >= 0 ; row_offset--)
    {
      old_row = m_oldNames[row_offset];

      for(int col_offset = 0; col_offset < old_row->_data.GetCount(); col_offset++)
      {
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col+col_offset );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();

        // if it's coming in empty, then we assume this is a delete and ignore the non editable cells and no-attribute cells
        if(old_row->_data[col_offset].IsEmpty() 
           &&  !(cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL ))
        {
          // and write new data
          success &= ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col+col_offset, 
                                                old_row->_data[col_offset].c_str());
        }
      } 
    }

    int num_rows_after = ctest->GetNumSectionCellRows();
    int num_cols_after = ctest->GetMaxNumSectionCellCols();

    if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
      update_all_struct = true;

    // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    return(success);
  }
  return(false);
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////          cSectionCutCommand           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


/// Undo type for undoing spreadsheet multi-cell cut and paste

cSectionCutCommand::cSectionCutCommand( CTestDocument *ddoc, const wxSheetBlock& block, vector<UnisonRowArray*>& clipboard_data, wxString& title )
: ewCommand( true, title ),
m_doc(ddoc),
m_block(block),
m_newNames(clipboard_data),
m_oldNames()
{
}

cSectionCutCommand::~cSectionCutCommand()
{  
  UnisonRowArray::ClearFromVector(m_newNames);
  UnisonRowArray::ClearFromVector(m_oldNames);
}

bool cSectionCutCommand::Do()
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;

    // clear the old names as we'll collect "new" old names. This allows us to not have to 
    // take precautions in case this is a Redo instead of a Do.
    UnisonRowArray::ClearFromVector(m_oldNames);

    if( !m_doc ) return(false);

    auto ctest = m_doc->GetCTest_no_sem();
    CSectionTable * table = m_doc->GetSectionTable();

    if( !table ) return(false);

    CSectionSheetAdapter * adapter = table->GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();

    if( !ctest || !adapter || !cacheTable)
      return(false);

    wxSheetCoords anchorCell(m_block.GetLeftTop());

    // the way the multicell works is that it is based upon the fist coord in the 
    // block.
    int obj_row = anchorCell.m_row;
    int obj_col = anchorCell.m_col;

    int num_rows_before = ctest->GetNumSectionCellRows();
    int num_cols_before = ctest->GetMaxNumSectionCellCols();

    UnisonRowArray *new_row = NULL;
    UnisonRowArray *old_row = NULL;

    // We'll do 2 passes. 
    // 1) The first is done to capture all of the current data
    // 2) To delete any cells that need deleting

    // first pass
    for( int row_offset = 0; row_offset < m_newNames.size(); row_offset++)
    {
      new_row = m_newNames[row_offset];

      // create the row to hold the current contents
      old_row = new UnisonRowArray;
      m_oldNames.push_back(old_row);

      for(int col_offset = 0; col_offset < new_row->_data.GetCount(); col_offset++)
      {
        // save the cell's current content in the oldNames vector
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col+col_offset );
        wxString oldString = now.GetDisplayString(); // default is expression string
        old_row->_data.Add(oldString);
      } 
    }

    // pass 2 is done in reverse 
    for( int row_offset = m_newNames.size() -1; row_offset >= 0 ; row_offset--)
    {
      new_row = m_newNames[row_offset];

      for(int col_offset = 0; col_offset < new_row->_data.GetCount(); col_offset++)
      {
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col+col_offset );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();

        // if it's coming in empty, then we assume this is a delete and ignore the non editable cells ore empty cells
        if(new_row->_data[col_offset].IsEmpty() 
           && !(cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL))
        {
          // and write new data
          success &= ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col+col_offset, 
                                                new_row->_data[col_offset].c_str());
        }
      } 
    }

    int num_rows_after = ctest->GetNumSectionCellRows();
    int num_cols_after = ctest->GetMaxNumSectionCellCols();

    if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
      update_all_struct = true;

    // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    return(success);
  }
  return(false);
}

bool cSectionCutCommand::Undo() 
{
   // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;

    if( !m_doc ) return(false);

    auto ctest = m_doc->GetCTest_no_sem();
    CSectionTable * table = m_doc->GetSectionTable();

    if( !table ) return(false);

    CSectionSheetAdapter * adapter = table->GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();

    if( !ctest || !adapter || !cacheTable)
      return(false);

    wxSheetCoords anchorCell(m_block.GetLeftTop());

    // the way the multicell works is that it is based upon the fist coord in the 
    // block.
    int obj_row = anchorCell.m_row;
    int obj_col = anchorCell.m_col;

    int num_rows_before = ctest->GetNumSectionCellRows();
    int num_cols_before = ctest->GetMaxNumSectionCellCols();

    UnisonRowArray *old_row = NULL;

    for( int row_offset = 0; row_offset < m_oldNames.size(); row_offset++)
    {
      old_row = m_oldNames[row_offset];

      for(int col_offset = 0; col_offset < old_row->_data.GetCount(); col_offset++)
      {
        // if it's coming in empty, then we assume this is a delete
        if(old_row->_data[col_offset].IsEmpty())
        {
          // ignore the empty string input for now as this will change the indices in the
          // middle of things
        }
        else
        {
          // and write new data
          ctest->InsertSectionCellRow(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col+col_offset, 
                                                old_row->_data[col_offset].c_str());
        }
      } 
    }
    int num_rows_after = ctest->GetNumSectionCellRows();
    int num_cols_after = ctest->GetMaxNumSectionCellCols();

    if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
      update_all_struct = true;

    // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    return(true);
  }
  return(false);
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////          sectionEnterCommand           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

/// Undo type for undoing spreadsheet entry 

csectionEnterCommand::csectionEnterCommand(CTestDocument *ddoc, const wxSheetBlock& block, const wxArrayString& objname ) 
: ewCommand( true, "Edit Text Block" ),
m_multicellEnter(true),
m_doc(ddoc),
m_coords(),
m_block(block),
m_newname_array(objname),
m_oldname_array(),
m_newname(),
m_oldname()
{
}



csectionEnterCommand::csectionEnterCommand(CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Edit Text " + objname ),
m_multicellEnter(false),
m_doc(ddoc),
m_coords(coords),
m_block(),
m_newname_array(),
m_newname(objname),
m_oldname_array(),
m_oldname()
{
}

csectionEnterCommand::~csectionEnterCommand()
{
}

bool csectionEnterCommand::Do()
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CSectionTable * table = m_doc->GetSectionTable();
  
    if( !table ) return(false);
  
    CSectionSheetAdapter * adapter = table->GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);

    int num_rows_before = ctest->GetNumSectionCellRows();
    int num_cols_before = ctest->GetMaxNumSectionCellCols();

    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);

            // cache what is there now...

            // added this way to reduce the number of times we get the ErrorTool
            m_oldname = cell->FetchCellCmdStr();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            success &= ctest->SetSectionCellValue(obj_row, obj_col, m_newname.c_str());
            if (success == false) { // something is wrong, return
                return( success );
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell

      // clear the old names as we'll collect "new" old names. This allows us to not have to 
      // take precautions in case this is a Redo instead of a Do.
      m_oldname_array.clear();;
      wxSheetCoords anchorCell(m_block.GetLeftTop());
      
      // the way the multicell works is that it is based upon the fist coord in the 
      // block.
      int obj_row = anchorCell.m_row;
      int obj_col = anchorCell.m_col;

      // We'll do 2 passes. 
      // 1) The first is done to capture all of the current data
      // 2) To delete any cells that need deleting

      // first pass
      for( int row_offset = 0; row_offset < m_newname_array.GetCount(); row_offset++)
      {
        // save the cell's current content in the oldNames vector
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();

        wxString oldString = now.GetDisplayString(); // default is expression string
        m_oldname_array.Add(oldString);

        // if it's coming in empty, then we assume this is a delete or a not editable which will be ignored entirely.
        if(m_newname_array[row_offset].IsEmpty() 
           || cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL)
        {
          // ignore the empty string input for now as this will change the indices in the
          // middle of things
        }
        else
        {
          // and write new data
          success &= ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col, 
                                                m_newname_array[row_offset].c_str());
        }
      }

      // pass 2 is done in reverse 
      for( int row_offset = m_newname_array.GetCount() -1; row_offset >= 0 ; row_offset--)
      {
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();

        // if it's coming in empty, then we assume this is a delete
        if(m_newname_array[row_offset].IsEmpty()
           &&  !(cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL ))

        {
          // and write new data
          ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col, 
                                                m_newname_array[row_offset].c_str());
        } 
      }
    }

    int num_rows_after = ctest->GetNumSectionCellRows();
    int num_cols_after = ctest->GetMaxNumSectionCellCols();

    if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
      update_all_struct = true;

    // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    return(success);
  }
  return(false);
}

bool csectionEnterCommand::Undo() 
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CSectionTable * table = m_doc->GetSectionTable();
  
    if( !table ) return(false);
  
    CSectionSheetAdapter * adapter = table->GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);

    int num_rows_after = ctest->GetNumSectionCellRows();
    int num_cols_after = ctest->GetMaxNumSectionCellCols();

    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);

             // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            success &= ctest->SetSectionCellValue(obj_row, obj_col, m_oldname.c_str());

          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
   {
      wxSheetCoords anchorCell(m_block.GetLeftTop());
  
      // the way the multicell works is that it is based upon the fist coord in the 
      // block.
      int obj_row = anchorCell.m_row;
      int obj_col = anchorCell.m_col;
  
      int num_rows_before = ctest->GetNumSectionCellRows();
      int num_cols_before = ctest->GetMaxNumSectionCellCols();
  
      // We'll do 2 passes. 
      // 1) The first is done to capture all of the current data
      // 2) To delete any cells that need deleting
  
      // first pass
      for( int row_offset = 0; row_offset < m_oldname_array.GetCount(); row_offset++)
      {
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();
  
        // if it's coming in empty, then we assume this is a delete and the blank cells
        if(m_oldname_array[row_offset].IsEmpty() 
           || cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL )
        {
          // once we see an empty string in the old data, then we know we're done here!
          break;
        }
        else
        {
          // and write new data
          success &= ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col, 
                                                m_oldname_array[row_offset].c_str());
        }
      }
  
      // pass 2 is done in reverse 
      for( int row_offset = m_oldname_array.GetCount() -1; row_offset >= 0 ; row_offset--)
      { 
        UTL_ToolCellData now = ctest->GetSectionCellData(obj_row+row_offset, obj_col );
        UTL_ToolCellInfo::CellAttributes cellAttr = now.GetCellAttributes();
        UTL_ToolCellInfo::CellType celltype = now.GetCellType();
  
        // if it's coming in empty, then we assume this is a delete and ignore the non editable cells and no-attribute cells
        if(m_oldname_array[row_offset].IsEmpty() 
           &&  !(cellAttr & UTL_ToolCellInfo::NOT_EDITABLE || celltype == UTL_ToolCellInfo::NO_CELL ))
        {
          // and write new data
          success &= ctest->SetSectionCellValue(anchorCell.m_row+row_offset, 
                                                anchorCell.m_col, 
                                                m_oldname_array[row_offset].c_str());
        }
      } 
    }

    // if the structure has changed then we must dumpt the cache,
    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    return(success);
  }
  return(false);
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Section Sheet           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


BEGIN_EVENT_TABLE ( CSectionSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_SETUP_FIRST, IDE_SETUP_LAST, CSectionSheet::OnCommand )
EVT_MENU_RANGE(   CUT_MENU_ID, PASTE_MENU_ID, CSectionSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, CSectionSheet::OnCellRightDown )
EVT_FIND( wxID_ANY, CSectionSheet::OnFind)
EVT_FIND_NEXT( wxID_ANY, CSectionSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, CSectionSheet::OnFind)

END_EVENT_TABLE ()


IMPLEMENT_CLASS( CSectionSheet, UnisonSheet )
CSectionSheet::CSectionSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
					const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name )
{
}
CSectionSheet::~CSectionSheet() 
{
}

void CSectionSheet::OnCellRightDown(wxSheetEvent &ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if(point.x == -1 && point.y == -1) {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
    else {
      point = ScreenToClient(point);
    }
    ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());

}

CTestDocument * CSectionSheet::GetCDocument()
{
  CSectionTable * secTable = (CSectionTable*)GetTable();
  if(secTable)
  {
    return secTable->GetCTestDocument();
  }
  return NULL;
}



CTestWindow *CSectionSheet::GetCTestWindow()
{
  UnisonBarPanel * barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return(CTestWindow*)barPanel->GetParentBarManager()->GetParent();
}


PrivacyWrapper<EVO_CTest> CSectionSheet::GetCTest_no_sem()
{
  CTestDocument * doc = GetCDocument();
  if(doc)
  {
    return doc->GetCTest_no_sem();
  }
  return NULL;
}



int CSectionSheet::CopyToClipboard()
{
  CSectionTable * ltxTable = (CSectionTable*)GetTable();
  if (ltxTable == NULL)     return 0;

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  CSectionSheetAdapter * adapter = ltxTable->GetCSectionSheetAdapter();

  int numCopies = 0;
  wxArrayInt secArray;
  if(GetSelectedSections(secArray) && secArray.GetCount() > 0)
  {
      if (wxTheClipboard->Open()) 
      {
        wxString secString;
        for(int ii = 0; ii < secArray.GetCount(); ii++)
        {
          // get the cell and see what's in it
          CacheCellWx * cell = cacheTable->GetCell(0, secArray[ii]);
          if ( cell != NULL)
          {
            secString += cell->FetchCellCmdStr();
            int row = 1;
            while (cell = cacheTable->GetCell(row, secArray[ii])) {
              wxString testString = cell->FetchCellCmdStr();
              if (!testString.IsNull())
              {
                secString += ",";
                secString += testString;
              }
              row++;
            }
            secString += ";";
            numCopies++;
          }
        }
        // copy cell onto the clipboard as a list of comma separated string
        wxTheClipboard->SetData ( new wxTextDataObject(secString));
        wxTheClipboard->Close();
      }
  }
  return numCopies;
}


bool CSectionSheet::PasteFromClipboard(int start)
{
  wxTextDataObject clipData;
  bool status = false;
  if( start >= 0 && wxTheClipboard->Open() )
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( wxTheClipboard->IsSupported( wxDF_TEXT ) 
        && UnisonCanAccessSharedMemory()
       && tryShmLock)
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return status;

      if( wxTheClipboard->GetData (clipData) )
      {
        int count = 0;
        int secLen = 0;
        int testLen = 0;
        wxString clipStr = clipData.GetText();
        wxString remainClipStr = clipStr;
        int remainLen = clipStr.Length();
        int col;
        status = true;
        while (remainClipStr.IsNull()==false) {
          wxString secStr = remainClipStr.BeforeFirst(';'); 
          secLen = secStr.Length() + 1;
          remainLen -= secLen;
          if (remainLen < 0) remainLen = 0;
          remainClipStr = clipStr.Right(remainLen);
          col = start + (count*2);
          // retrieve section name
          wxString secName = secStr.BeforeFirst(',');
          tobj->InsertSectionCellCol( col, secName);
          wxString remainSecStr = secStr.AfterFirst(',');
          int remainSecStrLen = remainSecStr.Length();
          wxString remainTestStr = remainSecStr;
          int row = 1;
          while (remainSecStr.IsNull() == false) {
            wxString testStr = remainSecStr.BeforeFirst(',');
            testLen = testStr.Length() + 1;
            remainSecStrLen -= testLen;
            if (remainSecStrLen < 0) remainSecStrLen = 0;
            remainSecStr = remainTestStr.Right(remainSecStrLen);
            tobj->SetSectionCellValue(row++, col, testStr);
          }
          count++;
        }
      }
    }
    wxTheClipboard->Close();
  }
  return status;
}


bool CSectionSheet::CutSections()
{
  wxArrayInt secArray;
  bool status = false;
  if(GetSelectedSections(secArray) && secArray.GetCount() > 0)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if( UnisonCanExecGhost() && 
        tryShmLock)
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return status;
      status = true;
      for(int ii = 0; ii < secArray.GetCount(); ii++)
      {
        tobj->DeleteSectionCellCol(secArray[ii]);
      }
    }
  }
  return status;
}


void CSectionSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  // fprintf(stderr, "CTestSheet::DoSheetDoubleClickEvent called\n");
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }
  
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  // is the semaphore available?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    auto tobj = GetCTest_no_sem();

    CSectionTable * ltxTable = (CSectionTable*)GetTable();
    if( !tobj || !ltxTable ) return;
  
    CSectionSheetAdapter * adapter = ltxTable->GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  
    if( !adapter || !cacheTable)
      return;
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
    {
      return;
    }
 
    // get the cell and see what's in it
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell && (cell->FetchCellCacheType() == WX_OBJECT_CELL))
    {
      const char * name = cell->FetchCellString(ev_ShowValue);
      if (name == NULL) return;
      const BaseSymbol *what = TR_FindSymbol( name );
      if (what) 
        ExamineObject(what, NULL);
    }
  }
}


void CSectionSheet::OnCommand(wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  CSectionTable * secTable = (CSectionTable*)GetTable();
  if(secTable == NULL){
    return;
  }

  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CSectionSheetAdapter * adapter = secTable->GetCSectionSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;
  ewDocManager * docmanager = NULL;
  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID); 
  bool editPopupEvent = (event.GetId() == IDE_CUT_SECTION_CELL  ) || (event.GetId() == IDE_COPY_SECTION_CELL  ) || (event.GetId() == IDE_PASTE_SECTION_CELL);

  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!editMenuEvent && !editPopupEvent)
  {
    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if(cell == NULL){
      return;
    }
    docmanager = tdoc->GetDocumentManager();
    if(docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT("CTestSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                   m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
    }

    if( !UnisonCanAccessSharedMemory() )
    {
      return;
    }

    int spare3 = cell->GetSpare3();
    int row = EXTRACT_ROW(spare3);
    int col = EXTRACT_COL(spare3);
    switch( event.GetId() )
    {
      case IDE_INSERT_SECTION:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;

          wxString currName = wxEmptyString;
          ChangeNameDialog dlg (this, wxID_ANY, "Create Section Name", "Enter Section Name", currName);
          SharedMemory::reverse_lock reverseShmLock;
          if (dlg.ShowModal()== wxID_OK) {
             SharedMemory::lock shmLock;
             currName = dlg.newName;
             tobj->InsertSectionCellCol(col, currName.ToAscii());
          }
        }
        break;
      case IDE_DELETE_SECTION:
        if( UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          tobj->DeleteSectionCellCol(col);
        }
        break;
      case IDE_CUT_SECTION:
        CopyToClipboard();
        CutSections();
        break;                
      case IDE_COPY_SECTION:
        CopyToClipboard();
        break;
      case IDE_PASTE_SECTION:
        PasteFromClipboard(col);
        break;
      case IDE_RESULT_TESTGROUP:
      {
        if( tryShmLock ) // is the semaphore avaliable?
        {
          auto tobj = GetCTest_no_sem();
          if (!tobj) return;
          UTL_ToolCellData foo = tobj->GetSectionCellData( row, col );
          Expr * ee = foo.GetExpr();
          ExamineExpr(ee);
        }
        break;
      }
      case IDE_SECTION_EXAMINE_TESTGROUP:
      {
        if( tryShmLock ) // is the semaphore avaliable?
        {
          const char * name = cell->FetchCellString(ev_ShowValue);
          if (name == NULL) return;

          const BaseSymbol *what = TR_FindSymbol( name, EV_TESTGROUP );
          if (what) 
            ExamineObject(what, NULL);
        }
        break;
      }
      case IDE_SECTION_FIND_TESTGROUP:
      {
        if(tdoc && cell->FetchCellCacheType() == WX_OBJECT_CELL && tdoc->GetCommandProcessor() && tryShmLock ) // must be READY
        {
          wxSheetSelection sel = GetEffectiveSelection();
          if(sel.GetCount() != 1)
          {
            return;
          }
          wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block

          wxArrayString arrytypes;
          wxArrayInt    inttypes;
          wxString seed = wxEmptyString;
          wxArrayString objectList;

          inttypes.Add((int)EV_UTEST);
          wxString eTypeName = ewObjectTypeName(EV_UTEST);
          arrytypes.Add(eTypeName);
          seed = cell->FetchCellDisplayStr();

          // invoke the object finder in single selection and creation mode and multiple selection
          if( ewFindObjectName2( this, arrytypes, objectList, seed, true, true) > 0 
              && UnisonCanAccessSharedMemory()
              && tryShmLock )
            {
              secTable->SetValue(block, objectList );
              tdoc->UpdateTest();
            }
        }
        break;
      }
      case CUT_MENU_ID:
      case IDE_CUT_SECTION_CELL:
        if( tryShmLock ) // must be READY
        {
          CutCells();
          ClearSelection(false);
          tdoc->UpdateTest();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_COPY_SECTION_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_PASTE_SECTION_CELL:
        if( tryShmLock ) // must be READY
        {
          PasteCells();
          ClearSelection(false);
          tdoc->UpdateTest();
        }
        break;
      case IDE_INSERT_TESTGROUP:
        {

          if(tdoc && tdoc->GetCommandProcessor() && tryShmLock ) // must be READY
          {
            wxSheetSelection sel = GetEffectiveSelection();
            if(sel.GetCount() != 1)
            {
              return;
            }

            wxSheetSelectionIterator selIter(sel);
            wxSheetCoords sheet_cell;
            int getNextValue = selIter.GetNext(sheet_cell);
            if (getNextValue == wxSHEET_SELITER_GET_END)
            {
              return;
            }

            wxArrayString arrytypes;
            wxArrayInt    inttypes;
            wxString seed = wxEmptyString;
            wxArrayString objectList;

            inttypes.Add((int)EV_UTEST);
            wxString eTypeName = ewObjectTypeName(EV_UTEST);
            arrytypes.Add(eTypeName);
            seed = cell->FetchCellDisplayStr();

            // invoke the object finder in single selection and creation mode and multiple selection
            if( ewFindObjectName2( this, arrytypes, objectList, seed, true, true) > 0 
                && UnisonCanAccessSharedMemory() )
            {
              auto tobj = GetCTest_no_sem();
              if(!tobj) return;

              tdoc->GetCommandProcessor()->Submit(new cSectionsInsertTestGroupCommand( tdoc, sheet_cell, objectList ));
              ClearSelection(false);
              tdoc->UpdateTest();
            }
          }
        }

        break;
      case IDE_DELETE_TESTGROUP:
        if(tdoc && tdoc->GetCommandProcessor() && tryShmLock ) // must be READY
        {
          wxSheetSelection sel = GetEffectiveSelection();
          if(sel.GetCount() < 1)
          {
            return;
          }
	
           tdoc->GetCommandProcessor()->Submit(new SectionsRemoveTestGroupCommand( tdoc, sel ));
           ClearSelection(false);
           tdoc->UpdateTest();
        }
        break;
    case UNDO_MENU_ID :
      if ( tryShmLock ) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Undo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      
    case REDO_MENU_ID :
      if ( tryShmLock ) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Redo();
	      tdoc->UpdateTest();
	    }
	}
      break;

      default:
        break;
    }
  }
  else if( UnisonCanAccessSharedMemory() )
  {
    switch(event.GetId())
    {
      case CUT_MENU_ID:
      case IDE_CUT_SECTION_CELL:
        if( tryShmLock ) // must be READY
        {
          CutCells();
          ClearSelection(false);
          tdoc->UpdateTest();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_COPY_SECTION_CELL:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_PASTE_SECTION_CELL:
        if( tryShmLock ) // must be READY
        {
          PasteCells();
          ClearSelection(false);
          tdoc->UpdateTest();
        }
        break;
    }
  }
  // instruct event processing that we have dealt with this event 
  // and to go away and never darken our doors again.
  event.Skip(false);
}



SectionsRemoveTestGroupCommand::SectionsRemoveTestGroupCommand( CTestDocument *ddoc, wxSheetSelection& selectionBlock ) 
: ewCommand( true, "Remove TestGroup(s)" ),
m_doc(ddoc),
m_rowColSelection(selectionBlock),
m_oldNames()
{
}

SectionsRemoveTestGroupCommand::~SectionsRemoveTestGroupCommand() 
{
  UnisonRowArray::ClearFromVector(m_oldNames);
}

bool SectionsRemoveTestGroupCommand::Do()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto test = m_doc->GetCTest_no_sem();
		CSectionTable* cSectionsTable = m_doc->GetSectionTable();
		if ( cSectionsTable == NULL || test == NULL){return false;}
    CacheTableWx *cacheTable = cSectionsTable->GetCacheTablePtr();
    if ((cacheTable==NULL)) {return false;}		
    CSectionSheet* sectionsSheet = dynamic_cast<CSectionSheet*>(cSectionsTable->GetView());

    if(sectionsSheet && m_rowColSelection.GetCount()>0)
    {
      // clear the old names as we'll collect "new" old names. This allows us to not have to 
      // take precautions in case this is a Redo instead of a Do.
      UnisonRowArray::ClearFromVector(m_oldNames);

      // save what is currently there
      wxSheetSelectionIterator selIter(m_rowColSelection);
      wxSheetCoords cell;
      UnisonRowArray * row = NULL;
      int last_row = -1;

      // First, we save all of the names that in the targeted spaces
      int getNextValue = selIter.GetNext(cell);
      while(getNextValue != wxSHEET_SELITER_GET_END)
      {
        switch (getNextValue)
        {
          case wxSHEET_SELITER_GET_LEFTTOP:
          case wxSHEET_SELITER_GET_NEXTROW:
            {
                // create a new row and put the string in it.
              row = new UnisonRowArray;
              m_oldNames.push_back(row);
  
              // WARNING: This should store the expression string NOT the display value.
              // For this set of cells, this will work fine.
              row->_data.Add(sectionsSheet->GetCellValue(cell));
              last_row = cell.m_row;
            }
            break;
            
          case wxSHEET_SELITER_GET_RIGHTBOTTOM:
          case wxSHEET_SELITER_GET_NEXTCOL:
            if(getNextValue == wxSHEET_SELITER_GET_RIGHTBOTTOM && last_row != cell.m_row)
            {
              // create a new row and put the string in it.
              row = new UnisonRowArray;
              m_oldNames.push_back(row);
            }
            // WARNING: This should store the expression string NOT the display value.
             // For this set of cells, this will work fine.

            // just add the string to the vector
            row->_data.Add(sectionsSheet->GetCellValue(cell));
            break;
        }
        getNextValue = selIter.GetNext(cell);
      }

      // now delete what is there but this time, we'll go in reverse. Otherwise, the
      // indices will be updated and we'll get lost.
      selIter.Reset(wxSHEET_SELITER_REVERSE);
      wxSheetCoords from;
      while (selIter.GetNext(from) != wxSHEET_SELITER_GET_END)
        test->DeleteSectionCellRow(from.GetRow(), from.GetCol());
      return true;
    }
  }
  return(false);
}

bool SectionsRemoveTestGroupCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto test = m_doc->GetCTest_no_sem();
		CSectionTable* cSectionsTable = m_doc->GetSectionTable();
		if ( cSectionsTable == NULL || test == NULL){return false;}
    CacheTableWx *cacheTable = cSectionsTable->GetCacheTablePtr();
    if ((cacheTable==NULL)) {return false;}		
    CSectionSheet* sectionsSheet = dynamic_cast<CSectionSheet*>(cSectionsTable->GetView());

    // here we restore the tests that we saved in the Do method above 
    if(sectionsSheet && m_rowColSelection.GetCount()>0 && m_oldNames.size()>0)
    {
      wxSheetSelectionIterator selIter(m_rowColSelection);
      wxSheetCoords first_cell;
      int getNextValue = selIter.GetNext(first_cell);

      if(getNextValue != wxSHEET_SELITER_GET_END)
      {
        // go through each row
        for(int row_offset = 0; row_offset < m_oldNames.size(); row_offset++)
        {
          UnisonRowArray *row = m_oldNames[row_offset];

          // go throug each column
          for(int col_offset = 0; col_offset < row->_data.GetCount(); col_offset++)
          {
            wxString theName = row->_data[col_offset];
            if( !theName.IsEmpty())
            {
              // and let the test object do its magic
              test->InsertSectionCellRow(row_offset+first_cell.m_row, 
                                        col_offset+first_cell.m_col, theName.c_str());
            }
          }
        }

        m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
        return(true);
      }
    }
  }
  return(false);
}


cSectionsInsertTestGroupCommand::cSectionsInsertTestGroupCommand( CTestDocument *ddoc, wxSheetCoords& cell, wxArrayString& rowArray ) 
: ewCommand( true, "Insert TestGroup(s)" ),
m_doc(ddoc),
m_cell(cell),
m_newNames(rowArray)
{
}

cSectionsInsertTestGroupCommand::~cSectionsInsertTestGroupCommand() 
{
}

bool cSectionsInsertTestGroupCommand::Do()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto test = m_doc->GetCTest_no_sem();
		CSectionTable* cSectionsTable = m_doc->GetSectionTable();
		if ( cSectionsTable == NULL || test == NULL){return false;}
    CacheTableWx *cacheTable = cSectionsTable->GetCacheTablePtr();
    if ((cacheTable==NULL)) {return false;}		
    CSectionSheet* sectionsSheet = dynamic_cast<CSectionSheet*>(cSectionsTable->GetView());

    if(sectionsSheet && m_cell.IsGridCell())
    {
      for(int row_offset = 0; row_offset < m_newNames.GetCount(); row_offset++)
      {
        wxString theName = m_newNames[row_offset];
        if( !theName.IsEmpty())
        {
          // and let the test object do its magic
          test->InsertSectionCellRow(row_offset+m_cell.m_row, 
                                    m_cell.m_col, theName.c_str());
        }
      }
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
      return(true);
    }
  }
  return(false);
}

bool cSectionsInsertTestGroupCommand::Undo()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(m_doc && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    auto test = m_doc->GetCTest_no_sem();
		CSectionTable* cSectionsTable = m_doc->GetSectionTable();
		if ( cSectionsTable == NULL || test == NULL){return false;}
    CacheTableWx *cacheTable = cSectionsTable->GetCacheTablePtr();
    if ((cacheTable==NULL)) {return false;}		
    CSectionSheet* sectionsSheet = dynamic_cast<CSectionSheet*>(cSectionsTable->GetView());

    if(sectionsSheet && m_cell.IsGridCell())
    {
      int last_row = m_cell.m_row + m_newNames.GetCount()-1;
      for(int row_offset = last_row; row_offset >= m_cell.m_row; row_offset--)
      {
        // and let the test object do its magic
        test->DeleteSectionCellRow(row_offset, m_cell.m_col);
      }
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
      return(true);
    }
  }
  return(false);
}

void CSectionSheet::OnFind(wxFindDialogEvent& event)
{
  event.Skip();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  wxString search_string = event.GetFindString();
  if(search_string.IsEmpty())
  {
    if( frame )frame->UnisonStatusText(wxT("No search string provided."));
    return;
  }

  wxEventType type = event.GetEventType();
  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    if (event.GetFlags() & wxFR_DOWN) // find next
    {
      wxSheetCoords coords = GetGridCursorCell();
      seek_row=coords.GetRow();    // current locus
      seek_col=coords.GetCol();    // current locus
      seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
      if(!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, false))
      {
        wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
      }
      else
      {
        wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
      }
    }
  }
  else // find previous
  {
    if (!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, true))
    {
      wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
    }
    else
    {
      wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
    }
  }
}

void CSectionSheet::CutCells()
{
  CSectionTable* ltxTable = dynamic_cast<CSectionTable*>(GetCacheTable());
  if ( ltxTable == NULL ){return;}

  vector<UnisonRowArray*> _clipboard_data;

  if(CopyCells(true))
  {
    wxSheetSelection sel = GetEffectiveSelection();
    if(sel.GetCount() == 1)
    {
      wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block

      wxSheetCoords anchorCell(block.GetLeftTop());
      wxSheetCoords lastCell(block.GetRightBottom());

      // We'll create the block's worth of data with empty strings
      for( int row = anchorCell.m_row; row <= lastCell.m_row; row++)
      {
        // create the row to hold the current contents
        UnisonRowArray* blank_row = new UnisonRowArray;
        _clipboard_data.push_back(blank_row);

        for(int col = anchorCell.m_col; col <= lastCell.m_col; col++)
        {
          blank_row->_data.Add(wxEmptyString);
        }
      }

      // semaphore required to access cell data
      SharedMemory::lock shmLock;
      wxString title(wxT("Cut"));
      ltxTable->ClearValues (block, _clipboard_data, title);

    }
    else
    {
       UnisonSetStatusText(wxString::Format ( "Non-contiguous cutting is not supported"));
    }
  }
  else
  {
    UnisonSetStatusText(wxString::Format ("There is no text to cut."));
  }
}

void CSectionSheet::PasteCells()
{
  CSectionTable* ltxTable = dynamic_cast<CSectionTable*>(GetCacheTable());
  if ( ltxTable == NULL ){
    return;
  }

  vector<UnisonRowArray*> _clipboard_data;

  // make sure data on the clipboard is text data
  if ( wxTheClipboard->Open())
  {
    if ( wxTheClipboard->IsSupported( wxDF_TEXT ))
    {
      // send command to paste data into cell, use the command processor for undo capability
      LTXTextDataObject clipData;
      if ( wxTheClipboard->GetData (clipData) )
      {
        int nRows = 0, nCols = 0;
  //      wxArrayString cellValues;
        wxString clipString = clipData.GetText();
        wxStringTokenizer clipRowTokenizer (clipString, _T("\n"), wxTOKEN_RET_EMPTY_ALL);
        while ( clipRowTokenizer.HasMoreTokens() )
        {
          UnisonRowArray * row = new UnisonRowArray;
          _clipboard_data.push_back(row);

          nCols = 0;
          wxStringTokenizer clipCellTokenizer (clipRowTokenizer.GetNextToken(), _T("\t"), wxTOKEN_RET_EMPTY_ALL);
          while ( clipCellTokenizer.HasMoreTokens() )
          {
            row->_data.Add(clipCellTokenizer.GetNextToken() );
       //     cellValues.Add ( clipCellTokenizer.GetNextToken() );
            nCols++;
          }
          nRows++;
        }
  
        wxSheetSelection sel = GetEffectiveSelection();
        wxSheetBlock block = sel.GetBlock(0);
        if(sel.GetCount() == 1 && ((nRows == block.GetHeight() && nCols == block.GetWidth()) || block.IsOneCell()))
        {
          // semaphore required to access cell data
          SharedMemory::lock shmLock;
          wxString title(wxT("Paste"));
          ltxTable->SetValues (block, _clipboard_data, title);
        }
        else
        {
           UnisonSetStatusText(wxString::Format ( "Selected region of %d rows and %d cols did not match clipboard data with %d rows and %d cols", 
                                                       block.GetHeight(), block.GetWidth(), nRows, nCols));
        }
      }
    }
    else
    {
      UnisonSetStatusText(wxString::Format ("There is no text on the clipboard to paste."));
    }
    wxTheClipboard->Close();
  }
}

bool CSectionSheet::GetSelectedSections(wxArrayInt& sectionArray)
{
  CSectionTable* ltxTable = (CSectionTable*)GetTable();
  if (ltxTable == NULL){
    return(false);
  }

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  CSectionSheetAdapter * adapter = ltxTable->GetCSectionSheetAdapter();
  if (cacheTable == NULL || adapter == NULL){
    return(false);
  }

// get selected sections
  wxSheetSelection sel = GetEffectiveSelection(); // includes the cursor cell coordinates
  if (sel.GetCount() != 1 )
  {
    return(false);
  }

  wxSheetSelectionIterator selIter(sel);
  wxSheetCoords selectedCellCoords;
  int lastRow = -1;
  int lastSection = -1;
  // only care about the section column
  bool rowChange = false;
  if (selIter.GetNext(selectedCellCoords) !=  wxSHEET_SELITER_GET_END)
    lastRow = selectedCellCoords.GetRow();
  do
  {
    if (lastRow != selectedCellCoords.GetRow()) break;
    int cache_row = 0, cache_col = 0;
    if (adapter->SSCoordsToCacheCoords(selectedCellCoords.GetRow(), selectedCellCoords.GetCol(), cache_row, cache_col))
    {
      CacheCellWx * selcell = cacheTable->GetCell(cache_row, cache_col);
      if(selcell != NULL){

        int selSection = cache_col / 2;
        if(selSection != lastSection)
        {
          sectionArray.Add(((cache_col%2)== 0) ? cache_col : cache_col - 1); // (selSection);
          lastSection = selSection;
        }
      }
    }
  } while (selIter.GetNext(selectedCellCoords) != wxSHEET_SELITER_GET_END);
  return(sectionArray.GetCount() > 0);
}

void CSectionSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  bool hasContext = false;
  CSectionTable* secTable = (CSectionTable*)GetTable();
  if(secTable == NULL || eventWindow == NULL ){
    return;
  }
  int cache_row = 0, cache_col = 0;
  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CSectionSheetAdapter * adapter = secTable->GetCSectionSheetAdapter();
  if(cacheTable == NULL || adapter == NULL){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;

  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost();   // must be READY
  bool compileInProgress = UnisonCompileInProcess();

  bool isLast = secTable->HasA(cell, BaseTestCacheTable::FAKE_LAST_ROW);
  wxSheetSelection sel = GetEffectiveSelection(); // includes the cursor cell coordinates
  
  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);
   
  if(secTable->HasA(cell, BaseTestCacheTable::SECTION_HEADING_ROW))
  {
	wxMenu menu;
	menu.SetTitle (_T("Section Operations"));
	wxMenuItem* item = menu.Append( IDE_INSERT_SECTION, _T("Insert Section..."));
    menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !isSelecting);

    item = menu.Append( IDE_DELETE_SECTION, _T("Delete Section..."));
    menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !isLast && !secTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));   
	menu.AppendSeparator();
    item = menu.Append( IDE_CUT_SECTION, _T("Cut Section"));
    menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !isLast && !secTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));
    item = menu.Append( IDE_COPY_SECTION, _T("Copy Section"));
    menu.Enable(item->GetId(), canAccessSharedMemory && !isLast && !secTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));
    item = menu.Append( IDE_PASTE_SECTION, _T("Paste Section"));
    menu.Enable(item->GetId(), canExecGhost && !compileInProgress);
    eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }
  else if( // cell->FetchCellCacheType() == WX_OBJECT_CELL && 
     secTable->HasA(cell, BaseTestCacheTable::OUTPUT_VALUE) )
  {
     wxMenu menu;
     menu.SetTitle (_T("Result Operations")); 
     wxMenuItem* item = NULL;
     item = menu.Append( IDE_RESULT_TESTGROUP, _T("Expr..."));
     menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && strlen(cell->FetchCellDisplayStr()));
     item = menu.Append( IDE_COPY_SECTION_CELL, _T("Copy"));
     menu.Enable(item->GetId(), canAccessSharedMemory && strlen(cell->FetchCellDisplayStr()));
     eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }

  else if( cell->FetchCellCacheType() == WX_OBJECT_CELL
          && secTable->HasA(cell, BaseTestCacheTable::INPUT_VALUE) )
  {
     wxMenu menu;
     ObjectCacheCellWx *objCell = (ObjectCacheCellWx*)cell;
     menu.SetTitle (_T("Test Group Objects Operations")); 
     wxMenuItem* item = menu.Append( IDE_SECTION_EXAMINE_TESTGROUP, _T("Examine..."));
     if(item != NULL && (!objCell->FetchObjectExists()|| !canAccessSharedMemory || isSelecting))
       menu.Enable(item->GetId(), false);
     item = menu.Append( IDE_SECTION_FIND_TESTGROUP, _T("Find..."));
     menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && canExecGhost && !compileInProgress && !secTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));
     menu.AppendSeparator();

     // to cut or copy, you must have something there.
     item = menu.Append( IDE_CUT_SECTION_CELL, _T("Cut"));
     menu.Enable(item->GetId(), objCell->FetchObjectExists() && canAccessSharedMemory && canExecGhost && !compileInProgress);

     item = menu.Append( IDE_COPY_SECTION_CELL, _T("Copy"));
     if(item != NULL && (!objCell->FetchObjectExists()|| !canAccessSharedMemory))
       menu.Enable(item->GetId(), false);

     item = menu.Append( IDE_PASTE_SECTION_CELL, _T("Paste"));
     menu.Enable(item->GetId(), canAccessSharedMemory && canExecGhost && !compileInProgress && !secTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));
     menu.AppendSeparator();

     // inserting a testgroup should be allowed when 
     // - it is an editable cell, 
     // - semaphore is available (no compiling and ghost execution can be done)
     // - there is a single contiguous selection
     // - there is a single column
     wxSheetBlock  block = sel.GetBlock(0);
     item = menu.Append( IDE_INSERT_TESTGROUP, _T("Insert TestGroup..."));
     menu.Enable(item->GetId(), canExecGhost && !compileInProgress && !secTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE) &&
                 sel.GetCount() == 1 &&  block.GetWidth()==1);

     // inserting a testgroup should be allowed when 
      // - it is an editable cell, 
      // - semaphore is available (no compiling and ghost execution can be done)
      // - there is a single column
     item = menu.Append( IDE_DELETE_TESTGROUP, _T("Delete TestGroup..."));
     bool lastRow = secTable->HasA(cell, BaseTestCacheTable::FAKE_LAST_ROW);
     menu.Enable(item->GetId(), objCell->FetchObjectExists() && canExecGhost && !compileInProgress && !lastRow &&  block.GetWidth()==1);
     eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }
  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}


////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////            S Section Adapter          /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

CSectionSheetAdapter::CSectionSheetAdapter() 
: m_spannedCells(NULL), m_min_col_width(80), m_max_col_width(120)
{
}

CSectionSheetAdapter::~CSectionSheetAdapter()
{
  if (m_spannedCells) delete m_spannedCells;
  m_spannedCells = NULL;
}

/// convenience function to get the test window from the wxsheet
CTestWindow * CSectionSheetAdapter::GetCTestWindow()
{
  CSectionTable * sheetTable = GetCSectionTable();
  return(sheetTable->GetCTestWindow());
}


/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void CSectionSheetAdapter::Rebuild()
{
  int cache_row = 0;// part of the cache coordinates and should never start over.
  CSectionTable * ltxTable = GetCSectionTable();
  if (!ltxTable) return;
  wxSheet * sheet = ltxTable->GetView();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if (!sheet || !cacheTable )
    return;
  
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);
  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths =  ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = userWidths;

  int num_rows = ltxTable->GetNumberRows();
  int num_cols = ltxTable->GetNumberCols();
  columnWidths.SetCount(num_cols, -1);
  userWidths.SetCount(num_cols, -1);
  for(int row = 0; row < num_rows; row++, cache_row++)
  {
    for(int col = 0; col < num_cols; col++)
    {
      CacheCellWx * cell = cacheTable->GetCell(cache_row, col);
      ltxTable->UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, columnWidths);
    }
  }
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);
  /// put the building of the span blocks here
  makeSpans();
}


bool CSectionSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
    if (ss_row >= 0 && ss_col >= 0)
    {
        cache_row = SSRowToCache(ss_row);
        cache_col = SSColToCache(ss_col);
        return true;
    }
    return false;
}

/// Clears the spanned blocks and applies the newly defined span blocks
void CSectionSheetAdapter::applySpanning()
{
  wxSheetSelection* sel = GetSpanSelection();
  CSectionTable * secTable = GetCSectionTable();

  if(secTable && secTable->HasSpannedCells())
  {
    secTable->clearSpans();
  }
  if(sel && secTable)
  {
    secTable->GetView()->SetDefaultColWidth(m_max_col_width);
    int max_sel = sel->GetCount();
    for(int index = 0; index < max_sel; index++)
    {
      const wxSheetBlock& block = sel->GetBlock(index);
	  secTable->SetCellSpan(block);
	}
  }
}

/// <summary>
/// Based upon the contents of the tree and wrapper, create the spanned blocks for
/// the sheet
/// </summary>
void CSectionSheetAdapter::makeSpans()
{
  if(m_spannedCells != NULL)
  {
    delete m_spannedCells;
    m_spannedCells = NULL;
  }

  int sheet_row = 0;
  int num_cols = GetCSectionTable()->GetNumberCols();
  if(num_cols > 0)
  {
    if(m_spannedCells == NULL) m_spannedCells = new wxSheetSelection();

    for (int i = 0; i < num_cols; ) {
      //-----------------------------        start_row, start_column, row count, column count
      m_spannedCells->SelectBlock(wxSheetBlock(sheet_row, i, 1, 2), false);
      i+= 2;
    }
  }
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Section Table           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


CSectionTable::CSectionTable (CTestDocument * doc, IdeConfigAccess * access)
:BaseTestCacheTable(doc, access)
{
    CSectionSheetAdapter *adapter = new CSectionSheetAdapter();
    adapter->SetSheetTable(this);
    SetCSectionSheetAdapter(adapter);

    _ColumnWidths.Empty();

    m_default_cell = makeDefaultCell(0);
    m_insensitive_default_cell = makeDefaultCell(1);

}
CSectionTable::~CSectionTable()
{
}


CTestDocument* CSectionTable::GetCTestDocument() 
{ 
  BaseTestDocument* doc = GetDocument();
  if(doc && doc->IsKindOf(CLASSINFO(CTestDocument)))
  {
    return (CTestDocument*)doc;
  }
  return NULL;
}

/// helper function to get access to this test window
CTestWindow * CSectionTable::GetCTestWindow()
{
  CSectionSheet *sheet = (CSectionSheet *)GetView(); // get wxsheet we use ..
  // once upon a time, the testwindow was the grandparent. With the addition of
  // the UnisonBar, we have to fish a bit more
  // sheet - content panel -- bar panel --- bar tender ---- test window
  if (!sheet) {
      return NULL;
  }
  return(sheet->GetCTestWindow());
}




wxSheetCellAttr CSectionTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  CSectionSheetAdapter * adapter = GetCSectionSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode  mode = getDisplayMode();

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;
           
    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell ) // since we're not locking the tool out any more,
      // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false); // again, is this needed? !UnisonCanAccessSharedMemory());
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}



void CSectionTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();  

  CSectionSheetAdapter* adapter = GetCSectionSheetAdapter();
  // uncomment
  if(adapter && settings)
  {
    adapter->SetColumnBoundaries(settings->GetLong("/CTestEditor/ColumnWidth/Minimum"),
                             settings->GetLong("/CTestEditor/ColumnWidth/Maximum"));
  }
}


/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void CSectionTable::doViewRebuild()
{
  CSectionSheetAdapter* adapter = GetCSectionSheetAdapter();
  if(adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
	adapter->Rebuild();
    adapter->applySpanning();

    // now update the actual column widths.
    ApplyColumnWidths();
  }
}


void CSectionTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update 
  // the view, but not the cache.
  doViewRebuild();
}

void CSectionTable::ApplyColumnWidths()
{
  CSectionSheet * sheet = (CSectionSheet *)GetView();
  if(sheet == NULL){
    return;
  }
  int num_cols = GetNumberCols();
  _ColumnWidths.SetCount(num_cols, -1);
  wxArrayInt userWidths = GetUserColumnWidths();
  userWidths.SetCount(num_cols, -1);

  int col = 0;
  sheet->BeginBatch();
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols; col++)
  {
    // first copy the value into the combined column widths list
    if(userWidths[col] > 0)
    {
      _ColumnWidths[col] = userWidths[col];
    }

    // now figure out what to do about it.
    if(_ColumnWidths[col] > 0) sheet->SetColWidth(col, _ColumnWidths[col]);
    else sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}

void CSectionTable::Rebuild(bool redrawTable)
{
  CSectionSheet * sheet = (CSectionSheet*)GetView();
  CSectionSheetAdapter * adapter = GetCSectionSheetAdapter();
  if (!adapter || !sheet) 
    return;
  sheet->BeginBatch();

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

  sheet->EndBatch();

  if(redrawTable) sheet->Refresh();
}


void CSectionTable::clearSpans()
{
  // clear selection
  if(m_spannedCells)
  {
    m_spannedCells->Clear();
  }
}


bool CSectionTable::IsAExec(const wxSheetCoords& coords)
{
  CSectionSheetAdapter * adapter = GetCSectionSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  int cache_row = 0, cache_col = 0;
  if(adapter == NULL || cacheTable == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL) { return false; }

  return (cell->FetchCellCacheType() == WX_OBJECT_CELL);
}

int CSectionTable::GetNumberRows()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
  {
    CSectionSheet * sheet = dynamic_cast<CSectionSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetNumSectionCellRows());
    }
  }
  return 2;
}


int CSectionTable::GetNumberCols()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
  {
    CSectionSheet * sheet = dynamic_cast<CSectionSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetMaxNumSectionCellCols());
    }
  }
  return 2;
}

void CSectionTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// Sets the stored cmd string
void CSectionTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString CSectionTable::GetString(const wxSheetCoords &coords )  
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {  
    CSectionSheetAdapter * adapter = GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return buffer;
  }
  return m_formula_string;
}

void CSectionTable::SetValue( const wxSheetCoords& coords, const wxString& mystr ) 
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if((IsAExec(coords) && !UnisonCanExecGhost()) || UnisonCompileInProcess() || !tryShmLock)
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

      wxString msg = wxT("Cannot change values in the test object while the system is busy.");
      if(IsAExec(coords) )
      {
        msg = wxT("Cannot change the execution object while the system is busy.");
      }
      if( frame )frame->UnisonStatusText(msg);
      wxLogMessage(msg);   
      return;
    }

    if( wxSheet::IsGridCell(coords) ) {
      CTestDocument *tdoc = GetCTestDocument();
      if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
      {
        tdoc->GetCommandProcessor()->Submit( new csectionEnterCommand( tdoc, coords, mystr ) );
      }
    }

    SetString(coords, mystr);
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if( sheet )
      sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar

}

// for use in cut and paste
void CSectionTable::SetValues( const wxSheetBlock& coords, vector<UnisonRowArray*>& clipboard_data, wxString& title )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanExecGhost() || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxString msg = wxT("Cannot change multiple values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  CTestDocument *tdoc = GetCTestDocument();
  if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
  {
    tdoc->GetCommandProcessor()->Submit( new cSectionPasteCommand( tdoc, coords, clipboard_data, title ) );
  }
  ResetString();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar

}
// for use in cut and paste
void CSectionTable::ClearValues( const wxSheetBlock& coords, vector<UnisonRowArray*>& clipboard_data, wxString& title )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanExecGhost() || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxString msg = wxT("Cannot change multiple values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  CTestDocument *tdoc = GetCTestDocument();
  if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
  {
    tdoc->GetCommandProcessor()->Submit( new cSectionCutCommand( tdoc, coords, clipboard_data, title ) );
  }
  ResetString();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar

}

// Set value for a block of cells, takes an array of strings
void CSectionTable::SetValue( const wxSheetBlock& coords, const wxArrayString &mystr )
{ 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanExecGhost() || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxString msg = wxT("Cannot change multiple values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  CTestDocument *tdoc = GetCTestDocument();
  if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
  {
    tdoc->GetCommandProcessor()->Submit( new csectionEnterCommand( tdoc, coords, mystr ) );
  }
  ResetString();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}



wxString CSectionTable::GetValue( const wxSheetCoords& coords )
{
    CSectionSheetAdapter * adapter = GetCSectionSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    // for the cell that is in edit mode, get the command line string
    if(IsEditMode(coords))
      return(GetString(coords));

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          ev_ExprDisplayMode  mode = getDisplayMode();
          if(InCopyMode())
          {
            mode = ev_ShowExpr; // override this
          }
          if(mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
          {
            ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
            if(exprCell->FetchCellExprFund() == EXPR_ENUM)
            {
              return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
            }
          }
          return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
        }
      }
    }
    return("");
}

CacheCellWx * CSectionTable::makeCacheCell(int obj_row, int obj_col)
{
  CacheCellWx *cell = NULL;
  CSectionSheet *sheet = dynamic_cast<CSectionSheet*>(GetView());
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int sectionCellAttribute = BaseTestCacheTable::NO_ATTRIBUTES; // start with no
  bool doFakeRow = true;          // This is the last row and we need to note this
  bool isSensitive = true;        // do we make the cell enabled?
  bool bNeedsDisplayCell = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || sheet == NULL || !tryShmLock )
  {
    // don't need a message here.
    return(NULL);
  }

  auto m_cTest = sheet->GetCTest_no_sem();
  if (!m_cTest) return cell;
  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
  UTL_ToolCellData foo = m_cTest->GetSectionCellData( obj_row, obj_col );
  UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
  UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
  // start filling up the test cell attribute
  sectionCellAttribute = UTLCellAttrToTest(cellAttr); 
  if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE){ 
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
  }

  int style_flags = 0;
  builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
  switch( celltype )
  {
    case UTL_ToolCellInfo::NO_CELL:
    {
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::LABEL:
    {
      style_flags |= WX_MARKER_2;
      sectionCellAttribute |= BaseTestCacheTable::SECTION_HEADING_ROW;
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));   
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
//      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
    }
    break;
    case UTL_ToolCellInfo::EXPR:
    {
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));  
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
      bNeedsDisplayCell = false; // don't overwrite whatever we've got
      int style_flags = 0;
      Expr * ee = foo.GetExpr(); 
      const ExprType &etype = (ee) ? ee->GetExprType() : foo.GetExprType();
      int fund_type = -1;
      builder.FishExpr(ee, etype, getDisplayMode(), getSiteNumber());
      builder.GetIntAttribute(ATTR_EXPR_FUND, &fund_type);
      // save this now in case we over write it with the pretty enum
      const char * orig_string = NULL;
      wxString valueString = wxEmptyString;
      if ( builder.GetStringAttribute( ATTR_VALUE_STRING, &orig_string))
        valueString = orig_string;
      if (ee && fund_type == EXPR_ENUM)
      {
        const char*prettyValue = ee->GetEnumValueOnly(getSiteNumber());
        builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(prettyValue)));
        // we'll have to go find the colors
        const char * cmd_string = NULL;
        const char * display_string = NULL;

        // should have been filled in by fish
        builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
        if ( cmd_string || !valueString.IsEmpty())
        {    
          // compare the display string and the expression string to the fully qualifed
          // results strings:
          int color = resultToColor( valueString.c_str(), cmd_string);                        
          if ( color )
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(color));  
          builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_OUTPUT_ARG_TEXT_COLOR)); 
        }                                                           
      }
      break;
    }
    case UTL_ToolCellInfo::OBJECT:
      builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER));
      builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL));  
      sectionCellAttribute |= CSectionTable::INPUT_VALUE;
      builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
      ev_type obj_type = foo.GetObjectType();
      const BaseSymbol* bs = foo.GetObject();
      builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL));
      builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));  
      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
      if (bs) {
        bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
        if(bitmap == NULL) bitmap = sheet_object;
      }
      break;
  }
  if(bNeedsDisplayCell)
  {
    // then we need to fill it create the cell contents based on this spec.  
    const char *dstr = foo.GetDisplayString(getDisplayMode());
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));

    dstr = foo.GetDisplayString();
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
  }
  builder.SetAttribute(ATTR_SPARE_1, new IntAData(sectionCellAttribute));
  builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)));
  cell = builder.MakeCacheCell();

  if(cell && bitmap != NULL)
  {
    SheetTechCell * sheetTech = cell->GetSheetTechHandler();
    if(sheetTech == NULL)
      return(cell); /*we're done here*/

    wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();
    if(attr == NULL || !attr->HasRenderer())
        return(cell); /*we're done here*/

    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    if(renderer)
    {
      renderer->set_bitmap(bitmap);
      renderer->set_offset(20);
      attr->SetRenderer( renderer);
    }
  }
  return(cell);
}


void CSectionTable::UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                                    int &min_col_width, int &max_col_width, wxArrayInt &columnWidths)
{
    // we should only need to go through this once to ge a proper dc
    if(cell && attr == NULL)
    {
      SheetTechCell * sheetTech = cell->GetSheetTechHandler();
      if(sheetTech)
      {
        attr = sheetTech->FetchCellAttrPointer();
        if(attr)
          dc.SetFont(attr->GetFont());
      }
    }

    int stored_col_width = columnWidths[col];        
    int calculated_width = CalculateCellWidth(cell, &dc, min_col_width, max_col_width, stored_col_width);
    columnWidths[col] = max(calculated_width, stored_col_width);
}

void CSectionTable::makeAll()
{
  CSectionSheet * sheet = dynamic_cast<CSectionSheet*>(GetView());
  CSectionSheetAdapter* adapter = GetCSectionSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(sheet == NULL || adapter == NULL || cacheTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {
    auto cobj = sheet->GetCTest_no_sem();
    if(cobj == NULL)
    {
      return;
    }
    sheet->GetClientSize(&sheet_width, &sheet_height);

    int cache_row = 0;// part of the cache coordinates and should never start over.
    wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
    wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

    // these will pertain to the whole sheet
    wxArrayInt userWidths =  GetUserColumnWidths();
    _ColumnWidths = userWidths;
    int min_column_width = adapter->GetMinColBoundary();
    int max_column_width = adapter->GetMaxColBoundary();

    // max row in sheet: go throught all sections and find out the max row need
    int nrows = cobj->GetNumSectionCellRows();
    // max columns in sheet: total number of section * 2 including two empty column for fake section
    int ncolumns = cobj->GetMaxNumSectionCellCols();

    _ColumnWidths.SetCount(ncolumns, -1);//ensure that the column widths array is at least as large as the section width
    userWidths.SetCount(ncolumns, -1); //ensure that the user widths array is at least as large as the section width

    for(int row = 0; row < nrows; row++, cache_row++)
    {
      int cache_col = 0; // restart the cache column index
      for(int col = 0; col < ncolumns; col++, cache_col++ )
      { 
        // make and stored the cell representation
        CacheCellWx *cell = makeCacheCell(row, col);
        cacheTable->SetCell(cell, cache_row, cache_col);
        UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, _ColumnWidths);
      }
    }

    UpdateSheetRowsCols(wxSHEET_UpdateAll);
    adapter->makeSpans();
  }
}






////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////      AttributeEnterCommand           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)
cAttributeEnterCommand::cAttributeEnterCommand(CTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
: ewCommand( true, "Edit Text Block" ),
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

cAttributeEnterCommand::cAttributeEnterCommand(CTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Edit Text " + objname ),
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

cAttributeEnterCommand::~cAttributeEnterCommand()
{
}

bool cAttributeEnterCommand::Do()
{
  // is the semaphore avaliable?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CAttributeTable * table = m_doc->GetAttributeTable();
  
    if( !table ) return(false);
  
    CAttributeSheetAdapter * adapter = table->GetCAttributeSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);


    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);

            int num_rows_before = ctest->GetNumAttrCellRows();
            int num_cols_before = ctest->GetMaxNumAttrCellCols();

            // cache what is there now...

            // added this way to reduce the number of times we get the ErrorTool
            m_oldname = cell->FetchCellCmdStr();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            success &= ctest->SetAttrCellValue(obj_row, obj_col, m_newname.c_str());
            if (success == false) // something is wrong, skip
                return success;
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);

            int num_rows_after = ctest->GetNumAttrCellRows();
            int num_cols_after = ctest->GetMaxNumAttrCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // make sure our input data matches the number of cells to fill
      if( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
        return(false);

      m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
      for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);

                int num_rows_before = ctest->GetNumAttrCellRows();
                int num_cols_before = ctest->GetMaxNumAttrCellCols();

                UTL_ToolCellData now = ctest->GetAttrCellData(obj_row, obj_col );
                wxString oldString = now.GetDisplayString();

                m_oldname_array.Add(oldString); // store old contents for future undo feature

                // only update if value has changed
                if( oldString.Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= ctest->SetAttrCellValue(obj_row, obj_col, m_newname_array[idx].c_str()); 
                  int num_rows_after = ctest->GetNumAttrCellRows();
                  int num_cols_after = ctest->GetMaxNumAttrCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  } 
  return(false);
}

bool cAttributeEnterCommand::Undo() 
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    bool success = true;
    bool update_all_struct = false;
  
    if( !m_doc ) return(false);
  
    auto ctest = m_doc->GetCTest_no_sem();
    CAttributeTable * table = m_doc->GetAttributeTable();
  
    if( !table ) return(false);
  
    CAttributeSheetAdapter * adapter = table->GetCAttributeSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
  
    if( !ctest || !adapter || !cacheTable)
      return(false);

    if( !m_multicellEnter )
    {
      if( wxSheet::IsGridCell(m_coords) )
      {
        int cache_row = 0, cache_col = 0;
        if( adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col) )
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
          if( cell )
          { 
            /// for now, the addressing has been encoded in spare3 and spare4
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);

            int num_rows_before = ctest->GetNumAttrCellRows();
            int num_cols_before = ctest->GetMaxNumAttrCellCols();

            // value hasn't changed, skip this one
            if( m_oldname.Cmp(m_newname) == 0 ){
              return(true);
            }
            // and write new data
            cacheTable->ZapCell(cache_row, cache_col);
            success &= ctest->SetAttrCellValue(obj_row, obj_col, m_oldname.c_str());

            int num_rows_after = ctest->GetNumAttrCellRows();
            int num_cols_after = ctest->GetMaxNumAttrCellCols();

            if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
              update_all_struct = true;
          } // if ( cell ) {
        } // if(adapter->SSCoords...
      } // if( table->IsGridCell(coords) )
    } // if (!m_multicellEnter)
    else
    { // Multicell
      for( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if( cell )
              { 
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);

                int num_rows_before = ctest->GetNumAttrCellRows();
                int num_cols_before = ctest->GetMaxNumAttrCellCols();

                // only update if value has changed
                if( m_oldname_array[idx].Cmp(m_newname_array[idx]) != 0 )
                {
                  cacheTable->ZapCell(cache_row, cache_col);

                  // and write new data
                  success &= ctest->SetAttrCellValue(obj_row, obj_col, m_oldname_array[idx].c_str()); 
                  int num_rows_after = ctest->GetNumAttrCellRows();
                  int num_cols_after = ctest->GetMaxNumAttrCellCols();

                  if( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    // spanneing, mapping, and redraw everything. THis can happen if the exec is
    // changed or if a display-if decision changes
    if( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
    }
    else
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
    }
    return(success);
  } 
  return(false);
}
////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C Attribute Sheet           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

BEGIN_EVENT_TABLE ( CAttributeSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_SETUP_FIRST, IDE_SETUP_LAST, CAttributeSheet::OnCommand )
EVT_MENU_RANGE(   CUT_MENU_ID, PASTE_MENU_ID, CAttributeSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, CAttributeSheet::OnCellRightDown )
EVT_FIND( wxID_ANY, CAttributeSheet::OnFind)
EVT_FIND_NEXT( wxID_ANY, CAttributeSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, CAttributeSheet::OnFind)
END_EVENT_TABLE ()


IMPLEMENT_CLASS( CAttributeSheet, UnisonSheet )
CAttributeSheet::CAttributeSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
					const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name )
{
}
CAttributeSheet::~CAttributeSheet() 
{
}

void CAttributeSheet::OnCellRightDown(wxSheetEvent &ev)
{
    wxPoint point = ev.GetPosition();
    // If from keyboard
    if(point.x == -1 && point.y == -1) {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
    else {
      point = ScreenToClient(point);
    }
    ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());

}

CTestDocument * CAttributeSheet::GetCDocument()
{
  CAttributeTable * ltxTable = (CAttributeTable*)GetTable();
  if(ltxTable)
  {
    return ltxTable->GetCTestDocument();
  }
  return NULL;
}



CTestWindow *CAttributeSheet::GetCTestWindow()
{
  UnisonBarPanel * barPanel = (UnisonBarPanel *)GetParent()->GetParent();
  return(CTestWindow*)barPanel->GetParentBarManager()->GetParent();
}


PrivacyWrapper<EVO_CTest> CAttributeSheet::GetCTest_no_sem()
{
  CTestDocument * doc = GetCDocument();
  if(doc)
  {
    return doc->GetCTest_no_sem();
  }
  return NULL;
}


void CAttributeSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  // fprintf(stderr, "CAttributeSheet::DoSheetDoubleClickEvent called\n");
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
  {
    event.Skip(true);
    return;
  }
  
  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }
  // is the semaphore available?
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock)
  {
    auto tobj = GetCTest_no_sem();

    CAttributeTable * ltxTable = (CAttributeTable*)GetTable();
    if( !tobj || !ltxTable ) return;
  
    CAttributeSheetAdapter * adapter = ltxTable->GetCAttributeSheetAdapter();
    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  
    if( !adapter || !cacheTable)
      return;
    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
    {
      return;
    }
 
    // get the cell and see what's in it
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell && (cell->FetchCellCacheType() == WX_OBJECT_CELL))
    {
      const char * name = cell->FetchCellString(ev_ShowValue);
      if (name == NULL) return;
      const BaseSymbol *what = TR_FindSymbol( name );
      if (what) 
        ExamineObject(what, NULL);
    }
  }
}


void CAttributeSheet::OnCommand(wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;

  CAttributeTable * secTable = (CAttributeTable*)GetTable();
  if(secTable == NULL){
    return;
  }

  CacheTableWx * cacheTable = secTable->GetCacheTablePtr();
  CAttributeSheetAdapter * adapter = secTable->GetCAttributeSheetAdapter();
  if(cacheTable == NULL || adapter == NULL ){
    return;
  }
  CTestDocument *tdoc = secTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;
  ewDocManager * docmanager = NULL;
  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID); 
  bool editPopupEvent = (event.GetId() == IDE_ATTR_CUT  ) || (event.GetId() == IDE_ATTR_COPY  ) || (event.GetId() == IDE_ATTR_PASTE);

  if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
  {
    m_context_coords = GetGridCursorCell();
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!editMenuEvent && !editPopupEvent)
  {
    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if(cell == NULL){
      return;
    }
    docmanager = tdoc->GetDocumentManager();
    if(docmanager && docmanager->GetEwdvDebug() & EWDV_DEBUG_07)
    {
      wxLogMessage(wxT("CAttributeSheet::OnCommand m_context_point(%d,%d) m_context_coords(%d,%d)"),
                   m_context_point.x, m_context_point.y, m_context_coords.GetRow(), m_context_coords.GetCol());
    }

    if( !UnisonCanAccessSharedMemory() )
    {
      return;
    }

    int spare3 = cell->GetSpare3();
    int row = EXTRACT_ROW(spare3);
    int col = EXTRACT_COL(spare3);
    switch( event.GetId() )
    {
      case IDE_ATTR_EDIT:
      {
        // TODO: when attributes are ready
        break;
      }   
      case CUT_MENU_ID:
      case IDE_ATTR_CUT:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_ATTR_COPY:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_ATTR_PASTE:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;
    case UNDO_MENU_ID :
      if (tryShmLock) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Undo();
	      tdoc->UpdateTest();
	    }
	}
      break;
      
    case REDO_MENU_ID :
      if (tryShmLock) // is the semaphore avaliable?
	{
	  auto tobj = tdoc->GetCTest_sem();
	  if( tdoc && tdoc->GetCommandProcessor() && tobj )
	    {
	      tdoc->GetCommandProcessor()->Redo();
	      tdoc->UpdateTest();
	    }
	}
      break;

      default:
        break;
    }
  }
  else if( UnisonCanAccessSharedMemory() )
  {
    switch(event.GetId())
    {
      case CUT_MENU_ID:
      case IDE_ATTR_CUT:
        if(tryShmLock) // must be READY
        {
          CutCells();
        }
        break;
      case COPY_PRIMARY_MENU_ID:
      case IDE_ATTR_COPY:
        CopyCells();
        break;
      case PASTE_MENU_ID:
      case IDE_ATTR_PASTE:
        if(tryShmLock) // must be READY
        {
          PasteCells();
        }
        break;
    }
  }
  // instruct event processing that we have dealt with this event 
  // and to go away and never darken our doors again.
  event.Skip(false);
}


void CAttributeSheet::OnFind(wxFindDialogEvent& event)
{
  event.Skip();
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  wxString search_string = event.GetFindString();
  if(search_string.IsEmpty())
  {
    if( frame )frame->UnisonStatusText(wxT("No search string provided."));
    return;
  }

  wxEventType type = event.GetEventType();
  if ( type == wxEVT_COMMAND_FIND || type == wxEVT_COMMAND_FIND_NEXT )
  {
    if (event.GetFlags() & wxFR_DOWN) // find next
    {
      wxSheetCoords coords = GetGridCursorCell();
      seek_row=coords.GetRow();    // current locus
      seek_col=coords.GetCol();    // current locus
      seek_pos=UnisonSheet::SEARCH_CELL_END;    // current locus
      if(!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, false))
      {
        wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
      }
      else
      {
        wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
        if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
      }
    }
  }
  else // find previous
  {
    if (!FindString(event.GetFindString(), (event.GetFlags() & wxFR_DOWN) == 0, (event.GetFlags() & wxFR_MATCHCASE) != 0, true))
    {
      wxString msg = wxString::Format("There are no more instances of \"%s\" to find.", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_LONG);
    }
    else
    {
      wxString msg = wxString::Format("Found \"%s\".", search_string.c_str());
      if( frame )frame->UnisonStatusText(msg, USTATUS_SHORT);
    }
  }
}


void CAttributeSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  bool hasContext = false;
  CAttributeTable* attrTable = (CAttributeTable*)GetTable();
  if(attrTable == NULL || eventWindow == NULL ){
    return;
  }
  int cache_row = 0, cache_col = 0;
  CacheTableWx * cacheTable = attrTable->GetCacheTablePtr();
  CAttributeSheetAdapter * adapter = attrTable->GetCAttributeSheetAdapter();
  if(cacheTable == NULL || adapter == NULL){
    return;
  }
  CTestDocument *tdoc = attrTable->GetCTestDocument();
  if (!tdoc) return;
  CTestWindow *twin = (CTestWindow *)tdoc->GetDocumentWindow(); // get its parent (x2)
  if (!twin) return;

  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost();   // must be READY
  bool compileInProgress = UnisonCompileInProcess();

  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);
   
  if (!(attrTable->HasA(cell, BaseTestCacheTable::BLOCK_HEADING_ROW)))
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(UnisonCanAccessSharedMemory() && tryShmLock )
    {
      auto tobj = GetCTest_no_sem();
      if (!tobj) return;
	  wxMenu menu;
      menu.SetTitle (_T("Attribute Operations"));
      wxMenuItem* item = menu.Append( IDE_ATTR_EDIT, _T("Edit..."));
      menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !attrTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));
      item = menu.Append( IDE_ATTR_CUT, _T("Cut"));
      menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !attrTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));
      item = menu.Append( IDE_ATTR_COPY, _T("Copy"));
      menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !attrTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));   
      item = menu.Append( IDE_ATTR_PASTE, _T("Paste"));
      menu.Enable(item->GetId(), !compileInProgress && canExecGhost && !attrTable->HasA(cell, BaseTestCacheTable::NOT_EDITABLE));   
      eventWindow->PopupMenu(&menu, pos.x, pos.y);
    }
  }
  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord); // coords where the context menu was popped.
}


////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////            C Attribute Adapter          /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

CAttributeSheetAdapter::CAttributeSheetAdapter() 
: m_min_col_width(20), m_max_col_width(150)
{
}

CAttributeSheetAdapter::~CAttributeSheetAdapter()
{
}

/// convenience function to get the test window from the wxsheet
CTestWindow * CAttributeSheetAdapter::GetCTestWindow()
{
  CAttributeTable * sheetTable = GetCAttributeTable();
  return(sheetTable->GetCTestWindow());
}


/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void CAttributeSheetAdapter::Rebuild()
{
  int cache_row = 0;// part of the cache coordinates and should never start over.
  CAttributeTable * ltxTable = GetCAttributeTable();
  if (!ltxTable) return;
  wxSheet * sheet = ltxTable->GetView();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if (!sheet || !cacheTable )
    return;
  
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);
  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths =  ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = userWidths;

  int num_rows = ltxTable->GetNumberRows();
  int num_cols = ltxTable->GetNumberCols();
  columnWidths.SetCount(num_cols, -1);
  userWidths.SetCount(num_cols, -1);
  for(int row = 0; row < num_rows; row++, cache_row++)
  {
    for(int col = 0; col < num_cols; col++)
    {
      CacheCellWx * cell = cacheTable->GetCell(cache_row, col);
      ltxTable->UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, columnWidths);
    }
  }
  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);
}


bool CAttributeSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
    if (ss_row >= 0 && ss_col >= 0)
    {
        cache_row = SSRowToCache(ss_row);
        cache_col = SSColToCache(ss_col);
        return true;
    }
    return false;
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Section Table           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////


CAttributeTable::CAttributeTable (CTestDocument * doc, IdeConfigAccess * access)
:BaseTestCacheTable(doc, access)
{
    CAttributeSheetAdapter *adapter = new CAttributeSheetAdapter();
    adapter->SetSheetTable(this);
    SetCAttributeSheetAdapter(adapter);

    _ColumnWidths.Empty();

    m_default_cell = makeDefaultCell(0);
    m_insensitive_default_cell = makeDefaultCell(1);

}
CAttributeTable::~CAttributeTable()
{
}


CTestDocument* CAttributeTable::GetCTestDocument() 
{ 
  BaseTestDocument* doc = GetDocument();
  if(doc && doc->IsKindOf(CLASSINFO(CTestDocument)))
  {
    return (CTestDocument*)doc;
  }
  return NULL;
}

/// helper function to get access to this test window
CTestWindow * CAttributeTable::GetCTestWindow()
{
  CAttributeSheet *sheet = (CAttributeSheet *)GetView(); // get wxsheet we use ..
  // once upon a time, the testwindow was the grandparent. With the addition of
  // the UnisonBar, we have to fish a bit more
  // sheet - content panel -- bar panel --- bar tender ---- test window
  if (!sheet) {
      return NULL;
  }
  return(sheet->GetCTestWindow());
}




wxSheetCellAttr CAttributeTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  CAttributeSheetAdapter * adapter = GetCAttributeSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode  mode = getDisplayMode();

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;
           
    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell ) // since we're not locking the tool out any more,
      // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false); // again, is this needed? !UnisonCanAccessSharedMemory());
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


void CAttributeTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();  

  CAttributeSheetAdapter* adapter = GetCAttributeSheetAdapter();
  // uncomment
  if(adapter && settings)
  {
    adapter->SetColumnBoundaries(settings->GetLong("/CTestEditor/ColumnWidth/Minimum"),
                             settings->GetLong("/CTestEditor/ColumnWidth/Maximum"));
  }
}


/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void CAttributeTable::doViewRebuild()
{
  CAttributeSheetAdapter* adapter = GetCAttributeSheetAdapter();
  if(adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
	adapter->Rebuild();

    // now update the actual column widths.
    ApplyColumnWidths();
  }
}


void CAttributeTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update 
  // the view, but not the cache.
  doViewRebuild();
}

void CAttributeTable::ApplyColumnWidths()
{
  CAttributeSheet * sheet = (CAttributeSheet *)GetView();
  if(sheet == NULL){
    return;
  }
  int num_cols = GetNumberCols();
  _ColumnWidths.SetCount(num_cols, -1);
  wxArrayInt userWidths = GetUserColumnWidths();
  userWidths.SetCount(num_cols, -1);

  int col = 0;
  sheet->BeginBatch();
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols; col++)
  {
    // first copy the value into the combined column widths list
    if(userWidths[col] > 0)
    {
      _ColumnWidths[col] = userWidths[col];
    }

    // now figure out what to do about it.
    if(_ColumnWidths[col] > 0) sheet->SetColWidth(col, _ColumnWidths[col]);
    else sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}

void CAttributeTable::Rebuild(bool redrawTable)
{
  CAttributeSheet * sheet = (CAttributeSheet*)GetView();
  CAttributeSheetAdapter * adapter = GetCAttributeSheetAdapter();
  if (!adapter || !sheet) 
    return;
  sheet->BeginBatch();

  // keep this upt to date with any possible configuration changes
  freeDefaultCell(0);
  freeDefaultCell(1);
  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  // since this is a complete rebuild, dump the cache and the wrapper map
  FlushCache();

  // makes the cachetable contents and the test wrapper map contents
  makeAll();

  ApplyColumnWidths();

  sheet->EndBatch();

  if(redrawTable) sheet->Refresh();
}

bool CAttributeTable::IsAExec(const wxSheetCoords& coords)
{
  CAttributeSheetAdapter * adapter = GetCAttributeSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  int cache_row = 0, cache_col = 0;
  if(adapter == NULL || cacheTable == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL) { return false; }

  return (cell->FetchCellCacheType() == WX_OBJECT_CELL);
}

int CAttributeTable::GetNumberRows()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock )
  {
    CAttributeSheet * sheet = dynamic_cast<CAttributeSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetNumAttrCellRows());
    }
  }
  return 2;
}


int CAttributeTable::GetNumberCols()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    CAttributeSheet * sheet = dynamic_cast<CAttributeSheet*>(GetView());
    if(sheet)
    {
      auto cobj = sheet->GetCTest_no_sem();
      if (cobj)
          return (cobj->GetMaxNumAttrCellCols());
    }
  }
  return 2;
}

void CAttributeTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// Sets the stored cmd string
void CAttributeTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString CAttributeTable::GetString(const wxSheetCoords &coords )  
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {  
    CAttributeSheetAdapter * adapter = GetCAttributeSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return buffer;
  }
  return m_formula_string;
}

void CAttributeTable::SetValue( const wxSheetCoords& coords, const wxString& mystr ) 
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if((IsAExec(coords) && !UnisonCanExecGhost()) || UnisonCompileInProcess() || !tryShmLock)
    {
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

      wxString msg = wxT("Cannot change values in the test object while the system is busy.");
      if(IsAExec(coords) )
      {
        msg = wxT("Cannot change the execution object while the system is busy.");
      }
      if( frame )frame->UnisonStatusText(msg);
      wxLogMessage(msg);   
      return;
    }

    if( wxSheet::IsGridCell(coords) ) {
      CTestDocument *tdoc = GetCTestDocument();
      if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
      {
        tdoc->GetCommandProcessor()->Submit( new cAttributeEnterCommand( tdoc, coords, mystr ) );
      }
    }

    SetString(coords, mystr);
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if( sheet )
      sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


// Set value for a block of cells, takes an array of strings
void CAttributeTable::SetValue( const wxSheetBlock& coords, const wxArrayString &mystr )
{ 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!UnisonCanExecGhost() || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    wxString msg = wxT("Cannot change multiple values in the test object while the system is busy.");
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  CTestDocument *tdoc = GetCTestDocument();
  if( tdoc && tdoc->GetCommandProcessor() && tdoc->GetCTest_no_sem() )
  {
    tdoc->GetCommandProcessor()->Submit( new cAttributeEnterCommand( tdoc, coords, mystr ) );
  }
  ResetString();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


wxString CAttributeTable::GetValue( const wxSheetCoords& coords )
{
    CAttributeSheetAdapter * adapter = GetCAttributeSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    // for the cell that is in edit mode, get the command line string
    if(IsEditMode(coords))
      return(GetString(coords));

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          ev_ExprDisplayMode  mode = getDisplayMode();
          if(InCopyMode())
          {
            mode = ev_ShowExpr; // override this
          }
          if(mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
          {
            ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
            if(exprCell->FetchCellExprFund() == EXPR_ENUM)
            {
              return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
            }
          }
          return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
        }
      }
    }
    return("");
}

CacheCellWx * CAttributeTable::makeCacheCell(int obj_row, int obj_col)
{
  CacheCellWx *cell = NULL;
  CAttributeSheet *sheet = dynamic_cast<CAttributeSheet*>(GetView());
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int attrCellAttribute = BaseTestCacheTable::NO_ATTRIBUTES; // start with no
  bool doFakeRow = true;          // This is the last row and we need to note this
  bool isSensitive = true;        // do we make the cell enabled?
  bool bNeedsDisplayCell = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || sheet == NULL || !tryShmLock )
  {
    // don't need a message here.
    return(NULL);
  }

  auto m_cTest = sheet->GetCTest_no_sem();
  if (!m_cTest) return cell;
  wxSheetCellBuilder builder(GetConfigAccess());
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
  builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
  UTL_ToolCellData foo = m_cTest->GetAttrCellData( obj_row, obj_col );
  UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
  UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();
  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
  builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
  // start filling up the test cell attribute
  attrCellAttribute = UTLCellAttrToTest(cellAttr); 
  if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE){ 
    builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
    builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
  }

  int style_flags = 0;
  builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
  switch( celltype )
  {
    case UTL_ToolCellInfo::NO_CELL:
    {
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::LABEL:
    {
      style_flags |= WX_MARKER_2;
      attrCellAttribute |= BaseTestCacheTable::BLOCK_HEADING_ROW;
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR));   
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
//      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
    }
    break;
    case UTL_ToolCellInfo::STRING:
    {
      attrCellAttribute |= BaseTestCacheTable::VALUE_STRING;
      int style_flags = 0;
      builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
    }
    break;
    default:
      break;
  }
  if(bNeedsDisplayCell)
  {
    // then we need to fill it create the cell contents based on this spec.  
    const char *dstr = foo.GetDisplayString(getDisplayMode());
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));

    dstr = foo.GetDisplayString();
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
  }

  builder.SetAttribute(ATTR_SPARE_1, new IntAData(attrCellAttribute));
  builder.SetAttribute(ATTR_SPARE_3, new IntAData(MAKE_ADDR_RC(obj_row, obj_col)));
  cell = builder.MakeCacheCell();

  return(cell);
}


void CAttributeTable::UpdateCellWidth(wxClientDC &dc, int col, CacheCellWx *cell, wxSheetCellAttr *attr, 
                                    int &min_col_width, int &max_col_width, wxArrayInt &columnWidths)
{
    // we should only need to go through this once to ge a proper dc
    if(cell && attr == NULL)
    {
      SheetTechCell * sheetTech = cell->GetSheetTechHandler();
      if(sheetTech)
      {
        attr = sheetTech->FetchCellAttrPointer();
        if(attr)
          dc.SetFont(attr->GetFont());
      }
    }

    int stored_col_width = columnWidths[col];        
    int calculated_width = CalculateCellWidth(cell, &dc, min_col_width, max_col_width, stored_col_width);
    columnWidths[col] = max(calculated_width, stored_col_width);
}

void CAttributeTable::makeAll()
{
  CAttributeSheet * sheet = dynamic_cast<CAttributeSheet*>(GetView());
  CAttributeSheetAdapter* adapter = GetCAttributeSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  if(sheet == NULL || adapter == NULL || cacheTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  if(UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {
    auto cobj = sheet->GetCTest_no_sem();
    if(cobj == NULL)
    {
      return;
    }
    // max row in sheet: go throught all sections and find out the max row need
    int nrows = cobj->GetNumAttrCellRows();
    // max columns in sheet: total number of section * 2 including two empty column for fake section
    int ncolumns = cobj->GetMaxNumAttrCellCols();

    sheet->GetClientSize(&sheet_width, &sheet_height);

    int cache_row = 0;// part of the cache coordinates and should never start over.
    wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
    wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

    // these will pertain to the whole sheet
    wxArrayInt userWidths =  GetUserColumnWidths();
    _ColumnWidths = userWidths;
    int min_column_width = adapter->GetMinColBoundary();
    int max_column_width = adapter->GetMaxColBoundary();

    _ColumnWidths.SetCount(ncolumns, -1);//ensure that the column widths array is at least as large as the section width
    userWidths.SetCount(ncolumns, -1); //ensure that the user widths array is at least as large as the section width

    for(int row = 0; row < nrows; row++, cache_row++)
    {
      int cache_col = 0; // restart the cache column index
      for(int col = 0; col < ncolumns; col++, cache_col++ )
      { 
        // make and stored the cell representation
        CacheCellWx *cell = makeCacheCell(row, col);
        cacheTable->SetCell(cell, cache_row, cache_col);
        UpdateCellWidth(dc, col, cell, attr, min_column_width, max_column_width, _ColumnWidths);
      }
    }

    UpdateSheetRowsCols(wxSHEET_UpdateAll);
  }
}







////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////             C  Test Window           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////
IMPLEMENT_CLASS( CTestWindow, BaseTestWindow)

BEGIN_EVENT_TABLE ( CTestWindow, BaseTestWindow )
  EVT_BUTTON( IDE_BREAKPOINT_BUTTON, CTestWindow::OnCommand )
END_EVENT_TABLE ()

CTestWindow::CTestWindow(ewView *vv, wxWindow *parentTab, const wxPoint& pos, const wxSize& size, signed int )
: BaseTestWindow (vv, parentTab, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("CTestEditor"))),
m_exec_sheet(NULL),
m_resync_button(NULL),
m_autosort_button(NULL),
m_time_text(NULL),
m_digital_sheet(NULL),
m_instrument_sheet(NULL),
m_autobaseCompute(NULL),
m_frequencyRadio(NULL),
m_periodRadio(NULL),
m_section_sheet(NULL),
m_attribute_sheet(NULL),
m_splitter(NULL)
{
// 145634 vsargsya 2013_11_07
  CTestDocument *tdoc = m_view ? (CTestDocument *) m_view->GetDocument() : NULL;
  //bool show_tool_tips = true;
  //int tip_delay = 1000; //milliseconds

  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame && frame->GetSettings())
  {
    m_double_click = frame->GetSettings()->GetLong("/TestEditor/DoubleClick");
    m_setup_expanded = frame->GetSettings()->GetBool("/TestEditor/SetupObjects/Expanded");
// 145634 vsargsya 2013_11_07
    m_block_height = frame->GetSettings()->GetDouble("/TestEditor/Setup/Height");
    m_port_height = frame->GetSettings()->GetDouble("/TestEditor/Port/Height");
    //tip_delay = frame->GetSettings()->GetLong(wxT("/Appearance/ToolTips/Delay"));
    //show_tool_tips = frame->GetSettings()->GetBool(wxT("/Appearance/ToolTips/Enable"));
  }

  //////////////////////////////////////////////////////////////////
  //////////////////    Main Panel is this    //////////////////////
  //////////////////////////////////////////////////////////////////

  wxBoxSizer *mainSizer = new wxBoxSizer( wxVERTICAL); 

  //////////////////////////////////////////////////////////////////
  //////////////////    Test Dashboard        //////////////////////
  //////////////////////////////////////////////////////////////////

// 145634 vsargsya 2013_11_07
  m_dashboard = new Dashboard(this, wxID_ANY);
  m_dashboard->Show();
  wxBoxSizer *dbSizer = new wxBoxSizer( wxHORIZONTAL );
  dbSizer->Add( m_dashboard, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand() );
  mainSizer->Add(dbSizer, 0, wxEXPAND );

  //////////////////////////////////////////////////////////////////
  //////////////////       Formula Bar        //////////////////////
  //////////////////////////////////////////////////////////////////

  m_command_text = new FormulaBar(this, wxID_ANY);
  m_command_text->Show();
  wxBoxSizer *formulaSizer = new wxBoxSizer( wxHORIZONTAL );
  formulaSizer->Add( m_command_text, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand() ); 
  mainSizer->Add(formulaSizer, 0, wxEXPAND );

  wxTextCtrl * txt = m_command_text->GetTextControl();
  disableRightClick(txt);

  //////////////////////////////////////////////////////////////////
  //////////////        Create the Bar Manager          ////////////
  //////////////////////////////////////////////////////////////////

  UnisonBarTender * uniBarMan = new UnisonBarTender(this);
  uniBarMan->SetDoubleClick(m_double_click);
  mainSizer->Add(uniBarMan, 1, wxEXPAND | wxFIXED_MINSIZE);

  //////////////////////////////////////////////////////////////////
  //////////////            Main Test Section           ////////////
  //////////////////////////////////////////////////////////////////

  UnisonBarPanel * blockBar = uniBarMan->AddUnisonBarPanel(wxT("Concurrent Test"), m_block_height);
  wxPanel * blockPane = new wxPanel(blockBar);
  wxBoxSizer *blockSizer = new wxBoxSizer( wxVERTICAL );

  // 02-27-2012 MEM Got rid of allowing closing of tabs and changed the style
  m_flat_notebook = new wxFlatNotebook(blockPane, wxID_ANY,wxDefaultPosition, wxDefaultSize, 
                                       wxFNB_FF2 |wxFNB_NO_X_BUTTON|wxFNB_TABS_BORDER_SIMPLE | wxFNB_BACKGROUND_GRADIENT |
                                       wxFNB_COLORFUL_TABS |wxFNB_BOTTOM|wxFNB_SMART_TABS
                                       | wxFNB_NO_NAV_BUTTONS | wxFNB_VG_USER1_AREA | wxFNB_VG_USER2_AREA );
  disableRightClick(m_flat_notebook); // Added so the default notebook tab context menu doesn't show
  m_flat_notebook->Connect(m_flat_notebook->GetId(), wxEVT_COMMAND_FLATNOTEBOOK_PAGE_CHANGED,
                      wxFlatNotebookEventHandler(CTestWindow::OnCTestPageChanged), NULL, this);

  blockSizer->Add(m_flat_notebook, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand());

  create_SetupPage(m_flat_notebook);
  create_ResourcePage(m_flat_notebook);
  create_ExecPage(m_flat_notebook);

  blockPane->SetSizerAndFit(blockSizer); // put this level of sizer in the panel
  blockPane->SetMinSize(wxDefaultSize);
  blockBar->SetBarContents(blockPane); // put our contents into the bar as its contents

  //////////////////////////////////////////////////////////////////
  //////////////          Port Definitions              ////////////
  //////////////////////////////////////////////////////////////////

  UnisonBarPanel * bottomBar = uniBarMan->AddUnisonBarPanel(wxT("Port Definitions"), m_port_height);
  wxBoxSizer *bottomsizer = new wxBoxSizer( wxHORIZONTAL );
  wxPanel * bottomPane = new wxPanel(bottomBar);
  // create port sheet

  m_port_sheet = new PortSheet(bottomPane, wxID_ANY, wxDefaultPosition, wxDefaultSize);

  // Set the height of a row or width of a col, -1 notation for labels
  //  use height/width = -1 to autosize from the row/col labels
  //  if ignore_min_size then set the value as is 
  m_port_sheet->SetColWidth( -1, 0 );
  m_port_sheet->AutoSizeCols(false);
  m_port_sheet->SetDefaultRowHeight ( 20 );
  m_port_sheet->SetFormulaBar(m_command_text);
  m_port_sheet->SetView(m_view);

  if(tdoc)
  { 
    m_port_sheet->SetTable( tdoc->GetPortTable(), false);  
  }

  bottomsizer->Add( m_port_sheet, 1, wxEXPAND );   
  bottomPane->SetSizerAndFit(bottomsizer);
  bottomPane->SetMinSize(wxDefaultSize);
  bottomBar->SetBarContents(bottomPane);

  //////////////////////////////////////////////////////////////////
  //////////////////        Finish It        //////////////////////
  //////////////////////////////////////////////////////////////////
  SetSizerAndFit(mainSizer);
  SetMinSize(wxDefaultSize);

  /// CCTEST TODO need to SetActiveId at the end of the CTestWindow::CTestWindow constructor
 // m_command_text->SetActiveId(m_blocks_sheet->GetId());

  // 141340 02-27-2012 MEM when we switched to the firefox buttons, 
  // we had to change the way we mad the background for the State: label to use.
  const wxColour& bg = m_flat_notebook->GetTabAreaColour();
  m_flat_notebook->SetUser1Text ( bg, wxColor(*wxBLACK), "State:");
}

CTestWindow::~CTestWindow()
{
  if(m_imageList)
  {
    delete m_imageList;
    m_imageList = NULL;
  }
}

// Hack to get the splitter to resize properly
void CTestWindow::FinalizeWindow()
{
  if(m_splitter)
  {
    m_splitter->SetSashPosition(70);
  }
}

void CTestWindow::SetPageSelection(int page, bool notify)
{
  if(m_flat_notebook)
  {
    m_flat_notebook->SetSelection(page, notify);
  }
}

/// page has changed so add a command processor record.
void CTestWindow::OnCTestPageChanged(wxFlatNotebookEvent& event)
{
  if(event.GetEventObject() == m_flat_notebook)
  {
    CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
    if( tdoc && tdoc->GetCommandProcessor() ) {
      tdoc->GetCommandProcessor()->Submit( new ctestPageChangedCommand( tdoc, event.GetSelection(), event.GetOldSelection() ) );
    }
  }
}

ctestPageChangedCommand::ctestPageChangedCommand(CTestDocument *doc, int page, int old_page)
: ewCommand(true, "Page Changed"),
m_doc(doc), m_to_page(page), m_from_page(old_page)
{

}
ctestPageChangedCommand::~ctestPageChangedCommand()
{
}

bool ctestPageChangedCommand::Do()
{
  if(m_doc)
  {
    CTestEditorView * ctestview = dynamic_cast<CTestEditorView *>(m_doc->GetFirstView());
    if(ctestview && ctestview->GetWindow())
     {
       CTestWindow * ctestwindow = dynamic_cast<CTestWindow *>(ctestview->GetWindow());
       if(ctestwindow)
       {
         ctestwindow->SetPageSelection(m_to_page);
         return true;
       }
     }
  }
  return false;
}

bool ctestPageChangedCommand::Undo()
{
  if(m_doc)
   {
     CTestEditorView * ctestview = dynamic_cast<CTestEditorView *>(m_doc->GetFirstView());
     if(ctestview && ctestview->GetWindow())
     {
       CTestWindow * ctestwindow = dynamic_cast<CTestWindow *>(ctestview->GetWindow());
       if(ctestwindow)
       {
         ctestwindow->SetPageSelection(m_from_page);
         return true;
       }
     }
  }
  return false;
}

/// m_splitter event handler. Always vetos the double click on m_splitter
/// and vetos the position change if it means it's less than 5.
void CTestWindow::OnSplitterEvent(wxSplitterEvent& event)
{
  if(event.GetEventType() == wxEVT_COMMAND_SPLITTER_DOUBLECLICKED)
  {
    event.Veto();
    event.Skip(false);
  }
  else if(event.GetEventType() == wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGING)
  {
    if (event.GetSashPosition() < 5)
      event.Veto();

// 145634 vsargsya 2013_11_07
	m_setup_sheet->Refresh();
     event.Skip(false);
  }
  
}

void CTestWindow::create_SetupPage(wxFlatNotebook*notebook)
{
  if(notebook)
  {
    wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);
    /// CCTEST TODO I think this can be a plain wxPanel and not a UnisonPanel since the 
     /// editor itself is a UnisonPanel the concern will be the SetFocus/KillFocus and 
     /// making sure that is propogated correctly
     wxPanel *page = new wxPanel(notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize);
     page->Show();

     // There are supposed to be 2 panels in Unison's CCTest Setup Panel
     m_splitter = new wxSplitterWindow(page, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSP_3D);
     m_splitter->SetSashGravity(0.75);
   //  m_splitter->SetMinimumPaneSize(100);
     m_splitter->Connect(m_splitter->GetId(), wxEVT_COMMAND_SPLITTER_DOUBLECLICKED,
                       wxSplitterEventHandler(CTestWindow::OnSplitterEvent), NULL, this);
     m_splitter->Connect(m_splitter->GetId(), wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGING,
                        wxSplitterEventHandler(CTestWindow::OnSplitterEvent), NULL, this);
     pageSizer->Add(m_splitter, wxSizerFlags(1).Expand());

     // all of this code is intended to allow the m_splitter to determine the size initial size of its 
     // contents and set the intial sash position to a reasonable 1/2 ish postion. Changing the order
     // of this can cause problems in the intial display
     wxSize clientSize = page->GetClientSize();
     clientSize.SetHeight(clientSize.y / 2);

    //SetupListData* l_entry = NULL;
    //SetupListData* l_exit = NULL;
    CTestDocument *tdoc = NULL;
    if(m_view)
    {
      tdoc = (CTestDocument *) m_view->GetDocument();
    }

    /*if( tdoc )
    {
      l_entry = tdoc->GetEntryData();
      l_exit = tdoc->GetExitData();
    }*/

    ////////////////////  top window begins /////////////////////////////
// 145634 vsargsya 2013_11_07
		wxPanel *topWindow = new wxPanel(m_splitter);
		// create object sizer, object lists
		wxBoxSizer *olistsizer = new wxBoxSizer(wxHORIZONTAL);

		// create setup sheet
		m_setup_sheet = new CTestSetupSheet(topWindow, wxID_ANY);
		// Set the height of a row or width of a col, -1 notation for labels
		//  use height/width = -1 to autosize from the row/col labels
		//  if ignore_min_size then set the value as is
		m_setup_sheet->SetRowHeight(-1, 0);
		m_setup_sheet->SetColWidth(-1, 0);
		m_setup_sheet->SetEqualColWidths(1);
		m_setup_sheet->SetDefaultRowHeight(20);
		m_setup_sheet->SetFormulaBar(m_command_text);
		m_setup_sheet->SetView(m_view);

		if (tdoc) 
			m_setup_sheet->SetTable(tdoc->GetSetupTable(), true);

		olistsizer->Add(m_setup_sheet, 1, wxEXPAND);
    topWindow->SetSizerAndFit(olistsizer);
    topWindow->SetMinSize(wxDefaultSize);// recover from fit call

    ////////////////////  top window ends /////////////////////////////
    ////////////////////  bottom window begins /////////////////////////////
    // the bottom window has 3 parts - the control area, the sections table and the attribute table
    wxPanel *bottomWindow = new wxPanel(m_splitter, wxID_ANY, wxDefaultPosition);
    wxBoxSizer *bottomSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *controlSizer = new wxBoxSizer(wxHORIZONTAL);

    // control area
    wxStaticText * sectionsText = new wxStaticText(bottomWindow, wxID_ANY, wxT("Sections"));
    controlSizer->Add(sectionsText,  wxSizerFlags(0));
    controlSizer->AddStretchSpacer(1);
    bottomSizer->Add(controlSizer, wxSizerFlags(0).Expand());

     // sections table
     m_section_sheet = new CSectionSheet(bottomWindow, wxID_ANY);
     bottomSizer->Add(m_section_sheet, wxSizerFlags(2).Expand());
     m_section_sheet->SetRowHeight(-1, 0);
     m_section_sheet->SetColWidth(-1, 0);
     m_section_sheet->SetFormulaBar(m_command_text);
     m_section_sheet->SetView(m_view);

     if(tdoc)
     { 
       m_section_sheet->SetTable( tdoc->GetSectionTable(), false);  
     }
#ifdef ATTRIBUTE_READY
     // attributes heading
     wxBoxSizer *attributesSizer = new wxBoxSizer(wxHORIZONTAL);
     wxStaticText * attributesText = new wxStaticText(bottomWindow, wxID_ANY, wxT("Attributes"));
     attributesSizer->AddStretchSpacer(1);
     attributesSizer->Add(attributesText,  wxSizerFlags(0));
     attributesSizer->AddStretchSpacer(1);
     bottomSizer->Add(attributesSizer, wxSizerFlags(0).Expand());

     // attributes table
     m_attribute_sheet = new CAttributeSheet(bottomWindow, wxID_ANY, wxDefaultPosition,wxDefaultSize);

     // Set the height of a row or width of a col, -1 notation for labels
     //  use height/width = -1 to autosize from the row/col labels
     //  if ignore_min_size then set the value as is
     m_attribute_sheet->SetRowHeight(-1, 1);
     m_attribute_sheet->SetColWidth( -1, 1);

     m_attribute_sheet->SetFormulaBar(m_command_text);
     m_attribute_sheet->SetView(m_view);

     if(tdoc)
     { 
       m_attribute_sheet->SetTable( tdoc->GetAttributeTable(), false);  
     }
     bottomSizer->Add(m_attribute_sheet, wxSizerFlags(0).Expand().Bottom());
#endif 
     bottomWindow->SetSizerAndFit(bottomSizer);
     bottomWindow->SetMinSize(wxDefaultSize);// recover from fit call

     ////////////////////  bottom window ends /////////////////////////////
     m_splitter->SplitHorizontally(topWindow, bottomWindow, 60);
     m_splitter->SetMinimumPaneSize(5);

     page->SetSizer(pageSizer);
     notebook->AddPage(page, wxT("Setup"));

     m_splitter->SetSashPosition(100);
  }
}

void CTestWindow::create_ResourcePage(wxFlatNotebook*notebook)
{
  if(notebook)
  {
     wxPanel * page = new wxPanel(notebook, wxID_ANY);
     wxBoxSizer * pageSizer = new wxBoxSizer(wxVERTICAL);

     //////////////////////////////////////////////////////////////////
     //////////////        Create the Bar Manager          ////////////
     //////////////////////////////////////////////////////////////////

     UnisonMiniBarTender * uniBarMan = new UnisonMiniBarTender(page);
     uniBarMan->SetDoubleClick(m_double_click);
     pageSizer->Add(uniBarMan, 1, wxEXPAND | wxFIXED_MINSIZE);

     //////////////////////////////////////////////////////////////////
     //////////////          Digital Timing                ////////////
     //////////////////////////////////////////////////////////////////

     UnisonBarPanel * digitalBar = uniBarMan->AddUnisonBarPanel(wxT("Digital Timing"), 0.0, true);
     wxPanel * digitalArea = new wxPanel(digitalBar, wxID_ANY);
     wxBoxSizer* digitalSizer = new wxBoxSizer(wxVERTICAL);

     // Create the control buttons area
     wxBoxSizer *controlSizer = new wxBoxSizer(wxHORIZONTAL);
     //wxSize clientSize = notebook->GetClientSize();
     m_autobaseCompute = new wxCheckBox(digitalArea, wxID_ANY, wxT("Auto compute base"));
     m_autobaseCompute->SetToolTip(wxT(CTestToolTips[AUTO_COMPUTE_TIP]));
     m_autobaseCompute->SetHelpText(wxT("Displays a dialog listing associated flow node major ids"));
     controlSizer->Add(m_autobaseCompute,  wxSizerFlags(0));
     controlSizer->AddStretchSpacer(1);

     m_autobaseCompute->Connect(m_autobaseCompute->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(CTestWindow::OnAutoComputeChecked),NULL, this);
     m_frequencyRadio = new wxRadioButton( digitalArea, wxID_ANY, _T("Frequency"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
     m_frequencyRadio->SetValue( false );
     m_frequencyRadio->SetToolTip(wxT(CTestToolTips[FREQUENCY_RADIO_TIP]));
     controlSizer->Add(m_frequencyRadio,  wxSizerFlags(0));
     m_frequencyRadio->Connect(m_frequencyRadio->GetId(), wxEVT_COMMAND_RADIOBUTTON_SELECTED, wxCommandEventHandler(CTestWindow::OnDisplayModeSelected),NULL, this);

     m_periodRadio = new wxRadioButton( digitalArea, wxID_ANY, _T("Period"), wxDefaultPosition, wxDefaultSize );
     m_periodRadio->SetToolTip(wxT(CTestToolTips[PERIOD_RADIO_TIP]));
     controlSizer->Add(m_periodRadio,  wxSizerFlags(0));
     m_periodRadio->Connect(m_periodRadio->GetId(), wxEVT_COMMAND_RADIOBUTTON_SELECTED, wxCommandEventHandler(CTestWindow::OnDisplayModeSelected),NULL, this);
     digitalSizer->Add(controlSizer, wxSizerFlags(0).Expand());

     wxBoxSizer* sheetSizer = new wxBoxSizer(wxHORIZONTAL);
     m_digital_sheet = new CDigitalSheet(digitalArea, wxID_ANY, wxDefaultPosition, wxDefaultSize);
     sheetSizer->Add(m_digital_sheet, wxSizerFlags(1).Expand());
     m_digital_sheet->SetView(m_view);
     m_digital_sheet->SetRowHeight(-1, 0);
     m_digital_sheet->SetColWidth( -1, 0);  // (-1, 1);
     m_digital_sheet->SetFormulaBar(m_command_text);
     digitalSizer->Add(sheetSizer, wxSizerFlags(1).Expand());

     CTestDocument * tdoc = NULL;
     if(m_view)
     {
       tdoc = (CTestDocument *) m_view->GetDocument();
     }

     if(tdoc)
     { 
       m_digital_sheet->SetTable( tdoc->GetDigitalTable(), false);  
     }

     digitalArea->SetSizer(digitalSizer);
     digitalBar->SetBarContents(digitalArea); // put our contents into the bar as its contents
     ////////////////////  digital window ends /////////////////////////////

     //////////////////////////////////////////////////////////////////
     //////////////          Instrument Timing             ////////////
    //////////////////////////////////////////////////////////////////

     UnisonBarPanel * instrumentBar = uniBarMan->AddUnisonBarPanel(wxT("Instrument Timing"), .33, true);
     instrumentBar->SetSashBitmap(true);
     wxPanel * instrumentArea = new wxPanel(instrumentBar, wxID_ANY);
     wxBoxSizer *instrVSizer = new wxBoxSizer(wxVERTICAL);
     wxBoxSizer *instrSizer = new wxBoxSizer(wxHORIZONTAL);

     instrSizer = new wxBoxSizer(wxHORIZONTAL);
     m_instrument_sheet = new CInstrumentSheet(instrumentArea, wxID_ANY);
     instrSizer->Add(m_instrument_sheet, wxSizerFlags(1).Expand());
     m_instrument_sheet->SetView(m_view);
     m_instrument_sheet->SetRowHeight(-1, 0);
     m_instrument_sheet->SetColWidth( -1, 0);
     m_instrument_sheet->SetFormulaBar(m_command_text);
     instrVSizer->Add(instrSizer, wxSizerFlags(1).Expand());

     if(tdoc)
     { 
       m_instrument_sheet->SetTable( tdoc->GetInstrumentTable(), false);  
     }
     instrumentArea->SetSizer(instrVSizer);
     instrumentBar->SetBarContents(instrumentArea); // put our contents into the bar as its contents

     ////////////////////  instrument window ends /////////////////////////////

     //////////////////////////////////////////////////////////////////
     //////////////          Sync Ref Timing               ////////////
     //////////////////////////////////////////////////////////////////
     UnisonBarPanel * syncRefBar = uniBarMan->AddUnisonBarPanel(wxT("Sync Reference Timing"), .66, true);
     syncRefBar->SetSashBitmap(true);
     wxPanel * syncrefArea = new wxPanel(syncRefBar, wxID_ANY);
     wxBoxSizer *syncRefVSizer = new wxBoxSizer(wxVERTICAL);
     wxBoxSizer *syncRefSizer = new wxBoxSizer(wxHORIZONTAL);
     syncRefSizer = new wxBoxSizer(wxHORIZONTAL);
     m_syncRef_sheet = new CSyncRefSheet(syncrefArea, wxID_ANY);
     syncRefSizer->Add(m_syncRef_sheet, wxSizerFlags(1).Expand());
     m_syncRef_sheet->SetView(m_view);
     m_syncRef_sheet->SetRowHeight(-1, 0); 
     m_syncRef_sheet->SetColWidth( -1, 0);
     m_syncRef_sheet->SetFormulaBar(m_command_text);
     syncRefVSizer->Add(syncRefSizer, wxSizerFlags(1).Expand());

     if(tdoc)
     { 
       m_syncRef_sheet->SetTable( tdoc->GetSyncRefTable(), false);  
     }
     syncrefArea->SetSizer(syncRefVSizer);
     syncRefBar->SetBarContents(syncrefArea); // put our contents into the bar as its contents
     ////////////////////  syncRef window ends /////////////////////////////

     page->SetSizer(pageSizer);
     notebook->AddPage(page, wxT("Resource"));
  }
}

void CTestWindow::setToolTipEnable(wxWindow* parent, bool tooltipEnable, signed int tooltipDelay)
{
  if(parent)
  {  
    const wxWindowList children = parent->GetChildren();
    int num_children = children.GetCount();
    for(int ii = 0; ii < num_children; ii++)
    {
      setToolTipEnable(children[ii], tooltipEnable, tooltipDelay);
    }

    wxToolTip * tip = parent->GetToolTip();
    if(tip)
    {
      tip->Enable(tooltipEnable);
      tip->SetDelay(tooltipDelay);
    }
  }
}
void CTestWindow::SetToolTipEnable(bool tooltipEnable, signed int tooltipDelay)
{
  setToolTipEnable(this, tooltipEnable, tooltipDelay);
}


void CTestWindow::create_ExecPage(wxFlatNotebook*notebook)
{
  if(notebook)
  {
    wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *controlSizer = new wxBoxSizer(wxHORIZONTAL);

    /// CCTEST TODO I think this can be a plain wxPanel and not a UnisonPanel since the 
    /// editor itself is a UnisonPanel the concern will be the SetFocus/KillFocus and 
    /// making sure that is propogated correctly
    wxPanel * page = new wxPanel(notebook, wxID_ANY);

    m_resync_button = new wxButton(page, wxID_ANY, wxT("Resync"));
    controlSizer->Add(m_resync_button,  wxSizerFlags(0));
    m_resync_button->Connect(m_resync_button->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(CTestWindow::OnResyncButtonClicked),NULL, this);
    controlSizer->AddStretchSpacer(1);
    m_resync_button->SetToolTip(wxT(CTestToolTips[RESYNC_BUTTON_TIP]));

    m_metricLabel = new wxStaticText(page, wxID_ANY, wxT("Metrics:"));
    controlSizer->Add(m_metricLabel,  wxSizerFlags(0).Border(wxTOP, 6));
    m_metricPanel = new wxPanel(page, wxID_ANY, wxDefaultPosition, wxDefaultSize);
    m_metricChoice = new wxChoice( static_cast<wxWindow*>(m_metricPanel), wxID_ANY, wxDefaultPosition, wxDefaultSize);
    controlSizer->Add(m_metricPanel, wxSizerFlags(0).Border(wxTOP, 0));
    m_metricChoice->Connect(m_metricChoice->GetId(),wxEVT_COMMAND_CHOICE_SELECTED,wxCommandEventHandler(CTestWindow::OnMetricOptionsChanged),NULL,this);
    m_metricChoice->SetToolTip(wxT(CTestToolTips[METICS_OPTION_TIP]));
    controlSizer->AddStretchSpacer(1);

    m_autosort_button = new wxButton(page, wxID_ANY, wxT("Automatic Sort"));
    controlSizer->Add(m_autosort_button,  wxSizerFlags(0));
    m_autosort_button->Connect(m_autosort_button->GetId(), wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(CTestWindow::OnAutoSortButtonClicked),NULL, this);
    controlSizer->AddStretchSpacer(1);
    m_autosort_button->SetToolTip(wxT(CTestToolTips[AUTO_SORT_TIP]));

    m_serialLabel = new wxStaticText(page, wxID_ANY, wxT("Serial:"));
    controlSizer->Add(m_serialLabel,  wxSizerFlags(0).Border(wxTOP, 6));
    m_serialPanel = new wxPanel(page, wxID_ANY, wxDefaultPosition, wxDefaultSize);
    m_serialChoice = new wxChoice(static_cast<wxWindow*>(m_serialPanel), wxID_ANY, wxDefaultPosition, wxDefaultSize);
    m_serialChoice->SetToolTip(wxT(CTestToolTips[SERIAL_OPION_TIP]));

    controlSizer->Add(m_serialPanel, wxSizerFlags(0).Border(wxTOP, 0));
    m_serialChoice->Connect(m_serialChoice->GetId(),wxEVT_COMMAND_CHOICE_SELECTED,wxCommandEventHandler(CTestWindow::OnSerialOptionsChanged),NULL,this);
    controlSizer->AddStretchSpacer(1);

    wxStaticText *timeLabel = new wxStaticText(page, wxID_ANY, wxT("Total Time: "));
    controlSizer->Add(timeLabel,  wxSizerFlags(0).Border(wxTOP, 6));

    // no spacer here
    // can't put a tip on static text
    m_time_text = new wxStaticText(page, wxID_ANY, wxT("unknown"));
    controlSizer->Add(m_time_text,  wxSizerFlags(0).Border(wxTOP, 6));
    controlSizer->AddStretchSpacer(2);

    pageSizer->Add(controlSizer, wxSizerFlags(0).Expand());

    m_exec_sheet = new CExecSheet(page, wxID_ANY);
    pageSizer->Add(m_exec_sheet, wxSizerFlags(1).Expand());
    m_exec_sheet->SetFormulaBar(m_command_text);
    m_exec_sheet->SetView(m_view);
    m_exec_sheet->SetRowHeight(-1, 0);
    m_exec_sheet->SetColWidth( -1, 1);
    m_exec_sheet->SetDefaultRowHeight ( 20 );
    m_exec_sheet->SetRowLabelWidth(20);

    CTestDocument * tdoc = NULL;
    if(m_view)
    {
      tdoc = (CTestDocument *) m_view->GetDocument();
    }

    if(tdoc)
    { 
      m_exec_sheet->SetTable( tdoc->GetExecTable(), false);  
    }

    page->SetSizerAndFit(pageSizer);
    page->SetMinSize(wxDefaultSize);

    notebook->AddPage(page, wxT("Execution"));
  }
}


void CTestWindow::OnResyncButtonClicked(wxCommandEvent &vent)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
  {
      CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
      if (tdoc != NULL)
      {
          auto ctest = tdoc->GetCTest_no_sem();
          if(ctest != NULL)
          {
              IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
              if (frame != NULL) 
                  frame->SetStatusText(wxString("Resync...") );
              ctest->ResyncExecuteTable();
              if (frame) frame->SetStatusText(wxString(""));
          }                    
      }
  }
}



void CTestWindow::updateExecControls()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(tryShmLock) // is the semaphore avaliable?
    {
      CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
      if (tdoc != NULL)
      {
        auto tobj = tdoc->GetCTest_no_sem();
        if (tobj)
        {
            if (m_serialChoice && m_metricChoice)
            {
                if (!m_serialChoice->GetCount() && !m_metricChoice->GetCount())
                {
                    // Build serial and metric option string list
                    EVO_CTest::Options serialOptions, metricOptions;
                    tobj->GetSerialOptions(serialOptions);
                    tobj->GetMetricsOptions(metricOptions);
                    int numSerialOptions = serialOptions.size();
                    int numMetricOptions = metricOptions.size();
                    int n = 0;
                    for (n = 0; n < numSerialOptions; n++) {
                        m_serialChoice->Append((wxString)serialOptions.at(n));
                    }
                    for (n = 0; n < numMetricOptions; n++) {
                        m_metricChoice->Append(metricOptions.at(n));
                    }
                }
                bool enableSerial = tobj->SerialEnabled();
                m_serialChoice->SetSelection(enableSerial ? 1 : 0);
                EVO_CTest::Metrics mode = tobj->GetMetricsMode();
                m_metricChoice->SetSelection((int)mode);
            }
            wxString time = tobj->GetTotalCTestTimeStr();
            if (m_time_text) 
                m_time_text->SetLabel(time);
            m_resync_button->Enable(tobj->IsButtonEnabled(EVO_CTest::RESYNC));
            m_autosort_button->Enable(tobj->IsButtonEnabled(EVO_CTest::AUTO_SORT));
            bool serialEnable = tobj->IsButtonEnabled(EVO_CTest::SERIAL);
            m_serialPanel->Enable(serialEnable);
            m_serialLabel->Enable(serialEnable);
            bool metricEnable = tobj->IsButtonEnabled(EVO_CTest::METRICS);
            m_metricPanel->Enable(metricEnable);
            m_metricLabel->Enable(metricEnable);
        }
      }
    }
}


void CTestWindow::updateResourceControls()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
    {
      CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
      if (tdoc != NULL)
	{
          auto tobj = tdoc->GetCTest_no_sem();
          if (tobj)
	    {
            m_command_text->CancelEntry(); // 143275 
	      bool acb = tobj->AutoComputeBase();
	      bool displayMode = tobj->GetDisplayPeriod();
	      if (m_autobaseCompute && m_autobaseCompute->GetValue() != acb )
		m_autobaseCompute->SetValue(acb);
	      if (m_periodRadio && m_frequencyRadio ) // only need to toggle one of them
		{
		  if (m_periodRadio->GetValue() == false && displayMode == true )
		    m_periodRadio->SetValue(true);
		  else if (m_frequencyRadio->GetValue() == false && displayMode == false  )
		    m_frequencyRadio->SetValue(!displayMode);
		}
	    }
	}
    }
}




void CTestWindow::OnAutoSortButtonClicked(wxCommandEvent &vent)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
  {
   	CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
   	if (tdoc != NULL)
   	{
  	  auto ctest = tdoc->GetCTest_no_sem();
	  if(ctest != NULL)
	  {
	  	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	    if (frame != NULL) 
	      frame->SetStatusText(wxString("Auto Sorting...") );
        ctest->AutomaticSort();
        if (frame) frame->SetStatusText(wxString("")); 
      }                    
    }
  }
}


void CTestWindow::OnSerialOptionsChanged(wxCommandEvent &event)
{
	int sel = m_serialChoice->GetCurrentSelection();
    wxArrayInt colArr;
	CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
    if( tdoc && tdoc->GetCommandProcessor() ) {
       execActionCommand::Action act = (sel == 0) ? execActionCommand::SERIAL_OFF : execActionCommand::SERIAL_ON;
       tdoc->GetCommandProcessor()->Submit( new execActionCommand( tdoc, act, colArr ) );
	}
}

void CTestWindow::OnMetricOptionsChanged(wxCommandEvent &event)
{
	int sel = m_metricChoice->GetCurrentSelection();
    wxArrayInt colArr;
    CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
    if( tdoc && tdoc->GetCommandProcessor() ) {
        execActionCommand::Action act =  (execActionCommand::Action)sel;
        tdoc->GetCommandProcessor()->Submit( new execActionCommand( tdoc, act, colArr ) );
	}
}

void CTestWindow::OnAutoComputeChecked(wxCommandEvent &event)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
    {
      CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
      if (tdoc != NULL)
	{
	if( tdoc && tdoc->GetCommandProcessor() )
	  {
	    tdoc->GetCommandProcessor()->Submit( new cCheckEnterCommand( tdoc, event.IsChecked() ) );
	  }
	}
    }
}

void CTestWindow::OnDisplayModeSelected(wxCommandEvent &event)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
    {
      CTestDocument *tdoc = (CTestDocument *)m_view->GetDocument();
      if (tdoc != NULL)
	{
	  if( tdoc && tdoc->GetCommandProcessor() )
	    {
	      // need to see which of the two buttons is being set...
	      // check event object vs pointer becasue the id are autogen
	      wxRadioButton *freq = GetRadioFrequency();
	      wxRadioButton *period = GetRadioPeriod();
	      wxWindow *eventobject = (wxWindow*)event.GetEventObject();
	      bool state = false; // in freq mode
	      
	      if ( eventobject == freq ) // the frequency button was changed
		{
		  if ( event.IsChecked()) 
		    state = false;
		  else state = true;
		}
	      else if ( eventobject == period ) // the period button was changed
		{
		  if ( event.IsChecked()) 
		    state = true;
		  else state = false;
		}
	      tdoc->GetCommandProcessor()->Submit( new cRadioEnterCommand( tdoc, state ) );
	    }
 	}
    }
}


void CTestWindow::adjust_ResourcePageColumnWidths()
{
   static const int SECTION_COL    = 0;
   static const int DIGSETUP_COL   = 1;
   static const int NAME_COL       = 2;
   static const int PRIM_COL       = 3;
   static const int INSTR_TAG_COL  = 2;
   static const int INSTR_NAME_COL = 3;

   CTestEditorView * viewx = (CTestEditorView*)GetView();
   if (!viewx) return;
   CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
   if (cdoc && m_digital_sheet && m_instrument_sheet && m_syncRef_sheet) 
   {
	  CDigitalTable *digitalTable = cdoc->GetDigitalTable();
      CInstrumentTable *instrumentTable = cdoc->GetInstrumentTable();
      CSyncRefTable *syncRefTable = cdoc->GetSyncRefTable();
      if (digitalTable && instrumentTable && syncRefTable)
      {
          int i;
          int maxCols = digitalTable->GetNumberCols();
          wxArrayInt digColWidths = digitalTable->GetColumnWidthsArray();
          wxArrayInt instrColWidths = instrumentTable->GetColumnWidthsArray();
          wxArrayInt syncColWidths = syncRefTable->GetColumnWidthsArray();

          // adjust section column width
          int proposedWidth = max( digColWidths[SECTION_COL], max(instrColWidths[SECTION_COL], syncColWidths[SECTION_COL]) );
          digColWidths[SECTION_COL] = instrColWidths[SECTION_COL] = syncColWidths[SECTION_COL] = proposedWidth;
          // adjust digital setup column width
          proposedWidth = max( digColWidths[DIGSETUP_COL], max(instrColWidths[DIGSETUP_COL], syncColWidths[DIGSETUP_COL]) );
          digColWidths[DIGSETUP_COL] = instrColWidths[DIGSETUP_COL] = syncColWidths[DIGSETUP_COL] = proposedWidth;
          // adjust name column width
          proposedWidth = instrColWidths[INSTR_TAG_COL] + instrColWidths[INSTR_NAME_COL];
          digColWidths[NAME_COL] = syncColWidths[NAME_COL] = proposedWidth;
          for (i = PRIM_COL; i < maxCols; i++) {
              proposedWidth = max(instrColWidths[i+1], max( digColWidths[i], syncColWidths[i]));
              instrColWidths[i+1] = digColWidths[i] = syncColWidths[i] = proposedWidth;
          }

          digitalTable->SetColumnWidthsArray(digColWidths);
          instrumentTable->SetColumnWidthsArray(instrColWidths);
          syncRefTable->SetColumnWidthsArray(syncColWidths);
          digitalTable->ApplyColumnWidths();
          instrumentTable->ApplyColumnWidths();
          syncRefTable->ApplyColumnWidths();
      }
   }
}

#ifdef SUPPORT_ATTRIBUTES
void CTestWindow::adjust_SetupPageColumnWidths()
{

   CTestEditorView * viewx = (CTestEditorView*)GetView();
   if (!viewx) return;
   CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
   if (cdoc && m_section_sheet && m_attribute_sheet) 
   {
	  CSectionTable *section_table = cdoc->GetSectionTable();
      CAttributeTable *attribute_table = cdoc->GetAttributeTable();
      if (section_table && attribute_table)
      {
          int i;
          int maxCols = section_table->GetNumberCols() - 2; // minus the last 2 empty columns
          wxArrayInt secColWidths = section_table->GetColumnWidthsArray();
          wxArrayInt attrColWidths = attribute_table->GetColumnWidthsArray();

          // adjust section column width
          int numAttrCols = attribute_table->GetNumberCols();
          int attrCol = 0;
          for (int i = 0; i < maxCols; ) {
              attrColWidths[attrCol++] = secColWidths[i] + secColWidths[i+1];
              i += 2;
          }

          section_table->SetColumnWidthsArray(secColWidths);
          attribute_table->SetColumnWidthsArray(attrColWidths);
          section_table->ApplyColumnWidths();
          attribute_table->ApplyColumnWidths();
      }
   }
}
#endif

// update the visualization os section and attribute spreadsheet
void CTestWindow::refreshSetup(bool flushCache)
{
  ewView *viewx = GetView();
  if(viewx)	 // make it wake up and smell the context change?
  {
    CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
    if(flushCache && cdoc && m_section_sheet /* && m_attribute_sheet */) 
    {
	  CSectionTable *section_table = cdoc->GetSectionTable();
	  section_table->FlushCache();	
	  section_table->Rebuild();
      m_section_sheet->Refresh(); //ForceRefresh (); 
#ifdef SUPPORT_ATTRIBUTES
      CAttributeTable *attr_table = cdoc->GetAttributeTable();
      attr_table->FlushCache();
      attr_table->Rebuild();
      m_attribute_sheet->Refresh();
#endif
// 145634 vsargsya 2013_11_07
	  cdoc->updateSetupPage();
    }
  }
}


// update the visualization of the section and attributes spreadsheets
void CTestWindow::rebuildSetup(bool redrawTable)
{
  ewView *viewx = GetView();
  if(viewx)	 // make it wake up and smell the context change?
  {
  	CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
  	if(cdoc && m_section_sheet /*&& m_attribute_sheet*/) 
    {
// 145634 vsargsya 2013_11_07
		BaseSetupSheetTable *setupTable = cdoc->GetSetupTable();
		if (setupTable)
			setupTable->Rebuild();

  	  CSectionTable *section_table = cdoc->GetSectionTable();
  	  section_table->Rebuild(false);
#ifdef SUPPORT_ATTRIBUTES
      CAttributeTable *attr_table = cdoc->GetAttributeTable();
      attr_table->Rebuild(false);
      adjust_SetupPageColumnWidths();
      if (redrawTable) m_attribute_sheet->Refresh();
#endif
  	}
    if(redrawTable) m_section_sheet->Refresh(); //ForceRefresh ();  
  }
}


// update the visualization of the resource spreadsheets
void CTestWindow::rebuildResource(bool redrawTable)
{
  ewView *viewx = GetView();
  if(viewx)	 // make it wake up and smell the context change?
  {
  	CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
  	if (cdoc && m_digital_sheet && m_instrument_sheet && m_syncRef_sheet) 
    {
      updateResourceControls();
  	  CDigitalTable *digital_table = cdoc->GetDigitalTable();
  	  digital_table->Rebuild(redrawTable);
      CInstrumentTable *instr_table = cdoc->GetInstrumentTable();
      instr_table->Rebuild(redrawTable);
      CSyncRefTable *sync_table = cdoc->GetSyncRefTable();
      sync_table->Rebuild(redrawTable);
      adjust_ResourcePageColumnWidths();
      if(redrawTable) m_digital_sheet->Refresh(); //ForceRefresh ();
      if (redrawTable) m_instrument_sheet->Refresh();
      if (redrawTable) m_syncRef_sheet->Refresh();

  	}
  }
}

void CTestWindow::refreshResource(bool flushCache)
{
  ewView *viewx = GetView();
  if(viewx)	 // make it wake up and smell the context change?
  {
    CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
    if(flushCache && cdoc && m_digital_sheet && m_instrument_sheet && m_syncRef_sheet ) 
    {
      updateResourceControls();
      CDigitalTable *digital_table = cdoc->GetDigitalTable();
	  digital_table->Rebuild(true);
      CInstrumentTable *instr_table = cdoc->GetInstrumentTable();
      instr_table->Rebuild(true);
      CSyncRefTable *sync_table = cdoc->GetSyncRefTable();
      sync_table->Rebuild(true);
      adjust_ResourcePageColumnWidths();
	  m_digital_sheet->Refresh(); //ForceRefresh ();  
      m_instrument_sheet->Refresh();
      m_syncRef_sheet->Refresh();
    }
  }
}


// update the visualization of the section spreadsheet
void CTestWindow::rebuildExec(bool redrawTable)
{
  ewView *viewx = GetView();
  if(viewx)	 // make it wake up and smell the context change?
  {
  	CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
  	if(cdoc && m_exec_sheet ) // is the semaphore avaliable? 
    {
      updateExecControls();
  	  CExecTable *exec_table = cdoc->GetExecTable();
  	  exec_table->Rebuild();
      if(redrawTable) m_exec_sheet->Refresh(); //ForceRefresh ();  
  	}
  }
}

void CTestWindow::refreshExec(bool flushCache)
{
  ewView *viewx = GetView();
  if(viewx)	 // make it wake up and smell the context change?
  {
	 CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
	 if(flushCache && cdoc && m_exec_sheet)
     {
       updateExecControls();
       CExecTable *exec_table = cdoc->GetExecTable();
	   exec_table->FlushCache();	
	   exec_table->Rebuild();
	   m_exec_sheet->Refresh(); //ForceRefresh ();  
     }
  }
}



wxString CTestWindow::getStateColorStr(EVCT_Status::State status)
{
  switch(status)
  {
    case EVCT_Status::READY_TO_EXECUTE:
    case EVCT_Status::GOOD:
      return wxString("LIGHT GREY");
    default:
      break;
  }
  return wxString("ORANGE");
}


void CTestWindow::UpdateState()
{

    ewView *viewx = GetView();
    if(viewx)	 // make it wake up and smell the context change?
    {
        CTestDocument *cdoc = (CTestDocument *)viewx->GetDocument();
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if(cdoc && m_exec_sheet && UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable? 
        {
            auto tobj = cdoc->GetCTest_no_sem();
            if (tobj)
            {
                EVCT_Status::State state = tobj->GetState();
                const char* state_str = EVO_CTest::GetStateString(state);
                wxString bg_color = getStateColorStr(state);
                getFlatNotebook()->SetUser2Text ( wxColor(bg_color), wxColor("BLACK"), state_str);
                Refresh();
            }
        }
    }
}


void CTestWindow::UpdatePages()
{
   rebuildSetup(true);
   rebuildResource(true);
   rebuildExec(true);
   UpdateState();
}

void CTestWindow::UpdateSetupPage()
{
    rebuildSetup(true);
}


void CTestWindow::UpdateResourcePage()
{
    rebuildResource(true);
}


void CTestWindow::UpdateExecPage()
{
    rebuildExec(true);
}

void CTestWindow::DoRefresh(int flushWhat) // get the sheet to redraw
{
  ewView *viewx = GetView();
  CTestDocument *tdoc = NULL;
  if(viewx && viewx->GetDocument())  // make it wake up and smell the context change?
  {
    tdoc = (CTestDocument *)viewx->GetDocument();
    tdoc->DisplayFreeze(); // designed to be semaphore free function
  }
  /// CCTEST TODO fill in CTestWindow::DoRefresh
  refreshSetup((flushWhat & CTestWindow::TE_REBUILD_SETUP_INFO)!= CTestWindow::TE_REBUILD_SETUP_INFO);
  refreshResource((flushWhat & CTestWindow::TE_REBUILD_RESOURCE_INFO) != CTestWindow::TE_REBUILD_RESOURCE_INFO);
  refreshExec((flushWhat & CTestWindow::TE_REBUILD_EXEC_INFO)!= CTestWindow::TE_REBUILD_EXEC_INFO);
  refreshPorts((flushWhat & CTestWindow::TE_REBUILD_PORT_INFO) != CTestWindow::TE_REBUILD_PORT_INFO);
  UpdateState();
}



/**
 * Tell the window's parent (should be the wxAuiNotebook)
 * that one of it's children grabbed to focus. In this way, the
 * wxAuiManager is told which tab to make active.
 * 
 * @param event
 */
void CTestWindow::OnChildFocus( wxChildFocusEvent& event)
{
  UnisonFrame * uniFrame = UnisonGetFrame();

  // We need to stop spamming. If our parent is already active, 
  // then there is no need to spam the auimanager. This will cut 
  // down on flickering when we click in the major id or global result
  // text fields.
  if(GetParent() != uniFrame->GetActivePane())
  {
    UnisonAuiChildFocusEvent(GetParent());
  }
  event.Skip(false);
}

void CTestWindow::OnCommand (wxCommandEvent &event )
{
  ewView *viewx = GetView();
  if(viewx == NULL || viewx->GetDocument() == NULL)
  {
    return;
  }
  CTestDocument *tdoc = (CTestDocument *)viewx->GetDocument();

  bool amCurrentView = tdoc == tdoc->GetDocumentManager()->GetCurrentDocument();
  if(!amCurrentView || !UnisonCanAccessSharedMemory())
  {
    // instruct event processing to keep processing. this isn't the correct
    // test editor or I can't get the shared memory
    event.Skip(!amCurrentView); 
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  switch(event.GetId())
  {    

#if 0 // I think this is wrong. This is the id for the lists' inserts etc.Also, this puts blanks in????
    case IDE_POPUP_TESTLIST_INSERTROW:
      {
        // this is not to be allowed when the test is executing. I didn't put the
        // check here b/c I'm doing it in the sheetAddBlockCommand::Do
        if( tdoc->GetCommandProcessor())
        {
          tdoc->GetCommandProcessor()->Submit( new sheetAddBlockCommand ( tdoc, 0 ) );
          tdoc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_STRUCT);
        }
      }
      break;
    case IDE_POPUP_TESTLIST_DELETEROW:
      {
        // this is not to be allowed when the test is executing. I didn't put the
        // check here b/c I'm doing it in the sheetDeleteBlockCommand::Do
        if( tdoc->GetCommandProcessor())
        {
          tdoc->GetCommandProcessor()->Submit( new sheetDeleteBlockCommand ( tdoc, 0 ) );
          tdoc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_STRUCT);
        }
      }
      break;
#endif
    // removed IDE_SPEC_CATEGORY_BUTTON: Concurrent Test can't set spec categories
    case IDE_BREAKPOINT_BUTTON:
      {  
        wxArrayString choices;
        wxArrayInt selected;
        wxString newBP = wxEmptyString;

        EVO_SharedFlowNode *sharedFlowNode = tdoc->GetTestGroup();
        UTL_BreakpointList bpList;

        if(UnisonCanAccessSharedMemory()  // 127942
           && sharedFlowNode && tryShmLock ) // is the semaphore avaliable? 
        {
          auto tobj = tdoc->GetCTest_no_sem();
          bpList = tobj->GetBreakpointList();
          parseBreakpointInfo(bpList, choices, selected );
        } // <---- so we release the semaphore while the dialog is up

        if(LtxEditBreakpointsDialog (this, choices, selected, newBP) == wxID_OK)
        {
          setBreakpointInfo(bpList, choices, selected);
          if(UnisonCanAccessSharedMemory()  // 127942
             && tryShmLock ) // is the semaphore avaliable? 
          {
            auto tobj = tdoc->GetCTest_no_sem();
            tobj->SetBreakpointList(bpList);

            if(!newBP.IsEmpty())
            {
              tobj->AddNewBreakpoint (newBP.c_str());
            }

            tdoc->UpdateBreakpointText(); // update the setting for breakpoint text field
          }
        }
      }
      break;
  case UNDO_MENU_ID :
    if (tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = tdoc->GetCTest_sem();
    if( tdoc && tdoc->GetCommandProcessor() && tobj )
      {
        tdoc->GetCommandProcessor()->Undo();
        tdoc->UpdateTest();
      }
  }
    break;

  case REDO_MENU_ID :
    if ( tryShmLock ) // is the semaphore avaliable?
  {
    auto tobj = tdoc->GetCTest_sem();
    if( tdoc && tdoc->GetCommandProcessor() && tobj )
      {
        tdoc->GetCommandProcessor()->Redo();
        tdoc->UpdateTest();
      }
  }
    break;

  }
}


//***********************************************************************************************************
//***********************************************************************************************************
//
//                                         CTestEditorView 
// 
//***********************************************************************************************************
//***********************************************************************************************************
IMPLEMENT_DYNAMIC_CLASS(CTestEditorView, BaseTestEditorView)

BEGIN_EVENT_TABLE( CTestEditorView, BaseTestEditorView)
// 145634 vsargsya 2013_11_07
EVT_MENU_RANGE(UNDO_MENU_ID, REDO_MENU_ID, CTestEditorView::OnCommand)
END_EVENT_TABLE ()

CTestEditorView::CTestEditorView()
: BaseTestEditorView()
{
  Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(CTestEditorView::OnCommand ) );
  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( CTestEditorView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( CTestEditorView::OnFind));
}

CTestEditorView::~CTestEditorView() 
{  
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool CTestEditorView::OnCreate( ewDocument *doc, signed int ) // flags)
{
  bool addpageselect = false;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame && frame->GetSettings())
    addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");

  wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
  if(editorfarm && doc )
  {
    m_panel = new CTestWindow(this, editorfarm, wxDefaultPosition, wxDefaultSize, 0 );  // m_parent
    if(m_panel)
    {
      SetWindow(m_panel);
      wxString title;
      doc->GetPrintableName(title);
      editorfarm->AddPage( m_panel, title, addpageselect ); 
      ChangeAuiBitmap(  EwIconObject );

      m_panel->Show();

/// /**
/// * On wxGTK there is an extra size event because of the way the
/// * notebook works, and so we have to workaround this
/// * by simply doing the split after it has been made visible:
/// */
/// 
      CTestWindow* win = (CTestWindow*)m_panel;
      win->FinalizeWindow();
      return(true); // success
    }
  }
  return(false); // didnt work
}

void CTestEditorView::OnChangeFilename()
{
  CTestDocument * tdoc = (CTestDocument*)GetDocument();
  if(tdoc)
  {
    ChangeAuiTitle ( tdoc->GetFilename() );
  }
}

void CTestEditorView::OnActivateView(bool activate, ewView *WXUNUSED(activeView), ewView *WXUNUSED(deactiveView))
{
  CTestDocument * tdoc = (CTestDocument*)GetDocument();
  if(tdoc && activate)
  {
    tdoc->DisplayFreeze();
  }
}

exIdHandles CTestEditorView::GetMenuHandles()
{
  exIdHandles viewMenuHandles;
  CTestDocument * tdoc = (CTestDocument*)GetDocument();

  bool amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();
  bool hasContext = false;
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory(); // 127942
  bool canExecGhost = UnisonCanExecGhost(); // must be READY
  bool compileInProcess = UnisonCompileInProcess();

  if(tdoc)
  {
    hasContext = tdoc->GetTestGroup() !=NULL; // MEM 2009-10-17 && tdoc->HasInputContext();
  }
  if(amCurrentView)
  {
    viewMenuHandles.Add(EXPAND_ALL_ID);
    viewMenuHandles.Add(COLLAPSE_ALL_ID);
    viewMenuHandles.Add(CLOSE_MENU_ID);
    viewMenuHandles.Add(wxID_PRINT_SETUP);
    viewMenuHandles.Add(wxID_PREVIEW);
    viewMenuHandles.Add(wxID_PRINT);
    viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);

    if(canAccessSharedMemory )
    {

      if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo())
      {
        viewMenuHandles.Add(UNDO_MENU_ID);
      }
      if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo())
      {
        viewMenuHandles.Add(REDO_MENU_ID);
      }

      viewMenuHandles.Add(CUT_MENU_ID);
      if(wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
      viewMenuHandles.Add(COMMENTS_MENU_ID);

      if(canExecGhost && !compileInProcess)
      {
        viewMenuHandles.Add(CLONE_MENU_ID);
        viewMenuHandles.Add(RENAME_MENU_ID);
        viewMenuHandles.Add(DELETE_MENU_ID);

        if(hasContext)
        {
          viewMenuHandles.Add(TEST_EXECUTE_ID);
        }
      }
    }
  }
  viewMenuHandles.Add(CLOSE_ALL_MENU_ID);

  return(viewMenuHandles);
}

exIdHandles CTestEditorView::GetToolbarHandles()
{
  exIdHandles viewToolbarHandles;
  CTestDocument * tdoc = (CTestDocument*)GetDocument();
  bool amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();

  // add the test execution menus as appropriate
  bool hasContext = false;

  if(tdoc)
  {
    hasContext = tdoc->GetTestGroup() != NULL; // MEM 2009-10-17  && tdoc->HasInputContext();
  }
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory(); // 127942 
  bool canExecGhost = UnisonCanExecGhost(); // must be READY
  bool compileInProcess = UnisonCompileInProcess();

  if(amCurrentView)
  {
    // add Find and Find Again
    //  viewMenuHandles.Add(FIND_MENU_ID);
    //  viewMenuHandles.Add(FINDAGAIN_MENU_ID);
    viewToolbarHandles.Add(wxID_PRINT);
    viewToolbarHandles.Add(COPY_PRIMARY_MENU_ID);
    if(canAccessSharedMemory)
    {
      viewToolbarHandles.Add(CUT_MENU_ID);
      if(wxTheClipboard->IsSupported( wxDF_TEXT ))viewToolbarHandles.Add(PASTE_MENU_ID);
      if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo())
      {
        viewToolbarHandles.Add(UNDO_MENU_ID);
      }
      if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo())
      {
        viewToolbarHandles.Add(REDO_MENU_ID);
      }
    }
  }

  if(hasContext && amCurrentView && canExecGhost && !compileInProcess)
  {
    viewToolbarHandles.Add(TEST_EXECUTE_ID);

    /// moved out to doc manager as this should always be avaialable
    //viewToolbarHandles.Add(TEST_RESET_ID);
  }
  ChangeAuiBitmap( EwIconObject );  ///< for aui gui changes

  // TODO: Add edit menu when we support the cut/copy/paste/undo etc.
  return(viewToolbarHandles);
}

int CTestEditorView::GetIcon()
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

  return MINI_CTEST;
}

int CTestEditorView::GetLockedIcon()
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

  return MINI_LOCKED_CTEST;
}

/** Override this function to render the view on the given device context. */
void CTestEditorView::OnDraw(wxDC *)
{
  // wxLogMessage( wxT("CTestWindow::OnDraw()") );
}




bool CTestEditorView::doWhat(int bits, int what)
{
  return(bits & what) == what;
}

/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened).
    hint is as yet unused but may in future contain application-specific
    information for making updating more efficient.
*/
void CTestEditorView::OnUpdate(ewView *, wxObject *hint)
{
  int do_what = CTestWindow::TE_DO_NOTHING;
  CTestDocument * tdoc = (CTestDocument*)GetDocument();

  if(GetEditor() && tdoc && tdoc->GetTestGroup() != NULL)
  {
    CTestWindow* twin = (CTestWindow*)GetEditor();

    // update menus and toolbar based upon our current settings if we are the active test
    if(twin && twin->isActiveTest())
    {
      UpdateToolbars();
      UpdateMenus();
    }
    ChangeAuiBitmap( EwIconObject );  ///< for aui gui changes

    /// HACK ALERT!!!!!
    /// This is a hack I had to put in. Basically, it avoids a hole in the source breakpoint flags
    /// when we are in the source editor and breakpoint changes are made. Some how, some one else
    /// gets the semaphore and we're deadlocked.

    /// TODO: due to the lack of reliable AtSourceBreakpoint, we'll ignore the message for the following hints
    std::intptr_t theHint = reinterpret_cast<std::intptr_t>(hint);
    if(theHint == exVIEW_REASON_BRK_ANY 
       || theHint == exVIEW_REASON_BRK_ADD 
       || theHint == exVIEW_REASON_BRK_DEL 
       || theHint == exVIEW_REASON_BRK_STATE
       || theHint == exVIEW_REASON_DEBUGGER_ANY)
    {
      return;
    }

    if(theHint == exVIEW_REASON_CONFIG_ANY)
    {
      IdeFrame * frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);

#if 0 /// CCTEST TODO What to do when the config changes in CTestEditorView::OnUpdate
      TestSheet * testSheet = (TestSheet*) twin->get_blocks_grid();
      if(testSheet && frame && frame->GetSettings())
      {
        IdeSettings *settings = frame->GetSettings();  

        testSheet->SetShowToolTips(frame->GetShowToolTips());
        testSheet->SetTipDelay(settings->GetLong(wxT("/Appearance/ToolTips/Delay")));
      }
#endif
    }
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(!UnisonCanAccessSharedMemory() || !tryShmLock)
    {
      tdoc->DisplayFreeze();
    }
    else
    {

	  if (!tdoc->ValidBaseSymbol())
	  {
		// pretty much nothing we can do here. We need OnIdle to come through and close this
		// down
		return;// 152294 2014-03-06
	  }

      if(theHint == exVIEW_REASON_GLOBAL_REFRESH)
      {
        tdoc->GlobalRefresh();
        return;
      }
// 145634 vsargsya 2013_11_07
	  if(theHint == exVIEW_REASON_SETUP_NEEDS_REFRESH)
	  {
		  do_what |= CTestWindow::TE_REBUILD_SETUP_INFO;
	  }

      // we need to decide what to do about the message. The hint tells us why we
      // we are called. However, we need to decide where to act upon it, whether
      // to do a complete flush and rebuild, or whether to flush just the stored values
      // and redraw.

#if 0 /// CCTEST TODO will need to refresh/rebuild the various pieces in CTestEditorView::OnUpdate
      // now work our way through the do_what bits
      if(doWhat(do_what, TestWindow::TE_REBUILD_BLOCK_INFO))
      {
        twin->rebuildBlocks(false);
      }
      if(doWhat(do_what, TestWindow::TE_REBUILD_PORT_INFO))
      {
        twin->rebuildPorts(false);
      }
#endif
      if (doWhat(do_what , CTestWindow::TE_REBUILD_SETUP_INFO))
          twin->rebuildSetup(false);
      if (doWhat(do_what, CTestWindow::TE_REBUILD_EXEC_INFO))
          twin->rebuildExec(false);
      if (doWhat(do_what, CTestWindow::TE_REBUILD_RESOURCE_INFO))
          twin->rebuildResource(false);
      twin->DoRefresh(do_what); // internally does a DisplayFreeze
    }
  }
}


void CTestEditorView::OnFind(wxFindDialogEvent& event)  // find event handlers 3-15-07 VG
{
  event.Skip();
  CTestWindow *testWindow = (CTestWindow *)GetWindow();
  if(testWindow == NULL)
  {
    return;
  }
  /// CCTEST CTestEditorView::OnFind needs to be filled in
}

/// callable to update the menus based upon the current state of the test editor
void CTestEditorView::UpdateMenus()
{
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  CTestDocument * tdoc = (CTestDocument*)GetDocument();

  if(mainFrame && mainFrame->GetDocManager() && tdoc)
  {
    ex_menubar_manager * menu_bar_manager = mainFrame->GetDocManager()->GetMenuManager();
    if(menu_bar_manager)
    {
      bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();

      // add the test execution menus as appropriate
      bool hasContext = tdoc->GetTestGroup() != NULL && tdoc->HasSubFlowParent(); // 143919 MEM 2012-08-08 

      exIdHandles viewMenuHandles;

      //viewMenuHandles.Add(TEST_PARAMCHECK_ID);
      //viewMenuHandles.Add(TEST_INITIALIZE_ID);
      viewMenuHandles.Add(TEST_EXECUTE_ID);

      /// TODO: What are these supposed to do and will they work?
      // viewToolbarHandles.Add(TEST_RESET_ID);

      /// TODO: have to create the dialog first then uncomment this
      // viewToolbarHandles.Add(TEST_VALIDATE_ID);
      // if we're not the current view, then we're not responsible for keeping these up to date      
      if(amCurrentView)
      {
        // if we've got a flow node and it's not at a source breakpoing 
        if(hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }

        viewMenuHandles.Empty();
        viewMenuHandles.Add(UNDO_MENU_ID);

        if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo()
           && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }

        viewMenuHandles.Empty();
        viewMenuHandles.Add(REDO_MENU_ID);

        if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo()
           && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }

        viewMenuHandles.Empty();
        viewMenuHandles.Add(COMMENTS_MENU_ID);
        if(!AtSourceBreakpoint())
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

void CTestEditorView::UpdateToolbars()
{
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  CTestDocument * tdoc = (CTestDocument*)GetDocument();

  if(mainFrame && mainFrame->GetDocManager() && tdoc)
  {
    ex_toolbar_manager * tool_bar_manager = mainFrame->GetDocManager()->GetToolbarManager();
    if(tool_bar_manager)
    {
      bool amCurrentView = tdoc == mainFrame->GetDocManager()->GetCurrentDocument();

      // add the test execution menus as appropriate
      bool hasContext = tdoc->GetTestGroup() != NULL; // MEM 2009-10-17 && tdoc->HasInputContext();

      exIdHandles viewToolbarHandles;
      viewToolbarHandles.Add(TEST_EXECUTE_ID);

      // if we're not the current view, then we're not responsible for keeping these up to date
      if(amCurrentView)
      {
        // if we've got a flow node and it's not source breakpoint 
        if(hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          tool_bar_manager->enable_on(viewToolbarHandles);
        }
        else
        {
          tool_bar_manager->enable_off(viewToolbarHandles);
        }

        viewToolbarHandles.Empty();
        viewToolbarHandles.Add(UNDO_MENU_ID);

        if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanUndo()
           && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
        {
          tool_bar_manager->enable_on(viewToolbarHandles);
        }
        else
        {
          tool_bar_manager->enable_off(viewToolbarHandles);
        }

        viewToolbarHandles.Empty();
        viewToolbarHandles.Add(REDO_MENU_ID);

        if(tdoc && tdoc->GetCommandProcessor() && tdoc->GetCommandProcessor()->CanRedo()
           && hasContext && UnisonCanExecGhost() && !UnisonCompileInProcess())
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

// edit event handlers
void CTestEditorView::OnCommand (wxCommandEvent &event )
{

  if( !UnisonCanAccessSharedMemory() )
  {
    return;
  }

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  // wxLogMessage( wxT("TestEditorView::OnCommand() id = %d"),  event.GetId() );
  CTestDocument * tdoc = (CTestDocument*)GetDocument();
  if(tdoc == NULL || m_panel == NULL){
    return;
  }

  bool amCurrentView = tdoc == GetDocumentManager()->GetCurrentDocument();
  EVO_SharedFlowNode *flow = tdoc->GetTestGroup();

  if(amCurrentView && flow)
  {
    if(event.GetId() >= TEST_PARAMCHECK_ID && event.GetId() <= TEST_EXECUTE_ID)
    {
      if(!UnisonCanExecGhost() || UnisonCompileInProcess())
      {
        // Although we're really not doing anything, 
        // instruct event processing that we have dealt with this event 
        // and to go away and never darken our doors again.
        event.Skip(false);
        return;
      }
      auto tobj = tdoc->GetCTest_sem();
      if(tobj == NULL)
      {
        wxLogMessage( wxT("No Test context is loaded.") );
      }
      else
      {
        switch(event.GetId())
        {
          case TEST_EXECUTE_ID:
            {
              bool success = tobj->DoExecute ();
              if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
              {
                wxLogMessage( wxT("CTestEditorView::OnCommand Execute %d result = %d"), 
                              event.GetId(), (int)success );
              }
              event.Skip(false);
            }
            break;
          case TEST_PARAMCHECK_ID:
            {
#if 0 /// CCTEST TODO CTestEditorView::OnCommand says class EVO_CTest has no member named DoParamCheck
              bool success = tobj->DoParamCheck(flow);
              if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
              {
                wxLogMessage( wxT("CTestEditorView::OnCommand param check %d result = %d"), 
                              event.GetId(), (int)success );
              }
#endif
              event.Skip(false);
            }
            break;
          case TEST_INITIALIZE_ID:
            {
#if 0 /// CCTEST TODO CTestEditorView::OnCommand says class EVO_CTest has no member named DoInitialize
              bool success = tobj->DoInitialize(flow);
              if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
              {
                wxLogMessage( wxT("CTestEditorView::OnCommand Initialize %d result = %d"), 
                              event.GetId(), (int)success );
              }
#endif
              event.Skip(false);
            }
            break;            
        }
      }
    }
    else if(event.GetId() == COMMENTS_MENU_ID)
    {
      if(!UnisonCanExecGhost() || UnisonCompileInProcess())
      {
        // Although we're really not doing anything, 
        // instruct event processing that we have dealt with this event 
        // and to go away and never darken our doors again.
        event.Skip(false);
        return;
      }
      auto tobj = tdoc->GetCTest_sem();
      ewObjectCommentDialog(GetEditor(), tobj->GetBasePointer());

      // instruct event processing that we have dealt with this event 
      // and to go away and never darken our doors again.
      event.Skip(false);
    }
    else if(event.GetId() == UNDO_MENU_ID && tryShmLock) // is the semaphore avaliable?
    {
        auto tobj = tdoc->GetCTest_sem();
        if( tdoc && tdoc->GetCommandProcessor() && tobj )
        {
          tdoc->GetCommandProcessor()->Undo();
          tdoc->UpdateTest();
        }
    }
    else if(event.GetId() == REDO_MENU_ID && tryShmLock) // is the semaphore avaliable?
      {
          auto tobj = tdoc->GetCTest_sem();
          if( tdoc && tdoc->GetCommandProcessor() && tobj )
          {
            tdoc->GetCommandProcessor()->Redo();
            tdoc->UpdateTest();
          }
      }
    else if(event.GetId() == wxID_PRINT || event.GetId() == wxID_PREVIEW || event.GetId() == wxID_PRINT_SETUP)
    {
      // print events get handled by the doc manager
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
    event.Skip();   // let the docmanager handle this event or keep fishing
  }
}

/// CCTEST TDOD CTestEditorView::OnCreatePrintout is mostly commented out.
wxPrintout *CTestEditorView::OnCreatePrintout()
{
    CTestWindow *window = (CTestWindow *)GetEditor();
    wxString testName = GetDocument()->GetFilename();
#if 0 /// CCTEST TODO need to fill in CTestEditorView::OnCreatePrintout
     TestEditorPrintout *rval = new TestEditorPrintout(window, wxGP_DEFAULT, testName, testName, testName);
#endif
wxPrintout * rval = NULL; /// CCTEST TODO CTestEditorView::OnCreatePrintout rval needs fixing too
//    wxLogMessage (wxT("TestEditorView::OnCreatePrintout"));
  return(rval);
}

////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////              CTestDocument           /////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
		used in a C++ implementation file to complete the declaration 
		of a class that has run-time type information, and whose 
		instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(CTestDocument, ewDocument)


CTestDocument::CTestDocument()
:BaseTestDocument ()
{
  IdeConfigAccess * access = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
  {
    access = frame->GetConfigAccess();
  }

// 145634 vsargsya 2013_11_07
  _setupArray.Add(new SetupListData ( this,  SETUP_ON_ENTRY));
  _setupArray.Add(new SetupListData ( this,  SETUP_ON_EXIT));

  m_portTable = new PortTable(this, new PortInterface(this, access), access );
  m_execTable = new CExecTable(this, access );
  m_digitalTable = new CDigitalTable(this, access );
  m_instrumentTable = new CInstrumentTable(this, access );
  m_syncRefTable = new CSyncRefTable(this, access);
  m_section_table = new CSectionTable(this, access );
  m_attribute_table = new CAttributeTable(this, access );

// 145634 vsargsya 2013_11_07
	m_setupTable = new CTestSetupSheetTable(this, access, _setupArray);
}

CTestDocument::~CTestDocument()
{
	// the sheet deletes this
	//   if (m_table)
	//     delete m_table;
	m_portTable = NULL;

}

bool CTestDocument::UsesGlobalResult()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock )
  {
    return(false);
  }
  auto tobj = GetCTest_no_sem();
  if(tobj)
    return(tobj->UsesGlobalResult());
  return(false);
}

void CTestDocument::UpdateTest()
{
  CTestEditorView * view = dynamic_cast<CTestEditorView*>(GetFirstView());
  if(view)
  {
    view->UpdateMenus();
    view->UpdateToolbars();
  }
}

void CTestDocument::ChangeGlobalResultExpr(const wxString& exprString)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || !tryShmLock )
  {
    return;
  }

  auto tobj = GetCTest_no_sem();
  if(tobj)
    tobj->ChangeGlobalResultExpr(exprString.c_str());
  return;
}

/**
 * Release any holds on previous flownodes (can this ever
 * happen in this architecture???), unregister if this is
 * different and we've previously registered, if the flownode
 * contains a test object, then save the flownode pointer,
 * register with it, NO LONGER EXECS SPECS!!!! That is done
 * in SetTest
 * 
 * NOTE: Nothing is done if we're at a source breakpoint
 * 
 * @param 
 */
void CTestDocument::doSetTestGroup(bool isReload)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( m_testGroup == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock )
  {
    // if we can't get the semaphore, then we can't get new data. 
    DisplayFreeze();
    return;
  }

  if(!isReload)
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

// 143919 MEM 2012-08-08 derived class's OnOpenDocument
/** At this point, all of the widgets have been created. This is
 *  the point at which the object is set into the document.
 */
bool CTestDocument::OnOpenDocument(const wxString& filename)
{
  bool success = true;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(!filename.IsEmpty() && tryShmLock)
  {
    EVO_SharedFlowNode * fn = (EVO_SharedFlowNode*) TR_FindSymbol(filename.c_str(), EV_CTESTGROUP);
    SetTestGroup(fn);
  }
  return(success);
}

// load,new,close? will call this to change the 
// test object context. -- caller gets the semaphore
int CTestDocument::initTest()
{
  m_test_group_name = wxEmptyString;

  auto ctest = GetCTest_no_sem();
  if(ctest == NULL)
  {
    return -1;
  }

  m_evtype = m_testGroup->GetType();
  ctest->IsBeingLoadedByTestTool();
  m_test_group_name = m_testGroup->GetDisplayName();
  updatePages();
  m_portTable->Rebuild( );

  DisplayFreeze();

// 145634 vsargsya 2013_11_07
  updateSetupPage();

  CTestEditorView * view = (CTestEditorView*)GetFirstView();
  if (view) {
      CTestWindow* twin = (CTestWindow*)view->GetWindow();
      if(twin) {
          if (m_section_table->GetNumberCols() > 2)
              twin->getFlatNotebook()->SetSelection(2);

          bool tooltips_enabled = true;
          signed int tooltip_delay = 1000; // in ms

          IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
          if(frame && frame->GetSettings())
          {
            tooltips_enabled = frame->GetShowToolTips(); // using the View->Tooltips menu that has been hooked up to the settings.
                                                         // GetSettings()->GetBool("/Appearance/ToolTips/Enable");
            tooltip_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
          }

          twin->SetToolTipEnable(tooltips_enabled, tooltip_delay);
      }
  }

  RegisterObjects();
  return(0);
}

// load,new,close? will call this to change the 
// test object context. -- caller gets the semaphore
int CTestDocument::reloadTest()
{
  m_test_group_name = wxEmptyString;

  auto ctest = GetCTest_no_sem();
  if(ctest == NULL)
  {
    return -1;
  }

  ctest->IsBeingLoadedByTestTool();
  m_test_group_name = m_testGroup->GetName();
  updatePages();
  m_portTable->Rebuild( );

  DisplayFreeze();

// 145634 vsargsya 2013_11_07
  updateSetupPage();

  RegisterObjects();

  CTestEditorView * view = (CTestEditorView*)GetFirstView();
  if (view) {
      CTestWindow* twin = (CTestWindow*)view->GetWindow();
      if(twin) {

          bool tooltips_enabled = true;
          signed int tooltip_delay = 1000; // in ms
        
          IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
          if(frame && frame->GetSettings())
          {
            tooltips_enabled = frame->GetShowToolTips(); // using the View->Tooltips menu that has been hooked up to the settings.
                                                         // GetSettings()->GetBool("/Appearance/ToolTips/Enable");
            tooltip_delay = frame->GetSettings()->GetLong("/Appearance/ToolTips/Delay");
          }
        
          twin->SetToolTipEnable(tooltips_enabled, tooltip_delay);
      }
  }

  return(0);
}

void CTestDocument::updateSetupPage()
{
    if (m_section_table && m_instrumentTable)
    {

        CTestEditorView * view = (CTestEditorView*)GetFirstView();
        if (view) {
            CTestWindow* twin = (CTestWindow*)view->GetWindow();
            if (twin) {
                twin->UpdateSetupPage();
            }
        }
    }
}

void CTestDocument::updateResourcePage()
{
    if (m_digitalTable && m_instrumentTable && m_syncRefTable)
    {
        CTestEditorView * view = (CTestEditorView*)GetFirstView();
        if (view) {
            CTestWindow* twin = (CTestWindow*)view->GetWindow();
            if (twin) {
                twin->UpdateResourcePage();
            }
        }
    }
}

void CTestDocument::updateExecPage()
{
    if ( m_execTable ) 
    {
        CTestEditorView * view = (CTestEditorView*)GetFirstView();
        if (view) {
            CTestWindow* twin = (CTestWindow*)view->GetWindow();
            if (twin) {
                twin->UpdateExecPage();
            }
        }
    }
}

// 142001 04-05-2012 MEM access the exec controls seperately
void CTestDocument::updateExecControls()
{
    if ( m_execTable ) 
    {
        CTestEditorView * view = (CTestEditorView*)GetFirstView();
        if (view) {
            CTestWindow* twin = (CTestWindow*)view->GetWindow();
            if (twin) {
                twin->updateExecControls();
            }
        }
    }
}


// will update the state of the test
void CTestDocument::updateState()
{
    CTestEditorView * view = (CTestEditorView*)GetFirstView();
    if (view) {
        CTestWindow* twin = (CTestWindow*)view->GetWindow();
        if (twin)
        {
            twin->UpdateState();
        }
    }
}

// will reload and refresh all setup, exec and resource pages along with state
void CTestDocument::updatePages()
{
    CTestEditorView * view = (CTestEditorView*)GetFirstView();
    if (view) {
         CTestWindow* twin = (CTestWindow*)view->GetWindow();
         if (twin)
         {
             twin->UpdatePages();
         }
     }
}


bool CTestDocument::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
							       int16 message3, int16 message4, int16 message5)
{
  BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;
  wxString localDocumentName = GetFilename().IsEmpty()? wxT("CTestDocument") : GetFilename().c_str();
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );

  ewDocManager * docManager = GetDocumentManager();
  if(docManager && docManager->GetEwdvDebug() & EWDV_DEBUG_07)
  {
    wxLogMessage(wxT("%s::OnClientMessage() message1 = %d %s message2 = %d message3 = %d message4 = %d message5 = %d"), 
                 localDocumentName.c_str(),
                 message1, EV_Name_ev_action(message1), message2, message3, message4, message5);
  }

  if( !UnisonCanAccessSharedMemory())
  {
    if(message1 == EV_TEST_PROG && message2 == EV_END_OF_TEST )
    {
   //   wxLogMessage(wxT("TIMING ISSUE !!!!!!!!!!!!!!!!!!!!!!!!!!!!"));
    }
    DisplayFreeze(); // do this to make sure that the icon follows the settings

    return(false);
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
  {
	switch(message1)
	{
	  case EV_RENAME:
            // at this point, we listen to the EV_RENAME as one of the test's dependents (setup objects)
            // may have been renamed. We only update the setup objects here. If we are renaming the test object 
            // and it has a flow node, we'd get this message too. However, we'd also get the EV_UTEST message which is
            // where we do the test object rename re-display (see the EV_UTEST comment below)
            {
// 145634 vsargsya 2013_11_07
				updateSetupPage();
            }
        break;

    case EV_SHARED_FLOWNODE:
      // the BaseSymbol sends out a EV_SHARED_FLOWNODE as the Notify message. treat as rename
        if(GetCTest_no_sem() == objPtr || GetTestGroup() == objPtr)
        {
          wxString title = objPtr->GetDisplayName();
            SetFilename(title, true);
          }

      break;
    case EV_GLOBAL_REFRESH:
    case EV_QUEUED_EVENTS:
        UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_STRUCT);
		break;
    case EV_INTERTOOL:
      if(GetCTest_no_sem() == objPtr)
      {
        switch( message2)
        {
          case EVO_CTest::AUTO_COMPUTE_EVENT:
          case EVO_CTest::DISPLAY_PERIOD_CHANGED:
          case EVO_CTest::RESOURCE_ROW_CHANGED:
            updateResourcePage();
          break;
        case EVO_CTest::TEST_CHANGED_EVENT:
          if (message3 == 0) // drop all
            updatePages();
          else  // update state only
            updateState();
          break;
          case EVO_CTest::ADD_SECTION_EVENT:
          case EVO_CTest::ADD_TEST_EVENT:
          case EVO_CTest::INSERT_SECTION_EVENT:
          case EVO_CTest::INSERT_TEST_EVENT:
          case EVO_CTest::REMOVE_SECTION_EVENT: 
          case EVO_CTest::REMOVE_TEST_EVENT: 
          case EVO_CTest::RENAME_SECTION_EVENT:
          case EVO_CTest::REPLACE_TEST_EVENT:
            updatePages();
          break;
          case EVO_CTest::RESYNC_TABLE_EVENT:
            updateExecPage();
            updateState();
            break;
          case EVO_CTest::MOVE_ROW_EVENT:
          case EVO_CTest::ENABLE_SECTION_EVENT:
          case EVO_CTest::AUTO_SORT_EVENT:
            updateExecPage();
          break;
          case EVO_CTest::SET_METRICS_EVENT:
          case EVO_CTest::SET_SERIAL_EVENT:
            updateExecControls();
          break;
// 145634 vsargsya 2013_11_07
          case EVO_Test::SETUP_OBJ_CHANGED:
            updateSetupPage();
          break;
        }
      }
	  break;
      case EV_DISPLAY_SITE_CHANGE : // multisite work
          UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
	    break;
	  case EV_TEST_PROG:
          switch( message2)
          {
            case EV_TP_NT_SHOW_STATE:
            case EV_TP_NT_BREAK:
            case EV_START_OF_TEST:
              UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_TEST_DATA);
              break;
            case EV_END_OF_TEST:
            case EV_TP_NT_ENDBATCH: // MEM 146032 04-15-2013
              if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
              {
                wxLogMessage(wxT("TestEditor::OnClientMessage received message2 = %s : %d" ),
                             DeciperNTProgMessage(message2).c_str(),message2);
              }

              UpdateAllViews(NULL, (wxObject*)ewVIEW_REASON_END_OF_TEST);
              break;
          }
      break;
      //Rename Window's Title SPR155341 31.10.2014 Lidia
    case EV_CTESTGROUP:
      if (GetTestGroup() == objPtr)
      {
        wxString title = objPtr->GetName();
        SetFilename(title, true);
      }
      break;
    }
  }
  return(true);
}

/// Get the allowed setup types from the test object.
void CTestDocument::GetAllowedSetupTypes(setup_object_type which, wxArrayString& allowedTypesArray)
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( !UnisonCanAccessSharedMemory() || GetTestGroup() == NULL || !tryShmLock )
  {
    return;
  }
  auto test = GetCTest_no_sem();
  evt_object_type objType = SetupListData::ConvertSetupType(which);

  if( test && objType != -1)
  {
    const ev_type * allowedTypes = test->GetSetupObjectTypes(objType);
    while(allowedTypes && *allowedTypes != EV_NOTHING)
    {
      wxString typeName = ewObjectTypeName(*allowedTypes);
      allowedTypesArray.Add(typeName); 

      allowedTypes++;
    }
  }
}


SetupListData *CTestDocument::GetSetupData(setup_object_type which)
{
  if(_setupArray.GetCount() == 2)
  {
    switch(which)
    {
      case SETUP_ON_ENTRY:
        return _setupArray[0];
      case SETUP_ON_EXIT:
         return _setupArray[1];
    }
  }
  return NULL;
}

/// CCTEST gets the test object type 
PrivacyWrapper<EVO_CTest> CTestDocument::GetCTest_sem() 
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    return GetCTest_no_sem();
  }
  return(NULL);
}

PrivacyWrapper<EVO_CTest> CTestDocument::GetCTest_no_sem() 
{
  if (m_testGroup && m_testGroup->IsCTestGroup())
  {
    return PrivacyWrapper<EVO_CTest>(static_cast<EVO_CTest *> (GetTest_no_sem()->GetBasePointer()));
  }
  return(NULL);
}



void CTestDocument::GlobalRefresh()
{
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  if( !UnisonCanAccessSharedMemory() || GetTestGroup() == NULL)
  {
    return;
  }
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
  {
   ewDocManager * docManager = GetDocumentManager();
   if(docManager && docManager->GetEwdvDebug() & EWDV_DEBUG_07)
   {
     wxLogMessage(wxT("%s::GlobalRefresh"), m_test_group_name.IsEmpty()? "unknown test" : m_test_group_name.c_str());
   }
    
    // we need to recover from the global refresh
    EVO_SharedFlowNode * newNode = (EVO_SharedFlowNode*)TR_FindSymbol(m_test_group_name.c_str());
    ewContext context(newNode, newNode?EV_FLOWNODE:EV_NOTHING );
      if(newNode == NULL) context.SetContext(NULL, ewContext::EW_CONTEXT_TYPE_NONE);
    SetContext(context);
  
    SetTestGroup(newNode);
  }
}


// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
		not be empty), and calls SaveObject. If SaveObject returns true, the
		document is set to unmodified; otherwise, an error message box is
		displayed.
*/
bool CTestDocument::OnSaveDocument( const wxString& ) // filename
{
	// doesnt need to implement save 
	return(true);
}


/** The default implementation calls OnSaveModified and
		DeleteContents, makes a default title for the document, 
		and notifies the views that the filename (in fact, the 
		title) has changed. 

		116488 needed to add new object naming...
		Hmmm this happens too late in the sequence.
*/
bool CTestDocument::OnNewDocument()
{
  //wxLogMessage( wxT("CTestDocument::OnNewDocument()") );

  if( !UnisonCanAccessSharedMemory() )
	{
    return(false);
	}

	// fix the tab, both the filename and (document)title are valid
	if(GetFirstView())
		((CTestEditorView*)GetFirstView())->ChangeAuiTitle ( GetFilename() );

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(tryShmLock) // is the semaphore avaliable?
  {
	EVO_CTest *xtest = (EVO_CTest *)new(BASE_SHMINFO) EVO_CTest( GetFilename().c_str() ); 

	// add some blocks ???
	if(xtest)
	{
#if 0 /// CCTEST TODO Does CTestDocument::OnNewDocument need to do something to make a new object useful?
		xtest->AppendBlock();   
#endif
	}
	// if it loaded, continue.
#if 0 /// CTEST TODO what does TestDocument::OnNewDocument do?
	// if it loaded, continue.
	SetTest( xtest );
#endif 
    return(true);
  }
  return(false);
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
void CTestDocument::DisplayFreeze()
{
  CTestEditorView * view = (CTestEditorView*)GetFirstView();
  view->UpdateMenus();
  view->UpdateToolbars();

  CTestWindow* twin = (CTestWindow*)view->GetWindow();
  if(twin)
  {
// 145634 vsargsya 2013_11_07
	  twin->updateDashboard(); 

    twin->widgetHasContext(IDE_BREAKPOINT_BUTTON);
// 145634 vsargsya 2013_11_07
    twin->widgetHasContext(IDE_ENABLE_ID_BUTTON);
    twin->widgetHasContext(IDE_MAJOR_ID_BUTTON);

    // update control options

    // DON'T DO THIS !!!!! update the visualization of the global result button
    // SPR mmarquez_UTL_127400 2009-12-05 do us both a favor and DON'T update this here.
    // int which = twin->getGlobalResultIconIndex(); // protected by UnisonCanAccessSharedMemory
    //twin->updateResultButton(which);

    twin->Refresh();// cause the sheets to redraw what they have. The virtual getattr functions will
                    // return default colors if appropriate.
  }
  view->ChangeAuiBitmap( EwIconObject );  ///< for aui gui changes
}


void CTestDocument::DebugDump()
{
  if( !UnisonCanAccessSharedMemory() )
	{
	  return;
	}
#if 0 ///CCTEST TODO CTestDocument::DebugDump is not coded
  SharedMemory::lock tryShmSem{SharedMemory::try_to_lock};
  if(tryShmSem ) // is the semaphore avaliable?
  {
	wxLogMessage( wxT("TestDocument::DebugDump()") );
	wxLogMessage( wxT("SetupListData m_masks = 0x%X"), (int)m_masks );
	wxLogMessage( wxT("SetupListData m_entry = 0x%X"), (int)m_entry );
	wxLogMessage( wxT("SetupListData m_exit = 0x%X"), (int)m_exit );
	wxLogMessage( wxT("TestSheetTable = 0x%X"), (int)m_table);
	if(m_table)
	{
		wxLogMessage( wxT("\t-EVO_CTest = 0x%X"), (int) m_table->GetTest() );
		wxLogMessage( wxT("\t-Rows = %d"), (int) m_table->GetNumberRows() );
		wxLogMessage( wxT("\t-Cols = %d"), (int) m_table->GetNumberCols() );
	}
	wxLogMessage( wxT("EVO_CTest = 0x%X"), (int)GetCTest_sem() ); 
	if(GetCTest_no_sem())
	{
		wxLogMessage( wxT("\t-Sections = %d"), (int) GetCTest_sem()->NumSections());
	}
	wxLogMessage( wxT("view = 0x%X"), (int)GetFirstView());
	if(GetFirstView())
	{
		wxLogMessage( wxT("\t-panel = 0x%X"), (int)((TestEditorView*)GetFirstView())->GetEditor() );
	}

	// add some CommandProcessor debugging help 140839
	wxLogMessage( wxT("CommandProcessor pointer = 0x%X"), (int)GetCommandProcessor() );
 	      
	// whats in the cp?
	ewCommand *cpcc = GetCommandProcessor()->GetCurrentCommand();
	if (cpcc) 
	  {
	    wxLogMessage( wxT("CommandProcessor current command = %X, %s"),
			  (int)cpcc, cpcc->GetName().c_str());
	  }

	// look at the list of commands
	const wxList& clist = GetCommandProcessor()->GetCommands();
	int ln=0, lmax = 0;
	lmax = clist.GetCount();
	for ( ln=0; ln<lmax; ln++ )
	  {
	    ewCommand *cx = (ewCommand *)clist.Item(ln)->GetData();
	    wxLogMessage( wxT("CommandProcessor  list[%d] %X, %s"),
			  ln, (int)cx, cx->GetName().c_str());	
	  }

  }
  #endif
}

//Rename m_test_group_name variable  SPR155341 31.10.2014 Lidia
void CTestDocument::RenameObject(BaseSymbol*bs)  
{
	if (bs->GetName() != NULL) {
	  if (!m_test_group_name.IsSameAs(bs->GetName()) && bs->GetType() == EV_CTESTGROUP) {
	    m_test_group_name=bs->GetName();
	  }
	}
}

//================================================================================================
// 145634 vsargsya 2013_11_07

BEGIN_EVENT_TABLE(CTestSetupSheet, BaseSetupSheet)
EVT_MENU_RANGE(IDE_POPUP_TESTLIST_FIRST, IDE_POPUP_TESTLIST_LAST, CTestSetupSheet::OnCommand)
EVT_MENU_RANGE( CUT_MENU_ID, PASTE_MENU_ID, CTestSetupSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN(wxID_ANY, CTestSetupSheet::OnCellRightDown)
EVT_SHEET_RANGE_SELECTED(wxID_ANY,CTestSetupSheet::RangeSelected)
EVT_SHEET_RANGE_SELECTING(wxID_ANY,CTestSetupSheet::RangeSelecting)
END_EVENT_TABLE()


IMPLEMENT_CLASS(CTestSetupSheet, BaseSetupSheet)
CTestSetupSheet::CTestSetupSheet(wxWindow *parent, wxWindowID id, const wxPoint& pos,
							   const wxSize& size, signed int style, const wxString& name)
   : BaseSetupSheet(parent, id, pos, size, style, name)
{
	m_context_coords = wxSheetCoords(wxDefaultCoord, wxDefaultCoord);
}

CTestSetupSheet::~CTestSetupSheet()
{
}
bool CTestSetupSheet::ClearSelection(bool send_event)
{
	return wxSheet::ClearSelection(send_event);
}

void CTestSetupSheet::RangeSelected(wxSheetRangeSelectEvent &evt)
{
//	cerr << "CTestSetupSheet::RangeSelected" << endl;
	evt.Skip(false);
}

void CTestSetupSheet::RangeSelecting(wxSheetRangeSelectEvent &evt)
{
//	cerr << "CTestSetupSheet::RangeSelecting" << endl;
	evt.Skip(false);
}

void CTestSetupSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
	//fprintf(stderr, "TestSheet::DoSheetDoubleClickEvent called\n");
	if (!HasMouseCursorMode(LTX_CURSOR_HAND))
	{
		event.Skip(true);
		return;
	}

	IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
	CTestSetupSheetTable *setupTable = (CTestSetupSheetTable *)GetTable();
	if (setupTable == NULL) 
		return;

	wxSheetSelection sel = GetEffectiveSelection();

	if(sel.GetCount() != 1)
	{
	   UnisonSetStatusText(wxString::Format ( "Non-contiguous block operations is not supported"));
	   return;
	}

	wxSheetBlock block = sel.GetBlock(0);

	if (block.GetWidth() != 1)
	{
		UnisonSetStatusText(wxString::Format ( "Multi-type operations is not supported"));
		return;
	}

	CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();
	CTestSetupSheetAdapter *adapter = (CTestSetupSheetAdapter*)setupTable->GetSetupSheetAdapter();

	int cache_row = 0, cache_col = 0;
	if (!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col)) return;

	// get the cell and see what's in it
	CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
	if (cell == NULL) 
		return;

	if (!UnisonCanAccessSharedMemory())
	{
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if (frame) frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
		wxLogMessage(wxT("Cannot access object while system is busy."));
		return;
	}
	BaseTestDocument *tdoc = setupTable->GetDocument();
	if (!tdoc) 
		return;

	UNO_TestGroup *tgroup = (UNO_TestGroup *)tdoc->GetTestGroup();

	if (cell->FetchCellCacheType() == WX_OBJECT_CELL)
	{
		const SetupListDataArray& setupArray  = setupTable->GetSetupData();
		SetupListData *setupListData = NULL;

		if (cache_row > 0 && cache_col <= CTEST_SETUP_EXIT_OBJECT)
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
				const BaseSymbol * baseSymbol = setupListData->GetObject(adapter->RowToObj(cache_row));

				if (baseSymbol)
				{
					if (tgroup && tgroup->GetType() == EV_TESTGROUP)
					{
						ewContext context(tgroup, EV_TESTGROUP); // 143787 MEM 2012-10-04 GeneratedFinder support
						ExamineObject(baseSymbol, &context); // examine a basesymbol
					} 
					else
						ExamineObject(baseSymbol, NULL); // examine a basesymbol
				}
				else
					FindSetupObj(tdoc, setupListData, block );
			}
		} 
	}

	// now, figure out what's in the cell to look at
	const BaseSymbol *what = NULL;
	const char *cell_value = cell->FetchCellString(ev_ShowValue);
	const char *cell_expr = cell->FetchCellString(ev_ShowExpr);
	ev_type what_type = EV_NOTHING;
}

void CTestSetupSheet::ShowContextMenu(wxWindow *eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
	wxSheetSelection sel = GetEffectiveSelection();

	if(sel.GetCount() != 1)
	{
	   UnisonSetStatusText(wxString::Format ( "Non-contiguous block operations is not supported"));
	   return;
	}

	wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block

	if (block.GetWidth() != 1)
	{
		UnisonSetStatusText(wxString::Format ( "Multi-type operations is not supported"));
		return;
	}

	bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
	bool canChangeSetup = CanChangeSetup();

	CTestSetupSheetTable *setupTable = (CTestSetupSheetTable *)GetTable();
	if (setupTable == NULL || eventWindow == NULL) return;

	BaseTestDocument *tdoc = setupTable->GetDocument();
	if (tdoc == NULL) return;

	UNO_TestGroup *tgroup = (UNO_TestGroup *)tdoc->GetTestGroup();
	if (tgroup == NULL) return;


	CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();
	CTestSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();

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
	if (cell == NULL) return;

	const char* cellStr = cell->FetchCellCmdStr();

	if (cache_row == 0) 
		return;

	// set up the sheet context prior to causing the menu event
	m_context_point = pos; // point where the context menu was popped.
	m_context_coords = coords; // coords where the context menu was popped.
	bool isSelecting = AdjustRightMouseSelection(m_context_coords);

	signed int item = -1;
	// for examine, make sure valid object is selected
	bool canExamine = false;
	bool canInsert = false;
	bool canDelete = false;
	bool canPaste = false;
	bool canMakeLocal = false;

	const SetupListDataArray& setupArray = setupTable->GetSetupData();
	int numObjs = 0;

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

	int index = adapter->ColToObj(cache_col);

	if (index != -1) 
	{
		numObjs = setupArray[index]->GetNumOfObjectRows();
		item = cache_row - 1;
	}

	switch (cache_col)
	{
	case CTEST_SETUP_ENTRY_OBJECT:
	case CTEST_SETUP_EXIT_OBJECT:
		if (cache_row - 1 <= numObjs)
		{
			bool canMoveUp = item > 0 && item < numObjs;
			bool canMoveDown = item < numObjs - 1;

			wxSheetSelection sel = GetEffectiveSelection(true);
			wxSheetSelectionIterator selIter(sel);
			wxSheetCoords cellCoord;
			while (selIter.GetNext(cellCoord) != wxSHEET_SELITER_GET_END )
			{
				if (cellCoord.m_col == cache_col)
				{
					if(cellCoord.m_row <= 1)
						canMoveUp = false;
					if (cellCoord.m_row >= numObjs )
						canMoveDown = false;
				}
			}

			menu.SetTitle(_T("Spec Mask Cell Operations"));
			menuItem = menu.Append(IDE_POPUP_TESTLIST_EXAMINE, _T("Examine..."));
			menu.Enable(menuItem->GetId(), block.GetHeight()==1  && item >= 0 && item < numObjs && canAccessSharedMemory);
			menuItem = menu.Append(IDE_POPUP_TESTLIST_FINDOBJECTS, _T("Find..."));
			menu.Enable(menuItem->GetId(), canAccessSharedMemory && canChangeSetup);

			menu.AppendSeparator();
			menuItem = menu.Append(IDE_POPUP_TESTLIST_MOVEUP, _T("Move Up"));
			menu.Enable(menuItem->GetId(), canMoveUp && canAccessSharedMemory && canChangeSetup);

			menuItem = menu.Append(IDE_POPUP_TESTLIST_MOVEDOWN, _T("Move Down"));
			menu.Enable(menuItem->GetId(), canMoveDown && canAccessSharedMemory && canChangeSetup);

			menu.AppendSeparator();
			menuItem = menu.Append(IDE_POPUP_TESTLIST_INSERTROW, _T("Insert Row(s)"));
			menu.Enable(menuItem->GetId(),  block.GetHeight()==1 && canAccessSharedMemory && canChangeSetup);

			menuItem = menu.Append(IDE_POPUP_TESTLIST_DELETEROW, _T("Delete Row(s)"));
			menu.Enable(menuItem->GetId(),   block.GetHeight()!=1 || (item >= 0 && item < numObjs && canAccessSharedMemory && canChangeSetup));
			menu.AppendSeparator();

			menuItem = menu.Append(IDE_POPUP_TESTLIST_CUT, _T("Cut"));
			menu.Enable(menuItem->GetId(),  block.GetHeight()!=1 || (item >= 0 && item < numObjs && canAccessSharedMemory && canChangeSetup));
			menuItem = menu.Append(IDE_POPUP_TESTLIST_COPY, _T("Copy"));
			menu.Enable(menuItem->GetId(),  block.GetHeight()!=1 || (item >= 0 && item < numObjs));
			menuItem = menu.Append(IDE_POPUP_TESTLIST_PASTE, _T("Paste"));
			menu.Enable(menuItem->GetId(),  canAccessSharedMemory && canChangeSetup && canPaste);
		}
		break;
	default:
		break;
	}
	eventWindow->PopupMenu(&menu, pos.x, pos.y);

	m_context_point = wxPoint(-1, -1); // point where the context menu was popped.
	m_context_coords = wxSheetCoords(-1, -1); // coords where the context menu was popped.
}


void CTestSetupSheet::OnCommand(wxCommandEvent& event)
{
// Undo /Redo menus will be enabled only for TestGroup which has flownode
// see TestEditorView::UpdateMenus()
// 	// add the test execution menus as appropriate
//	bool hasContext = tdoc->GetTestGroup() != NULL && tdoc->HasSubFlowParent(); // 143919 MEM 2012-08-08

	CTestSetupSheetTable *setupTable = (CTestSetupSheetTable *)GetTable();
	if (setupTable == NULL) 
		return;

	BaseTestDocument *tdoc = setupTable->GetDocument();
	if (tdoc == NULL) 
		return;

	wxString objname;
	// clear the status bar
	UnisonSetStatusText(wxT(""), USTATUS_LONG);

	CTestSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();

	const SetupListDataArray& setupArray  = setupTable->GetSetupData();

	wxSheetSelection sel = GetEffectiveSelection();

	if(sel.GetCount() != 1)
	{
	   UnisonSetStatusText(wxString::Format ( "Non-contiguous block operations is not supported"));
	   return;
	}

	wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block

	if (block.GetWidth() != 1)
	{
		UnisonSetStatusText(wxString::Format ( "Multi-type operations is not supported"));
		return;
	}

	if (m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
	{
		m_context_coords = GetGridCursorCell();
	}

	int row = m_context_coords.GetRow();
	int col = m_context_coords.GetCol();
	SetupListData *setupListData = NULL;
	int item = -1;

	if (row > 0 && col <= CTEST_SETUP_EXIT_OBJECT)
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
			if (setupListData)
			{
				if (setupListData && tdoc && tryShmLock)
				{
					BaseSymbol *obj = tdoc->GetTestGroup();
					if (obj && obj->GetType() == EV_TESTGROUP)
					{
						ewContext context(obj, EV_TESTGROUP); // 143787 MEM 2012-10-04 GeneratedFinder support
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
	case IDE_POPUP_TESTLIST_FINDOBJECTS :
		{
			FindSetupObj(tdoc, setupListData, block );
		}
		break;

	case IDE_POPUP_TESTLIST_MOVEUP:
	   if (item >= 0 && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
	   {
		   if( tdoc->GetCommandProcessor() )
			 tdoc->GetCommandProcessor()->Submit( 
				new SetupMoveCommand( tdoc, setupListData, setupListData->GetSectionType(), 
									  SetupMoveCommand::MOVE_UP, adapter->RowToObj(block.GetTop()), block.GetHeight() ) );

		   ((CTestDocument*)tdoc)->updateSetupPage();
		   return;
	   }
	   break;
	case IDE_POPUP_TESTLIST_MOVEDOWN:
		if (item >= 0 && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
		{
			if( tdoc->GetCommandProcessor() )
			  tdoc->GetCommandProcessor()->Submit( 
				 new SetupMoveCommand( tdoc, setupListData, setupListData->GetSectionType(), 
									   SetupMoveCommand::MOVE_DOWN, adapter->RowToObj(block.GetTop()), block.GetHeight() ) );

		   ((CTestDocument*)tdoc)->updateSetupPage();
		   return;
		}
		break;
	case IDE_POPUP_TESTLIST_INSERTROW :
		if (item >= 0 && UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
		{
			wxArrayString arrytypes;
			arrytypes = setupListData->GetAllowedTypes();
			wxString seed = setupListData->GetName(item);
			wxArrayString objectList;
			int num_obj = ewFindObjectName2(this, arrytypes, objectList, seed, UnisonCanExecGhost(), // must be READY
											true); // in ewObjectFinder.cpp
			if (objectList.GetCount() <= 0) 
				UnisonSetStatusText(wxT("No object was selected"), USTATUS_LONG);
			else if (tdoc->GetCommandProcessor()) 
				tdoc->GetCommandProcessor()->Submit(new SetupInsertCommand(tdoc, setupListData, setupListData->GetSectionType(), item, objectList));
		}
		break;
	case IDE_POPUP_TESTLIST_DELETEROW :
	   if (UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
	   {
		   DeleteCells();
		   ClearSelection();
	   }
	   break; 
   case IDE_POPUP_TESTLIST_CUT :
   case CUT_MENU_ID:
	   if (/*selRows.GetCount() && */UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
	   {
		   CutCells();
		   ClearSelection();
	   }
	   break;

    case IDE_POPUP_TESTLIST_COPY :
    case COPY_PRIMARY_MENU_ID :
		if (UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
		{
			CopyCells();
		}
	   break;
    case IDE_POPUP_TESTLIST_PASTE :
	case PASTE_MENU_ID:
		if (UnisonCanAccessSharedMemory() && CanChangeSetup() && tryShmLock)
		{
			PasteCells();
		}
	   break;
	default:
		event.Skip(); // let the docmanager handle this event
		break;
	}
	tdoc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_SETUP_NEEDS_REFRESH);
}


void CTestSetupSheet::DeleteCellsImpl(int col, int startRow, int delCount, bool bCut)
{
	CTestSetupSheetTable *setupTable = (CTestSetupSheetTable *)GetTable();
	if (setupTable == NULL) 
		return;

	BaseTestDocument *tdoc = setupTable->GetDocument();
	if (tdoc == NULL || !tdoc->GetCommandProcessor()) 
		return;

	tdoc->GetCommandProcessor()->Submit(new CTestSetupDelCommand(tdoc, col, startRow, delCount, bCut));
}

BaseSetupEnterCommand* CTestSetupSheet::CreateSetupEnterCommand(BaseTestDocument *doc, const wxSheetBlock& selection, const wxArrayString& objname)
{
	return new CTestSetupEnterCommand(doc, selection, objname);
}

//================================================================================================
// 145634 vsargsya 2013_11_07

int CTestSetupSheetAdapter::ObjToCol(setup_object_type type) 
{ 
	switch (type)
	{
	case EVT_ON_ENTRY:
		return CTEST_SETUP_ENTRY_OBJECT;
	case EVT_ON_EXIT:
		return CTEST_SETUP_EXIT_OBJECT;
	default:
		return CTEST_SETUP_COLUMN_MAX;
	}
	return CTEST_SETUP_COLUMN_MAX;
}

//================================================================================================
// 145634 vsargsya 2013_11_07

CTestSetupEnterCommand::CTestSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname)
   : BaseSetupEnterCommand(ddoc, selection, objname)
{
}

CTestSetupEnterCommand::CTestSetupEnterCommand(BaseTestDocument *ddoc, const wxSheetCoords& coords, const wxString& objname)
   : BaseSetupEnterCommand(ddoc, coords, objname)
{
}

CTestSetupEnterCommand::~CTestSetupEnterCommand()
{
}

bool CTestSetupEnterCommand::DoImpl(int cache_row, int cache_col, const wxString& newname, wxString& oldname, bool )
{
	CTestSetupSheetTable *setupTable =  (CTestSetupSheetTable*)m_doc->GetSetupTable();

	if (!setupTable) 
		return false;

	BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
	CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

	if(!adapter || !cacheTable) 
		return false;

	CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
	if (cell) 
		// added this way to reduce the number of times we get the ErrorTool
		oldname = cell->FetchCellCmdStr();

	// value hasn't changed, skip this one
	if (oldname.Cmp(newname) == 0) 
		return false;

	// and write new data
	cacheTable->ZapCell(cache_row, cache_col);

	const SetupListDataArray& setupArray  = m_doc->GetSetupTable()->GetSetupData();
	SetupListData *setupListData = NULL;

	if (cache_row > 0 && cache_col <= CTEST_SETUP_EXIT_OBJECT)
	{
		int index = adapter->ColToObj(cache_col);
		if (index != -1) 
			setupListData = setupArray[index];
	}

	int row = adapter->RowToObj(cache_row);
	if (setupListData)
	{
		if (newname.IsEmpty())
		{
			wxArrayInt deletedIndex;
			deletedIndex.Add(row);

			setupListData->DeleteObject(row, oldname);
		} 
		else
		{
			setupListData->EnterObject(row, newname, oldname);
		}
	} 
	return true;
}
//======================================================================================================
// 145634 vsargsya 2013_11_07

CTestSetupDelCommand::CTestSetupDelCommand(BaseTestDocument *ddoc, int col, int startRow, int delCount, bool bCut)
	: BaseSetupDelCommand(ddoc, col, startRow, delCount, bCut)
{
}

CTestSetupDelCommand::~CTestSetupDelCommand()
{
}

bool CTestSetupDelCommand::DoImpl(int cache_row, int cache_col, wxString& oldname, bool)
{
	CTestSetupSheetTable *setupTable =  (CTestSetupSheetTable*)m_doc->GetSetupTable();

	if (!setupTable) 
		return false;

	BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
	CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

	if(!adapter || !cacheTable) 
		return false;

	CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
	if (cell) 
		// added this way to reduce the number of times we get the ErrorTool
		oldname = cell->FetchCellCmdStr();

	// and write new data
	cacheTable->ZapCell(cache_row, cache_col);

	const SetupListDataArray& setupArray  = m_doc->GetSetupTable()->GetSetupData();
	SetupListData *setupListData = NULL;

	if (cache_row > 0 && cache_col <= CTEST_SETUP_EXIT_OBJECT)
	{
		int index = adapter->ColToObj(cache_col);
		if (index != -1) 
			setupListData = setupArray[index];
	}

	int row = adapter->RowToObj(cache_row);

	if (setupListData)
	{
		setupListData->DeleteObject(row, oldname);
	} 
	return true;
}

bool CTestSetupDelCommand::UnDoImpl(int cache_row, int cache_col, const wxString& oldname)
{
	CTestSetupSheetTable *setupTable =  (CTestSetupSheetTable*)m_doc->GetSetupTable();

	if (!setupTable) 
		return false;

	BaseSetupSheetAdapter *adapter = setupTable->GetSetupSheetAdapter();
	CacheTableWx *cacheTable = setupTable->GetCacheTablePtr();

	if(!adapter || !cacheTable) 
		return false;

	// and write new data
	cacheTable->ZapCell(cache_row, cache_col);

	const SetupListDataArray& setupArray  = m_doc->GetSetupTable()->GetSetupData();
	SetupListData *setupListData = NULL;

	if (cache_row > 0 && cache_col <= CTEST_SETUP_EXIT_OBJECT)
	{
		int index = adapter->ColToObj(cache_col);
		if (index != -1) 
			setupListData = setupArray[index];
	}

	int row = adapter->RowToObj(cache_row);

	if (setupListData)
	{
		setupListData->InsertObject ( row, oldname);
	} 
	return true;
}
//================================================================================================
// 145634 vsargsya 2013_11_07

CTestSetupSheetTable::CTestSetupSheetTable(BaseTestDocument *parent, LTXConfigAccess *access, SetupListDataArray& setupArray)
   : BaseSetupSheetTable(parent, access, setupArray)
{
	CTestSetupSheetAdapter *adapter = new CTestSetupSheetAdapter();
	adapter->SetSheetTable(this);
	SetSheetAdapter(adapter);

	SetUserColumnWidth( 0, 300 );
	SetUserColumnWidth( 1, 300 );
}

CTestSetupSheetTable::~CTestSetupSheetTable()
{
}

#define HEADER_ROW 1
#define EMPTY_ROW 1

int CTestSetupSheetTable::GetNumberRows()
{
	int maxRow = 0;
	for (int i = 0; i < CTEST_SETUP_COLUMN_MAX; i++)
	{
		int iObjs = 0;
		switch (i)
		{
		case CTEST_SETUP_ENTRY_OBJECT:
			iObjs = GetNumberOfObjs(SLD_ENTRY_OBJ) + HEADER_ROW + EMPTY_ROW; break;
		case CTEST_SETUP_EXIT_OBJECT:
			iObjs = GetNumberOfObjs(SLD_EXIT_OBJ) + HEADER_ROW + EMPTY_ROW; break;
		}
		if (iObjs > maxRow) maxRow = iObjs;
	}
	return maxRow;
}

int CTestSetupSheetTable::GetNumberCols()
{
	return CTEST_SETUP_COLUMN_MAX;
}

CacheCellWx* CTestSetupSheetTable::makeCacheCell(int grid_row, int grid_col, bool readOnlyRow)
{
	CacheCellWx *cell = NULL;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
	if (!UnisonCanAccessSharedMemory() || !tryShmLock)
		return NULL;

	int style_flags = 0;
	wxString display_string, cmd_string; // display string and expression string
	//bool top_bar = false;    // black bar along top of cell
	//bool read_only = false;  // read only cell
	const char **bitmap = NULL;    // pointer to icon data if used

	wxSheetCellBuilder builder(GetConfigAccess());
	builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER), true);
	builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL), true);

	builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(WX_STY_PLAIN));

	// Set the default settings for the cell. If we actually find something later,
	// we'll override these w/ appropriate values.
	builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
	builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));


	if (grid_col < CTEST_SETUP_COLUMN_MAX) // enty, exit
	{
		if (grid_row == 0) // headers
		{
			switch (grid_col)
			{
			case CTEST_SETUP_ENTRY_OBJECT:
				display_string = cmd_string = "Entry Objects"; 	break;
			case CTEST_SETUP_EXIT_OBJECT:
				display_string = cmd_string = "Exit Objects"; 	break;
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
		} 
		else // data
		{
			CTestSetupSheetAdapter *adapter = GetSetupSheetAdapter();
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
            if (bs)
              bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
            else
						  bitmap = LTXGetObjectBitmapData(obj_type);
					} 
					else 
						bitmap = sheet_object;
				}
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
		if (sheetTech == NULL) return (cell); /*we're done here*/

		wxSheetCellAttr *attr = sheetTech->FetchCellAttrPointer();
		if (attr == NULL || !attr->HasRenderer()) return (cell); /*we're done here*/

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

wxSheetCellAttr CTestSetupSheetTable::GetAttr(const wxSheetCoords& coords, wxSheetAttr_Type kind)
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
wxString CTestSetupSheetTable::GetString(const wxSheetCoords& coords)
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
				if (cell) buffer = cell->FetchCellCmdStr();
			}
		}
		return buffer;
	}
	return m_formula_string;
}

/// Sets the stored cmd string
void CTestSetupSheetTable::SetString(const wxSheetCoords& coords, const wxString& buffer)
{
	m_formula_string = buffer;
	SetEditMode(coords);
}

void CTestSetupSheetTable::ResetString()
{
	// cause us to reread the cached cell
	m_formula_string = wxEmptyString;
	SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

void CTestSetupSheetTable::SetValue(const wxSheetCoords& coords, const wxString& mystr)
{
	SheetAdapterWx *adapter = GetSheetAdapter();
	CacheTableWx *cacheTable = GetCacheTablePtr();

	if (!UnisonCanExecGhost())
	{
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if (frame) frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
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
		tdoc->GetCommandProcessor()->Submit(new CTestSetupEnterCommand(tdoc, coords, mystr));
	}
	ResetString();
	UnisonSheet *sheet = (UnisonSheet *)GetView();
	if (sheet) sheet->DoSelectionChanged(sheet->GetGridCursorCell()); // this will update the formula bar
}

// Set value for a block of cells, takes an array of strings
void CTestSetupSheetTable::SetValue(const wxSheetBlock& coords, const wxArrayString& mystr)
{
	if (!UnisonCanExecGhost())
	{
		IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
		if (frame) frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
		wxLogMessage(wxT("Cannot access object while system is busy."));
		return;
	}

	BaseTestDocument *tdoc = GetDocument();
	if (tdoc && tdoc->GetCommandProcessor())
	{
		tdoc->GetCommandProcessor()->Submit(new CTestSetupEnterCommand(tdoc, coords, mystr));
	}

	ResetString();
	UnisonSheet *sheet = (UnisonSheet *)GetView();
	if (sheet) sheet->DoSelectionChanged(sheet->GetGridCursorCell()); // this will update the formula bar
}

wxString CTestSetupSheetTable::GetValue(const wxSheetCoords& coords)
{
	SheetAdapterWx *adapter = GetSheetAdapter();
	CacheTableWx *cacheTable = GetCacheTablePtr();
	wxSheet *sheet = GetView();

	if (sheet->IsCellEditControlShown() || IsEditMode(coords)) return (GetString(coords));

	if (cacheTable && adapter && wxSheet::IsGridCell(coords))
	{
		int cache_row = 0, cache_col = 0;
		if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
		{
			CacheCellWx *cell = cacheTable->GetCell(cache_row, cache_col);
			if (cell)
			{
				ev_ExprDisplayMode  mode = getDisplayMode();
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

