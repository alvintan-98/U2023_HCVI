//
// Copyright (C) Trillium A Division of LTX 2008
//               ALL RIGHTS RESERVED
//
// Module: ltxControls.cpp
// Created: Mar 13, 2008
// Description:  Branding layer for the wxWidgets
//
#ifndef LTX_CONTROLS_HXX
#include <ltxControls.h>
#endif
#ifndef SHEET_WORKS_HXX
#endif
#ifndef UNISON_FRAMEWORK_H
#include <UnisonFramework.h>
#endif
#include <wx/colour.h>
#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/tokenzr.h>
#include <wx/textbuf.h>
#include <wx/textfile.h>
#include <wx/regex.h>//AA.
#include "FindHelper.h"//AA.
#include <guibuilder.h>
#include "ShmemMutex.h"

using namespace std;

const char *sash_xpm[]={
"25 4 3 1",
"# c #949294",
". c #dedfde",
"a c #ffffff",
"...#a...#a...#a...#a...#a",
"..#a...#a...#a...#a...#a.",
".#a...#a...#a...#a...#a..",
"#a...#a...#a...#a...#a..."};

//////////////////////////////////////////////////////////////////
//////////////       F O R M U L A  B A R       //////////////////
//////////////////////////////////////////////////////////////////
BEGIN_EVENT_TABLE ( FormulaBar, wxPanel )
EVT_MENU(   CUT_MENU_ID, FormulaBar::OnCut)
EVT_MENU(   COPY_PRIMARY_MENU_ID, FormulaBar::OnCopy)
EVT_MENU(   PASTE_MENU_ID, FormulaBar::OnPaste)
END_EVENT_TABLE ()

FormulaBar::FormulaBar(wxWindow* parent, wxWindowID id)
: wxPanel(parent, id), m_active_id(wxID_ANY), m_startValue(wxEmptyString)
{
  // create sizer
   wxBoxSizer *topsizer = new wxBoxSizer( wxHORIZONTAL); 

   // create test sheet
  m_formula = new wxTextCtrl(this, wxID_ANY, wxEmptyString,
               wxDefaultPosition,wxDefaultSize,wxTE_PROCESS_ENTER);

  topsizer->Add(m_formula, 1, wxEXPAND);
  SetSizerAndFit(topsizer);
  SetMinSize(wxDefaultSize); // recover from the Fit 2009-08-04 MEM

  // we have to put the event connection on the text ctl b/c
  // the sheet doesn't recognize the wxEVT_COMMAND_TEXT_ENTER
  m_formula->Connect(m_formula->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
						wxCommandEventHandler (FormulaBar::OnEnterFormula), NULL, this );

  m_formula->Connect(m_formula->GetId(), wxEVT_COMMAND_TEXT_UPDATED, 
						 wxCommandEventHandler (FormulaBar::OnUpdatedFormula), NULL, this );

  m_formula->Connect(m_formula->GetId(), wxEVT_KEY_DOWN, 
						  wxKeyEventHandler (FormulaBar::OnKeyDownFormula), NULL, this );

}


void FormulaBar::ChangeValue(const wxString& value, bool discardEdits)
{
  // make sure we don't send the text changed message
//  fprintf(stderr,"FormulaBar::ChangeValue(%s, %s)\n", 
  //             value.IsEmpty()?"blank": value.c_str(),
    //           discardEdits ?"discardEdits" : "don't discardEdits");

  m_formula->ChangeValue(value);
  if (discardEdits) 
  {
    m_formula->DiscardEdits();
    m_startValue = value;
  }
}
wxString FormulaBar::GetString()
{
  return m_formula->GetValue();
}
void FormulaBar::ClearString()
{
  ChangeValue(GetString(), true);
//  m_formula->ChangeValue(m_startValue);
//  m_formula->DiscardEdits();
}

// will update the buffer value to be that of the id
/// 3 cases:
/// active id is -1 meaning we haven't set this yet
/// active id equals id which means we need to just move to the next cell
/// active id is NOT the same as the new id (we're switching to a new sheet
void FormulaBar::SetActiveId(wxWindowID id)
{
  wxWindow *mainPanel = GetParent();

  if(m_active_id != wxID_ANY && id != m_active_id)
  {
    // final case is that we are switching to a different sheet
    // finish any current edits
    CompleteEntry(true);

    CancelEntry();
  }

  m_startValue = wxEmptyString;
  m_active_id = id; // probably should do some synchronizing to the id's contents

  // I'm writing this generically in case we want to attach a formula in so 
  // other manner. Just do the IsKindOf for what you are looking for.
  wxWindow * activeWindow = FindWindowById(GetActiveId(), mainPanel);
  if(activeWindow && activeWindow->IsKindOf(CLASSINFO(UnisonSheet)))
  {
    UnisonSheet * sheet = (UnisonSheet*)activeWindow;
 //   fprintf(stderr,"SetActiveId to %s\n", sheet->GetName().c_str());
    LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();
    if(table)
    {
      // get string should return the expression string for a unison sheet
      table->ResetString(); // turns off edit mode
      m_startValue = table->GetString(sheet->GetGridCursorCell());
    }
  }
  // discard any previous edits
  ChangeValue(m_startValue, true);
}

wxWindowID FormulaBar::GetActiveId()
{
  return m_active_id;
}

//////////////////////////////////////////////////////////////////
//////////////     U N I S O N  S H E E T       //////////////////
//////////////////////////////////////////////////////////////////
BEGIN_EVENT_TABLE (UnisonSheet, wxSheet)
EVT_CHILD_FOCUS( UnisonSheet::OnChildFocus)
EVT_SHEET_SELECTING_CELL(wxID_ANY, UnisonSheet::SelectionChanging )
EVT_SHEET_SELECTED_CELL(wxID_ANY, UnisonSheet::SelectionChanged )
EVT_SHEET_EDITOR_CREATED(wxID_ANY, UnisonSheet::OnEditorCreated )
EVT_SHEET_EDITOR_DISABLED(wxID_ANY, UnisonSheet::OnEditorStateChanged )
EVT_SHEET_COL_SIZED(wxID_ANY, UnisonSheet::OnSheetColSized)
EVT_SHEET_CELL_LEFT_DCLICK(wxID_ANY, UnisonSheet::OnDoubleClick)
END_EVENT_TABLE ()

IMPLEMENT_CLASS( UnisonSheet, wxSheet )

UnisonSheet::UnisonSheet(wxWindow *parent, wxWindowID id,const wxPoint& pos,
             const wxSize& size,signed int style,const wxString& name)
: wxSheet(parent, id, pos, size, style, name), m_formulaBar(NULL), m_view(NULL),
  seek_row(0),seek_col(0),seek_pos(UnisonSheet::SEARCH_CELL_END),seek_top(0),seek_bottom (INT_MAX),
  seek_left(0),seek_right(INT_MAX)

{
}

UnisonSheet::~UnisonSheet()
{
  // checks to see if the wxSheet owns the sheet table.
  if(!GetSheetRefData()->m_ownTable)
  {
  	wxSheetTable* table = GetTable();

    // SPR 126444 2009-08-31 shut down any active edit controls. Otherwise,
    // it sends message out to the rest of the world and makes us crash.
    if (IsCellEditControlShown())
        HideCellEditControl();
  
    if (GetEditControl().Ok())
    {
      GetSheetRefData()->m_cellEditor.DestroyControl();
      GetSheetRefData()->m_cellEditor.Destroy();
    }
    GetSheetRefData()->m_cellEditorCoords = wxNullSheetCoords;
  
  	if(table)
  	{
  	  delete table;
  	  SetTable(NULL, false);
  	}
  }
}

void UnisonSheet::OnChildFocus(wxChildFocusEvent& event)
{
  // call the virtual handler
  UnisonAuiChildFocusEvent(this);
  event.Skip(false);
}

void UnisonSheet::EnumStringToSelection(int match_enum_index, const wxString& usersChoice)
{
  LTXSheetCacheTable* ltxTable = (LTXSheetCacheTable*)GetTable();
  if(ltxTable == NULL){return;}

  SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if(adapter == NULL || cacheTable == NULL){return;}

  wxSheetSelection sel = GetEffectiveSelection();
  if(sel.GetCount() > 0 && match_enum_index >= 0)
  {
    // for each selection group
    for(int ii = 0; ii < sel.GetCount(); ii++)
    {
       wxSheetBlock block = sel.GetBlock(ii);
       for ( int row = block.GetTop(); row <= block.GetBottom(); row++ )
       {
         for ( int col = block.GetLeft(); col <= block.GetRight(); col++ )
         {
           int cache_row = -1, cache_col = -1;
           if(!adapter->SSCoordsToCacheCoords(row, col, cache_row, cache_col))
           {
             continue;
           }
           CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
           if(cell == NULL || cell->FetchCellCacheType() != WX_EXPR_CELL)
           {
             continue;
           }

           ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
           if(exprCell->FetchCellExprFund() == EXPR_ENUM && exprCell->FetchEnumIndex() == match_enum_index)
           {
             ltxTable->SetValue( wxSheetCoords(row, col), usersChoice);
           }
         }
       }
    }
  }
}


void UnisonSheet::ExprFundStringToSelection(ExprFundementalType fundType, const wxString& usersChoice,const wxArrayInt& inttypes)
{
  LTXSheetCacheTable* ltxTable = (LTXSheetCacheTable*)GetTable();
  if(ltxTable == NULL){return;}

  SheetAdapterWx * adapter = ltxTable->GetSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if(adapter == NULL || cacheTable == NULL){return;}

  wxSheetSelection sel = GetEffectiveSelection();
  // for each selection group
  for(int ii = -1; ii < sel.GetCount(); ii++)
  {
     wxSheetBlock block = sel.GetBlock(ii);

     for ( int row = block.GetTop(); row <= block.GetBottom(); row++ )
     {
       for ( int col = block.GetLeft(); col <= block.GetRight(); col++ )
       {
         int cache_row = -1, cache_col = -1;
         if(!adapter->SSCoordsToCacheCoords(row, col, cache_row, cache_col))
         {
           continue;
         }
         CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
         if(cell == NULL || cell->FetchCellCacheType() != WX_EXPR_CELL)
         {
           continue;
         }


         ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
		 int obtyp = (int)exprCell->FetchEvObjType();
		 int idx = inttypes.Index(obtyp);
		
         if(exprCell->FetchCellExprFund() == fundType && 
            ((fundType != EXPR_OBJECT_REF) || (obtyp == (int)EV_NOTHING) ||(!inttypes.IsEmpty() && inttypes.Index(obtyp) != wxNOT_FOUND)))
         {
           ltxTable->SetValue( wxSheetCoords(row, col), usersChoice);
         }
       }
     }
  }
}


void UnisonSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
//  fprintf(stderr, "UnisonSheet::DoSheetDoubleClickEvent\n");
}
void UnisonSheet::OnDoubleClick(wxSheetEvent& event)
{
  if(event.GetEventType() == wxEVT_SHEET_CELL_LEFT_DCLICK)
  {
	DoSheetDoubleClickEvent(event);
  }
}
void UnisonSheet::OnSheetColSized(wxSheetCellSizeEvent& event)
{
  if (event.GetEventType() == wxEVT_SHEET_COL_SIZED)
  {
//	fprintf(stderr,"TestSheet::OnSheetColSize wxEVT_SHEET_COL_SIZED"));
	// The user has made a change to the column width. We should record the new 
	// column size and perform any updates required
	DoSheetColSized(event.GetCol(), event.GetSize());
  }
}


void UnisonSheet::setActiveId(wxWindowID id)
{
  if(m_formulaBar){m_formulaBar->SetActiveId(id);}
}
wxWindowID UnisonSheet::getActiveId()
{
  if(m_formulaBar){return m_formulaBar->GetActiveId();}
  return wxID_ANY;
}


void UnisonSheet::OnEditorCreated(wxSheetEditorCreatedEvent& event)
{
  // some sheets have problems dealing with formula
  if(m_formulaBar == NULL){return;}

  if(event.GetEventType() == wxEVT_SHEET_EDITOR_CREATED)
  {
 //   fprintf(stderr,"%s::OnEditorCreated\n", GetName().c_str());
  	const wxSheetCellEditor cellEditor = GetEditControl();
  	if(cellEditor.Ok())
  	{
      if (m_formulaBar) 
      {
        m_formulaBar->SetActiveId(GetId());
      }

  	  wxWindow* editor = cellEditor.GetControl();
  	  if(editor && editor->IsKindOf(CLASSINFO(wxTextCtrl)))
  	  {
    		editor->Connect(editor->GetId(), wxEVT_COMMAND_TEXT_UPDATED, 
    					wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );

        wxTextCtrl * ted = (wxTextCtrl*)editor;
        LTXSheetCacheTable * table = (LTXSheetCacheTable*)GetTable();
        // gets the command string from the cell
        wxString value = table->GetString(event.GetCoords());

        // turns on edit mode and copies the value into the tmp buffer
        table->SetString(event.GetCoords(), value);
        // copies the command string into the cell editor's text control
        ted->ChangeValue(value);
        // this is the start of an edit, it is NOT modified yet
        ted->DiscardEdits();
  	  }
#if 0 // this is not fully functional
  	  else if(editor && editor->IsKindOf(CLASSINFO(LTXCellComboControl)))
      {
        LTXCellComboControl * cbox = (LTXCellComboControl*)editor;
        LTXSheetCacheTable * table = (LTXSheetCacheTable*)GetTable();

    		cbox->Connect(cbox->GetId(), wxEVT_COMMAND_COMBOBOX_SELECTED, 
    					wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );

        cbox->Connect(cbox->GetId(), wxEVT_COMMAND_TEXT_UPDATED, 
               wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );

        if(table && event.GetCoords().GetRow() > 0)
        {
          // all of this so that we can update the list of choices
          wxArrayString& choices = table->GetCellChoices(event.GetCoords());
          cbox->SetChoices(choices);
          cbox->Refresh();
        }
      }
#endif
      // 130330 02-16-2011 MEM hook up event handlers for our new
      // editor
  	  else if(editor && editor->IsKindOf(CLASSINFO(wxCheckBox)))
      {
        wxCheckBox * checkBox = (wxCheckBox*)editor;
        LTXSheetCacheTable * table = (LTXSheetCacheTable*)GetTable();

        // this is sent from GTK ONLY when the user clicks the button. Otherwise, 
        // wx blocks of the transmission from GTk to the wx event processing.
    		checkBox->Connect(checkBox->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, 
    					wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );

        // these are so that if the checkbox is active and we navigate, then we
        // drop out of being an active check box
        checkBox->Connect(checkBox->GetId(), wxEVT_KEY_DOWN,  
               wxKeyEventHandler (UnisonSheet::OnKeyDown), NULL, this );
        checkBox->Connect(checkBox->GetId(), wxEVT_KEY_UP,  
                wxKeyEventHandler (UnisonSheet::OnKeyUp), NULL, this );
        checkBox->Connect(checkBox->GetId(), wxEVT_CHAR,  
                wxKeyEventHandler (UnisonSheet::OnKeyCellUpdate), NULL, this );
      }
  	}
  }
}

// 130330 02-16-2011 This is the wxCheckbox added event handler to capture the 
// wxEVT_CHAR event and let the sheet's  handler handle it UNLESS it is a 
// space key in which case let the wxCheckbox handler handle it.
void UnisonSheet::OnKeyCellUpdate(wxKeyEvent& event)
{ 
  if ( event.GetEventType() == wxEVT_CHAR && event.GetKeyCode() != WXK_SPACE)
      OnChar(event);
  else 
    event.Skip(true); // let the control's OnChar event handler deal with it.
}

// the save hasn't occured yet. however, the editor is about to go 
// away. 
void UnisonSheet::OnEditorStateChanged(wxSheetEvent& event)
{
  if(m_formulaBar == NULL){return;}
  UnisonFrame *frame = UnisonGetFrame();
  if (frame != NULL)
	frame->CheckClipboardAndUpdateMenu();

  if(event.GetEventType() == wxEVT_SHEET_EDITOR_DISABLED)
  {
//    fprintf(stderr,"%s::OnEditorStateChanged\n", GetName().c_str());
  	const wxSheetCellEditor cellEditor = GetEditControl();
  	if(cellEditor.Ok())
  	{
      wxWindow* editor = cellEditor.GetControl();
  	  if(editor && editor->IsKindOf(CLASSINFO(wxTextCtrl)))
  	  {
    		editor->Disconnect(editor->GetId(), wxEVT_COMMAND_TEXT_UPDATED, 
    					   wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );
  	  }
#if 0 // this is not fully functional
  	  else if(editor && editor->IsKindOf(CLASSINFO(wxComboBox)))
      {
        editor->Disconnect(editor->GetId(), wxEVT_COMMAND_COMBOBOX_SELECTED, 
              wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );
  
        editor->ConnDisconnectect(editor->GetId(), wxEVT_COMMAND_TEXT_UPDATED, 
               wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );
      }
#endif 
      // 130330 02-16-2011 Remove what we added
  	  else if(editor && editor->IsKindOf(CLASSINFO(wxCheckBox)))
      {
    		editor->Disconnect(editor->GetId(), wxEVT_COMMAND_CHECKBOX_CLICKED, 
    					wxCommandEventHandler (UnisonSheet::OnCellUpdate), NULL, this );
        editor->Disconnect(editor->GetId(), wxEVT_KEY_DOWN,  
               wxKeyEventHandler (UnisonSheet::OnKeyDown), NULL, this );
        editor->Disconnect(editor->GetId(), wxEVT_KEY_UP,  
                wxKeyEventHandler (UnisonSheet::OnKeyUp), NULL, this );
        editor->Disconnect(editor->GetId(), wxEVT_CHAR,  
                wxKeyEventHandler (UnisonSheet::OnKeyCellUpdate), NULL, this );

      }

      // we need to discard the fact that the formula bas has edits
      // but make sure we don't send events. 
      m_formulaBar->ChangeValue( m_formulaBar->GetString(), true);
	  }
  }
}


/// So that the sheet knows that it has a formula bar and which one.
void UnisonSheet::SetFormulaBar(FormulaBar * formulaBar)
{
  m_formulaBar = formulaBar; 
}

void UnisonSheet::DoSheetColSized(int col, int new_size)
{
  LTXSheetCacheTable * table = (LTXSheetCacheTable*)GetTable();
  if(table)
  {
	// The user has made a change to the column width. I need to record the new 
	// column size.
	table->SetUserColumnWidth(col, new_size);
  }
}

/// editor is changing so we need to update the formula bar to match the cell contents
// when the editor is created, it first clears the text (which sends us on OnCellUpdate message)
// and then sends us the real data. So, the first time through, the editor is cleared. 
void UnisonSheet::OnCellUpdate(wxCommandEvent& event)
{
  if(m_formulaBar == NULL){event.Skip(); return;}// so that the sheet can do what it needs to
  
  wxString value = event.GetString();
  if(m_formulaBar->GetString() != value)
  {
    m_formulaBar->ChangeValue(value); // change value isn't supposed to send a message!
  }

  if(event.GetEventType() == wxEVT_COMMAND_CHECKBOX_CLICKED)
  {
    if (event.IsChecked() && m_formulaBar->GetString() != "on")
    {
      m_formulaBar->ChangeValue("on"); // change value isn't supposed to send a message!
      SetCellValue(GetEditControlCoords(), "on");// 143275
    }
    else if(!event.IsChecked() && m_formulaBar->GetString() != "off")
    {
      m_formulaBar->ChangeValue("off"); // change value isn't supposed to send a message!
      SetCellValue(GetEditControlCoords(), "off");// 143275
    }
  }
#if 0 // not fully funcational
  else if(event.GetEventType() == wxEVT_COMMAND_COMBOBOX_SELECTED)
  {
    // we need to enter the changes immediately
    // do it the manual way 
    if (IsCellEditControlCreated())
       DisableCellEditControl(true);
  }
#endif
}

void UnisonSheet::DoSelectionChanged(const wxSheetCoords& coords)
{
  LTXSheetCacheTable* table = (LTXSheetCacheTable*)GetTable();
  if(table == NULL || m_formulaBar == NULL){return;}

 // fprintf(stderr,"%s::DoSelectionChanged(%d, %d)\n",  GetName().c_str(), coords.GetRow(), coords.GetCol());
  // if the sheet is using the formula bar, then we have to tell it 
  // to go update itself based upon this new selection.
  if(m_formulaBar)
  {    
    m_formulaBar->SetActiveId(GetId());
  }

  MakeCellVisible(coords);
}

/// gets the new cell's value and saves to buffer and textctrl
void UnisonSheet::SelectionChanged(wxSheetEvent& event)
{
  UnisonSheet * eventSheet = (UnisonSheet*)event.GetEventObject();
  if(eventSheet && eventSheet->IsKindOf(CLASSINFO(wxSheet)))
  {
  	const wxSheetCoords& coords = eventSheet->GetGridCursorCell();
  	if(eventSheet->IsGridCell(coords) && eventSheet->IsCellShown(coords))
  	{
      eventSheet->DoSelectionChanged(coords);
  	}
    event.Skip(); // so that the sheet can change cursor and stuff
  }
}

// 130330 02-16-2011 MEM some controls cannot (or doesn't make sense to) 
// take partial inputs for each editor control that is like this, add it.
bool UnisonSheet::CanUpdateFromFormula()
{
  const wxSheetCellEditor cellEditor = GetEditControl();
  if (IsCellEditControlShown() && cellEditor.Ok() && cellEditor.GetControl()
     && (cellEditor.GetControl()->IsKindOf(CLASSINFO(wxCheckBox))
         || cellEditor.GetControl()->IsKindOf(CLASSINFO(wxComboBox))))
    return false;
  return  true;
}

/**
 * If a cell editor is open and the focus isn't in the cell and we're doing
 * some editing in, say the formula bar, then we need to keep the 2 in 
 * sync. I tried closing the cell editor in these situations, but it does
 * a SetFocus which causes some odd behavior.
 * 
 * Under normal circumstances, you shouldn't use this.
 * 
 * @param value  String to set into the editor.
 */
void UnisonSheet::UpdateCellEditor(wxString& value)
{
  if(m_formulaBar == NULL){ return;}

  // if they went from cell editting to the formula bar, then we need to 
  // resync the editor. Otherwise, the formula bar updates don't appear
  // in the cell in real time.
  const wxSheetCellEditor cellEditor = GetEditControl();
  if (IsCellEditControlShown() && cellEditor.Ok())
  {
    wxWindow * edWindow = cellEditor.GetControl();
    if (edWindow && edWindow->IsKindOf(CLASSINFO(wxTextCtrl)))
    {
      wxTextCtrl * textControl = (wxTextCtrl *)edWindow;
      textControl->ChangeValue(value);
    }
  }
}

void UnisonSheet::SetMouseCursorMode(int mode, wxWindow *win)
{
    wxCHECK_RET(win, wxT("Invalid window"));

    m_mouseCursorMode = mode;

    if (win == m_gridWin)
    {
        if (m_gridWin->m_mouseCursor == mode)
            return;

        m_gridWin->m_mouseCursor = mode;
    }
    else if (win == m_cornerLabelWin)
    {
        if (m_cornerLabelWin->m_mouseCursor == mode)
            return;

        m_cornerLabelWin->m_mouseCursor = mode;
	}
    else if (win == m_rowLabelWin)
    {
        if (m_rowLabelWin->m_mouseCursor == mode)
            return;

        m_rowLabelWin->m_mouseCursor = mode;
    }
    else if (win == m_colLabelWin)
    {
        if (m_colLabelWin->m_mouseCursor == mode)
            return;

        m_colLabelWin->m_mouseCursor = mode;
	}
    else if (win == this)
    {
        if (m_mouseCursor == mode)
            return;

        m_mouseCursor = mode;
	}

    switch ( mode )
    {
		case  LTX_CURSOR_HAND:
		{	
		  static wxCursor handCursor(wxCURSOR_HAND);
		  win->SetCursor( handCursor );
		}
	    break;
        case WXSHEET_CURSOR_RESIZE_ROW :
        case WXSHEET_CURSOR_SPLIT_HORIZONTAL :
        {
            win->SetCursor( GetSheetRefData()->m_rowResizeCursor );
            break;
        }
        case WXSHEET_CURSOR_RESIZE_COL :
        case WXSHEET_CURSOR_SPLIT_VERTICAL :
        {
            win->SetCursor( GetSheetRefData()->m_colResizeCursor );
            break;
        }
		case LTX_CURSOR_HOURGLASS:
		{
			win->SetCursor(*wxHOURGLASS_CURSOR);
			break;
		}

        default:
            win->SetCursor( *wxSTANDARD_CURSOR );
    }
}

wxSheetSelection UnisonSheet::GetEffectiveSelection(bool copy_cursor)
{
  wxSheetSelection sel;
  if (GetSelection())
    sel = *GetSelection();
  
  if (!GetSelectingBlock().IsEmpty())
    sel.SelectBlock(GetSelectingBlock());
  
  // regardless whether it has a selection, add the gridcursor cell to the selection.
  // if not already there
  if (copy_cursor && ContainsGridCell(GetGridCursorCell()))
  {
    if (!sel.Contains(GetGridCursorCell()))
        sel.SelectBlock(wxSheetBlock(GetGridCursorCell(), 1, 1));
  }
  sel.SetBoundingBlock(wxSheetBlock(0, 0, GetNumberRows(), GetNumberCols()));
  return sel;
}

bool UnisonSheet::DoCopyCurrentSelectionToClipboard(bool copy_cursor, const wxChar& colSep)
{
    if (DoCopyCurrentSelectionToInternalSelection(copy_cursor))
    return DoCopyInternalSelectionToClipboard(colSep);
    return false;
}
bool UnisonSheet::DoCopyInternalSelectionToClipboard(const wxChar& colSep)
{
    if (!wxTheClipboard->Open())
        return false;

    // save data to clipboard, we want the internal data back if possible
    wxDataObjectComposite *data = new wxDataObjectComposite;
  //  data->Add(new wxSheetDataObject(GetSheetRefData()->m_copiedData), true);
    data->Add(new LTXTextDataObject(DoCopyInternalSelectionToString(colSep)), false);
    wxTheClipboard->SetData( data );

    wxTheClipboard->Close();
    return true;
}

bool UnisonSheet::DoCopyCurrentSelectionToInternalSelection(bool copy_cursor)
{
    wxPairArrayIntPairArraySheetString &copiedData = GetSheetRefData()->m_copiedData.GetData();
    copiedData.Clear();

    wxSheetSelection sel = GetEffectiveSelection(copy_cursor);
    if(sel.GetCount() != 1)
    {
      return false;
    }

    wxSheetSelectionIterator selIter(sel);
    wxSheetCoords cell;
    while (selIter.GetNext(cell) != wxSHEET_SELITER_GET_END)
        copiedData.GetOrCreateValue(cell.m_row).Add(cell.m_col, GetCellValue(cell));

    return copiedData.GetCount() > 0;
}

wxString UnisonSheet::DoCopyInternalSelectionToString(const wxChar& colSep)
{
    wxPairArrayIntPairArraySheetString &copiedData = GetSheetRefData()->m_copiedData.GetData();
    wxString value;
    GetSheetRefData()->m_copiedData.RemoveEmpty();
    if (copiedData.GetCount() == 0)
        return value;

    int i, r, c;
    int row, col;
    int nrows = copiedData.GetCount();

    // find leftmost col
    int left_col = copiedData.ItemValue(0).ItemKey(0);
    for (r = 1; r < nrows; r++)
    {
        if (left_col > copiedData.ItemValue(r).ItemKey(0))
            left_col = copiedData.ItemValue(r).ItemKey(0);
    }

    int last_row=copiedData.ItemKey(0), last_col=left_col;
    for (r = 0; r < nrows; r++)
    {
        row = copiedData.ItemKey(r);
        int ncols = copiedData.ItemValue(r).GetCount();
        for (i = last_row; i < row; i++)
            value += wxT("\n");

        last_col = left_col;

        for (c = 0; c < ncols; c++)
        {
            col = copiedData.ItemValue(r).ItemKey(c);
            for (i = last_col; i < col; i++)
                value += colSep;

            value += copiedData.ItemValue(r).ItemValue(c);
            last_col = col;
        }
        last_row = row;
    }
    return value;
}
void UnisonSheet::CutCells()
{
  LTXSheetCacheTable* ltxTable = GetCacheTable();
  if ( ltxTable == NULL ){
    return;
  }
  if(CopyCells(true))
  {
    wxSheetSelection sel = GetEffectiveSelection();
    if(sel.GetCount() == 1)
    {
      wxSheetBlock block = sel.GetBlock(0); // if CopyCells was successful, then we've only got one block
      wxArrayString writeString;
      for ( int row = block.GetTop(); row <= block.GetBottom(); row++ )
        for ( int col = block.GetLeft(); col <= block.GetRight(); col++ )
          writeString.Add(_T(""));

      ltxTable->SetValue (block, writeString);
    }
  }
}

bool UnisonSheet::CopyCells(bool pre_cut)
{
  LTXSheetCacheTable* ltxTable = GetCacheTable();
  if ( ltxTable == NULL){return false;}
  bool copy_success = true;
  ltxTable->BeginCopy(); // make sure you don't return from here unless we EndCopy
  if (!DoCopyCurrentSelectionToClipboard())
  {
    copy_success = false;
    // if we failed to copy to the clipboard, try to tell them why
    wxSheetSelection sel = GetEffectiveSelection();

    if(sel.GetCount() != 1)
    {
      UnisonSetStatusText(wxString::Format ("Cannot %s non-rectangular selections", pre_cut ? wxT("cut") : wxT("copy")));
    }
    else 
       UnisonSetStatusText(wxString::Format ("Cannot %s the current selection", pre_cut ? wxT("cut") : wxT("copy")));
  }
  else
  {
	  // copy was successful. We have to make sure that the menu shows the Paste option
	  UnisonFrame *frame = UnisonGetFrame();
	  if (frame != NULL)
	  {
		  frame->CheckClipboardAndUpdateMenu ();
	  }
 
  }
  ltxTable->EndCopy();
  return copy_success;
}

void UnisonSheet::PasteCells(bool ignoreEmptyRows)
{
  LTXSheetCacheTable* ltxTable = GetCacheTable();
  if ( ltxTable == NULL ){
    return;
  }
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
        wxArrayString cellValues;
        wxString clipString = clipData.GetText();
        wxStringTokenizer clipRowTokenizer (clipString, _T("\n"), wxTOKEN_RET_EMPTY_ALL);
        while ( clipRowTokenizer.HasMoreTokens() )
        {
          nCols = 0;
          wxStringTokenizer clipCellTokenizer (clipRowTokenizer.GetNextToken(), _T("\t"), wxTOKEN_RET_EMPTY_ALL);
          while ( clipCellTokenizer.HasMoreTokens() )
          {
            cellValues.Add ( clipCellTokenizer.GetNextToken() );
            nCols++;
          }
          if (!ignoreEmptyRows)
            nRows++;
          else if (nCols > 0)
            nRows++;
        }
  
        wxSheetSelection sel = GetEffectiveSelection();
        wxSheetBlock block = sel.GetBlock(0);
        if(sel.GetCount() == 1 && nRows == block.GetHeight() && nCols == block.GetWidth())
        {
          SharedMemory::lock shmLock; // semaphore required to access cell data
          ltxTable->SetValue (block, cellValues);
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

wxSheetSelection UnisonSheet::GetRowSelection(int row, int endColumn)
{
    wxSheetSelection sel;
    if (GetSelection())
        sel = *GetSelection();
    if (!GetSelectingBlock().IsEmpty())
    {
        sel.SelectBlock(GetSelectingBlock());
    }
    else if (row > 0)// use the row
    {
        sel.SelectBlock(wxSheetBlock(row, 0, 1, endColumn));
    }
    // bound out header row, the add row, and the debug/tag columns
    // sel.SetBoundingBlock(wxSheetBlock(1, 0, (row - 1), endColumn));
    return sel;
}

bool UnisonSheet::CopyCellRows(int row)
{
    LTXSheetCacheTable* ltxTable = (LTXSheetCacheTable*)GetTable();
    if(ltxTable == nullptr)
        return false;

    CacheTableWx*  cacheTable = ltxTable->GetCacheTablePtr();
    if(cacheTable == nullptr)
        return false;

    std::set<int> rows = {};
    // Get up until nullptr cell to know how many columns there are
    int endColumn = 0;
    // col starts at 1 since group columns start at index 0 in the sheet
    for (int col = 1; col < GetNumberCols(); ++col)
    {
        CacheCellWx * cell = cacheTable->GetCell(row, col);
        if(cell == nullptr)
        {
            endColumn = col;
            break;
        }
    }

    SetCaptureWindow(NULL);
    // Loop through iterator to know what rows need to be copied
    // As well as highlight the rows
    wxSheetSelection sel = GetRowSelection(row, endColumn);
    wxSheetSelectionIterator selIter(sel);
    wxSheetCoords            cell;
    wxString                 strCells;
    while (selIter.GetNext(cell) != wxSHEET_SELITER_GET_END)
    {
        if (rows.count(cell.m_row) == 0)
        {
            rows.emplace(cell.m_row);
            SelectRow(cell.m_row, true, false);
            DeselectCols(endColumn, GetNumberCols());
        }
    }

    // After finding the selected rows and columns, do the copy portion next
    wxPairArrayIntPairArraySheetString& copiedData = GetSheetRefData()->m_copiedData.GetData();
    copiedData.Clear();
    ltxTable->BeginCopy(); // make sure you don't return from here unless we EndCopy
    for (auto const row : rows)
    {
        for (int col = 2; col < endColumn; ++col)
        {
            wxSheetCoords cell(row, col);
            copiedData.GetOrCreateValue(row).Add(col, GetCellValue(cell));
        }
    }
    DoCopyInternalSelectionToClipboard();
    ltxTable->EndCopy();
    return true;
}

// this string finder was ported from the LTX spreadsheet.
// it will work on most sheets, but it is virtual, so if you have
// special requirements, you will have the ability to handle them.
bool UnisonSheet::FindString ( const wxString& search_string, int dir, int csen, bool useValue ) 
{
  if ( search_string.IsEmpty() ) return false;
  int ival = false; 
  int row = 0, col = 0, pos = 0, slen = 0, clen = 0;
  int search_result = false;
  wxString cell_string = wxEmptyString;

  seek_top = 0; // set up default seek range to be the entire sheet.
  seek_bottom = GetNumberRows();
  seek_left=0;
  seek_right = GetNumberCols();
  
  slen = search_string.Length();
  if ( slen == 0 ) return false;
  
  while( NextSeekPosition ( row, col, pos, dir ) != 0 )
  { 
    cell_string = GetCellValue( wxSheetCoords(row,col) ); // get the cell string - ignore v/e mode for now...
    if( !cell_string.IsEmpty() ) // has one, continue
    {
      const char *cstring = cell_string.c_str();
      clen = cell_string.Length();
      if( !dir ) // go thataway >
      {
        if( cstring && clen >= slen && clen > 0 && pos < clen ) // we can compare it
        {
          if ( !csen ) search_result = strncasecmp(&cstring[pos], search_string.c_str(), slen );
          else search_result = strncmp( &cstring[pos], search_string.c_str(), slen ); // 3-21-95 VG

          if( search_result == 0 ) // fish on!
          {
            SetGridCursorCell ( wxSheetCoords(row, col) ); // move the entry cell to where the match is
            {
              // SelectText ( pos, pos+slen ); ** HEY!! this fires off the store cell text **
              seek_row=row;    // current locus
              seek_col=col;    // current locus
              seek_pos=pos;    // current locus
            }
            return(true); // we've matched therefor we be.
          }
        }
        else seek_pos = UnisonSheet::SEARCH_CELL_END; // did you signal?
      }
      else
      { // rev search, make 7 up yours.
        if( pos == UnisonSheet::SEARCH_CELL_END )  { 
          pos = clen; seek_pos = clen;
        }
        if( cstring && clen >= slen && clen > 0 && pos >= 0 ) // we can compare it
        {
          if ( !csen ) search_result = strncasecmp(&cstring[pos], search_string.c_str(), slen );
          else search_result = strncmp( &cstring[pos], search_string.c_str(), slen ); // 3-21-95 VG
          if( search_result == 0 ) // matched
          {
            SetGridCursorCell ( wxSheetCoords(row, col) ); // move the entry cell to where the match is
            {
              // SelectText ( pos, pos+slen);
              seek_row=row;    // current locus
              seek_col=col;    // current locus
              seek_pos=pos;    // current locus
            }

            // clean up before we return
            return(true); 
          }
        }
        else seek_pos = 0; // did you signal?
      }
    }
    else
    { // null or empty string, tag it and keep lookin
      if(!dir) seek_pos = UnisonSheet::SEARCH_CELL_END;
      else seek_pos = 0; // did you signal?
    }
    // clean up before we try again
    cell_string = wxEmptyString;
  }

  return(false); // it doesnt exist
}

bool UnisonSheet::FindStringR ( const wxString& search_string, int dir, bool csen,
					 bool wrap, bool whole_word, wxRegEx* pRe, int *found_start_pos, int *found_end_pos) 
{
  if ( search_string.IsEmpty() ) return false;
  int ival = false; 
  int row = 0, col = 0, pos = 0, slen = 0, clen = 0;
  int search_result = false;
  wxString cell_string = wxEmptyString;

  seek_top = 0; // set up default seek range to be the entire sheet.
  seek_bottom = GetNumberRows() - 1;
  seek_left=0;
  seek_right = GetNumberCols() - 1;
  
  slen = search_string.Length();
  if ( slen == 0 ) 
		return false;

  bool regex=pRe!=NULL;

  int row_start_from = seek_row, col_start_from = seek_col;
  while( NextSeekPositionWrp ( row, col, pos, dir, wrap ) != 0 )
  { 
    if(wrap && row_start_from == row && col_start_from == col)
    {
      return false;
    }

    cell_string = GetCellValue( wxSheetCoords(row,col) ); // get the cell string - ignore v/e mode for now...
    if( !cell_string.IsEmpty() ) // has one, continue
    {
      const char *cstring = cell_string.c_str();
      clen = cell_string.Length();//!cell_string.IsEmpty()=>clen > 0
      if( !dir ) // go thataway >
      {
        search_result = false;

        if (regex)
        {
          search_result = pRe->Matches( &cstring[pos]);
        }
        else
        {
          if ( clen - pos >= slen && pos < clen ) // we can compare it
          {
            search_result = FindHelper::StrCmp( whole_word, csen, cstring, pos, clen, search_string.c_str(), slen );
          }
        }

        if( search_result==true ) // fish on!
          {
            SetGridCursorCell ( wxSheetCoords(row, col) ); // move the entry cell to where the match is
            MakeCellVisible(wxSheetCoords(row, col));
            if(regex)
            {
              size_t start, len;
              pRe->GetMatch(&start, &len);
              if (found_start_pos) *found_start_pos = start;
              if (found_end_pos  ) *found_end_pos   = start+len;
            }else
            {
              if (found_start_pos) *found_start_pos = pos;
              if (found_end_pos  ) *found_end_pos   = pos+slen;
            }
            
            //SelectText ( pos, pos+slen ); ** HEY!! this fires off the store cell text **
            seek_row=row;    // current locus
            seek_col=col;    // current locus
            seek_pos=pos;    // current locus

            return(true); // we've matched therefor we be.
          }

        if (regex)
        {
          seek_pos = UnisonSheet::SEARCH_CELL_END; 
        }
        else
        if (! (clen - pos >= slen && pos < clen))
        {
          seek_pos = UnisonSheet::SEARCH_CELL_END; 
        }
      }
      else
      { // rev search, make 7 up yours.
        if( pos == UnisonSheet::SEARCH_CELL_END )  { 
          pos = clen; seek_pos = clen;
        }

        search_result = false;

        if (regex)
        {
          search_result = pRe->Matches( cstring );
        }
        else
        {
          if ( cstring && clen >= slen && pos >= 0 ) // we can compare it
          {
            search_result = FindHelper::StrCmp( whole_word, csen, cstring, pos, clen, search_string.c_str(), slen );
          }
        }

        if ( search_result == true ) // matched
        {
          SetGridCursorCell ( wxSheetCoords(row, col) ); // move the entry cell to where the match is
          MakeCellVisible(wxSheetCoords(row, col));
          {
            // SelectText ( pos, pos+slen);
            seek_row=row;    // current locus
            seek_col=col;    // current locus
            seek_pos=pos;    // current locus
          }

          if(regex)
          {
            size_t start, len;
            pRe->GetMatch(&start, &len);
            if (found_start_pos) *found_start_pos = start;
            if (found_end_pos  ) *found_end_pos   = start+len;
          }else
          {
            if (found_start_pos) *found_start_pos = pos;
            if (found_end_pos  ) *found_end_pos   = pos+slen;
          }
            // clean up before we return
            return(true); 
        }

        if (regex)
        {
          seek_pos = 0;
        }
        else
          if (! (clen >= slen &&  pos >= 0))
        {
          seek_pos = 0;
        }

      }
    }
    else
    { // null or empty string, tag it and keep lookin
      if(!dir) 
		    seek_pos = UnisonSheet::SEARCH_CELL_END;
      else 
				seek_pos = 0; // did you signal?
    }
    // clean up before we try again
    cell_string = wxEmptyString;
  }

  return(false); // it doesnt exist
}



#ifdef UNUSED_IDE_LIB_CODE
bool UnisonSheet::FindStringA ( const wxString& search_string, int dir, bool csen,
                bool wrap, bool whole_word, wxRegEx* pRe) 
{
  if ( search_string.IsEmpty() ) 
    return false;

  int ival = false; 
  int row = 0, col = 0;
  int search_result = false;
  wxString cell_string = wxEmptyString;

  seek_top = 0; // set up default seek range to be the entire sheet.
  seek_bottom = GetNumberRows() - 1;
  seek_left=0;
  seek_right = GetNumberCols() - 1;
  
  if ( search_string.Length() == 0 ) 
		return false;

  bool regex=(pRe!=NULL);

  int row_start_from = seek_row, col_start_from = seek_col;
  while( NextSeekPositionA ( dir, wrap ) != 0 )
  { 
    row = seek_row;
    col = seek_col;

    if(wrap && row_start_from == row && col_start_from == col)
    {
      return false;
    }

    cell_string = GetCellValue( wxSheetCoords(row,col) );
    if( !cell_string.IsEmpty() ) // has one, continue
    {
      search_result = FindHelper::StrMatch ( cell_string, search_string, whole_word, csen, pRe);

      if( search_result==true )
        {
          SetGridCursorCell ( wxSheetCoords(row, col) ); // move the entry cell to where the match is
          MakeCellVisible ( wxSheetCoords(row, col) );
          return(true); // we've matched therefor we be.
        }
    }
    
    // clean up before we try again
    cell_string = wxEmptyString;
  }

  return(false); // it doesnt exist
}
#endif // UNUSED_IDE_LIB_CODE


// find where we are, and where we should go next...
// eeek.
bool UnisonSheet::NextSeekPosition ( int& irow, int& icol, int& ipos, int dir ) 
{
  // the 'pos' value is a little triki, because we dont know how
  // long the string in the cell is here ( though we could look it
  // up I suppose, burn some more time ). When do we like overflow
  // into the next cell ? Assign it MAX_INT to seek_pos when were 
  // done scanning ++ and 0 when were scanning -- ?

  if( !dir ) // going downwards
  {
    if( seek_pos == UnisonSheet::SEARCH_CELL_END ) // go to the next cell
    {
      seek_pos = UnisonSheet::SEARCH_CELL_BEGIN; // next!
      seek_col++; // inc col count
      if( seek_col > seek_right ) // hit the right wall
      {
        seek_col = seek_left; // make it the left wall
        seek_row++; // and inc the row count
        if( seek_row > seek_bottom ) // weve reached bottom
        {
          irow = seek_row;
          icol = seek_col;
          ipos = seek_pos;
          return(false); // start to dig. were done
        }
      }
    }
    else
    {  // go to the next pos in the current cell.
      seek_pos++;
    }

    irow = seek_row;
    icol = seek_col;
    ipos = seek_pos;
    return(true); // we can keep on working.
  }
  else
  { // up, up and away.

    if( seek_pos == UnisonSheet::SEARCH_CELL_BEGIN ) // go to the next cell
    {
      seek_pos = UnisonSheet::SEARCH_CELL_END; // next!
      seek_col--; // inc col count
      if( seek_col < seek_left ) // hit the left wall
      {
        seek_col = seek_right; // make it the left wall
        seek_row--; // and inc the row count
        if( seek_row < seek_top ) // weve reached topside
        {
          irow = seek_row;
          icol = seek_col;
          ipos = seek_pos;
          return(false); // were done
        }
      }
    }
    else
    {  // go to the prev pos in the current cell. 
      seek_pos--; 
    }

    irow = seek_row;
    icol = seek_col;
    ipos = seek_pos;
    return(true); // keep on working.
  }
  // you never get here .. one of the if/elses will return
}

// find where we are, and where we should go next...
// eeek.
bool UnisonSheet::NextSeekPositionWrp ( int& irow, int& icol, int& ipos, int dir, bool wrap ) 
{
  // the 'pos' value is a little triki, because we dont know how
  // long the string in the cell is here ( though we could look it
  // up I suppose, burn some more time ). When do we like overflow
  // into the next cell ? Assign it MAX_INT to seek_pos when were 
  // done scanning ++ and 0 when were scanning -- ?

  if ( !dir ) { // going downwards
    if ( seek_pos == UnisonSheet::SEARCH_CELL_END ) { // go to the next cell
      seek_pos = UnisonSheet::SEARCH_CELL_BEGIN; // next!
      seek_col++; // inc col count
      if ( seek_col > seek_right ) { // hit the right wall
        seek_col = seek_left; // make it the left wall
        seek_row++; // and inc the row count
        if ( seek_row > seek_bottom ) { // weve reached bottom
          if (wrap) {
            seek_row=seek_top;
          }
          else {
            irow = seek_row;
            icol = seek_col;
            ipos = seek_pos;
            return(false); // start to dig. were done
          }
        }
      }
    }
    else {  // go to the next pos in the current cell.
      seek_pos++;
    }

    irow = seek_row;
    icol = seek_col;
    ipos = seek_pos;
    return(true); // we can keep on working.
  }
  else { // up, up and away.

    if ( seek_pos == UnisonSheet::SEARCH_CELL_BEGIN ) { // go to the next cell
      seek_pos = UnisonSheet::SEARCH_CELL_END; // next!
      seek_col--; // inc col count
      if ( seek_col < seek_left ) { // hit the left wall
        seek_col = seek_right; // make it the left wall
        seek_row--; // and inc the row count
        if ( seek_row < seek_top ) { // weve reached topside
          if (wrap) {
            seek_row=seek_bottom;
          }
          else {
            irow = seek_row;
            icol = seek_col;
            ipos = seek_pos;
            return(false); // were done
          }
        }
      }
    }
    else {  // go to the prev pos in the current cell. 
      seek_pos--; 
    }

    irow = seek_row;
    icol = seek_col;
    ipos = seek_pos;
    return(true); // keep on working.
  }
  // you never get here .. one of the if/elses will return
}

#ifdef UNUSED_IDE_LIB_CODE
bool UnisonSheet::NextSeekPositionA ( int dir, bool wrap ) 
{
  if( !dir ) // going downwards
  {
      seek_col++; // inc col count
      if( seek_col > seek_right ) // hit the right wall
      {
        seek_col = seek_left; // make it the left wall
        seek_row++; // and inc the row count
        if( seek_row > seek_bottom ) // weve reached bottom
        {
          if(wrap)
            seek_row=seek_top;
          else
            return(false); // start to dig. were done
        }
      }
    return(true); // we can keep on working.
  }
  else
  { // up, up and away.      
      seek_col--; // inc col count
    if ( seek_col < seek_left ) // hit the left wall
    {
      seek_col = seek_right; // make it the left wall
      seek_row--; // and inc the row count
      if ( seek_row < seek_top ) // weve reached topside
      {
        if (wrap)
          seek_row=seek_bottom;
        else
          return(false); // were done
      }
    }
    return(true); // keep on working.
  }
  // you never get here .. one of the if/elses will return
}
#endif // UNUSED_IDE_LIB_CODE

LTXSheetCacheTable* UnisonSheet::GetCacheTable()
{
  wxSheetTable * sheetTable = GetTable();
  if(sheetTable && sheetTable->IsKindOf(CLASSINFO(LTXSheetCacheTable)))
  {
    return (LTXSheetCacheTable*)sheetTable;
  }
  return NULL;
}

// if there is a selection, then the coords must be part of the selection.
// if the coords are not part of the current selection, the seleciton is
// cleared and the gridcursor is set to the coords. If there is no selection,
// the gridcursorcell is set to the coords.
// lastly, the selection is compared to the coords. If we are only selecting
// the one cell then we don't say it is a seleciton.
bool UnisonSheet::AdjustRightMouseSelection(const wxSheetCoords& coords)
{
  bool isSelecting = false;

  wxSheetSelection * sel = GetSelection();
  if(sel && sel->HasSelection())
  {
    isSelecting = true;
  }

  // Note that if we ARE selecting and the gridcursor cell isn't selected
  // and the coords are NOT the same as the gridcursorcell, then that 
  // doesn't change. The command is responsible for determining what to
  // do in this case.

  // always move the grid cursor cell to the mouse selection
  if(!isSelecting && GetGridCursorCell() != coords)
     SetGridCursorCell( coords );

  // if there is a current selection and where mouse was clicked is not in
  // the selection, then clear the selection
  if(isSelecting && !IsCellSelected(coords))
  {
    ClearSelection();
    SetGridCursorCell( coords );
    isSelecting = false;
  }

  // lastly, if we are only selecting the gridcursor, for our purposes here,
  // we say it is NOT being selected
  if(isSelecting && sel->GetBoundingBlock() == wxSheetBlock(GetGridCursorCell(), 1,1))
  {
    isSelecting = false;
  }
  return isSelecting;
}

// 130330 02-16-2011 MEM  event so we know where the mouse clicked coordinates so 
// we know which cell force = true if we want to create the editor regardless where 
// the mouse clicked force = false if we make sure the mouse clicked where the editor 
// would have been returns true if this is a specially handled cell. In which case, 
// we've called the editor if needed or we've just done some drawing. 
// otherwise, returns false so let the normal code handle it.
bool UnisonSheet::specialHandling(wxMouseEvent& event, const wxSheetCoords& coords, bool force)
{
  bool bhandled = false;
  // to keep the editor behavior more consistent with the LTX spreadsheet widget,
  // we do a little fiddling with the set-up here.
  LTXSheetCacheTable* table = (LTXSheetCacheTable*)GetTable();
  if(table)
  {
    wxSheetCellAttr attr = table->GetAttr(coords,wxSHEET_AttrAny);
    if(attr != wxNullSheetCellAttr && attr.HasRenderer())
    {
      wxSheetCellRenderer ren = attr.GetRenderer(this, coords);
      wxSheetCellRendererRefData* renRef = (wxSheetCellRendererRefData *)ren.GetRefData();

      // the first click once and active editor we have is the toggle (wxChoice) See if
      // that is the renderer that we have.
      if(renRef && renRef->IsKindOf(CLASSINFO(LtxSheetBoolRendererRefData)))
      {
        bhandled = true; // for our purposes, this was handled.
        LtxSheetBoolRendererRefData* renderer = (LtxSheetBoolRendererRefData *)renRef;

        // if it's up to the mouse click to determine if the editor is created,
        // check it here
        if(!force)
        {
          wxRect cellRect = CellToRect(coords); //logical rectangle

          // if the renderer's rect doesn't contain the mouse click, then get out
          if(!renderer->HitTest(attr,cellRect, event.m_x, event.m_y))
            return bhandled; // we handle anything that is a LtxSheetBoolRendererRefData
        }

        /// I'm trying to get to what is the hotspot and if mouse clicked then
        // activate cell's editor
        if(!IsCellEditControlCreated() )
        {
          // Enable the editor
          EnableCellEditControl(GetGridCursorCell());
          if( IsCellEditControlCreated() )
          {
            wxWindow * controlWindow = GetSheetRefData()->m_cellEditor.GetControl();
            if(controlWindow && controlWindow->IsKindOf(CLASSINFO(wxCheckBox)))
            {
              wxCheckBox * checkbox = (wxCheckBox*)controlWindow;
              wxRect rect = controlWindow->GetRect();

              // was the click with in the toggle button or some where else in the cell?
              if(rect.Contains(event.m_x, event.m_y))
              {

                bool value = checkbox->IsChecked();
                wxString strValue =  value  ? wxT("on") : wxT("off");

                if (SendEvent(wxEVT_SHEET_CELL_VALUE_CHANGING, coords, NULL, strValue, value ? 1 : 0) != wxSheet::EVT_VETOED)
                {
                  wxSheetTable *table = GetTable();
                  if (table && table->CanSetValueAs(coords, wxSHEET_VALUE_BOOL))
                      table->SetValueAsBool(coords, value);
                  else
                    table->SetValue( coords, strValue );

                  // send the click event into the editor
                  GetSheetRefData()->m_cellEditor.StartingClick(event);
                }
              }
            }
          }
        }
      }
    } // end LtxSheetBoolRendererRefData
  }
  return bhandled;
}

// 130330 02-16-2011 MEM this exceptions the wxSheet handling of not drawing the cursor 
// highlight if we have an active editor. 
bool UnisonSheet::ControlNeedsHighlight()
{
  if(IsCellEditControlShown())
  {
    wxWindow * win = GetEditControl().GetControl();
    // add the ones you want this behavior for
    if(win && win->IsKindOf(CLASSINFO(wxCheckBox)))
    {
      return true;
    }
  }
  return false;
}
// 130330 02-16-2011 MEM this is so that the painting will acknowledge we want 
// the cursor cell highlight around some of our editors.
void UnisonSheet::DrawCursorHighlight(wxDC& dc, const wxSheetSelection& blockSel)
{
    // Make sure that the cursor is valid (just in case)
    if ( !ContainsGridCell(GetGridCursorCell()) && GetNumberRows() && GetNumberCols() )
        GetSheetRefData()->m_cursorCoords.Set(0, 0);

    // don't show highlight when the edit control is shown
    if (!blockSel.Contains(GetGridCursorCell()) || (IsCellEditControlShown() && !ControlNeedsHighlight()))
        return;

    DrawCursorCellHighlight(dc, GetAttr(GetGridCursorCell()));
}

void UnisonSheet::ProcessGridCellMouseEvent( wxMouseEvent& event )
{
    int x, y;
    m_mousePos = event.GetPosition();
    CalcUnscrolledPosition( m_mousePos.x, m_mousePos.y, &x, &y );
    wxSheetCoords coords(XYToGridCell( x, y ));

    //wxPrintf("Mouse %d %d, %d %d\n", x, y, m_mousePos.x, m_mousePos.y);

    // VZ: if we do this, the mode is reset to WXSHEET_CURSOR_SELECT_CELL
    //     immediately after it becomes WXSHEET_CURSOR_RESIZE_ROW/COL under wxGTK
	
//////////////////////////////////////////////////////////////////////////////////
/////////////////      E N T E R I N G   A N D   L E A V I N G  //////////////////
//////////////////////////////////////////////////////////////////////////////////
    if ( event.Entering() || event.Leaving() )
    {
      if(event.Leaving())
      {
        UpdateToolTipHandler(event, true );

      }
	    if ( !HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
		  SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
        //m_gridWin->SetCursor( *wxSTANDARD_CURSOR );

// 		int x, y;
// 		int row_num = coords.GetRow();
// 		int mode = GetMouseCursorMode();
// // 		static LimitSheetTable* ltxTable = (LimitSheetTable*)GetTable();
// 		if(ltxTable != NULL )
// 		{
// 			if (ltxTable->HasA(coords,LimitSheetTable::HYPERLINK))
// 			{
// 				SetMouseCursorMode (LTX_CURSOR_HAND,m_gridWin);// reset all modes
// 				return;
// 			}
// 			else
// 				SetMouseCursorMode (0,m_gridWin);// reset all modes
//
// 		}
//         return;
    }
//////////////////////////////////////////////////////////////////////////////////
///////////////////////////////// D R A G G I N G ////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
    if ( event.Dragging() && event.LeftIsDown() )
    {
        //wxLogDebug("pos(%d, %d) coords(%d, %d)", pos.x, pos.y, coords.GetRow(), coords.GetCol());

        // Don't start doing anything until the mouse has been dragged at
        // least 3 pixels in any direction...
        if (!m_isDragging)
        {
            SetCaptureWindow(m_gridWin);

            if (m_startDragPos == wxDefaultPosition)
            {
                m_startDragPos = m_mousePos;
                return;
            }
            if ((abs(m_startDragPos.x - m_mousePos.x) < 4) &&
                (abs(m_startDragPos.y - m_mousePos.y) < 4))
                return;
        }

        bool can_scroll = true;
        m_isDragging = true;
        if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
        {
            // Hide the edit control, so it won't interfer with drag-shrinking.
            if ( IsCellEditControlShown() )
                DisableCellEditControl(true);

            if ( ContainsGridCell(GetSelectingAnchor()) && ContainsGridCell(coords) &&
                 !HasSelectionMode(wxSHEET_SelectNone) )
            {
                if (HasSelectionMode(wxSHEET_SelectSingle))
                    HighlightSelectingBlock( GetSelectingAnchor(), GetSelectingAnchor());
                else
                    HighlightSelectingBlock( GetSelectingAnchor(), coords );
            }
        }
        else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW) )
        {
            int row_top    = GetRowTop(m_dragRowOrCol);
            int min_height = GetMinimalRowHeight(m_dragRowOrCol);
            y = wxMax( y, row_top + min_height );
            can_scroll = false; // y != m_dragLastPos;

            if (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZING, wxSheetCoords(m_dragRowOrCol, -1),
                                  y-row_top, &event) != EVT_VETOED)
            {
                DrawRowColResizingMarker( y );
            }
        }
        else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL) )
        {
            int col_left  = GetColLeft(m_dragRowOrCol);
            int min_width = GetMinimalColWidth(m_dragRowOrCol);
            x = wxMax( x, col_left + min_width );
            can_scroll = false; // x != m_dragLastPos;
            if (SendCellSizeEvent(wxEVT_SHEET_COL_SIZING, wxSheetCoords(-1, m_dragRowOrCol),
                                  x-col_left, &event) != EVT_VETOED)
            {
                DrawRowColResizingMarker( x );
            }
        }

        if (can_scroll &&
            !wxRECT_CONTAINS(wxRect(wxPoint(0,0), m_gridWin->GetClientSize()), m_mousePos))
        {
            if (!m_mouseTimer)
                StartMouseTimer();
        }
        else
            StopMouseTimer();

        return;
    }

    StopMouseTimer();
    SetCaptureWindow(NULL);
    m_isDragging = false;
    m_startDragPos = wxDefaultPosition;



//////////////////////////////////////////////////////////////////////////////////
//////////////////////        L E F T   D O W N         //////////////////////////
//////////////////////////////////////////////////////////////////////////////////
    if ( event.LeftDown() && ContainsGridCell(coords) )
    {
        if ( SendEvent(wxEVT_SHEET_CELL_LEFT_DOWN, coords, &event) == EVT_SKIPPED)
        {
            if ( !event.ControlDown() && HasSelection() )
            {
                wxSheetBlock block(0, 0, GetNumberRows(), GetNumberCols());

                if (!HasSelectionMode(wxSHEET_SelectNone) &&
                    SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                   block, false, false, &event) != EVT_VETOED)
                {
                    ClearSelection(true);
                }
            }

            if ( event.ShiftDown() )
            {
                wxSheetBlock block(GetGridCursorCell(), coords);
                block = FixSelectionBlock(block);

                if (!HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectSingle) &&
                    SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                         block, true, true, &event) != EVT_VETOED)
                {
                    SelectBlock(block, event.ControlDown(), true);
                }
            }
            else if ( m_dragRowOrCol < 0 ) //(XToEdgeOfGridCol(x) < 0) && (YToEdgeOfGridRow(y) < 0) )
            {
                if (IsCellEditControlCreated())
                    DisableCellEditControl(true);

                MakeCellVisible( coords );

                if ( !ContainsGridCell(GetSelectingAnchor()) )
                    SetSelectingAnchor(coords);

                wxSheetBlock block(coords, 1, 1);
                block = FixSelectionBlock(block);

                if ( event.ControlDown() )
                {
                    // toggle cell selection
                    int sel = IsCellSelected(coords);
                    if (!HasSelectionMode(wxSHEET_SelectNone) &&
                        SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                             block, !sel, !sel, &event) != EVT_VETOED)
                    {
                        if (HasSelectionMode(wxSHEET_SelectRows) ||
                            HasSelectionMode(wxSHEET_SelectCols))
                        {
                            if (sel)
                                DeselectBlock(block, true);
                            else
                                SelectBlock(block, true, true);
                        }
                        else if (HasSelectionMode(wxSHEET_SelectSingle))
                            SelectCell(coords, false, true);
                        else
                            ToggleCellSelection(coords, !sel, true);

                        SetSelectingBlock(wxNullSheetBlock);
                    }
                }
                else
                {
//                     tag-mks-136964 if (GetGridCursorCell() == coords)
//                         m_waitForSlowClick = true;


                    SetGridCursorCell( coords );
                    // FIXME weird? Always highlight a whole row/col when not in select cells?
                    // wxGrid does this, I'm not sure it makes sense?
                    if ( !HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectCells|wxSHEET_SelectSingle) &&
                          SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                               block, true, false, &event) != EVT_VETOED)
                        HighlightSelectingBlock( block );

                    // 130330 02-16-2011 MEM if we're a LtxSheetBoolRendererRefData 
                    // and the mouse click was ON the renderer, then create the editor 
                    // and do the edit
                    specialHandling(event, coords, false);
              }
            }
        }
    }

//////////////////////////////////////////////////////////////////////////////////
/////////////////////    L E F T    D O U B L E   C L I C K      /////////////////
//////////////////////////////////////////////////////////////////////////////////
    else if ( event.LeftDClick() && ContainsGridCell(coords) )
    {
	  int row = YToEdgeOfGridRow(y);
	  int col = XToEdgeOfGridCol(x);
	  if ( row < 0 && col < 0  &&
        (SendEvent(wxEVT_SHEET_CELL_LEFT_DCLICK, coords, &event) == EVT_SKIPPED))
    {
        if ((coords == GetGridCursorCell()) && CanEnableCellControl(GetGridCursorCell()))
        {
            ClearSelection(true);
            EnableCellEditControl(GetGridCursorCell());
            if ( IsCellEditControlCreated() )
                GetSheetRefData()->m_cellEditor.StartingClick(event);

            m_waitForSlowClick = false;
        }
    }
	  else if(row >= 0 && col < 0)
	  {
		  // adjust row height depending on label text
		  if (CanDragRowSize())
			  AutoSizeRowLabelHeight( row );

		  SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
		  m_dragLastPos  = -1;
	  }
	  else if(col >= 0 && row < 0)
	   {
		   // adjust col width depending on label text
		   if (CanDragColSize())
           {	
             AutoSizeCol( col, false );

             //144572 MEM 2012-09-21 we want col to actually be of value not the 
             SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, col),
                                GetColWidth(col), &event );
           }

		   SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
		   m_dragLastPos  = -1;
	   }
    }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////       L E F T    U P       ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
    else if ( event.LeftUp() )
    {
        StopMouseTimer();
        SetCaptureWindow(NULL);

        if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL)||(HasMouseCursorMode(LTX_CURSOR_HAND)))
        {

            if ((coords == GetGridCursorCell()) && m_waitForSlowClick &&
                CanEnableCellControl(GetGridCursorCell()))
            {
              // 130330 02-16-2011 MEM insert a special function to allow 
              // the sheet to deal with the special needs of some of our editors
              if(!specialHandling(event, coords, true))
              {
                // this is the original code
                ClearSelection(true);
                EnableCellEditControl(GetGridCursorCell());
                if ( IsCellEditControlCreated() )
                  GetSheetRefData()->m_cellEditor.StartingClick(event);
              }
                m_waitForSlowClick = false;

            }
            else if ( !GetSelectingBlock().IsEmpty() )
            {
                if (!HasSelectionMode(wxSHEET_SelectNone) &&
                    SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                         GetSelectingBlock(), true, true, &event) != EVT_VETOED)
                {
                    SelectBlock(GetSelectingBlock(), true, true);
                    SetSelectingBlock(wxNullSheetBlock);
                }
            }
        }
        else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW) )
        {
            // Note: send event *after* doing default processing in this case
            if (DoEndDragResizeRowCol())
                SendCellSizeEvent( wxEVT_SHEET_ROW_SIZED, wxSheetCoords(m_dragRowOrCol, -1),
                                   GetRowHeight(m_dragRowOrCol), &event );

            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
        }
        else if ( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL) )
        {
            // Note: send event *after* doing default processing in this case
            if (DoEndDragResizeRowCol())
                SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, m_dragRowOrCol),
                                   GetColWidth(m_dragRowOrCol), &event );

            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
        }

        // Show edit control, if it has been hidden for drag-shrinking.
        if (IsCellEditControlCreated() && !IsCellEditControlShown())
            ShowCellEditControl();

        if (!m_keySelecting)
            SetSelectingAnchor(wxNullSheetCoords);

        m_dragLastPos = -1;

        // send after default processing, they can use own evt handler
        SendEvent(wxEVT_SHEET_CELL_LEFT_UP, coords, &event);
    }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////     R I G H T    D O W N   ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

    else if ( event.RightDown() && ContainsGridCell(coords) )
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);

        if (SendEvent(wxEVT_SHEET_CELL_RIGHT_DOWN, coords, &event) == EVT_SKIPPED)
        {
            // no default action at the moment



          // coords is where the CONTEXT menu was popped up, not where the cursor cell is.
          
          wxSheetSelection * sel = GetSelection();
          if(!IsCellSelected(coords))
          {
            SelectCell( coords, true );
          }


        }
    }

//////////////////////////////////////////////////////////////////////////////////
////////////////////    R I G H T   D O U B L E   C L I C K      /////////////////
//////////////////////////////////////////////////////////////////////////////////

    else if ( event.RightDClick() && ContainsGridCell(coords) )
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);

        if (SendEvent(wxEVT_SHEET_CELL_RIGHT_DCLICK, coords, &event) == EVT_SKIPPED)
        {
            // no default action at the moment
        }
    }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////      R I G H T    U P      ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

    else if ( event.RightUp() && ContainsGridCell(coords) )
    {
        if (IsCellEditControlCreated())
            DisableCellEditControl(true);

        if (SendEvent(wxEVT_SHEET_CELL_RIGHT_UP, coords, &event) == EVT_SKIPPED)
        {
            // no default action at the moment
        }
    }
//////////////////////////////////////////////////////////////////////////////////
////////////////////////////       M O V I N G      //////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

    else if ( event.Moving() && !event.IsButton() )
    {
        if ( (coords.GetRow() < 0) || (coords.GetCol() < 0) )
        {
            // out of grid cell area
            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);

            return;
        }

        m_dragRowOrCol = -1;
		// if this is not by an edge, then dragRow and dragCol will be -1
        int dragRow = YToEdgeOfGridRow( y );
        int dragCol = XToEdgeOfGridCol( x );

		if(dragRow < 0 && dragCol < 0)
		{
		  /// I'm trying to get to what is the hotspot and set the cursor to the hand
		  // we're not near abt edge, so we must be in a cell
		  if(coords.GetRow() >= 0 && coords.GetCol() >= 0)
		  {
  			LTXSheetCacheTable* table = (LTXSheetCacheTable*)GetTable();
        bool isHANDled = false;// 130330 02-16-2011 MEM
		bool alreadySelected = false;
  			if(table)
  			{
  			  wxSheetCellAttr attr = table->GetAttr(coords,wxSHEET_AttrAny);
  			  if(attr != wxNullSheetCellAttr && attr.HasRenderer())
  			  {
    				wxSheetCellRenderer ren = attr.GetRenderer(this, coords);
    				wxSheetCellRendererRefData* renderer = (wxSheetCellRendererRefData *)ren.GetRefData();
    				wxRect cellRect = CellToRect(coords); //logical rectangle
            
				   if (renderer && renderer->IsKindOf(CLASSINFO(LtxSheetRendererRefData)))
				   {
					  LtxSheetRendererRefData * ltx_rrfd = (LtxSheetRendererRefData*)renderer;
					  if ( ltx_rrfd->get_bitmap() != NULL 
								&& x < ltx_rrfd->get_offset() + cellRect.GetLeft() + 2 + ltx_rrfd->get_bitmap_offset()
								&& x > cellRect.GetLeft() + WXSHEET_LABEL_EDGE_ZONE + ltx_rrfd->get_bitmap_offset()
								&& y < cellRect.GetBottom() 
								&& y > cellRect.GetTop() + WXSHEET_LABEL_EDGE_ZONE )
							{
							  SetMouseCursorMode(LTX_CURSOR_HAND, m_gridWin);
						isHANDled = true;// 130330 02-16-2011 MEM
      				}
					else if (renderer ) // if it is a hyperlink
					{
						int style_flags = ((LtxSheetRendererRefData *)renderer)->get_draw(0);
						static int flag= 0;

						if (style_flags & WX_HAS_HYPERLINK ) {

                            SetMouseCursorMode(LTX_CURSOR_HAND, m_gridWin);
							isHANDled = true;
							

						}
					}
           }
          }
          if(!isHANDled)// 130330 02-16-2011 MEM
          {
            SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
          }			
        }
      }
      UpdateToolTipHandler(event, GetMouseCursorMode() != WXSHEET_CURSOR_SELECT_CELL);
		}
		else
		{
		  // check if this is inside a spanned cell, if so don't drag
		  if ( (dragRow >= 0) || (dragCol >= 0) )
		  {
			  const wxSheetBlock cellBlock(GetCellBlock(coords));
			  if (!cellBlock.IsOneCell() &&
				  ((dragRow != cellBlock.GetBottom()) || (dragCol != cellBlock.GetRight())))
				  dragRow = dragCol = -1;
		  }

		  // Dragging on the corner of a cell to resize in both
		  // directions is not implemented yet...
		  if ( (dragRow >= 0) && (dragCol >= 0) )
		  {
			SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
		  }
		  else if ( dragRow >= 0 )
		  {
			  m_dragRowOrCol = dragRow;

			  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
			  {
				  if ( CanDragRowSize() && CanDragGridSize() &&
					  (SendCellSizeEvent(wxEVT_SHEET_ROW_SIZE, wxSheetCoords(m_dragRowOrCol, -1),
										 GetRowHeight(m_dragRowOrCol), &event) != EVT_VETOED) )
				  {
					  SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW, m_gridWin);

					  SetCaptureWindow(m_gridWin);
				  }
				  else
					  m_dragRowOrCol = -1;
			  }

			  //if ( dragCol >= 0 )
			   //   m_dragRowOrCol = dragCol;
		  }
		  else if ( dragCol >= 0 )
		  {
			  m_dragRowOrCol = dragCol;

			  if ( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL)|| HasMouseCursorMode(LTX_CURSOR_HAND) )
			  {
				  if ( CanDragColSize() && CanDragGridSize() &&
					  (SendCellSizeEvent(wxEVT_SHEET_COL_SIZE, wxSheetCoords(-1, m_dragRowOrCol),
										 GetColWidth(m_dragRowOrCol), &event) != EVT_VETOED) )
				  {
					  SetMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL, m_gridWin);
					  SetCaptureWindow(m_gridWin);
				  }
				  else
					  m_dragRowOrCol = -1;
			  }
		  }

		  // Neither on a row or col edge
		  if ( (m_dragRowOrCol < 0) && !HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
		  {
			 SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
		  }

		}
    }
}


// the selection is ABOUT to change. 
void UnisonSheet::DoSelectionChanging(const wxSheetCoords& coords)
{
 // fprintf(stderr,"%s::DoSelectionChanging(%d, %d)\n", GetName().c_str(), coords.GetRow(), coords.GetCol());

  if(IsGridCell(coords) && IsCellShown(coords))
  {
    // we only need to deal with this if we've got a formula bar
    if(m_formulaBar)
    {
      // if we have an edit control, then CompleteEntry doesn't do anything
      // otherwise, we want to complete it.
      m_formulaBar->CompleteEntry();
    }
    RefreshCell(coords);
  }
}

/// writes the value into the old cell - in a real sheet, we should have somewhere
/// else the gets updated.
void UnisonSheet::SelectionChanging(wxSheetEvent& event)
{
  UnisonSheet * eventSheet = (UnisonSheet*)event.GetEventObject();
  if(eventSheet && eventSheet->IsKindOf(CLASSINFO(wxSheet)))
  {
    const wxSheetCoords& coords = eventSheet->GetGridCursorCell();
    eventSheet->DoSelectionChanging(coords);

    // Stop an event from propagating to its parent window, returns the old
    event.StopPropagation();

    // so that the sheet can change cursor and stuff
    event.Skip(); 
  }
}

/////////////////////////////////////////////////////////////////////////////////////
// Print Support for UnisonSheet
// Warning: row/column brakes are untested. RowHeader and ColHeader are untested.
////////////////////////////////////////////////////////////////////////////////////
void UnisonSheet::StringToLines( const wxString& value, wxArrayString& lines )
{
    int startPos = 0;
    int pos;
    wxString eol = wxTextFile::GetEOL( wxTextFileType_Unix );
    wxString tVal = wxTextFile::Translate( value, wxTextFileType_Unix );

    while ( startPos < (int)tVal.Length() )
    {
        pos = tVal.Mid(startPos).Find( eol );
        if ( pos < 0 )
        {
            break;
        }
        else if ( pos == 0 )
        {
            lines.Add( wxEmptyString );
        }
        else
        {
            lines.Add( value.Mid(startPos, pos) );
        }
        startPos += pos+1;
    }
    if ( startPos < (int)value.Length() )
    {
        lines.Add( value.Mid( startPos ) );
    }
}

wxArrayString UnisonSheet::GetTextLines(wxDC& dc,const wxString& data,wxFont& font,const wxRect& rect){

	wxArrayString lines;
    
	wxCoord x = 0, y = 0, curr_x = 0;
    wxCoord max_x = rect.GetWidth();

    dc.SetFont(font);
    wxStringTokenizer tk(data , _T(" \n\t\r"));
    wxString thisline = wxEmptyString;

    while ( tk.HasMoreTokens() )
    {
        wxString tok = tk.GetNextToken();
        //FIXME: this causes us to print an extra unnecesary
        //       space at the end of the line. But it
        //       is invisible , simplifies the size calculation
        //       and ensures tokens are separated in the display
        tok += _T(" ");

        dc.GetTextExtent(tok, &x, &y);
        if ( curr_x + x > max_x)
        {
            lines.Add( wxString(thisline) );
            thisline = tok;
            curr_x=x;
        }
        else
        {
            thisline+= tok;
            curr_x += x;
        }
    }
    //Add last line
    lines.Add( wxString(thisline) );

    return lines;
}

void UnisonSheet::DrawTextInRectangle(wxDC& dc,wxString& str,wxRect& rect,wxFont& font,int horizAlign,int vertAlign,int textOrientation){
	
	wxCoord w,h;
	dc.DrawRectangle(rect.x,rect.y,rect.width,rect.height);
	
	dc.SetFont(font);
	
	wxArrayString lines;
	
	wxArrayString naturalLines;
	StringToLines(str,naturalLines);
	
	rect.x+=2;
	rect.width-=2;
	for(int i=0;i<naturalLines.Count();i++){
		wxArrayString wrappedLines=GetTextLines(dc,naturalLines.Item(i),font,rect);
		for(int j=0;j<wrappedLines.Count();j++)
			lines.Add(wrappedLines.Item(j));
	}
	
	DrawTextRectangle(dc,lines,rect,horizAlign,vertAlign,textOrientation);
	
}

void UnisonSheet::DrawTextRectangle(wxDC& dc,const wxArrayString& lines,const wxRect& rect,int horizAlign,int vertAlign,int textOrientation ){

    signed int textWidth, textHeight;
    signed int lineWidth, lineHeight;
    int nLines;

    dc.SetClippingRegion( rect );

    nLines = lines.GetCount();
    if( nLines > 0 )
    {
        int l;
        float x = 0.0, y = 0.0;

        if( textOrientation == wxHORIZONTAL )
            GetTextBoxSize(dc, lines, &textWidth, &textHeight);
        else
            GetTextBoxSize( dc, lines, &textHeight, &textWidth );

        switch( vertAlign )
        {
        case wxALIGN_BOTTOM:
            if( textOrientation == wxHORIZONTAL )
                y = rect.y + (rect.height - textHeight - 1);
            else
                x = rect.x + rect.width - textWidth;
            break;

        case wxALIGN_CENTRE:
            if( textOrientation == wxHORIZONTAL )
                y = rect.y + ((rect.height - textHeight)/2);
            else
                x = rect.x + ((rect.width - textWidth)/2);
            break;

        case wxALIGN_TOP:
        default:
            if( textOrientation == wxHORIZONTAL )
                y = rect.y + 1;
            else
                x = rect.x + 1;
            break;
        }

        // Align each line of a multi-line label
        for( l = 0; l < nLines; l++ )
        {
            dc.GetTextExtent(lines[l], &lineWidth, &lineHeight);

            switch( horizAlign )
            {
            case wxALIGN_RIGHT:
                if( textOrientation == wxHORIZONTAL )
                    x = rect.x + (rect.width - lineWidth - 1);
                else
                    y = rect.y + lineWidth + 1;
                break;

            case wxALIGN_CENTRE:
                if( textOrientation == wxHORIZONTAL )
                    x = rect.x + ((rect.width - lineWidth)/2);
                else
                    y = rect.y + rect.height - ((rect.height - lineWidth)/2);
                break;

            case wxALIGN_LEFT:
            default:
                if( textOrientation == wxHORIZONTAL )
                    x = rect.x + 1;
                else
                    y = rect.y + rect.height - 1;
                break;
            }

            if( textOrientation == wxHORIZONTAL )
            {
                dc.DrawText( lines[l], (int)x, (int)y );
                y += lineHeight;
            }
            else
            {
                dc.DrawRotatedText( lines[l], (int)x, (int)y, 90.0 );
                x += lineHeight;
            }
        }
    }
    dc.DestroyClippingRegion();
}


void UnisonSheet::GetTextBoxSize( wxDC& dc,const wxArrayString& lines,signed int *width, signed int *height )
{
    signed int w = 0;
    signed int h = 0;
    signed int lineW, lineH;

    size_t i;
    for ( i = 0;  i < lines.GetCount();  i++ )
    {
        dc.GetTextExtent( lines[i], &lineW, &lineH );
        w = wxMax( w, lineW );
        h += lineH;
    }

    *width = w;
    *height = h;
}

//
// Figure out how a Unison Sheet breaks up into pages
bool UnisonSheet::CalcSheetPagination(int max_width, int max_height, set<int>&row_brakes, set<int>&col_brakes, int flags, vector<int> &rowsPerPage, vector<int> &colsPerPage)
{
    //
    // Calculate columns per page
    colsPerPage.clear();
    colsPerPage.push_back(0);
    long widthCount = ((flags & PrintRowHeader) ? GetRowLabelWidth() : 0);

    for (int i=0;i<GetNumberCols();i++)
    {
        bool break_page = false;
        widthCount+=GetColWidth(i);
        //
        // is this row a suggested breaking point for a page?
        if (col_brakes.count(i))
        {
            int nextWidthCount = widthCount;
            //
            // see if the next col break will fit on this page
            for (int ii = i + 1; ii < GetNumberCols(); ii++)
            {
                if (col_brakes.count(ii)) // made it, it will fit, don't break here
                    break;
                else
                {
                    nextWidthCount += GetColWidth(ii);
                    if (nextWidthCount >= max_width)
                    {
                        // won't fit, break page here
                        break_page = true;
                        break;
                    }
                }
            }
        }
        if (break_page || widthCount >= max_width) // if this column will not fit on the page, break here
        {
            colsPerPage.push_back(i);
            widthCount = GetColWidth(i) + ((flags & PrintRowHeader) ? GetRowLabelWidth() : 0);
        }
    }
    //
    // Calculate rows per page
    rowsPerPage.clear();
    rowsPerPage.push_back(0);
    long heightCount = ((flags & PrintColHeader) ? GetColLabelHeight() : 0);

    for(int i=0; i < GetNumberRows(); i++) {
	bool break_page = false;
	heightCount += GetRowHeight(i);
	//
	// is this row a suggested breaking point for a page?
	if (row_brakes.count(i))
	{
	    int nextHeightCount = heightCount;
	    //
	    // see if the next row break will fit on this page
	    for (int ii = i + 1; ii < GetNumberRows(); ii++)
	    {
		if (row_brakes.count(ii)) // made it, it will fit, don't break here
		    break;
		else
		{
		    nextHeightCount += GetRowHeight(ii);
		    if (nextHeightCount >= max_height)
		    {
			// won't fit, break page here
			break_page = true;
			break;
		    }
		}
	    }
	}
	if (break_page || heightCount >= max_height) // if this row will not fit on the page, break here
	{
	    rowsPerPage.push_back(i); // mark current row as the first row of a new page
            heightCount = GetRowHeight(i) + ((flags & PrintColHeader) ? GetColLabelHeight() : 0);
	}
    }
    return true;
}

////////////////////////////////////////
// Print one page of a UnisonSheet
bool UnisonSheet::PrintSheetPage(wxDC *dc, wxRect &drawRectangle, set<int>&row_brakes, set<int>&col_brakes, int page, int flags)
{
    int countWidth=0;
    int countHeight=0;
    int maxWidth = drawRectangle.GetWidth();
    int maxHeight = drawRectangle.GetHeight();
    int cellInitialH=drawRectangle.y;
    int cellInitialW=drawRectangle.x;
    vector<int> rowsPerPage, colsPerPage;
	
    CalcSheetPagination(maxWidth, maxHeight, row_brakes, col_brakes, flags, rowsPerPage, colsPerPage);

    int colPageIdx = page % colsPerPage.size();
    int rowPageIdx = page / colsPerPage.size();
    int from_row = rowsPerPage[rowPageIdx];
    int to_row = (rowPageIdx >= rowsPerPage.size()-1) ? GetNumberRows() : rowsPerPage[rowPageIdx+1];
    int from_col = colsPerPage[colPageIdx];
    int to_col = (colPageIdx >= colsPerPage.size()-1) ? GetNumberCols() : colsPerPage[colPageIdx+1];

    if (flags & PrintColHeader)
    {
        if (flags & PrintRowHeader)
        {
            dc->DrawRectangle(countWidth,cellInitialH,GetRowLabelWidth(),GetColLabelHeight());
            countWidth+=GetRowLabelWidth();
        }
        for (int i=from_col; i < to_col; i++)
        {
            wxFont cellFont = GetAttrFont(wxSheetCoords(0,i));
            cellFont.SetWeight (wxFONTWEIGHT_BOLD);
            wxString cellString = GetColLabelValue(i);
            wxRect cellRect(countWidth,cellInitialH,GetColWidth(i),GetColLabelHeight());
            DrawTextInRectangle(*dc,cellString,cellRect,cellFont,wxALIGN_CENTER, wxALIGN_CENTER);
            countWidth+=GetColWidth(i);
        }
        cellInitialH += GetColLabelHeight();
    }
		
    ///////////////////////////////////
    // draw row headers if requested //
    countHeight=cellInitialH;
    if (flags & PrintRowHeader)
    {
	for(int i=from_row; i < to_row;i++){
	    wxFont cellFont = GetAttrFont(wxSheetCoords(i,0));
	    cellFont.SetWeight (wxFONTWEIGHT_BOLD);
	    wxString cellString = GetRowLabelValue(i);
	    wxRect cellRect(cellInitialW,countHeight,GetRowLabelWidth(),GetRowHeight(i));
	    DrawTextInRectangle(*dc,cellString,cellRect,cellFont,wxALIGN_CENTER,wxALIGN_CENTER);
	    countHeight+=GetRowHeight(i);
	}
	cellInitialW=GetRowLabelWidth();
    }
    ////////////////////////////////
    // Draw cell content //
    countHeight=cellInitialH;
    for(int j=from_row; j < to_row; j++){
	countWidth=cellInitialW;
	for(int k=from_col; k < to_col; k++){
 	    wxBrush bgBrush(GetAttrBackgroundColour(wxSheetCoords(j,k)));
 	    dc->SetBrush(bgBrush);
	    wxFont cellFont = GetAttrFont(wxSheetCoords(j,k));
	    cellFont.SetWeight (wxFONTWEIGHT_NORMAL);
	    wxString cellString = GetCellValue(wxSheetCoords(j,k));
	    wxRect cellRect(countWidth,countHeight,GetColWidth(k),GetRowHeight(j));
	    DrawTextInRectangle(*dc,cellString,cellRect,cellFont);
	    countWidth+=GetColWidth(k);
			
	}
	countHeight+=GetRowHeight(j);

    }
    return true;
}

bool UnisonSheet::PrintSheetPage(wxDC *dc, wxRect &drawRectangle, int page, int flags)
{
    set<int> dummy, dummy2;
    return PrintSheetPage (dc, drawRectangle, dummy, dummy2, page, flags);
}

int UnisonSheet::GetNumPages (wxRect &drawRectangle, set<int>&row_brakes, set<int>&col_brakes, int flags)
{
     int maxWidth = drawRectangle.GetWidth();
     int maxHeight = drawRectangle.GetHeight();
     vector<int> rowsPerPage, colsPerPage;

     CalcSheetPagination(maxWidth, maxHeight, row_brakes, col_brakes, flags, rowsPerPage, colsPerPage);
     return (rowsPerPage.size() * colsPerPage.size());
}

int UnisonSheet::GetNumPages (wxRect &drawRectangle, int flags)
{
    set<int> dummy, dummy2;
    return GetNumPages (drawRectangle, dummy, dummy2, flags);
}


/// if there is an pending and there isn't an editor for it,
/// then we have to deal with it manually
void FormulaBar::CancelEntry()
{
  wxWindow *mainPanel = GetParent();

  if( mainPanel != NULL)
  {
    wxWindow * activeWindow = FindWindowById(GetActiveId(), mainPanel);
    if(activeWindow && activeWindow->IsKindOf(CLASSINFO(UnisonSheet)))
    {
      UnisonSheet * sheet = (UnisonSheet*)activeWindow;
  
      LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();
      sheet->ClearSelection(false);
  
      const wxSheetCoords& coords = sheet->GetGridCursorCell();
      if(sheet->IsGridCell(coords) && sheet->IsCellShown(coords))
      {
        if (!sheet->IsCellVisible(coords))
        {
          sheet->MakeCellVisible(coords);
        }
  
        // turn off edit mode and reset the saved string
        table->ResetString();
    
        // since edit mode is turned off, we'll get the cmd string of the cached cell
        // at this coordinates
        wxString m_buffer = table->GetString(coords);

        // discard any editor and DON'T save the data this time.
        sheet->DisableCellEditControl(false);

        // cause the cell to redraw
        sheet->RefreshCell(coords); // redraw if the editor isn't showing
    
        // make the formula bar show the previous data. Note that ChangeValue doesn't
        // send any messages
        ChangeValue(m_buffer, true); // updates the formula bar, discards previous edits
      }
    }
  }
}

/// if there is an pending and there isn't an editor for it,
/// then we have to deal with it manually
void FormulaBar::CompleteEntry(bool force)
{
  wxWindow *mainPanel = GetParent();

  wxWindow * activeWindow = FindWindowById(GetActiveId(), mainPanel);
  if(activeWindow && activeWindow->IsKindOf(CLASSINFO(UnisonSheet)))
  {
    UnisonSheet * sheet = (UnisonSheet*)activeWindow;
    const wxSheetCoords& coords = sheet->GetGridCursorCell();
    wxString value = GetString();

    if(!sheet->IsCellEditControlCreated() && value != m_startValue)
    {
      // I'm letting the sheet do the refresh here becuase it may
      // actually cause a bigger change than just as single cell.
      sheet->SetCellValue(coords, value);
      ClearString();
    }
    // do it the manual way 
    else if (force && sheet->IsCellEditControlCreated())
    {
      sheet->DisableCellEditControl(true);
      ClearString();
    }
  }
}

/// looking for the escape key.... cancel the formula down. The cell editor will cancel 
/// with it's own event handler.SetString
void FormulaBar::OnKeyDownFormula(wxKeyEvent& event)
{
  wxObject * eventObject = event.GetEventObject();
  if(eventObject && eventObject->IsKindOf(CLASSINFO(wxTextCtrl)))
  {
  	wxTextCtrl * txtCtrl = (wxTextCtrl*)eventObject;
  	if (event.GetKeyCode() == WXK_ESCAPE && GetActiveId() != wxID_ANY 
        && txtCtrl->GetId() == m_formula->GetId())
  	{
      CancelEntry();	
      // event.Skip(false); unnecesary to call this since the caller already set it to false
		  return;
	  }
	}
	event.Skip(true); // let the caller handle it.
}


/// the formula text has changed, so update the cell contents.
/// this calls the table->SetValue directly, but in a real sheet, we shouldn't
/// do that.
void FormulaBar::OnUpdatedFormula(wxCommandEvent& event)
{
  wxObject * eventObject = event.GetEventObject();
  wxWindow * frame = GetParent();
  if(eventObject && eventObject->IsKindOf(CLASSINFO(wxTextCtrl)) 
		&& GetActiveId() != wxID_ANY && frame != NULL)
  {
  	 wxWindow * activeWindow = FindWindowById(GetActiveId(), frame);
  	 if(activeWindow && activeWindow->IsKindOf(CLASSINFO(UnisonSheet)))
  	 {
  	   UnisonSheet * sheet = (UnisonSheet*)activeWindow;
  	   LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();
  	   sheet->ClearSelection(false);
  
  	   wxString value = m_formula->GetValue();
  	   const wxSheetCoords& coords = sheet->GetGridCursorCell();
  	   if(sheet->IsGridCell(coords) && sheet->IsCellShown(coords))
  	   {
    		 if (!sheet->IsCellVisible(coords))
    		 {
    		   sheet->MakeCellVisible(coords);
    		 }
         // 130330 02-16-2011 MEM - some editors don't like partial updates... disallow
         if (!sheet->CanUpdateFromFormula())
         {
           wxString m_buffer = table->GetValue(coords);
           m_formula->ChangeValue(value);
           event.Skip(false); // let it think this was handled
           return;
         }
    		 wxSheetCellAttr attr = table->GetAttr(coords, wxSHEET_AttrCell);
    		 if(!attr.GetReadOnly())
    		 {
           // this updates the cell editor if one has been invoked. I tried
           // always invoking one, but that caused the focus to change incorrectly
           // to the newly created cell editor instead of remaining in the forumula bar.
           sheet->UpdateCellEditor(value);
    
    		   // here we need to update the cell string that is visible. This is not yet entered
           // into an object
    		   table->SetString(coords, value); // set the string to show in the buffer
           sheet->RefreshCell(coords);
    		 }
  	   }
  	}
  }
}

/// Just have the sheet's normal handing take care of the entry
void FormulaBar::OnEnterFormula(wxCommandEvent& event)
{
  wxObject * eventObject = event.GetEventObject();
  wxWindow * frame = GetParent();
  if(eventObject && eventObject->IsKindOf(CLASSINFO(wxTextCtrl)) 
		&& GetActiveId() != wxID_ANY && frame != NULL)
  {
	 wxWindow * activeWindow = FindWindowById(GetActiveId(), frame);
	 if(activeWindow && activeWindow->IsKindOf(CLASSINFO(UnisonSheet)))
	 {
	   UnisonSheet * sheet = (UnisonSheet*)activeWindow;
     const wxSheetCoords& coords = sheet->GetGridCursorCell();

     // if we have an edit control, then CompleteEntry doesn't do anything
     // otherwise, we want to complete it.
     CompleteEntry();

     // do it the manual way 
     if (sheet->IsCellEditControlCreated())
        sheet->DisableCellEditControl(true);

     // if we can't move down, then we'll have to do what that does
	   if (!sheet->MoveCursorDown(false))
       {
         // call the selection change sequence if we don't move
         sheet->DoSelectionChanging(coords);
         sheet->DoSelectionChanged(coords);
       }
     }
  }
}

void FormulaBar::OnCut ( wxCommandEvent& event)
{
  GetTextControl()->Cut();
}

void FormulaBar::OnCopy ( wxCommandEvent& event)
{
  GetTextControl()->Copy();
}

void FormulaBar::OnPaste ( wxCommandEvent& event)
{
  GetTextControl()->Paste();
}

IMPLEMENT_DYNAMIC_CLASS(UnisonBarButton, wxPanel)
BEGIN_EVENT_TABLE (UnisonBarButton, wxPanel)
EVT_MOUSE_EVENTS(UnisonBarButton::OnMouseEvent )
EVT_CHILD_FOCUS( UnisonBarButton::OnChildFocus)
EVT_SET_FOCUS(UnisonBarButton::OnFocus)
EVT_KILL_FOCUS(UnisonBarButton::OnFocus)
//EVT_CONTEXT_MENU( UnisonBarButton::OnContextMenu)
EVT_PAINT(UnisonBarButton::OnPaint) 
END_EVENT_TABLE ()

void UnisonBarButton::OnChildFocus(wxChildFocusEvent& event)
{
  // MEM 2009-03-17 tell the aui manager a child has focus
  UnisonAuiChildFocusEvent(this);
  event.Skip(false);
}
void UnisonBarButton::OnFocus(wxFocusEvent& event)
{
 // fprintf(stderr,"UnisonBarButton::OnFocus focus event"));
  if(this != this->FindFocus())
  {
    // MEM 2009-03-17 So we can redraw the correct sash
    Refresh();
  }
}

void UnisonBarButton::OnMouseEvent(wxMouseEvent& event)
{
  UnisonBarButton *barButton = NULL;
  wxStaticText * stext = NULL;
  wxWindow * eventWindow = (wxWindow*)event.GetEventObject();
  if(eventWindow == NULL ) {return;}

  if (eventWindow->IsKindOf(CLASSINFO(UnisonBarButton)))
  {
	 barButton = (UnisonBarButton*)eventWindow;
  }
  else if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
  {
	stext = (wxStaticText*)eventWindow;
	barButton = (UnisonBarButton*)stext->GetParent();
  }
  if (barButton == NULL){	return;}

  UnisonBarPanel *barPanel = barButton->GetParentBarPanel();
  UnisonBarTender *barManager = barPanel->GetParentBarManager();

  if(event.LeftDown())
  {		
	if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	{
	  int eventX = event.GetX();
	  int eventY = event.GetY();	
	  stext->ClientToScreen(&eventX, &eventY);
	  ScreenToClient(&eventX, &eventY);

	  event.m_x = eventX;
	  event.m_y = eventY;
	}
    barManager->LeftDown(barButton, event);
  }
  else if(event.LeftUp())
  {
	// this will happen at the end of our double click
	if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	 {
	   int eventX = event.GetX();
	   int eventY = event.GetY();	
	   stext->ClientToScreen(&eventX, &eventY);
	   ScreenToClient(&eventX, &eventY);

	   event.m_x = eventX;
	   event.m_y = eventY;
	 }
	// Release mouse and unset the cursor
    barManager->LeftUp(barButton, event);
  }
  else if(event.Dragging())
  {
	 if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	{
	  int eventX = event.GetX();
	  int eventY = event.GetY();	
	  stext->ClientToScreen(&eventX, &eventY);
	  ScreenToClient(&eventX, &eventY);

	  event.m_x = eventX;
	  event.m_y = eventY;
	}
	barManager->Dragging(barButton, event);
  }
  else if(event.Moving())
   {
	 if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	 {
	   int eventX = event.GetX();
	   int eventY = event.GetY();	
	   stext->ClientToScreen(&eventX, &eventY);
	   ScreenToClient(&eventX, &eventY);

	   event.m_x = eventX;
	   event.m_y = eventY;
	 }

	barManager->Entering(barButton, event);

   }
  else if(event.Entering())
  {
	if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	{
	  int eventX = event.GetX();
	  int eventY = event.GetY();	
	  stext->ClientToScreen(&eventX, &eventY);
	  ScreenToClient(&eventX, &eventY);

	  event.m_x = eventX;
	  event.m_y = eventY;
	}

	barManager->Entering(barButton, event);
  }
  else if(event.Leaving())
  {
	if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	{
	  int eventX = event.GetX();
	  int eventY = event.GetY();	
	  stext->ClientToScreen(&eventX, &eventY);
	  ScreenToClient(&eventX, &eventY);

	  event.m_x = eventX;
	  event.m_y = eventY;
	}
	barManager->Leaving(barButton, event);
  }
  else if(event.LeftDClick())
  {
	// this gets seen when the second left down is detected so that the 
	// bar tender doesn't capture the mouse
	if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	 {
	   int eventX = event.GetX();
	   int eventY = event.GetY();	
	   stext->ClientToScreen(&eventX, &eventY);
	   ScreenToClient(&eventX, &eventY);

	   event.m_x = eventX;
	   event.m_y = eventY;
	 }
	 barManager->LeftDClick(barButton, event);
  }
  else if(event.RightDown())
  {
	// show my own menu
	if(eventWindow->IsKindOf(CLASSINFO(wxStaticText)))
	{
	  int eventX = event.GetX();
	  int eventY = event.GetY();	
	  stext->ClientToScreen(&eventX, &eventY);
	  ScreenToClient(&eventX, &eventY);

	  event.m_x = eventX;
	  event.m_y = eventY;
	}
	barManager->RightDown(barButton, event);

	// don't let the base class handle this one
	event.Skip(false);
	return;
  }
  event.Skip();
}

void UnisonBarButton::OnPaint(wxPaintEvent &WXUNUSED(event)) 
{
  wxPaintDC dc(this);
  if(ShowArrow())
  {
    int margin = 1;
    int margin2 = 2*margin;
    int barHeight = GetSize().GetHeight()/2;
    int m_btnHeight = barHeight - margin2;
    int m_btnWidth = barHeight - margin2;
    int m_btnWidth2 = m_btnWidth/2;
    int m_btnHeight2 = m_btnHeight/2;
    int x = m_btnWidth2+2*margin2+1;
    int y_mid = m_btnHeight2+margin2+1;

    dc.SetPen(*wxBLACK_PEN);
    dc.SetBrush(m_hilightBrush);

    wxPoint button[3];
    if (m_barPanel->IsExpanded()) {
    button[0].x = x - (m_btnWidth2+1);
    button[0].y = y_mid - (m_btnWidth2);
    button[1].x = x + (m_btnWidth2+1);
    button[1].y = button[0].y;
    button[2].x = x;
    button[2].y = button[0].y + m_btnHeight;
    }else{
    button[0].x = x - (m_btnWidth2);
    button[0].y = y_mid - (m_btnHeight2+1);
    button[1].x = button[0].x;
    button[1].y = y_mid + (m_btnHeight2+1);
    button[2].x = button[0].x + m_btnWidth;
    button[2].y = y_mid;
    }
    dc.DrawPolygon(3, button); //, 0, 0,wxWINDING_RULE);
  }
  else if(HasSash())
  {
    int m_oldX = this->GetSize().GetWidth()/2 - m_sash_bitmap->GetWidth()/2;
    dc.DrawBitmap(*m_sash_bitmap, m_oldX, 0);
  }
}

UnisonBarButton::UnisonBarButton(UnisonBarPanel *parent, wxWindowID id,const wxString& label,bool showArrow, const wxPoint& pos,
								 const wxSize& size, signed int style,const wxString& name)
: wxPanel(parent, id, pos, size, style,  name), m_barPanel(parent), m_sash_height(20), m_show_arrow(showArrow), m_sash_bitmap(NULL)
{

  wxBoxSizer * buttonSizer = new wxBoxSizer( wxHORIZONTAL); 
  m_text = new wxStaticText(this, wxID_ANY, label);
  m_text->Connect(m_text->GetId(), wxEVT_LEFT_DOWN, 
				  wxMouseEventHandler(UnisonBarButton::OnMouseEvent), NULL, this);
	m_text->Connect(m_text->GetId(), wxEVT_MOTION,				  
			   wxMouseEventHandler(UnisonBarButton::OnMouseEvent), NULL, this);
	m_text->Connect(m_text->GetId(), wxEVT_RIGHT_DOWN,				  
				 wxMouseEventHandler(UnisonBarButton::OnMouseEvent), NULL, this);
	m_text->Connect(m_text->GetId(), wxEVT_LEFT_DCLICK, 				  
			   wxMouseEventHandler(UnisonBarButton::OnMouseEvent), NULL, this);
	m_text->Connect(m_text->GetId(), wxEVT_LEAVE_WINDOW, 				  
			   wxMouseEventHandler(UnisonBarButton::OnMouseEvent), NULL, this);
	m_text->Connect(m_text->GetId(), wxEVT_ENTER_WINDOW, 				  
			   wxMouseEventHandler(UnisonBarButton::OnMouseEvent), NULL, this);

  m_hilightBrush = wxBrush(wxSystemSettings::GetColour (wxSYS_COLOUR_WINDOWTEXT), wxSOLID);
  if(ShowArrow())
  {
    buttonSizer->AddSpacer(20);
    buttonSizer->Add(m_text, 0, 0);
    SetSizer(buttonSizer);
  }
  else
  {
    buttonSizer->AddStretchSpacer(1);
    buttonSizer->Add(m_text, wxSizerFlags(0).Expand());
    buttonSizer->AddStretchSpacer(1);
    SetSizer(buttonSizer);
  }
  m_sash_height = GetSize().GetHeight();

}


UnisonBarButton::~UnisonBarButton()
{
  if(m_sash_bitmap)
  {
    delete m_sash_bitmap;
    m_sash_bitmap = NULL;
  }
}
/**
 * SetSashBitmap - The top bar should not have a sash.
 * Unfortunately, having the controling application tell us this
 * whether this is the first one.
 * 
 * @param hasSashBitmap - If true, then create the sash bitmap.
 *                      else do nothing.
 */
void UnisonBarButton::SetSashBitmap(bool hasSashBitmap)
{
  if(hasSashBitmap && !ShowArrow() && !HasSash())
  {
    // now decide if we should show the sash
    m_sash_bitmap = new wxBitmap(sash_xpm);
  }
}

bool UnisonBarButton::SetCursor( const wxCursor &cursor )
{
    // setting an invalid cursor is ok, it means that we don't have any special
    // cursor
    if ( m_cursor.IsSameAs(cursor) )
    {
        // no change
        return false;
    }

    m_cursor = cursor;

    wxWindowList childList = GetChildren();
	wxWindowList::compatibility_iterator iter = childList.GetFirst();
	while(iter)
	{
	  wxWindow * win = iter->GetData();
	  if(win)
	  {
		win->SetCursor(cursor);
	  }
	  iter = iter->GetNext();
	}

    return true;
}

void UnisonBarButton::ChangeLabel ( const wxString &string ) // 10/14/2008 VG 
{
  if (m_text)
    m_text->SetLabel ( string );
}

#ifdef UNUSED_IDE_LIB_CODE
const wxString UnisonBarButton::GetLabel() 
{
  return m_text->GetLabel();
}
#endif // UNUSED_IDE_LIB_CODE


IMPLEMENT_DYNAMIC_CLASS(UnisonBarPanel, wxPanel)
BEGIN_EVENT_TABLE (UnisonBarPanel, wxPanel)
END_EVENT_TABLE ()


UnisonBarPanel::UnisonBarPanel(UnisonBarTender *parent,const wxString& caption, bool locked)
: wxPanel(parent), m_barManager(parent), m_locked(locked), m_isHot(false), 
  m_contents(NULL), m_prev_bar_position(0), m_expanded(true)
{
  m_barSizer = new wxBoxSizer( wxVERTICAL); 
  m_bar = new UnisonBarButton(this, wxID_ANY, caption, parent->ShowArrow(), wxDefaultPosition, wxDefaultSize);
  m_barSizer->Add(m_bar, 0, wxEXPAND);

  SetSizer(m_barSizer);
}
void UnisonBarPanel::Expand(bool expand)
{
  if (m_bar && !m_bar->HasArrow()) return;
  m_expanded = expand;
  if(m_contents == NULL){return;}
  m_contents->Show(m_expanded);
}

void UnisonBarPanel::SetSashBitmap(bool hasSashBitmap)
{
  m_bar->SetSashBitmap(hasSashBitmap);
}

void UnisonBarPanel::SetBarContents(wxPanel * panel)
{
  m_contents = m_barSizer->Add(panel, 1, wxEXPAND);
  if(m_bar && m_bar->HasArrow())
  {
    Expand(IsExpanded());
  }
  else if(m_contents)
  {
    m_contents->Show(true);
  }
}

bool UnisonBarPanel::SetCursor( const wxCursor &cursor )
{
    // setting an invalid cursor is ok, it means that we don't have any special
    // cursor
    if ( m_cursor.IsSameAs(cursor) )
    {
        // no change
        return false;
    }

    m_cursor = cursor;

    wxWindowList childList = GetChildren();
	wxWindowList::compatibility_iterator iter = childList.GetFirst();
	while(iter)
	{
	  wxWindow * win = iter->GetData();
	  if(win)
	  {
		win->SetCursor(cursor);
	  }
	  iter = iter->GetNext();
	}

    return true;
}

IMPLEMENT_DYNAMIC_CLASS(UnisonMiniBarTender, UnisonBarTender)


IMPLEMENT_DYNAMIC_CLASS(UnisonBarTender, wxPanel)

BEGIN_EVENT_TABLE(UnisonBarTender, wxPanel)
    EVT_PAINT(UnisonBarTender::OnPaint)
    EVT_MOUSE_EVENTS(UnisonBarTender::OnMouseEvent)
    EVT_SCROLL(UnisonBarTender::OnScroll) // 144867 vsargsya 2014_08_27
END_EVENT_TABLE()

void UnisonBarTender::Init()
{
    m_container.SetContainerWindow(this);
	m_barSizer = NULL;
    m_sashCursorNS = wxCursor(wxCURSOR_SIZENS);
	m_handCursor = wxCursor(wxCURSOR_HAND);
    m_sashTrackerPen = wxPen(*wxBLACK, 5, wxSOLID);
    m_isHot = false;
    m_dragMode = false;
    m_oldX = 0;
    m_oldY = 0;
	m_current_panel = wxID_ANY;
	m_startY = 0;
	m_needsErase = false;
  m_show_button = true;
}
bool UnisonBarTender::Create(wxWindow *parent, wxWindowID id,const wxPoint& pos,const wxSize& size,
                                   signed int style,const wxString& name)
{
  if ( !wxWindow::Create(parent, id, pos, size, style, name) )
	  return false;

	m_barSizer = new BarSizer();
	SetSizer(m_barSizer);

    return true;
}

UnisonBarTender::~UnisonBarTender()
{
}

/// Adds an empty unision bar to the manager
UnisonBarPanel* UnisonBarTender::AddUnisonBarPanel(const wxString& caption, float sash_position, bool expanded)
{
  UnisonBarPanel * ubp = new UnisonBarPanel(this, caption, m_bar_array.IsEmpty());
  ubp->Expand(expanded);
  ubp->SetSashPosition(sash_position);

  int index = m_bar_array.GetCount(); // count before is where we're putting this item
  m_bar_array.Add(ubp->GetId());
  m_barSizer->Add(ubp, 1, wxEXPAND);

  return ubp;
}

bool UnisonBarTender::SetCursor( const wxCursor &cursor )
{
    // setting an invalid cursor is ok, it means that we don't have any special
    // cursor
    if ( m_cursor.IsSameAs(cursor) )
    {
        // no change
        return false;
    }

    m_cursor = cursor;

    wxWindowList childList = GetChildren();
	wxWindowList::compatibility_iterator iter = childList.GetFirst();
	while(iter)
	{
	  wxWindow * win = iter->GetData();
	  if(win)
	  {
		win->SetCursor(cursor);
	  }
	  iter = iter->GetNext();
	}

    return true;
}

void UnisonBarTender::ExpandAll()
{
  // ok, I'll write it... 
  UnisonBarPanel *ubp = NULL;
  int nn = 0, max= m_bar_array.GetCount();
  for ( nn=0; nn<max; nn++)
    {
      ubp = (UnisonBarPanel*)FindWindowById ( m_bar_array[nn], this ); 
      if ( ubp )
	  ubp->Expand(true);
    }
}

void UnisonBarTender::CollapseAll()
{
  // ok, I'll write it... 
  UnisonBarPanel *ubp = NULL;
  int nn = 0, max = (int)m_bar_array.GetCount();
  for ( nn=0; nn<max; nn++)
    {
      ubp = (UnisonBarPanel*)FindWindowById ( m_bar_array[nn], this ); 
      if ( ubp )
	  ubp->Expand(false);
    }
}

#ifdef UNUSED_IDE_LIB_CODE
int UnisonBarTender::NumPanels()  ///< return number of UnisonBarPanels  
{
  return m_bar_array.GetCount();
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
UnisonBarPanel *UnisonBarTender::GetPanel ( int num )  ///< return a UnisonBarPanel
{
  if ( num < (int)m_bar_array.GetCount() )
    return  (UnisonBarPanel*)FindWindowById ( m_bar_array[num], this ); 
  return NULL;
}
#endif // UNUSED_IDE_LIB_CODE

void UnisonBarTender::SetPanelName ( int num, const wxString&str ) ///< change UnisonBarPanel name
{
  if ( num < (int)m_bar_array.GetCount() )
    {
      UnisonBarPanel *ubp = (UnisonBarPanel*)FindWindowById ( m_bar_array[num], this ); 
      if (ubp)
	{
	  UnisonBarButton *ubb = ubp->GetBarButton();
	  if (ubb)
	    {
	      ubb->ChangeLabel (str);
	      ubb->Update();
	    }
	}
    }
}

#ifdef UNUSED_IDE_LIB_CODE
wxString UnisonBarTender::GetPanelName ( int num ) ///< return UnisonBarPanel name
{
  if ( num < (int)m_bar_array.GetCount() )
    {
      UnisonBarPanel *ubp = (UnisonBarPanel*)FindWindowById ( m_bar_array[num], this ); 
      if (ubp)
	{
	  UnisonBarButton *ubb = ubp->GetBarButton();
	  if (ubb)
	    {
	      return ubb->GetLabel();
	    }
	}
    }
  return wxEmptyString;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void UnisonBarTender::SetPanelExpand ( int num, bool expand) ///< expand/collapse UnisonBarPanel
{
  if ( num < (int)m_bar_array.GetCount() )
    {
      UnisonBarPanel *ubp = (UnisonBarPanel*)FindWindowById ( m_bar_array[num], this ); 
      if (ubp)
	{
	  ubp->Expand ( expand );
	}
    }
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
bool UnisonBarTender::GetPanelExpand ( int num ) ///< return UnisonBarPanel expand state
{
  if ( num < (int)m_bar_array.GetCount() )
    {
      UnisonBarPanel *ubp = (UnisonBarPanel*)FindWindowById ( m_bar_array[num], this ); 
      if (ubp)
	{
	  return ubp->IsExpanded();
	}
    }
  return false;
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
UnisonBarButton *UnisonBarTender::GetBar ( int num ) ///< return a UnisonBarButton for a panel 
{
  if ( num < (int)m_bar_array.GetCount() )
    {
      UnisonBarPanel *ubp = (UnisonBarPanel*)FindWindowById ( m_bar_array[num], this ); 
      if (ubp)
	return ubp->GetBarButton();
    }
  return NULL;
}
#endif // UNUSED_IDE_LIB_CODE
 
// Paints the border and sash
void UnisonBarTender::OnPaint(wxPaintEvent& event)
{
  event.Skip();
}

// In live mode, resize child windows in idle time
void UnisonBarTender::OnInternalIdle()
{
  wxWindow::OnInternalIdle();

}


void UnisonBarTender::RightDown(UnisonBarButton *, wxMouseEvent& )
{
#if 0
	wxMenu menu;
	menu.Append( IDE_POPUP_TESTLIST_MOVEUP, _T("Expand"));
	menu.AppendSeparator();
	menu.Append( IDE_POPUP_TESTLIST_EXAMINE, _T("Collapse All"));
	menu.Append( IDE_POPUP_TESTLIST_FINDOBJECTS, _T("Collapse Others"));
	PopupMenu(&menu, pos.x, pos.y);
#endif
}

void UnisonBarTender::LeftDClick(UnisonBarButton *barButton, wxMouseEvent& event)
{
  signed int this_down = m_stopWatch.Time(); //event.GetTimestamp();
  m_stopWatch.Start(0);

  m_oldX = event.GetX();
  m_oldY = event.GetY();	

  if (barButton) barButton->ClientToScreen(&m_oldX, &m_oldY);
  ScreenToClient(&m_oldX, &m_oldY);
  m_startY = m_oldY;

  //fprintf(stderr, "UnisonBarTender::LeftDClick %dms ", abs(this_down));
  // did it go down inside our button?
  switch ( SashHitTest(barButton, event.GetX(), event.GetY()) )
  {
	case UBAR_SASH_HIT:
	case UBAR_TWIST_HIT:
	{
	  // save the ID of the currently active panel
	   m_current_panel = barButton->GetParentBarPanel()->GetId();
  
	   if(abs(this_down) < barButton->GetParentBarPanel()->GetParentBarManager()->GetDoubleClick() )
	   {
		 m_isHot = true;
		 //fprintf(stderr, "do double click\n");
		 if (HasCapture())
		   ReleaseMouse();
  
  	  // save the ID of the currently active panel
  		 m_current_panel = barButton->GetParentBarPanel()->GetId();
  		 LeftUp(barButton, event);
	   }
	 }
	 break;
  }
}

void UnisonBarTender::LeftDown(UnisonBarButton *barButton, wxMouseEvent& event)
{
  signed int this_down = m_stopWatch.Time(); //event.GetTimestamp();
  m_stopWatch.Start(0);

  m_oldX = event.GetX();
  m_oldY = event.GetY();	

  if (barButton) barButton->ClientToScreen(&m_oldX, &m_oldY);
  ScreenToClient(&m_oldX, &m_oldY);
  m_startY = m_oldY;

 // fprintf(stderr, "UnisonBarTender::LeftDown %dms ", abs(this_down));
  // did it go down inside our button?
  switch ( SashHitTest(barButton, event.GetX(), event.GetY()) )
  {
	case UBAR_SASH_HIT:
	{
	  // save the ID of the currently active panel
	  m_current_panel = barButton->GetParentBarPanel()->GetId();

	  if(abs(this_down) < barButton->GetParentBarPanel()->GetParentBarManager()->GetDoubleClick() )
	  {
		m_isHot = true;
	//	fprintf(stderr, "do double click\n");
		if (HasCapture())
		  ReleaseMouse();

	 // save the ID of the currently active panel
		m_current_panel = barButton->GetParentBarPanel()->GetId();
		LeftUp(barButton, event);
	  }
	  else if(!barButton->GetParentBarPanel()->IsLocked())
	  {
		// Start the drag now
		m_dragMode = true;
		SetCursor(m_sashCursorNS);
		//fprintf(stderr, "start move\n");

		// Capture mouse and set the cursor
		CaptureMouse(); 		
		DrawTracker(m_oldX, m_oldY);
		m_needsErase = true;
	   }
	}
	break;
	case UBAR_TWIST_HIT:
	  {
		m_isHot = true;
		// save the ID of the currently active panel
		m_current_panel = barButton->GetParentBarPanel()->GetId();
	  }
	  break;
  }
}
void UnisonBarTender::LeftUp(UnisonBarButton *barButton, wxMouseEvent& event)
{
  // I think regardless, we want to make sure we no longer have the pointer
  if(HasCapture())
  {
  	ReleaseMouse();
    Refresh(); // MEM 2009-03-17 Just refresh this whole window. That will remove the sash
    }
  // Release mouse and unset the cursor
  if (m_dragMode)
  {
	m_dragMode = false;

	SetCursor(*wxSTANDARD_CURSOR);
	m_isHot = false;

	if (m_needsErase) 
	{
	  DrawTracker(m_oldX, m_oldY);
	  m_needsErase = false;
	}

	UnisonBarPanel * barPanel = (UnisonBarPanel*)FindWindowById(m_current_panel, this);
	if(barPanel && !barPanel->IsLocked())
	{
	  barPanel->SetSashPosition((float)m_oldY/(float)GetSize().GetHeight());
	  Layout();
	}
	m_current_panel = wxID_ANY;
  }
  else if(m_isHot)
  {
	 SetCursor(*wxSTANDARD_CURSOR);
	 m_isHot = false;
	 UnisonBarPanel * barPanel = (UnisonBarPanel*)FindWindowById(m_current_panel, this);
	 if(barPanel)
	 {
	    barPanel->Expand(!barPanel->IsExpanded());
		barPanel->Refresh();
		Layout();
	 }
	 m_current_panel = wxID_ANY;
  }
}
void UnisonBarTender::Entering(UnisonBarButton *barButton, wxMouseEvent& event)
{
  int where = SashHitTest(barButton, event.GetX(), event.GetY());
  
  if(where == UBAR_SASH_HIT && !barButton->GetParentBarPanel()->IsLocked())
  {
	// use the global version so that all of our bar windows deal with the cursor
	SetCursor(m_sashCursorNS);
  } 
  else if(where == UBAR_TWIST_HIT)
  {
	// use the global version so that all of our bar windows deal with the cursor
	 SetCursor(m_handCursor);
	 m_isHot = true;
  }
}
void UnisonBarTender::Leaving(UnisonBarButton *barButton, wxMouseEvent& event)
{
  // use the global version so that all of our bar windows deal with the cursor
  SetCursor(*wxSTANDARD_CURSOR);
}

#define min(a,b) (a > b ? b : a)
#define max(a,b) (a > b ? a : b)

void UnisonBarTender::Dragging(UnisonBarButton *barButton, wxMouseEvent& event)
{
  if (m_dragMode && barButton)
  {
	//erase the old
	if (m_needsErase)
	{
	  DrawTracker(m_oldX, m_oldY);
	  m_needsErase =false;
	}
	// only draw the new if it is with in the size of this panel.
	UnisonBarPanel * barPanel = barButton->GetParentBarPanel();
	if(barPanel )
	{
	  // so look at the new values
	  int screenX =  event.GetX();
	  int screenY = event.GetY();
	  int sashHeight = barPanel->GetSashHeight();
	  wxPoint pt = barPanel->GetPosition();
	  wxSize uniWindowSize = GetSize();

	  // the minimum y is at the bottom of the previous panel's sash
	  int min_y = max(barPanel->GetPreviousBarPosition()+sashHeight,sashHeight);
	  // the maximum y is at the bottom of this bar or bottom of the window
	  int max_y = min(pt.y + barPanel->GetSize().GetHeight()-sashHeight, 
					  uniWindowSize.GetHeight()-sashHeight);

	  // can't drag past the last (m-n)*sashHeight at the bottom,
	  // cant drag past the first n*sashHeight at the top.
	  if(screenY < min_y || screenY > max_y)
	  {
		m_needsErase = true;
		DrawTracker(m_oldX, m_oldY);
		return;
	  }
	  // draw the new
	  m_needsErase = true;
	  DrawTracker(event.GetX(), event.GetY());
	  m_oldX = event.GetX();
	  m_oldY = event.GetY();
	}
  }
}
// Draw the sash tracker (for whilst moving the sash)
void UnisonBarTender::DrawTracker(int x, int y)
{
    int w, h;
    GetClientSize(&w, &h);

    wxScreenDC screenDC;
    int x1, y1;
    int x2, y2;

	x1 = x; y1 = 2;
	x2 = x; y2 = h-2;

	x1 = 2; y1 = y;
	x2 = w-2; y2 = y;

	if ( y1 > h )
	{
		y1 = h;
		y2 = h;
	}
	else if ( y1 < 0 )
	{
		y1 = 0;
		y2 = 0;
	}

    ClientToScreen(&x1, &y1);
    ClientToScreen(&x2, &y2);

    screenDC.SetLogicalFunction(wxINVERT);
    screenDC.SetPen(m_sashTrackerPen);
    screenDC.SetBrush(*wxTRANSPARENT_BRUSH);
    screenDC.DrawLine(x1, y1, x2, y2);

    screenDC.SetLogicalFunction(wxCOPY);
}


int UnisonBarTender::SashHitTest(UnisonBarButton *barButton, int x, int y)
{
  if(barButton)
  {
	wxRect screenRect = barButton->GetRect();
	if(x >= 0 && x < 20 && y >= 0 && y <20)
	{
	  return UBAR_TWIST_HIT;
	}
	else if(screenRect.Contains(x,y))
	{
	  return UBAR_SASH_HIT;
	}
  }
  return UBAR_NO_HIT;
}
void UnisonBarTender::OnMouseEvent(wxMouseEvent& event)
{
  if(event.LeftUp())
  {
	// note that if we have the mouse, all of the mouse events come to this window.
	// so, the mouse up will come here so here is where we must release it.... otherwise it is
	// the grab of death redeux
	// Release mouse and unset the cursor
	if (m_dragMode)
	{
	  ReleaseMouse();
	  m_dragMode = false;

	  SetCursor(*wxSTANDARD_CURSOR);
	  m_isHot = false;

	  //DrawTracker(m_oldX, m_oldY);
	  Refresh(); // MEM 2009-03-27 Just redraw this whole window instead of just the sash

	  // move the panel here
	  UnisonBarPanel * barPanel = (UnisonBarPanel*)FindWindowById(m_current_panel, this);
	  if(barPanel && !barPanel->IsLocked() )
	  {
		if(abs(m_oldY - m_startY) > 3)
		{
		  barPanel->SetSashPosition((float)m_oldY/(float)GetSize().GetHeight());
		}
		Layout();
	  }
	  m_current_panel = wxID_ANY;
	}
	else if(m_isHot)
	{
	   SetCursor(*wxSTANDARD_CURSOR);
	   m_isHot = false;
	  // move the panel here
	   UnisonBarPanel * barPanel = (UnisonBarPanel*)FindWindowById(m_current_panel, this);
	   if(barPanel)
	   {
		 barPanel->Expand(!barPanel->IsExpanded());
		 barPanel->Refresh();
		 Layout();
	   }
	   m_current_panel = wxID_ANY;
	}
  }
  else if(event.Dragging())
  {
	UnisonBarPanel * barPanel = (UnisonBarPanel*)FindWindowById(m_current_panel, this);
	UnisonBarButton * barButton = barPanel->GetBarButton();
	Dragging( barButton, event);
  }

  event.Skip();
}

// 144867 vsargsya 2014_08_27
void UnisonBarTender::OnScroll(wxScrollEvent& event)
{
	event.Skip(false);
}

//#define DO_MINE
//---------------------------------------------------------------------------
// BarSizer
//---------------------------------------------------------------------------
IMPLEMENT_CLASS(BarSizer, wxBoxSizer)

BarSizer::BarSizer(  )
    : wxBoxSizer( wxVERTICAL )
{
}

void BarSizer::RecalcSizes()
{
	if (m_children.GetCount() == 0)
		return;

	// set up our arrays to track the expectations
	wxArrayInt expectedSashPosition;
	wxArrayInt windowExpanded;

	// first pass stores the expectations
	wxPoint pt( m_position );
	int num_children = m_children.GetCount();
	int num_expanded = 0;
	int sash_height =  0;
	wxSizerItemList::compatibility_iterator node = m_children.GetFirst();
	while (node)
	{
		wxSizerItem *item = node->GetData();
		if(item->IsShown() &&item->IsWindow()&& item->GetWindow() 
			&& item->GetWindow()->IsKindOf(CLASSINFO(UnisonBarPanel)))
		{
			UnisonBarPanel * bar = (UnisonBarPanel *)item->GetWindow();
			sash_height = bar->GetSashHeight();
			bool expanded = bar->IsExpanded();
			num_expanded +=  expanded ? 1 : 0;
			windowExpanded.Add((int)expanded);

			int sash_position = lrintf(floor(bar->GetSashPosition()*m_size.GetHeight()));
			int expected_bar_height = bar->GetSize().GetHeight();

			if(!expanded && windowExpanded.GetCount() == num_children)
			{
				// if the last bar is collapsed, then we stick it on the bottom. Update the 
				// expected sash position and height to indicate that.
				sash_position = m_size.GetHeight() - sash_height;
			}
			expectedSashPosition.Add(sash_position);
		}
		node = node->GetNext();
	}

	// special case .. 
	if(num_expanded == 1 && windowExpanded[0])
	{
	  // fix all others small at the bottom. it won't happen naturally
	  for(int ii = num_children - 1, factor = 1; ii > 0; ii--, factor++)
	  {
		expectedSashPosition[ii] = m_size.GetHeight() - factor * sash_height;
	  }
	}

	int expectedIndex = 0; // index into our expectations
	int current_y_pos = 0;  // current y position cursor  <<== sash goes here!
	int next_y_pos = 0;    // the next y position cursor
	int previousHeight = 0;   // need this to tell the bar what is before it
	node = m_children.GetFirst();
    while (node)
    {
        wxSizerItem     *item = node->GetData();

        if (item->IsShown())
        {
            wxSize size( item->GetMinSizeWithBorder() );
			wxCoord height = size.y;

		    if(item->IsWindow()&& item->GetWindow() 
			   && item->GetWindow()->IsKindOf(CLASSINFO(UnisonBarPanel)))
			{
			  next_y_pos = expectedIndex >= expectedSashPosition.GetCount()-1
							? m_size.GetHeight() : expectedSashPosition[expectedIndex+1];

              height = windowExpanded[expectedIndex]? next_y_pos - current_y_pos: sash_height;
			  expectedIndex++;

			  UnisonBarPanel * barPanel = (UnisonBarPanel*)item->GetWindow();
			  barPanel->SetPreviousBarPosition(current_y_pos - previousHeight);
			}

			wxPoint child_pos( pt );
			wxSize  child_size( size.x, height );

			if (item->GetFlag() & (wxEXPAND | wxSHAPED))
				child_size.x = m_size.x;

			item->SetDimension( child_pos, child_size );

			current_y_pos += height;
			pt.y += height;
			previousHeight = height;
        }

        node = node->GetNext();
    }
}

wxSize BarSizer::CalcMin()
{
    if (m_children.GetCount() == 0)
        return wxSize();

    m_stretchable = 0;
    m_minWidth = 0;
    m_minHeight = 60;
    m_fixedWidth = 0;
    m_fixedHeight = 0;

    // precalc item minsizes and count proportions
    wxSizerItemList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        wxSizerItem *item = node->GetData();
        if ( item->IsShown() )
        {
		  item->CalcMin();  // result is stored in the item

		  m_stretchable += item->GetProportion();
        }

        node = node->GetNext();
    }

    // Total minimum size (width or height) of sizer
    int maxMinSize = 0;
    node = m_children.GetFirst();
    while (node)
    {
        wxSizerItem *item = node->GetData();

        if (item->IsShown() && item->GetProportion() != 0)
        {
            int stretch = item->GetProportion();
            wxSize size( item->GetMinSizeWithBorder() );
            int minSize;

            // Integer division rounded up is (a + b - 1) / b
            // Round up needed in order to guarantee that all
            // all items will have size not less then their min size
            minSize = ( size.y*m_stretchable + stretch - 1)/stretch;

            if (minSize > maxMinSize)
                maxMinSize = minSize;
        }
        node = node->GetNext();
    }

    // Calculate overall minimum size
    node = m_children.GetFirst();
    while (node)
    {
        wxSizerItem *item = node->GetData();

        if (item->IsShown())
        {
            wxSize size( item->GetMinSizeWithBorder() );
            if (item->GetProportion() != 0)
            {
                size.y = (maxMinSize*item->GetProportion())/m_stretchable;
            }
            else
            {
				m_fixedHeight += size.y;
				m_fixedWidth = wxMax( m_fixedWidth, size.x );
            }

			m_minHeight += size.y;
			m_minWidth = wxMax( m_minWidth, size.x );
        }
        node = node->GetNext();
    }

    return wxSize( m_minWidth, m_minHeight );
}



//////////////////////////////////////////////////////////////////
//////////////       U N I S O N  L I S T       //////////////////
//////////////////////////////////////////////////////////////////

IMPLEMENT_CLASS( UnisonListCtrl, wxListCtrl )



UnisonListCtrl::UnisonListCtrl( wxWindow *parent,
				const wxWindowID id,
				const wxPoint& pos,
				const wxSize& size,
				signed int style,
				ewView *view )
                   : wxListCtrl (parent, id, pos, size, style), 
		     m_view(view),
		     m_iconnumber(),
		     m_imagelist(NULL)
{
	m_blank_row_attr.SetTextColour(*wxLIGHT_GREY);
	// in a derived class, the m_imagelist can be initialized here
}


ewDocument *UnisonListCtrl::GetDocument() 
{
  return GetView()?GetView()->GetDocument(): NULL;
}

/** Selects or unselects all list entries, 
    @param enable true means select all, false means unselect all
*/
void UnisonListCtrl::SetSelectAll(bool enable)
{
  int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
  int state = enable ? wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED : 0;
  int num_items = GetItemCount();

  for(int ii = 0; ii < num_items; ii++)
  {
    SetItemState(ii, state, mask);
  }
}

/** select all items in the given range, unselect those 
    not in the range
    @param from_item is the starting index in the list
    @param num is the number of following indexes to act upon
*/
void  UnisonListCtrl::SelectRange(int from_item, int num)
{
  int mask = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;
  int state = wxLIST_STATE_FOCUSED | wxLIST_STATE_SELECTED;

  int num_items = GetItemCount();
  if(num_items > 0 && num > 0 && from_item >= 0 && from_item+num >= 0 && from_item+num < num_items)
  {
    for(int ii = 0; ii < num_items; ii++)
    {
     SetItemState(ii, (ii >= from_item && ii < (from_item+num)) ? state : 0, mask);
    }
  }
}
 
/** returns an array of int of the selected items indices
 *  note that this assumes the last item is the dummy row */
int UnisonListCtrl::GetSelections(wxArrayInt& itemList)
{
  signed int item = -1;
  for(;;)
  {
    item = GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1 || item == GetItemCount()-1){
      break;
    }
    itemList.Add(item); // collect the entries
  }
  return itemList.GetCount();
}





//=========================================================================
//
// site toggle for test editor
//
//=========================================================================

#include <wx/gdicmn.h>

#define STOFF 4

// ==========================================================================
// event table (the events siteToggle ** RECEIVES **)
// ==========================================================================

BEGIN_EVENT_TABLE(siteToggle,wxControl)
	EVT_PAINT(siteToggle::OnPaint)
	EVT_LEFT_DOWN(siteToggle::OnLeftClick)
END_EVENT_TABLE()
	// note that "LEFT_DOWN" isn't really the same as a left click
	// (a LEFT_DOWN followed by a LEFT_UP with the mouse over the
	// control for both events). That said, unless the control must
	// process double click and/or drag events, treating "down" as
	// a "click" is usually sufficient (and much eaisier).

// ==========================================================================
// implemetation
// ==========================================================================

IMPLEMENT_DYNAMIC_CLASS(siteToggle,wxControl)

//------------------------------------------------------------------------
// public functions
//------------------------------------------------------------------------
  siteToggle::siteToggle()
    : wxControl(),
      m_signal(EW_SITE_INACTIVE),
      m_solo(EW_SOLO_OFF),
      m_down(1),
      m_maxstates(1)	
{
  // Default constructor.
  Init();
}

//------------------------------------------------------------------------
#ifdef UNUSED_IDE_LIB_CODE
siteToggle::siteToggle(wxWindow* parent,
		       wxWindowID id,
		       const wxString& label,
		       const wxPoint& pos,
		       const wxSize& size,
		       long style,
		       const wxValidator& val)
  : wxControl(),
    m_signal(EW_SITE_INACTIVE),
    m_solo(EW_SOLO_OFF),
    m_down(1),
    m_maxstates(1)	
{
  // Constructor, creating and showing a toggle.
  Init();
  Create(parent,id,label,pos,size,style,val);
}
#endif // UNUSED_IDE_LIB_CODE

//------------------------------------------------------------------------
siteToggle::~siteToggle()
{
  //Destructor, destroying the toggle. Nothing needed in this case.
}

//------------------------------------------------------------------------
#ifdef UNUSED_IDE_LIB_CODE
bool siteToggle::Create(wxWindow* parent,
			wxWindowID id,
			const wxString& label,
			const wxPoint& pos,
			const wxSize& size,
			long style,
			const wxValidator& val)
{
  // Creates the toggle for two-step construction.
  
  style |= wxNO_BORDER;
  // wxMSW will add a simple border otherwise
  // not required for wxGTK
  
  wxControl::Create(parent,id,pos,size,style,val );
  // note that the wxControl (but not the wxWindow) has already
  // been constructed by one of the two constructors above
  // *prior* to this call (otherwise, this fuction
  // (wxControl::Create()) wouldn't exist to be called!).
  
  SetLabel(label);
  // SetLabel() from the wxControl class
  // in wxMSW, wxControl re-uses the wxWindow label variable
  // while wxGTK actually stores a second variable directly
  // in wxControl. As a result, calling this before the
  // wxControl::Create() call in wxMSW has no effect and
  // the label will *NOT* be set until a subsequent
  // SetLabel() call is issued!
  
  if (size == wxDefaultSize) SetSize(DoGetBestSize());
  // SetSize() from the wxWindow class
  // since the DoGetBestSize() routine uses the label
  // to determine the size, need to call this manually
  // after SetLabel() is called.
  
  SetBackgroundColour(parent->GetBackgroundColour());
  SetForegroundColour(parent->GetForegroundColour());
  SetFont(parent->GetFont());
  // in wxMSW the default yields a white background and black
  // foreground while wxGTK follows the parent's settings. Of
  // course, one really shouldn't assume any particular
  // behavior constructing a "custom" control, but rather,
  // should explicitly set things as desired. In this case,
  // these characteristics are set equal to the parent's.
  
  return (TRUE);
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
//------------------------------------------------------------------------
int siteToggle::GetValue() const
{
  return (m_down); // Gets the state of the toggle : 0 means off.
}
#endif // UNUSED_IDE_LIB_CODE

//------------------------------------------------------------------------
#ifdef UNUSED_IDE_LIB_CODE
void siteToggle::SetValue(const int state)
{
  m_down = state; // Sets the toggle to the given state : 0 means off, >0 = on-ish 
  Refresh(); // Refresh() from the wxWindow class
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
int siteToggle::GetSignal() const { return m_signal; } // Gets the state of the signal.
#endif // UNUSED_IDE_LIB_CODE
#ifdef UNUSED_IDE_LIB_CODE
void siteToggle::SetSignal(const int state)  // Sets the signal to the given state 
{
  m_signal = state;
  Refresh(); // Refresh() from the wxWindow class
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
void siteToggle::SetSolo( int state )  
{
  m_solo = state;
  Refresh(); // Refresh() from the wxWindow class
}
#endif // UNUSED_IDE_LIB_CODE

#ifdef UNUSED_IDE_LIB_CODE
int siteToggle::GetSolo() const { return m_solo; } // Gets the state of the signal.
#endif // UNUSED_IDE_LIB_CODE

//------------------------------------------------------------------------
void siteToggle::OnLeftClick(wxMouseEvent&  event )
{
  // Changes the state of the toggle and repaints the window.
  // Then, sends out the wxEVT_COMMAND_CUSTOM_TOGGLED event.
  
  if ( event.AltDown() ) // alt was down -- clear all -- caught by OS :(
    {
      m_signal = EW_SITE_INACTIVE;      // coloring for the signal area of the control
      m_solo = EW_SOLO_OFF;        // coloring for the signal area of the control
      Refresh(); // Refresh() from the wxWindow class      
    }
  else if ( event.ControlDown() ) // ctrl was down -- inc solo
    {
      m_solo++;

      if (m_solo == EW_SOLO ) // automagic...
	m_down = 1;

      if (m_solo> EW_NOTSOLO) 
	{
	  m_signal = EW_SITE_ACTIVE;      // coloring for the signal area of the control
	  m_solo = EW_SOLO_OFF; 
	}
      wxCommandEvent eventOut(wxEVT_COMMAND_SITE_TOGGLED,GetId());
      if (m_down>0) eventOut.SetInt(wxCUSTOM_SITE_IS_DOWN);
      else eventOut.SetInt(wxCUSTOM_SITE_IS_UP);      
      ProcessEvent(eventOut);			
      Refresh(); // Refresh() from the wxWindow class
    }
  else if (event.ShiftDown() ) // shift was down -- inc signal
    {
      m_signal++; 
      if (m_signal> EW_SITE_ACTIVE )// EW_SITE_SHOWN)
	m_signal = EW_SITE_UNKNOWN; 
      Refresh(); // Refresh() from the wxWindow class
    }
  else
    {
      m_down++;
      
      // do state limiting here
      if ( m_down > m_maxstates ) m_down = 0;
      
      Refresh(); // Refresh() from the wxWindow class
      
      wxCommandEvent eventOut(wxEVT_COMMAND_SITE_TOGGLED,GetId());
      // GetId() from the wxWindow class
      
      if (m_down>0) eventOut.SetInt(wxCUSTOM_SITE_IS_DOWN);
      else eventOut.SetInt(wxCUSTOM_SITE_IS_UP);
      // For more complex event handling, you can derive a class from
      // wxCommandEvent and provide the additional functionality needed.
      // As is, wxCommandEvent provides set & get functions for int,
      // wxString, and void * types (as well as some internal types
      // used in the stock wxWindows controls (wxCheckBox, etc)).
      
      ProcessEvent(eventOut);			
      // ProcessEvent() from the wxEvtHandler class
      // this call will actually send out the event 
    }
}

//------------------------------------------------------------------------	
void siteToggle::OnPaint(wxPaintEvent& WXUNUSED(event))
{
  
  // use static wxColour GetColour(wxSystemColour index) for things
  // options are :
  // wxSYS_COLOUR_SCROLLBAR           The scrollbar grey area. 
  // wxSYS_COLOUR_BACKGROUND          The desktop colour. 
  // wxSYS_COLOUR_ACTIVECAPTION       Active window caption. 
  // wxSYS_COLOUR_INACTIVECAPTION     Inactive window caption. 
  // wxSYS_COLOUR_MENU                Menu background. 
  // wxSYS_COLOUR_WINDOW              Window background. 
  // wxSYS_COLOUR_WINDOWFRAME         Window frame. 
  // wxSYS_COLOUR_MENUTEXT            Menu text. 
  // wxSYS_COLOUR_WINDOWTEXT          Text in windows. 
  // wxSYS_COLOUR_CAPTIONTEXT         Text in caption, size box and scrollbar arrow box. 
  // wxSYS_COLOUR_ACTIVEBORDER        Active window border. 
  // wxSYS_COLOUR_INACTIVEBORDER      Inactive window border. 
  // wxSYS_COLOUR_APPWORKSPACE        Background colour MDI applications. 
  // wxSYS_COLOUR_HIGHLIGHT           Item(s) selected in a control. 
  // wxSYS_COLOUR_HIGHLIGHTTEXT       Text of item(s) selected in a control. 
  // wxSYS_COLOUR_BTNFACE             Face shading on push buttons. 
  // wxSYS_COLOUR_BTNSHADOW           Edge shading on push buttons. 
  // wxSYS_COLOUR_GRAYTEXT            Greyed (disabled) text. 
  // wxSYS_COLOUR_BTNTEXT             Text on push buttons. 
  // wxSYS_COLOUR_INACTIVECAPTIONTEXT Colour of text in active captions. 
  // wxSYS_COLOUR_BTNHIGHLIGHT        Highlight colour for buttons (same as wxSYS_COLOUR_3DHILIGHT). 
  // wxSYS_COLOUR_3DDKSHADOW          Dark shadow for three-dimensional display elements. 
  // wxSYS_COLOUR_3DLIGHT             Light colour for three-dimensional display elements. 
  // wxSYS_COLOUR_INFOTEXT            Text colour for tooltip controls. 
  // wxSYS_COLOUR_INFOBK              Background colour for tooltip controls. 
  // wxSYS_COLOUR_DESKTOP             Same as wxSYS_COLOUR_BACKGROUND. 
  // wxSYS_COLOUR_3DFACE              Same as wxSYS_COLOUR_BTNFACE. 
  // wxSYS_COLOUR_3DSHADOW            Same as wxSYS_COLOUR_BTNSHADOW. 
  // wxSYS_COLOUR_3DHIGHLIGHT         Same as wxSYS_COLOUR_BTNHIGHLIGHT. 
  // wxSYS_COLOUR_3DHILIGHT           Same as wxSYS_COLOUR_BTNHIGHLIGHT. 
  // wxSYS_COLOUR_BTNHILIGHT          Same as wxSYS_COLOUR_BTNHIGHLIGHT. 
  
  wxPaintDC dc((wxWindow *) this);
  int ww=0, hh=0;
  
  GetSize(&ww,&hh); // GetSize() from the wxWindow class
  wxBrush brush(GetBackgroundColour(),wxSOLID); // GetBackgroundColour() from the wxWindow class
  
  // set the DC's brushes, font, and text background colour
  dc.SetBackground(brush); // brush for dc.Clear()
  dc.SetBrush(brush);
  dc.SetTextBackground(GetBackgroundColour()); 	// GetBackgroundColour() from the wxWindow class

  dc.SetFont(GetFont()); 	// GetFont() from the wxWindow class
  
  // make a small font ...
  wxFont f1 ( 6,                   // int pointSize,
	     wxFONTFAMILY_DEFAULT, // wxFontFamily family,
	     wxFONTSTYLE_NORMAL,   // int style, 
	     wxFONTWEIGHT_NORMAL,  // wxFontWeight weight, 
	     false,                //  const bool underline = false, 
	     "",                   //  const wxString& faceName = "", 
	     wxFONTENCODING_DEFAULT ); //  wxFontEncoding encoding = wxFONTENCODING_DEFAULT)

  if ( f1.Ok() )
    dc.SetFont (f1);
  
  // calculate the position for the text (label) = centered on the control
  int tw=0, th=0, tx=0/*, ty=0*/;
  dc.GetTextExtent(GetLabel(),&tw,&th);  	// GetLabel() from the wxControl class
  tx = (ww - tw) / 2;	// yes, x and/or y can be negative and then the text will
  //ty = th; // (hh - th) / 2; 	// get clipped at both ends by the DC
  
  //	dc.BeginDrawing();  // start the actual drawing
  
  dc.Clear(); // erase the window area, clear the window to brush colour

  wxColourDatabase mycolors;

  wxBrush brush1( *wxBLACK, wxSOLID); 
  wxPen pen1( *wxBLACK ); 
  dc.SetBrush(brush1);
  dc.SetPen(pen1);
  
  if ( IsEnabled()) // go further  -- IsEnabled() from the wxWindow class
    { 
      // draw main rect 
      if (m_solo == EW_SOLO_OFF) // not soloing, look in signal for color
	{
	  switch ( m_signal )
	    {
	    case EW_SITE_INACTIVE : 
	      brush1.SetColour ( GetBackgroundColour() );
	      pen1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT ) );
	      break;
	    case EW_SITE_ACTIVE :
	      brush1.SetColour ( mycolors.Find("YELLOW") );
	      // brush1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT)  );
	      pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	      break;
// 	    case EW_SITE_SHOWN :
// 	      brush1.SetColour ( mycolors.Find("ORANGE") );
// 	      pen1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
// 	      break;
	    default: // dont know ...
	      brush1.SetColour ( mycolors.Find("MAGENTA") );
	      pen1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	      break;
	    }
	}
      else if (m_solo == EW_SOLO ) // we are the solo control
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );
	  //  brush1.SetColour ( mycolors.Find("MAROON") );
	  pen1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	}
      else if (m_solo == EW_NOTSOLO ) // we are not the solo contrl
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT ) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	}
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      //dc.DrawRoundedRectangle(0, 0, ww, hh, 4.0);
      dc.DrawRectangle(0, 0, ww, hh);
      
      // draw on/off rect
      if (m_down == 0)
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT) );
	}
      else
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );
	  pen1.SetColour (wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHT) );
	}
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      //dc.DrawRoundedRectangle(STOFF, STOFF, ww-(STOFF*2), th+STOFF, 4.0);
      dc.DrawRectangle(STOFF, STOFF, ww-(STOFF*2), th+STOFF);

      // draw text
      if (m_solo == EW_SOLO_OFF || m_solo == EW_SOLO ) // not soloing, just do select
	{
	  if (m_down == 0)
	    {
	      dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );  
	    }
 	  else
	    {
	      dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT) );  
	    }
	}
      else if (m_solo == EW_NOTSOLO ) // we are not the solo contrl
	{
	  dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT) );  
	}
       dc.DrawText ( GetLabel(), tx, STOFF+2 );
    }
   else // control is disabled, draw it so
    {	
      // draw main rect 
      brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
      pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      dc.DrawRoundedRectangle(0, 0, ww, hh, 4.0);
      
      // draw on/off rect
      if (m_down == 0)
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
	}
      else
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER) );
	}
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      dc.DrawRoundedRectangle(2, 2, ww-4, th+4, 4.0);
      
      // draw text
      brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT) );
      pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT) );
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      dc.DrawText ( GetLabel(), 6, 4+th );
      
      // wxSYS_COLOUR_ACTIVEBORDER        Active window border. 
      // wxSYS_COLOUR_INACTIVEBORDER      Inactive window border. 
      // draw border???
    }
   
  //	dc.EndDrawing(); // end of drawing
}


//------------------------------------------------------------------------
// protected functions
//------------------------------------------------------------------------
wxSize siteToggle::DoGetBestSize() const
{
  // overrided wxControl::DoGetBestSize()
  // calculates the "minimum" window size depending on the control's label
  
  //int ww = 19, hh = 32;
  int ww = 24, hh = 32;
   //int ww = 31, hh = 31;
// dont calc, just do it.
//   wxClientDC dc((wxWindow *) this);
//   dc.SetFont(GetFont()); // GetFont() from wxWindow class
//   dc.GetTextExtent(GetLabel(),&w,&h); // GetLabel() from the wxControl class
//   w += 16; 
//   h += 8; // some padding around the text + 4 for the button borders	
//   h *= 2; 
  return (wxSize(ww,hh));	
}

//------------------------------------------------------------------------
// private functions
//------------------------------------------------------------------------
void siteToggle::Init()
{
  // "standard" Init() function
  
}


//=========================================================================
//
// site toggle for SV Viewer
//
// the bigger (signal) area 
//    is bkg color if there isnt any data for site (EW_SIGNAL_EMPTY)
//    is yellow if there is data for that site (EW_SIGNAL_DATA)
//    is bkg col for non-solo site ()
//    is select color for solo site ().
// the center dot (value) 
//    is select color if that site is being viewed. (value=true)
//    is bkg color if not. (value=false) 
//    is unchanged if soloed, though you shouldnt be able to solo
//              an unselected sit...
// the solo function is SHIFT+MB1, any other click turns it off
//   with that, the single solo site is all select color, the rest of 
//   the sites have the bigger area be BG, and the center dot retains 
//   its un/selected state coloring.
//
//=========================================================================
// EW_SIGNAL_UNKNOWN
// EW_SIGNAL_EMPTY
// EW_SIGNAL_DATA


// ==========================================================================
// event table (the events svSite ** RECEIVES **)
// ==========================================================================

BEGIN_EVENT_TABLE(svSite,wxControl)
	EVT_PAINT(svSite::OnPaint)
	EVT_LEFT_DOWN(svSite::OnLeftClick)
END_EVENT_TABLE()
	// note that "LEFT_DOWN" isn't really the same as a left click
	// (a LEFT_DOWN followed by a LEFT_UP with the mouse over the
	// control for both events). That said, unless the control must
	// process double click and/or drag events, treating "down" as
	// a "click" is usually sufficient (and much eaisier).

// ==========================================================================
// implemetation
// ==========================================================================

IMPLEMENT_DYNAMIC_CLASS(svSite,wxControl)

//------------------------------------------------------------------------
// public functions
//------------------------------------------------------------------------
  svSite::svSite()
    : wxControl(),
      m_signal(EW_SIGNAL_EMPTY),
      m_solo(EW_SOLO_OFF),
      m_down(1),
      m_maxstates(1),
      m_view(NULL)
{
  // Default constructor.
  Init();
}

//------------------------------------------------------------------------
svSite::svSite(wxWindow* parent,
		       wxWindowID id,
		       const wxString& label,
		       const wxPoint& pos,
		       const wxSize& size,
		       signed int style,
		       const wxValidator& val)
  : wxControl(),
    m_signal(EW_SIGNAL_EMPTY),
    m_solo(EW_SOLO_OFF),
    m_down(1),
    m_maxstates(1),
    m_view(NULL),
    m_selectbrush()
{
  // Constructor, creating and showing a toggle.
  Init();
  Create(parent,id,label,pos,size,style,val);
}

//------------------------------------------------------------------------
svSite::~svSite()
{
  //Destructor, destroying the toggle. Nothing needed in this case.
}

ewView *svSite::GetContext() 
{
  return m_view;
}

void svSite::SetContext ( ewView *value ) 
{
  m_view = value;
}

//------------------------------------------------------------------------
bool svSite::Create(wxWindow* parent,
			wxWindowID id,
			const wxString& label,
			const wxPoint& pos,
			const wxSize& size,
			signed int style,
			const wxValidator& val)
{
  // Creates the toggle for two-step construction.
  
  style |= wxNO_BORDER;
  // wxMSW will add a simple border otherwise
  // not required for wxGTK
  
  wxControl::Create(parent,id,pos,size,style,val );
  // note that the wxControl (but not the wxWindow) has already
  // been constructed by one of the two constructors above
  // *prior* to this call (otherwise, this fuction
  // (wxControl::Create()) wouldn't exist to be called!).
  
  SetLabel(label);
  // SetLabel() from the wxControl class
  // in wxMSW, wxControl re-uses the wxWindow label variable
  // while wxGTK actually stores a second variable directly
  // in wxControl. As a result, calling this before the
  // wxControl::Create() call in wxMSW has no effect and
  // the label will *NOT* be set until a subsequent
  // SetLabel() call is issued!
  
  if (size == wxDefaultSize) SetSize(DoGetBestSize());
  // SetSize() from the wxWindow class
  // since the DoGetBestSize() routine uses the label
  // to determine the size, need to call this manually
  // after SetLabel() is called.
  
  SetBackgroundColour(parent->GetBackgroundColour());
  SetForegroundColour(parent->GetForegroundColour());
  SetFont(parent->GetFont());
  // in wxMSW the default yields a white background and black
  // foreground while wxGTK follows the parent's settings. Of
  // course, one really shouldn't assume any particular
  // behavior constructing a "custom" control, but rather,
  // should explicitly set things as desired. In this case,
  // these characteristics are set equal to the parent's.
  
  // init default color of the signal area
  m_selectbrush.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );
  
  return (TRUE);
}

int svSite::GetValue() const
{
  return (m_down); // Gets the state of the toggle : 0 means off.
}

 void svSite::SetValue(const int state)
{
  m_down = state; // Sets the toggle to the given state : 0 means off, >0 = on-ish 
  if ( m_signal != EW_SIGNAL_DATA )
    m_down = 0; // you cant set a control that has no data/signal behind it

  Refresh(); // Refresh() from the wxWindow class
}

int svSite::GetSignal() const // Gets the state of the signal.
{
  return m_signal; 
} 

void svSite::SetSignal(const int state)  // Sets the signal to the given state 
{
  m_signal = state;
  Refresh(); // Refresh() from the wxWindow class
}

void svSite::SetSolo( int state )  
{
  m_solo = state;
  Refresh(); // Refresh() from the wxWindow class
}

int svSite::GetSolo() const // Gets the state of the signal.
{
  return m_solo; 
}  

void svSite::OnLeftClick(wxMouseEvent&  event )
{
  // Changes the state of the toggle and repaints the window.
  // Then, sends out the wxEVT_COMMAND_CUSTOM_TOGGLED event.
  
   if ( event.ShiftDown() ) 
    {
      m_solo++;
      
      if (m_solo == EW_SOLO ) // automagic...
	m_down = 1;
      
      if (m_solo > EW_NOTSOLO) 
	{
	  m_signal = EW_SIGNAL_DATA;      // coloring for the signal area of the control
	  m_solo = EW_SOLO_OFF; 
	}

      wxCommandEvent eventOut(wxEVT_COMMAND_SITE_TOGGLED, GetId() );
      if ( m_down>0 )
	eventOut.SetInt(wxCUSTOM_SITE_IS_DOWN);
      else 
	eventOut.SetInt(wxCUSTOM_SITE_IS_UP);      
      
      ProcessEvent(eventOut);			
      Refresh(); // Refresh() from the wxWindow class
    }
   // else if ( event.ControlDown() ) // ctrl was down at click time
   else 
    { 
      m_down++;

      if ( m_signal != EW_SIGNAL_DATA ) // behavior for sv viewer
	m_down = 0; // you cant set a control that has no data/signal behind it
      
      // do state limiting here
      if ( m_down > m_maxstates ) m_down = 0;
      
      Refresh(); // Refresh() from the wxWindow class
      
      wxCommandEvent eventOut(wxEVT_COMMAND_SITE_TOGGLED,GetId());
      // GetId() from the wxWindow class
      
      if (m_down > 0)
	eventOut.SetInt(wxCUSTOM_SITE_IS_DOWN);
      else 
	eventOut.SetInt(wxCUSTOM_SITE_IS_UP);
      // For more complex event handling, you can derive a class from
      // wxCommandEvent and provide the additional functionality needed.
      // As is, wxCommandEvent provides set & get functions for int,
      // wxString, and void * types (as well as some internal types
      // used in the stock wxWindows controls (wxCheckBox, etc)).
      
      ProcessEvent(eventOut);			
      // ProcessEvent() from the wxEvtHandler class
      // this call will actually send out the event 
    }
}

//------------------------------------------------------------------------	
void svSite::OnPaint(wxPaintEvent& WXUNUSED(event))
{
  
  // use static wxColour GetColour(wxSystemColour index) for things
  // options are :
  // wxSYS_COLOUR_SCROLLBAR           The scrollbar grey area. 
  // wxSYS_COLOUR_BACKGROUND          The desktop colour. 
  // wxSYS_COLOUR_ACTIVECAPTION       Active window caption. 
  // wxSYS_COLOUR_INACTIVECAPTION     Inactive window caption. 
  // wxSYS_COLOUR_MENU                Menu background. 
  // wxSYS_COLOUR_WINDOW              Window background. 
  // wxSYS_COLOUR_WINDOWFRAME         Window frame. 
  // wxSYS_COLOUR_MENUTEXT            Menu text. 
  // wxSYS_COLOUR_WINDOWTEXT          Text in windows. 
  // wxSYS_COLOUR_CAPTIONTEXT         Text in caption, size box and scrollbar arrow box. 
  // wxSYS_COLOUR_ACTIVEBORDER        Active window border. 
  // wxSYS_COLOUR_INACTIVEBORDER      Inactive window border. 
  // wxSYS_COLOUR_APPWORKSPACE        Background colour MDI applications. 
  // wxSYS_COLOUR_HIGHLIGHT           Item(s) selected in a control. 
  // wxSYS_COLOUR_HIGHLIGHTTEXT       Text of item(s) selected in a control. 
  // wxSYS_COLOUR_BTNFACE             Face shading on push buttons. 
  // wxSYS_COLOUR_BTNSHADOW           Edge shading on push buttons. 
  // wxSYS_COLOUR_GRAYTEXT            Greyed (disabled) text. 
  // wxSYS_COLOUR_BTNTEXT             Text on push buttons. 
  // wxSYS_COLOUR_INACTIVECAPTIONTEXT Colour of text in active captions. 
  // wxSYS_COLOUR_BTNHIGHLIGHT        Highlight colour for buttons (same as wxSYS_COLOUR_3DHILIGHT). 
  // wxSYS_COLOUR_3DDKSHADOW          Dark shadow for three-dimensional display elements. 
  // wxSYS_COLOUR_3DLIGHT             Light colour for three-dimensional display elements. 
  // wxSYS_COLOUR_INFOTEXT            Text colour for tooltip controls. 
  // wxSYS_COLOUR_INFOBK              Background colour for tooltip controls. 
  // wxSYS_COLOUR_DESKTOP             Same as wxSYS_COLOUR_BACKGROUND. 
  // wxSYS_COLOUR_3DFACE              Same as wxSYS_COLOUR_BTNFACE. 
  // wxSYS_COLOUR_3DSHADOW            Same as wxSYS_COLOUR_BTNSHADOW. 
  // wxSYS_COLOUR_3DHIGHLIGHT         Same as wxSYS_COLOUR_BTNHIGHLIGHT. 
  // wxSYS_COLOUR_3DHILIGHT           Same as wxSYS_COLOUR_BTNHIGHLIGHT. 
  // wxSYS_COLOUR_BTNHILIGHT          Same as wxSYS_COLOUR_BTNHIGHLIGHT. 
  
  wxPaintDC dc((wxWindow *) this);
  int ww=0, hh=0;
  
  GetSize(&ww,&hh); // GetSize() from the wxWindow class
  wxBrush brush(GetBackgroundColour(),wxSOLID); // GetBackgroundColour() from the wxWindow class
  
  // set the DC's brushes, font, and text background colour
  dc.SetBackground(brush); // brush for dc.Clear()
  dc.SetBrush(brush);
  dc.SetTextBackground(GetBackgroundColour()); // GetBackgroundColour() from the wxWindow class

  dc.SetFont(GetFont()); // GetFont() from the wxWindow class
  
  // make a small font ...
  wxFont f1 ( 6,                   // int pointSize,
	      wxFONTFAMILY_DEFAULT, // wxFontFamily family,
	      wxFONTSTYLE_NORMAL,   // int style, 
	      wxFONTWEIGHT_NORMAL,  // wxFontWeight weight, 
	      false,                //  const bool underline = false, 
	      "",                   //  const wxString& faceName = "", 
	      wxFONTENCODING_DEFAULT ); //  wxFontEncoding encoding = wxFONTENCODING_DEFAULT)
  
  if ( f1.Ok() )
    dc.SetFont (f1);
  
  // calculate the position for the text (label) = centered on the control
  int tw=0, th=0, tx=0/*, ty=0*/;
  dc.GetTextExtent(GetLabel(),&tw,&th);  	// GetLabel() from the wxControl class
  tx = (ww - tw) / 2;	// yes, x and/or y can be negative and then the text will
  //ty = th; // (hh - th) / 2; 	// get clipped at both ends by the DC
  
  // dc.BeginDrawing();  // start the actual drawing
  
  dc.Clear(); // erase the window area, clear the window to brush colour
  
  wxColourDatabase mycolors;
  
  wxBrush brush1( *wxBLACK, wxSOLID); 
  wxPen pen1( *wxBLACK ); 
  dc.SetBrush(brush1);
  dc.SetPen(pen1);
  
  if ( IsEnabled()) // go further  -- IsEnabled() from the wxWindow class
    { 
      // draw main rect 
      if ( m_solo == EW_SOLO_OFF) // not soloing, look in signal for color
	{
	  switch ( m_signal )
	    {
	    case EW_SIGNAL_EMPTY : 
	      brush1.SetColour ( GetBackgroundColour() );
	      pen1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT ) );
	      break;
	    case EW_SIGNAL_DATA :
	      brush1.SetColour ( mycolors.Find("YELLOW") );
	      pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	      break;
	    default: // dont know ...
	      brush1.SetColour ( mycolors.Find("MAGENTA") );
	      pen1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	      break;
	    }
	}
      else if (m_solo == EW_SOLO ) // we are the solo control
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );
	  //  brush1.SetColour ( mycolors.Find("MAROON") );
	  pen1.SetColour ( wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	}
      else if (m_solo == EW_NOTSOLO ) // we are not the solo contrl
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT ) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_BTNHIGHLIGHT) );
	}
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      //dc.DrawRoundedRectangle(0, 0, ww, hh, 4.0);
      dc.DrawRectangle(0, 0, ww, hh);
      
      // draw on/off rect
      if (m_down == 0)
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT) );
	}
      else
	{
	  brush1 = m_selectbrush; // 125069
	  //brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );
	  pen1.SetColour (wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHT) );
	}
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      //dc.DrawRoundedRectangle(STOFF, STOFF, ww-(STOFF*2), th+STOFF, 4.0);
      dc.DrawRectangle(STOFF, STOFF, ww-(STOFF*2), th+STOFF);

      // draw text
      if (m_solo == EW_SOLO_OFF || m_solo == EW_SOLO ) // not soloing, just do select
	{
	  if (m_down == 0)
	    {
	      dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );  
	    }
 	  else
	    {
	      dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT) );  
	    }
	}
      else if (m_solo == EW_NOTSOLO ) // we are not the solo contrl
	{
	  dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT) );  
	}
       dc.DrawText ( GetLabel(), tx, STOFF+2 );
    }
   else // control is disabled, draw it so
    {	
      // draw main rect 
      brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
      pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      dc.DrawRoundedRectangle(0, 0, ww, hh, 4.0);
      
      // draw on/off rect
      if (m_down == 0)
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_INACTIVEBORDER) );
	}
      else
	{
	  brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER) );
	  pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER) );
	}
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      dc.DrawRoundedRectangle(2, 2, ww-4, th+4, 4.0);
      
      // draw text
      brush1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT) );
      pen1.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT) );
      dc.SetBrush(brush1);
      dc.SetPen(pen1);
      dc.DrawText ( GetLabel(), 6, 4+th );
      
      // wxSYS_COLOUR_ACTIVEBORDER        Active window border. 
      // wxSYS_COLOUR_INACTIVEBORDER      Inactive window border. 
      // draw border???
    }
   
  //	dc.EndDrawing(); // end of drawing
}
 
// Sets the color for the select area 125069
void svSite::SetSelectColor (const wxString &str ) 
{
  if (str.IsEmpty())
    m_selectbrush.SetColour (wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT) );
  else
    m_selectbrush.SetColour ( str  );

}


//------------------------------------------------------------------------
// protected functions
//------------------------------------------------------------------------
wxSize svSite::DoGetBestSize() const
{
  // overrided wxControl::DoGetBestSize()
  // calculates the "minimum" window size depending on the control's label  
  //int ww = 19, hh = 32;
  int ww = 24, hh = 32;
  
  return (wxSize(ww,hh));	
}

//------------------------------------------------------------------------
// private functions
//------------------------------------------------------------------------
void svSite::Init()
{
  // "standard" Init() function
}

UnisonPrintout::UnisonPrintout(ewDocManager *docMgr, const wxString& title, wxString header_arg, wxString footer_arg) :
     wxPrintout(title), m_docMgr(docMgr), m_header(header_arg), m_footer (footer_arg), m_headerHeight(30), m_footerHeight(30), m_pageNumberHeight(30), m_font(11, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT)
{
}

//
// Return a wxRect representing the drawable area of the page minus the space
// used by the header, footer and page number.
wxRect UnisonPrintout::GetDrawRect ()
{
    SetScale();
    int width = m_pageRect.GetWidth();
    int height = m_pageRect.GetHeight() - m_headerHeight - m_footerHeight - m_pageNumberHeight;
    int x = m_pageRect.GetLeft();
    int y = m_pageRect.GetTop() + m_headerHeight;
    return wxRect(x, y, width, height);
}

//
// Print the header and footer to the DC
void UnisonPrintout::PrintHeaderFooter(int page)
{
    SetScale();
    wxDC *dc = GetDC();
    if (!dc) return;
    int countHeight = 0;
    int fontSize = 11;
    wxCoord width, height, descent, yLoc;

    wxFont origFont = dc->GetFont();
    dc->SetFont(m_font);

    if (!m_header.IsEmpty())
    {
	dc->DrawText (m_header, 0, 0); // margin is already figured into the origin of the device context, so we don't have 
                                       //  to worry about it.
    }
    if (true/*m_pageNumber*/)
    {
         wxString pageNumber = wxString::Format ("Page %d", page);
         dc->GetTextExtent(pageNumber, &width, &height, &descent);   // find the width of the page number
         yLoc = m_pageRect.GetBottom() - height - descent; // calculate the y location of the page number
         dc->DrawText (pageNumber, (m_pageRect.GetWidth() - width) / 2, yLoc); // center the page number
         countHeight = m_pageRect.GetBottom() - m_pageNumberHeight;
    }
    if (!m_footer.IsEmpty())
    {
	dc->GetTextExtent(m_footer, &width, &height, &descent); // get the height of the footer expression
	yLoc = countHeight - height - descent;                  // position footer at the bottom of the height allocated to it.
	dc->DrawText (m_footer, 0, yLoc);                       //  minus the height required to print the footer itself
    }
    dc->SetFont (origFont);
}

//
// Guaranteed to be before any other functions are called
void UnisonPrintout::SetScale()
{
    const wxPageSetupData *pageSetupData = NULL;
    if (m_docMgr)
    {   // get page setup data from the doc manager
        pageSetupData = m_docMgr->GetPageSetupData();
        MapScreenSizeToPageMargins (*pageSetupData);                 // set the userscale and margins
        m_pageRect = GetLogicalPageMarginsRect(*pageSetupData);      // get the drawable page area
    }

}


IMPLEMENT_CLASS ( UnisonSelectionDlog, wxDialog )
  
BEGIN_EVENT_TABLE(UnisonSelectionDlog, wxDialog )
END_EVENT_TABLE()

/** LtxGetMultipleSelection
 * multiple selection dialog with a cancel, none, all, ok button set.
 * parent - parent window to use
 * caption - dialog caption
 * message - dialog message
 * choices - array of strings to choose from
 * selected - input: array of indices indicating who is selected
 *            output: array of indices indicating who is now selected
 * newItem - String to be added by caller
 * size - size of the dialog
 * returns returns return code from dlg.ShowModal
 */
UnisonSelectionDlog::UnisonSelectionDlog(wxWindow *parent, const wxString& caption, const wxString& message, 
                             const wxArrayString& choices, wxArrayInt& selected,wxString& seed,
                             signed int style, const wxSize& size)
:wxDialog(parent, wxID_ANY, caption, wxDefaultPosition, size, wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
  m_textCtrl(NULL), m_choiceList(NULL)
{

  m_choiceList = new wxListCtrl ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                                  style | wxLC_REPORT | wxHSCROLL | wxVSCROLL | wxBORDER_SUNKEN |wxLC_NO_HEADER, 
                                  wxDefaultValidator, wxT("choiceList"));

  m_choiceList->InsertColumn(0, wxT("Items"));
  m_choiceList->SetColumnWidth(0, size.GetWidth()-15);

  for ( int itemIdx = 0; itemIdx < choices.GetCount(); itemIdx++)
  {
    wxString label = choices[itemIdx];
    m_choiceList->InsertItem(itemIdx, label);
  }

  // set check boxes on selected items
  wxArrayInt::iterator selectedIter;
  for (selectedIter = selected.begin(); selectedIter != selected.end(); ++selectedIter)
	{
    m_choiceList->SetItemState(*selectedIter, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED );
  }

  wxString gbfString = "V{ %w<                          ";
  gbfString +=         "  H{ 'Items:'  <spc>+}.lt+       "
		                   "  $1+,1:choiceList              ";
  gbfString += message;
  gbfString += "  [--].lr+:textString                    "
		           "  <hdiv>+                                "
               "  H{ [_CANCEL_] [_OK_]}.1a               "
		           " }+,1  														      ";

  wxGuiBuilder gbf( gbfString.c_str() );

  gbf << wxGbWindowStub(1, m_choiceList );
  gbf << wxGbTextCtrl(wxT("textString"), &m_textCtrl);

  if( gbf.Build(this, wxID_ANY))
  {
    SetMinSize( wxSize(100, 100) );
    SetSizer(gbf.GetSizer());
    Centre();

    m_textCtrl->SetWindowStyle(wxTE_PROCESS_ENTER);
    m_textCtrl->Connect(m_textCtrl->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
                      wxCommandEventHandler(UnisonSelectionDlog::OnTextEnter), NULL, this);
    m_choiceList->Connect(m_choiceList->GetId(), wxEVT_COMMAND_LIST_ITEM_ACTIVATED, 
                       wxListEventHandler(UnisonSelectionDlog::OnDoubleClick), NULL, this);
    m_choiceList->Connect(m_choiceList->GetId(), wxEVT_COMMAND_LIST_ITEM_SELECTED, 
                        wxListEventHandler(UnisonSelectionDlog::OnSelection), NULL, this);

    m_textCtrl->ChangeValue(seed);
    m_textCtrl->SetFocus();
    m_textCtrl->SelectAll();
  }
}

int UnisonSelectionDlog::GetSelections(wxArrayString& aSelections)
{
  signed int item = -1;
  for(;;)
  {
    item = m_choiceList->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1 || item > m_choiceList->GetItemCount()-1){
      break;
    }
    wxListItem info;
    info.SetId(item);
    info.SetColumn(0);

    if(m_choiceList->GetItem(info))
    {
      aSelections.Add(info.GetText()); // collect the entries
    }
  }
  return aSelections.GetCount();
}

int UnisonSelectionDlog::GetSelections(wxArrayInt& aSelections) 
{
  int num_selected = m_choiceList->GetSelectedItemCount();
  signed int item = -1;
  for(int sel = 0; sel < num_selected; sel++)
  {
    item = m_choiceList->GetNextItem(item, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
    if(item == -1)
    {
      break; // we're done
    }

    wxListItem info;
    info.SetId(item);
    info.SetColumn(0);

    if(m_choiceList->GetItem(info))
    {
      aSelections.Add(info.GetId());
    }
  }
  return aSelections.GetCount();
}

void UnisonSelectionDlog::OnTextEnter(wxCommandEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxTextCtrl)))
  {
    // just tell the dialog to close, nothing else needs to be done here
    EndModal(wxID_OK);
  }
}


void UnisonSelectionDlog::OnDoubleClick(wxListEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxListCtrl)))
  {
    wxListCtrl * listCtrl = (wxListCtrl *)eventobject;
    if(listCtrl->HasFlag(wxLC_SINGLE_SEL))
    {
      // then put the selected string into the text field
      wxArrayString aSelections;
      if (GetSelections(aSelections) <= 0)
      {
        return;
      }
      m_textCtrl->ChangeValue(aSelections[0]);
    }
    // just tell the dialog to close, nothing else needs to be done here
    EndModal(wxID_OK);
  }
}
void UnisonSelectionDlog::OnSelection(wxListEvent& event)
{
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(eventobject && eventobject->IsKindOf(CLASSINFO(wxListCtrl)))
  {
    wxListCtrl * listCtrl = (wxListCtrl *)eventobject;
    if(listCtrl->HasFlag(wxLC_SINGLE_SEL))
    {
      // then put the selected string into the text field
      wxArrayString aSelections;
      if (GetSelections(aSelections) <= 0)
      {
        return;
      }
      m_textCtrl->ChangeValue(aSelections[0]);
    }
  }
}


