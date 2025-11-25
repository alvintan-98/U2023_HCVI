////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/CutPaste.h> // sbadalya 151315 02-12-2014

#ifndef _PSETUP_TOOL_HXX
    #include "psetup.hxx"
#endif

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);

const char *CLOCK_TITLE = "Timing";

// both the clock instrument and sync sheets use these for knowing what column they are on
const int CLOCK_WAVEFORMREF_NAME_COL = 0;
const int CLOCK_PRIMARY_COL = CLOCK_WAVEFORMREF_NAME_COL+1;
const int CLOCK_TYPE_COL = CLOCK_PRIMARY_COL+1;
const int CLOCK_USER_VALUE_COL = CLOCK_TYPE_COL+1;
const int CLOCK_ACTUAL_COL = CLOCK_USER_VALUE_COL+1;
const int CLOCK_ERROR_COL = CLOCK_ACTUAL_COL+1;
const int CLOCK_DISABLECOMPRESSION_COL = CLOCK_ERROR_COL + 1;        //SPR161328 Add Disable Compression field to the PatternSetup Timing panel
const int CLOCK_WAVEFORMTABLES_COL = CLOCK_DISABLECOMPRESSION_COL+1;

const int CLOCK_NUM_COLUMNS = 7; // if this values change, update the array we send SetColMinWidths
const int SYNC_INSTR_NUM_COLUMNS = 6; //this value is added for SyncSheet and InstrumentSheet

// both the clock and sync sheets use these for their context menus
const int CLOCK_NAME_MENU = 0;
const int CLOCK_PP_MENU = 1;
const int CLOCK_EXPR_MENU = 2;
const int CLOCK_DISCOMPESS_MENU = 3;  //SPR161328 Add menu for Disable Compression field 
const int CLOCK_WFTS_MENU = 4;

const int CLOCK_DEFAULT_FREEZE_COL = 1;

const int CLOCK_SHEET_SIDE = 0;
const int CLOCK_INSTR_SIDE = 1;
const int CLOCK_SYNC_SIDE  = 2;

const int DEFAULT_INSTR_PERCENTAGE = 40;
const int DEFAULT_CLOCK_PERCENTAGE = 70;

const char * clock_headings[] =
{
    "Waveform Ref", "Primary", "Clock", "User Value", "Actual", "Error", "Disable Compression", "WaveformTables"    //SPR161328 Add Disable Compression field to the PatternSetup Timing panel
};
const char * instr_headings[] =
{
    "Instrument Pins", "Primary", " ", "User Value", "Actual", "Error"
};
const char * sync_headings[] =
{
    "Sync Name", "Primary", "Clock", "User Value", "Actual", "Error"
};

/// remove the heading row (decrement 1) and then each timeset index spans 5 rows
/// returns -1 on error
int ClockSheetAdapter::SSRowToObj(int ss_row)
{
    int normalized_row = ss_row-1;

    if(normalized_row >= 0)
    {
        normalized_row = normalized_row / 5;
    }
    return(normalized_row);
}


// node is just the cachetable row
// cachetable is akin to a fully expanded spreadsheet
/**********************************************************
* *
* *
* *       C L O C K   S H E E T  I N T E R F A C E
* *
* *
**********************************************************/

ClockSheet::ClockSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, 
                       int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, CLOCK_NUM_COLUMNS), 
    m_adapter(NULL), m_object_finder(NULL)
{
    // synchronize to the menu settings
    m_adapter = new  ClockSheetAdapter();

    m_icons = new pm_cache(sheet);
    m_icons->load_xpm_data ((char**) WAVEFORM_SET_XPM, WAVEFORM_SET_ICON );

    SetColMinWidth(50);

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    //int minWidths[CLOCK_NUM_COLUMNS] =
    //{80,  // Waveform Ref
    //    40,   // Primary Check box
    //    50,   // Clk Type
    //    50,   // User Value
    //    50,   // Actual
    //    50};  // Error
    //SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(CLOCK_DEFAULT_FREEZE_COL); // default freeze column

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

ClockSheet::~ClockSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;

    if(m_icons)
    {
        delete m_icons;
    }
}

void ClockSheet::EntryCellChange(int , int )
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    ClockEditor * ed = (ClockEditor*)GetEditor();
    if(ed == NULL){return;}

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager== NULL)  {return;}

    EW_EntryValue value;
    memset(&value, 0, sizeof(EW_EntryValue));

    value._entry_id = COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)COPY_MENU_ID, value._sensistive, True);

    value._entry_id = CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)CUT_MENU_ID, value._sensistive, True);

    value._entry_id = PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)PASTE_MENU_ID, value._sensistive, True);
}

Boolean ClockSheet::DoCustomCut()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if(!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
        {
            return False; // we'll not do anything w/ this
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;
    toCol++;

    // reverseDeleteSelected will recalculate the selected.
    if ( fromCol == CLOCK_WAVEFORMREF_NAME_COL && toCol >= CLOCK_WAVEFORMREF_NAME_COL)
    {
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name and flag for each selected row. this
        // creates the needed undo records.

        int groupId = undoList->GetUndoGroupID();

        if(m_adapter == NULL) { return True; } // shouldn't even have made it here...

        int fromMainRow = -1, toMainRow = -1;
        if(getSelectRegion(fromRow, toRow - 1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;
            for (int i = 0; i < num_rows; i++)
            {
                SetCellText(fromRow, CLOCK_WAVEFORMREF_NAME_COL, "", groupId, "Cut" ,True);
            }
        }

        RedrawAll();

        return True; // don't let it do the standard cut!!
    }

//  else if(fromCol >= CLOCK_WAVEFORMTABLES_COL && fromRow == toRow-1) // cut waveformtables
//  {
//      edit_copy_cb(GetWidget(), NULL, NULL);
//      int groupId = undoList->GetUndoGroupID();
//      int fromMainRow = -1, toMainRow = -1;
//
//      if(toCol > fromCol)
//      {
//          toCol--;
//          for (int iCol = toCol; iCol >= fromCol; iCol--)
//              SetCellText(fromRow, iCol, "", groupId, "Cut" ,True);
//
//          RedrawAll();
//      }
//
//      Unselect();
//      return True; // don't let it do the standard cut!!
//  }

    return False; // don't let it do the standard cut!!
}

Boolean ClockSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "ClockSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    else if (!EntryCell(fromRow, fromCol))
    {
        return False; // set an entry cell first
    }
    else
    {
        // entry cell set this
        toRow = fromRow;
        toCol = fromCol;
    }
    // single cell selection or no selection
    if(selection_type == SH_NO_SELECTION || 
       (fromRow == toRow && fromCol == toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }

    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "ClockSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);
    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "ClockSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    bool bEmpty = (spare1 & PS_IS_EMPTY);
    bool bReadOnly = (spare1 & PS_IS_READ_ONLY);

    if(entry_id == CUT_MENU_ID)
    {
        return (!bEmpty && !bReadOnly);
    }
    else if(entry_id == COPY_MENU_ID)
    {
        return !bEmpty;
    }
    else if(entry_id == PASTE_MENU_ID)
    {
        return !bReadOnly;
    }

    return False;
}

void ClockSheet::DrawCell(int ss_row, int ss_col)
{
    if (m_adapter == NULL) { return; }
    if(ss_col != CLOCK_USER_VALUE_COL && ss_col < CLOCK_WAVEFORMTABLES_COL) { return; }
    const char *seed = GetCellText(ss_row, ss_col);
    if(seed == NULL || *seed == '\0') { return; }

    Widget wid = GetWidget();
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True);

    int width = 0, height = 0;
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    Pixmap tsPixMap = m_icons->get_pm_at(WAVEFORM_SET_ICON);
    if(getIconDimensions(tsPixMap, (unsigned int *)&width, (unsigned int *)&height))
    {
        width = height = 16;
    }

    // we'll have to draw the icon here
    if(tsPixMap != None)
    {
        XCopyArea( display, tsPixMap, window,  gc, 0, 0, width, height, left, top );  // do icon
    }
}

void ClockSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return;
    }

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if(GetCellLocation(rr, CLOCK_WAVEFORMREF_NAME_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    minWidths[CLOCK_WAVEFORMREF_NAME_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = CLOCK_WAVEFORMREF_NAME_COL; cc < num_cols; cc++  )
    {
        int textWidth = 45;// by default I'm not going smaller than this
        Boolean last_chance = False; // in case we are spanning a row
        // for what ever reason, we didn't find something visible in the pin name columns
        // this can happen if the user has dragged the columns to hide it. we will automatically set 
        // everything to the default
        if(first_visible_row >= 0)

        {
            for(rr = first_visible_row; rr < num_rows; rr++)
            {
                int rowWidth = -1;
                int left= 0, top=0, right=0, bottom=0;
                if(!GetCellLocation(rr, cc, left, top, right, bottom))
                {
                    if(last_chance)
                    {
                        break; // stop when we get to non visible
                    }
                    last_chance = True;
                }
    
                last_chance = False;
                SHStyleData style;
                style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc,&style);
    
                const char* text = getCellObjectText(rr, cc, mode);
                if(text)
                {
                    rowWidth = XTextWidth(style.font, text, strlen(text));
                    if(style.baseStyle == SH_STY_COMBO_BOX)  { 
                        rowWidth += LEVEL_QUANTA;
                    }
                }
                textWidth = maxWidth(rowWidth,textWidth);
            }
        }
        if(cc >= CLOCK_WAVEFORMTABLES_COL) {
            textWidth += LEVEL_QUANTA;
        }
        //else if(cc > CLOCK_WAVEFORMTABLES_COL)
        //{
        //    textWidth = 100;
        //}

        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

// zap the cache
void ClockSheet::zapCache()
{
    if(m_adapter) m_adapter->Zap();
}

// returns the number of rows in the object. returns 0 if no
// object found. 
int ClockSheet::GetNumOfObjectRows()
{
    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);
    if(psetup)
    {
        SharedMemory::lock shmLock;
        return(psetup->GetNumWaveformRefs());
    }
    return(0);
}

int ClockSheet::GetNumOfDisplayRows()
{
    return(GetNumOfObjectRows()*5 + 2);
}

// returns the number of columns in the object. returns 0 if no object found;
int ClockSheet::GetNumOfObjectCols()
{
    return (CLOCK_NUM_COLUMNS + getMaxWFTablesByRow() + 1);
}

int ClockSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols());
}

void ClockSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

// how many categories do we have?
Boolean ClockSheet::calculate_internals()
{
    return(True);
}

void ClockSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        const SHStyleData * cell_style = cell->FetchCellStyle();
        if( cell_style )
        {
            *style = *cell_style;
        }
    }
}

/**
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 7 Append
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Freeze
*/
void ClockSheet::do_name_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    ClockSheet *page = ( ClockSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }
     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         case 2: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

         case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         case 4: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;

         case 6: // Insert a row
             page->InsertWaveformRefRows();
             break;
         case 7: // Append a row
             page->AppendWaveformRefRows();
              break;
         case 8: // Delete a row
             page->DeleteWaveformRefRows();
              break;

         case 10: // Freeze
               page->Freeze();
               break;
    }
}

void ClockSheet::invokeWaveformTableFinder()
{
    if(m_object_finder == NULL)
    {
        m_object_finder = utlCreateObjectFinder(GetWidget(), gcm);
        m_object_finder->SetApplicationData(this);

        Widget button = m_object_finder->GetSelectionBoxChild(XmDIALOG_APPLY_BUTTON);
        if (button)
        {
            XtManageChild(button);
            XtAddCallback(m_object_finder->GetSelectionBox(), XmNapplyCallback, (XtCallbackProc) ClockSheet::changeTimeSetCB, (XtPointer)m_object_finder);
        }
    }

    int ss_row = 0, ss_col = 0;
    if(!EntryCell(ss_row, ss_col))
    {
        UpdateStatus("No cell is selected.");
        return;
    }

    //const char *seed = GetCellText(ss_row, CLOCK_WAVEFORMTABLES_COL);
    //m_object_finder->Show(EV_UWAVEFORM_TABLE, changeTimeSetCB, "WaveformTables", seed ? seed: "" );
    //m_object_finder->ClearList(); // to force a remapping
    m_object_finder->ShowFinder(EV_UWAVEFORM_TABLE, changeTimeSetCB);
}

/**
 * Convert spreadsheet row numbers to object main row numbers
 * 
 * @param fromRow   Starting spreadsheet row
 * @param toRow     Ending spreadsheet row
 * @param fromMainRow
 *                  Staring main object row
 * @param toMainRow Ending object main row.
 * 
 * @return False if an invalid row is given or if the result is non sensical.
 */
Boolean ClockSheet::getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return False;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return False;}

    SharedMemory::lock shmLock;
    fromMainRow = m_adapter->SSRowToObj(fromRow);
    toMainRow = m_adapter->SSRowToObj(toRow);

    return (fromMainRow > -1 && toMainRow >= fromMainRow);
}

void ClockSheet::InsertWaveformRefRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;

            int num_rows = toMainRow - fromMainRow; // there are 5 ss rows for each data row.
            InsertRows(toRow - fromRow, fromRow, False,-1, NULL,True);
            ProcessInsertRows(num_rows, fromRow);
        }
    }

    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();

    Unselect();
}

void ClockSheet::AppendWaveformRefRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow; // there are 5 ss rows for each data row.
            InsertRows(toRow - fromRow, fromRow, False,-1, NULL,True);
            insertRows(fromRow, fromRow+num_rows, True);
            UpdateDisplay();
            FlushContents();
        }
    }

            UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();

    Unselect();
}

void ClockSheet::DeleteWaveformRefRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow; // there are 5 ss rows for each data row.
            // don't use the built in process to delete and undo as it does tab deliminated undos
            DeleteRows(toRow - fromRow, fromRow, False, -1, NULL, True);
            ProcessDeleteRows(num_rows, fromRow);
            UndoList * ulist = getUndoList();
            if (ulist) ulist->Clear();
            Unselect();

            ClockEditor *pEditor = (ClockEditor *) GetEditor();
            if(pEditor)
            {
                EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
                pEditor->sendEvent(event);
                delete event;
            }
        }
    }

}

void ClockSheet::InsertWaveformTableCols(bool atEnd)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No cols are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toCol++;

    if(toCol > fromCol)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_cols = toCol - fromCol;

            ClockViewData * view = getClockViewData();
            if(view == NULL) { return; }
            EVO_PatSetup *psetup = GetPSetupObject(view->GetRowContext(0));
            if(psetup == NULL) { return; }

            psetToolApp->SetWatchCursor(True);

            //bool isSuccess = false;

            SharedMemory::lock shmLock;

            int insert_index = fromCol - CLOCK_WAVEFORMTABLES_COL;
            if(atEnd) insert_index++;

            for(int wf_index = fromMainRow; wf_index < toMainRow; wf_index++)
            {
                for(int table_index = fromCol; table_index < toCol; table_index++)
                {
                    // doesn't return any value (should return true or false)
                    //isSuccess |=
                    psetup->InsertWaveformTable(wf_index, insert_index);
                }
            }

            //if(isSuccess)
            {
                zapCache();
                UpdateDisplay();
                RedrawAll();

                UndoList * ulist = getUndoList();
                if (ulist) ulist->Clear();
                Unselect();
            }

            psetToolApp->SetWatchCursor(False);
        }
    }
}

void ClockSheet::DeleteWaveformTableCols()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No cols are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toCol++;

    if(toCol > fromCol)
    {
        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_cols = toCol - fromCol;

            ClockViewData * view = getClockViewData();
            if(view == NULL) { return; }
            EVO_PatSetup *psetup = GetPSetupObject(view->GetRowContext(0));
            if(psetup == NULL) { return; }

            psetToolApp->SetWatchCursor(True);

            //bool isSuccess = false;

            SharedMemory::lock shmLock;

            for(int wf_index = fromMainRow; wf_index < toMainRow; wf_index++)
            {
                int delete_index = fromCol - CLOCK_WAVEFORMTABLES_COL;

                for(int table_index = fromCol; table_index < toCol; table_index++)
                {
                    // doesn't return correct value
                    //isSuccess |=
                    psetup->RemoveWaveformTable(wf_index, delete_index);
                }
            }

            //if(isSuccess)
            {
                zapCache();
                UpdateDisplay();
                RedrawAll();

                UndoList * ulist = getUndoList();
                if (ulist) ulist->Clear();
                Unselect();

                ClockEditor *pEditor = (ClockEditor *) GetEditor();
                if(pEditor)
                {
                    EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
                    pEditor->sendEvent(event);
                    delete event;
                }
            }

            psetToolApp->SetWatchCursor(False);
        }
    }
}

void ClockSheet::changeTimeSetCB(Widget, XtPointer clientData, XtPointer call)
{
    utlObjectFinderDialog *objFinder = (utlObjectFinderDialog *) clientData;
    XmSelectionBoxCallbackStruct * scb = (XmSelectionBoxCallbackStruct *) call;
    if(objFinder == NULL || scb == NULL) { return; }

    if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
    {
        ClockSheet *sheet = (ClockSheet *) objFinder->GetApplicationData();
        if(sheet == NULL) { return; }

        Widget textWidget = objFinder->GetSelectionBoxChild(XmDIALOG_TEXT);
        if(textWidget == NULL) { return; }

        char *text = XmTextGetString(textWidget);
        int ss_row = 0, ss_col = 0;
        if(!sheet->EntryCell(ss_row, ss_col))
        {
            sheet->UpdateStatus("No cell is selected.");
            return;
        }

        if(text)
        {
            if(*text != '\0')
            {
                sheet->SetCellText(ss_row, ss_col, text);
                sheet->ChangeEntryCell(ss_row, ss_col + 1);
            }

            XtFree(text);
            text = NULL;
        }

        // clear selection
        XmTextSetString(textWidget, (char *) "");
        /*
        Widget selectionList = objFinder->GetSelectionBoxChild( XmDIALOG_LIST );
        if(selectionList)
        {
            XmListDeselectAllItems( selectionList );
        }
        */
    }
}

/**
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze
*/
void ClockSheet::do_primary_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    ClockSheet *page = ( ClockSheet *)evm_get_info_pointer ( w );
    if (page == NULL) { return;}

    switch (item_no)
    {
        case 2:
        case 3:
            page->SetSelectedPrimary(item_no == 2); 
            break;
        case 5:
            page->Freeze();
             break;
    }
}

void ClockSheet::SetSelectedPrimary(Boolean enable)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow; // make it inclusive
    }
    for(int rr = fromRow; rr <= toRow; rr++)
    {
        SharedMemory::lock shmLock;
        SetCellText(rr, CLOCK_PRIMARY_COL, enable?"on":"off");// SetCellText already did the UpdateHeader
    }
    Unselect();
    FlushContents();//zapcache and by default, will redraw all
}

Expr * ClockSheet::getCellExpr( int ss_row, int )
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return NULL;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return NULL;}

    SharedMemory::lock shmLock;
    int wf_index = m_adapter->SSRowToObj(ss_row);
    if(wf_index < 0){return NULL;}

    //const Expr *UserT0Expr = NULL;
    //const Expr *UserC0Expr = NULL;
    //psetup->GetTimeSetUserExpr(wf_index, UserT0Expr, UserC0Expr);
    //if(isT0Row(ss_row)) {
    //    return (Expr*)UserT0Expr;
    //}
    //return (Expr *)UserC0Expr;
    return NULL; // BSB. ???
}

/**
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Cut
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Copy
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 4 Paste
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Freeze
*/
void ClockSheet::do_user_value_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    ClockSheet *page = ( ClockSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }

     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         //case 2: // Expr...
         //    page->SpawnTool(ss_row, ss_col);
         //    break;

        case 2: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 4: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;

        case 6: // Freeze
               page->Freeze();
               break;
   }
}

int ClockSheet::columnToClockMenu(int ss_col)
{
    if(ss_col == CLOCK_WAVEFORMREF_NAME_COL){
        return(CLOCK_NAME_MENU);
    }
    if(ss_col == CLOCK_PRIMARY_COL) {
        return(CLOCK_PP_MENU);
    }
    //if(ss_col == CLOCK_USER_VALUE_COL){
    //    return(CLOCK_EXPR_MENU);
    //}
    if(ss_col >= CLOCK_WAVEFORMTABLES_COL){
        return(CLOCK_WFTS_MENU);
    }
    if (ss_col == CLOCK_DISABLECOMPRESSION_COL) {
        return CLOCK_DISCOMPESS_MENU;
    }
    return(MULTIMENU_DEFAULT);
}

/**
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmTITLE  ); // 0 WFTS Operations
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 3 Examine...
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 7 Paste
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 9 Insert
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 10 Append
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 11 Delete
*/
void ClockSheet::do_wfts_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    ClockSheet *page = ( ClockSheet *) evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // find...
                page->invokeWaveformTableFinder();
            break;

        case 3: // Examine...
             {
                 PSetupToolApp * app = (PSetupToolApp *)page->GetApplication();
                 const char * name = page->GetCellText(ss_row, ss_col);
                 if(name && app)
                 {
                     app->BrowseToEditor(name, EW_CLOCK_EDITOR);
                 }
             }
             break;

        case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 7: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 9: // Insert a wft row
            page->InsertWaveformTableCols();
            break;
        case 10: // Append a wft row
            page->InsertWaveformTableCols(true);
            break;
        case 11: // Delete a wft row
            page->DeleteWaveformTableCols();
            break;
    }
}

//SPR161328 Add menu for Disable Compression field 
void ClockSheet::SetSelectedDisableCompression(Boolean enable)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow; // make it inclusive
    }
    for(int rr = fromRow; rr <= toRow; rr++)
    {
        SharedMemory::lock shmLock;
        SetCellText(rr, CLOCK_DISABLECOMPRESSION_COL, enable?"on":"off");// SetCellText already did the UpdateHeader
    }
    Unselect();
    FlushContents();//zapcache and by default, will redraw all
}

void ClockSheet::do_disable_compression_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = (intptr_t) client_data;
    ClockSheet *page = ( ClockSheet *)evm_get_info_pointer ( w );
    if (page == NULL) { return;}

    switch (item_no)
    {
        case 2:
        case 3:
            page->SetSelectedDisableCompression(item_no == 2); 
            break;
        case 5:
            page->Freeze();
             break;
    }
}

/// \todo ClockSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo ClockSheet::PostBGMenu for now, menus only work on individual columns
void ClockSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if(mouse_row >= 0 && mouse_col >= 0 && mouse_row < NRows() && mouse_col < NCols())
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {         
            int selection_type = HasSelection();

            // There is a selection, is our point in the selection?
            if ( ( (mouse_row < fromRow || mouse_row > toRow) && selection_type != SH_COL_SELECTION )
                 || ( (mouse_col < fromCol || mouse_col > toCol) && selection_type != SH_ROW_SELECTION ) )
            {
                // Either no selection exists or the mouse click was not in the 
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;              
                }
           }
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && mouse_col != fromCol)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
            }
        }
        else
        {
            fromRow = toRow = mouse_row;
            fromCol = toCol = mouse_col;
        }

        // for now until we get a final answer, the column must match 
        if(fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToClockMenu(mouse_col);
        switch(menu_to_use)
        {
            case CLOCK_PP_MENU:
                setupPPMenu(mouse_row, mouse_col);
                break;
            case CLOCK_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case CLOCK_EXPR_MENU:
                setupExprMenu(mouse_row, mouse_col);
                break;
            case CLOCK_DISCOMPESS_MENU:   //SPR161328 Add menu for Disable Compression field
                setupDisCompressMenu(mouse_row, mouse_col);
                break;
            case CLOCK_WFTS_MENU:
                setupWfTsMenu(mouse_row, mouse_col);
                break;
        }
    }

    if(m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

/**
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze
*/
void ClockSheet::setupPPMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_PP_MENU;
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Set
    m_popup_menu->disable_menu_entry(menu,3); // Clear
    m_popup_menu->disable_menu_entry(menu,5); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,5); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Set
        m_popup_menu->enable_menu_entry(menu,3); // Clear
    }
}

/**
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Cut
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Copy
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 4 Paste
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Freeze
*/
void ClockSheet::setupExprMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_EXPR_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,6); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,6); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    //if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
    //{
    //    if(!(spare1 & PS_IS_EMPTY))
    //    {
    //        m_popup_menu->enable_menu_entry(menu,2); // Expr...
    //    }
    //}

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Cut
        m_popup_menu->enable_menu_entry(menu,3); // Copy
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste
    }
}

/**
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Freeze
*/
void ClockSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_NAME_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep

    m_popup_menu->disable_menu_entry(menu,10); // Freeze
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,6); // Insert
    m_popup_menu->disable_menu_entry(menu,7); // Append
    m_popup_menu->disable_menu_entry(menu,8); // Delete

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,10); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow;
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    //if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
    //{
    //    if(!(spare1 & PS_IS_EMPTY))
    //    {
    //        m_popup_menu->enable_menu_entry(menu,3); // Examine...
    //    }
    //    
    //    m_popup_menu->enable_menu_entry(menu,2); // Find...
    //}

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Cut
        m_popup_menu->enable_menu_entry(menu,3); // Copy
        m_popup_menu->enable_menu_entry(menu,6); // Insert

        // 150074 10-11-2013 BSB
        if(m_adapter->SSRowToObj(ss_row) < GetNumOfObjectRows() - 1)
        {
            m_popup_menu->enable_menu_entry(menu,7); // Append
        }
    }

    // right now, Waveform Ref cells can be empty
    if(spare1 & PS_IS_MAIN_ROW)
    {
        m_popup_menu->enable_menu_entry(menu,8); // Delete
    }

    m_popup_menu->enable_menu_entry(menu,4); // Paste
}

/**
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmTITLE  ); // 0 WFTS Operations
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 3 Examine...
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 7 Paste
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 9 Insert
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 10 Append
*     menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 11 Delete
*/
void ClockSheet::setupWfTsMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_WFTS_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep
    m_popup_menu->enable_menu_entry(menu,8); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Find
    m_popup_menu->disable_menu_entry(menu,3); // Examine
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,7); // Paste
    m_popup_menu->disable_menu_entry(menu,9); // Insert
    m_popup_menu->disable_menu_entry(menu,10); // Append
    m_popup_menu->disable_menu_entry(menu,11); // Delete

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow;
        ss_col = fromCol;
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        if(fromRow == toRow)
        {
            m_popup_menu->enable_menu_entry(menu, 3); // Examine
        }
        m_popup_menu->enable_menu_entry(menu, 5); // Cut
        m_popup_menu->enable_menu_entry(menu, 6); // Copy
        m_popup_menu->enable_menu_entry(menu, 9); // Insert
    }

    // 150074 10-11-2013 BSB
    // Append and Delete
    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);
    if(psetup)
    {
        int tableIndex = ss_col - CLOCK_WAVEFORMTABLES_COL;
        int wf_index = m_adapter->SSRowToObj(ss_row);

        SharedMemory::lock shmLock;
        int wf_tables = psetup->GetNumWaveformTables(wf_index);

        // Is is last WaveformTable?
        if (!(spare1 & PS_IS_EMPTY) && tableIndex < wf_tables - 1)
        {
            m_popup_menu->enable_menu_entry(menu, 10); // Append
        }

        // Is it magic col?
        if (tableIndex < wf_tables)
        {
            m_popup_menu->enable_menu_entry(menu, 11); // Delete
        }
    }

    if(fromRow == toRow)
    {
        m_popup_menu->enable_menu_entry(menu, 2); // Find
    }

    m_popup_menu->enable_menu_entry(menu, 7); // Paste
}

//SPR161328 Add menu for Disable Compression field
void ClockSheet::setupDisCompressMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_DISCOMPESS_MENU;
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Set
    m_popup_menu->disable_menu_entry(menu,3); // Clear
    m_popup_menu->disable_menu_entry(menu,5); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,5); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Set
        m_popup_menu->enable_menu_entry(menu,3); // Clear
    }
}

evm_multimenu * ClockSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 5 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( CLOCK_NAME_MENU, "timingNameMenu", (XtCallbackProc)ClockSheet::do_name_menu);
    menu_control->add_menu( CLOCK_PP_MENU, "timingPrimaryMenu", (XtCallbackProc)ClockSheet::do_primary_menu);
    menu_control->add_menu( CLOCK_EXPR_MENU, "timingExprMenu", (XtCallbackProc)ClockSheet::do_user_value_menu);
    menu_control->add_menu( CLOCK_DISCOMPESS_MENU, "timingDisCompressMenu", (XtCallbackProc)ClockSheet::do_disable_compression_menu);  //SPR161328 Add menu for Disable Compression field
    menu_control->add_menu( CLOCK_WFTS_MENU, "timingWfTsMenu", (XtCallbackProc)ClockSheet::do_wfts_menu);

    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 7 Append
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Freeze

    menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze 

    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Freeze

    menu_control->add_menu_entry( CLOCK_DISCOMPESS_MENU, XmTITLE  ); // 0 Disable Compression
    menu_control->add_menu_entry( CLOCK_DISCOMPESS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_DISCOMPESS_MENU, XmPUSHBUTTON ); // 2 Set
    menu_control->add_menu_entry( CLOCK_DISCOMPESS_MENU, XmPUSHBUTTON ); // 3 Clear
    menu_control->add_menu_entry( CLOCK_DISCOMPESS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_DISCOMPESS_MENU, XmPUSHBUTTON ); // 5 Freeze 

    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmTITLE  ); // 0 WFTS Operations
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 3 Examine...
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 7 Paste
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 9 Insert
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 10 Append
    menu_control->add_menu_entry( CLOCK_WFTS_MENU, XmPUSHBUTTON ); // 11 Delete

    return(menu_control);
}

/// Get the applications browser view data
ClockViewData * ClockSheet::getClockViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){
        return(ClockViewData * )app->GetViewData(EW_CLOCK_EDITOR, NULL);
    }
    return(NULL);
}

const char * ClockSheet::getColumnHeading(int ss_col)
{
    if(ss_col >= CLOCK_WAVEFORMREF_NAME_COL && ss_col <= CLOCK_WAVEFORMTABLES_COL) {
        return(clock_headings[ss_col]);
    }
    return(NULL);
}

EV_TS_DisplayFields ClockSheet::getDataField(int ss_col)
{
    switch(ss_col)
    {
        case CLOCK_USER_VALUE_COL: 
            return(EV_TS_USER);
        case CLOCK_ACTUAL_COL: 
            return(EV_TS_ACTUAL);
        case CLOCK_ERROR_COL: 
            return(EV_TS_ERROR);
        default:
            break;
    }
    return(EV_TS_DISPLAY_LAST_FIELD);
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void ClockSheet::makeCell(int ss_row, int ss_col)
{
    shAlignType eAlignType = SH_TOP_ALIGN;

    if(  m_adapter == NULL ){
        return;
    }
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return;
    }

    bool bReadOnly = false; // is cel readonly
    shJustifyType eJustType = (ss_row == 0 || ss_col == CLOCK_PRIMARY_COL) ? SH_CENTER_JUSTIFY : SH_LEFT_JUSTIFY;
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application

    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(ss_row);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    // is this the heading row?
    if(ss_row == 0)
    {
        eAlignType = SH_BOTTOM_ALIGN;

        const char * heading = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        spare_1 |= PS_IS_HEADING;
    }
    else if(psetup && ss_row < NRows()-1)
    {
        spare_1 |= PS_IS_MAIN_ROW;

        int wf_index = m_adapter->SSRowToObj(ss_row);
        int sub_row = SSRowToSubRow(ss_row);

        SharedMemory::lock shmLock;

        if(ss_col == CLOCK_TYPE_COL)
        {
            static char buff[16];
            if(sub_row)
                sprintf(buff, "C%d", sub_row - 1);
            else
                sprintf(buff, "T0");

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buff)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buff)));

            spare_1 |= PS_IS_LABEL_ROW;
        }
        else if(ss_col == CLOCK_WAVEFORMREF_NAME_COL)
        {
            const char * name = psetup->GetWaveformRef(wf_index);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
        }
        else if(ss_col == CLOCK_PRIMARY_COL)
        {
            eAlignType = SH_CENTER_ALIGN;

            const char * isSet =
                psetup->GetClockPrimaryPeriod(Clocking::Clock(Clocking::T0 + sub_row),
                                              wf_index) ? "on" : "off";

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(isSet)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(isSet)));

            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TOGGLE_BUTTON));
        }
        else if(ss_col == CLOCK_DISABLECOMPRESSION_COL)   //SPR161328 Add Disable Compression field to the PatternSetup Timing panel
        {
            eAlignType = SH_CENTER_ALIGN;

            const char * isSet =
                psetup->GetDisableCompression(wf_index) ? "on" : "off";

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(isSet)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(isSet)));

            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TOGGLE_BUTTON));
        }
        else if(ss_col >= CLOCK_WAVEFORMTABLES_COL)
        {
            int wf_index = m_adapter->SSRowToObj(ss_row);
            int wf_tables = psetup->GetNumWaveformTables(wf_index);

            if(wf_tables == -1)
            {
                wf_tables = 0;
            }

            int tmp_col = CLOCK_WAVEFORMTABLES_COL + wf_tables;

            const char *buff = NULL;

            if(ss_col <  tmp_col)
            {
                buff = psetup->GetWaveformTable(wf_index, ss_col - CLOCK_WAVEFORMTABLES_COL);

                builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buff)));
                builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buff)));
            }
            else if(ss_col > tmp_col)
            {
                bReadOnly = true;
            }
            else // ss_col == tmp_col
            {
                spare_1 |= PS_IS_EMPTY;
            }

            if (buff && *buff)
            {
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

                // since we've got a tree model, what level is this row at, but we abandon
                // the root level -- hence the -1 (internal to the getRowNodeLevel
                int level = getRowNodeLevel(ss_row);
                level = level < 0? 0: level;

                // indentation is mod 16.
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA + (LEVEL_QUANTA*level) +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
            }
        }
        else
        {
            EV_TS_DisplayFields field = getDataField(ss_col);

            ev_ExprDisplayMode mode = app->GetDisplayMode();
            const char * display_string = psetup->GetWaveformRefCellString(wf_index,
                                                                           Clocking::Clock(Clocking::T0 + sub_row),
                                                                           field, mode);
            const char * cmd_string = display_string;
            const char * val_string = display_string;

            if(mode != ev_ShowExpr)
            {
                cmd_string = psetup->GetWaveformRefCellString(wf_index,
                                                              Clocking::Clock(Clocking::T0 + sub_row),
                                                              field, ev_ShowExpr);
            }
            if(mode != ev_ShowValue)
            {
                val_string = psetup->GetWaveformRefCellString(wf_index,
                                                              Clocking::Clock(Clocking::T0 + sub_row),
                                                              field, ev_ShowValue);
            }
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));

            if(ss_col == CLOCK_USER_VALUE_COL && val_string && *val_string)
            {
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

                // since we've got a tree model, what level is this row at, but we abandon
                // the root level -- hence the -1 (internal to the getRowNodeLevel
                int level = getRowNodeLevel(ss_row);
                level = level < 0? 0: level;

                // indentation is mod 16.
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA + (LEVEL_QUANTA*level) +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
            }
        }
    }

    builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(eJustType));

    if(ss_row >= NRows()-1)
    {
        spare_1 |= PS_IS_EMPTY;
    }
    // now look if this is the very last row in which case we need to set all non Waveform Ref
    // cells to readonly
    if( ( ss_row >= NRows()-1 && ss_col != CLOCK_WAVEFORMREF_NAME_COL ) ||
        ( ss_row > 0 && ( ss_col == CLOCK_TYPE_COL || ss_col == CLOCK_USER_VALUE_COL ||
                          ss_col == CLOCK_ACTUAL_COL || ss_col == CLOCK_ERROR_COL ) ) )
    {
        bReadOnly = true;
    }

    if(bReadOnly)
    {
        spare_1 |= PS_IS_READ_ONLY;

        Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
    }

    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));

    const char * cmd_string = NULL;
    builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
    if(cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= PS_IS_EMPTY;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

// does not include toRow
void ClockSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;
    bool succeeded = true;
    int wf_index = m_adapter->SSRowToObj(fromRow);

    if(atEnd) wf_index++;

    // only do this on main rows
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = psetup->InsertWaveformRef(wf_index);
    }

    psetToolApp->SetWatchCursor(False);
}

void ClockSheet::InsertMainRow(int wf_index)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return;}

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "ClockSheet::InsertMainRow(%d)", wf_index);

    psetup->InsertWaveformRef(wf_index);
}

// does not include toRow
void ClockSheet::deleteRows(int fromRow, int toRow)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;
    bool succeeded = true;
    int wf_index = m_adapter->SSRowToObj(fromRow);

    // we don't need to do this in reverse b/c we keep deleteing
    // the same row over and over since there is no relevant ss row data
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = psetup->RemoveWaveformRef(wf_index);
    }

    psetToolApp->SetWatchCursor(False);
}

void ClockSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    FlushContents();
}

void ClockSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    FlushContents();
}

PSetXMLEvtHandler * ClockSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new ClockingXmlParser(this);
}

EV_String * ClockSheet::serialize(int ss_row, int main_row, int mode)
{
    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    if (main_row < 0){ return rtval;}

    ClockViewData * view = getClockViewData();
    if(view == NULL){return(rtval);}

    TimingRowContext *timeRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timeRowCxt);
    if(psetup == NULL) {return(rtval);}

    int num_ts_rows = psetup->GetNumWaveformRefs();

    const char * wfString = (main_row >= num_ts_rows)? "" :
        psetup->GetWaveformRef(main_row);
    char buff[32];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n<WfRef>";
    output += wfString;
    output += "</WfRef>\n";

    int num_tables = psetup->GetNumWaveformTables(main_row);
    if(num_tables && wfString && *wfString != '\0')
    {
        for(int table_index = 0; table_index < num_tables; table_index++)
        {
            const char *pWaveformTable = psetup->GetWaveformTable(main_row, table_index);
            if(pWaveformTable)
            {
                sprintf(buff, "<WaveformTable_%d>", table_index);
                output += buff;
                output += pWaveformTable;
                sprintf(buff, "</WaveformTable_%d>\n", table_index);
                output += buff;
            }
        }

        ev_ExprDisplayMode displayMode= ev_ShowValue;
        PSetupToolApp *app = (PSetupToolApp *) GetApplication();
        if(app)
        {
            displayMode = app->GetDisplayMode();
        }

        for(int clock_index = Clocking::T0; clock_index < Clocking::MaxClock; clock_index++)
        {
            sprintf(buff, "<PrimaryC%d>", clock_index);
            output += buff;
            output += psetup->GetClockPrimaryPeriod(Clocking::Clock(clock_index), main_row) ? "on" : "off";
            sprintf(buff, "</PrimaryC%d>\n", clock_index);
            output += buff;

            EV_TS_DisplayFields field = EV_TS_USER;
            const char *pUserValue = psetup->GetWaveformRefCellString(main_row, Clocking::Clock(clock_index),
                                                                      EV_TS_USER, displayMode);
            if(pUserValue)
            {
                sprintf(buff, "<UserValueC%d>", clock_index);
                output += buff;
                output += pUserValue;
                sprintf(buff, "</UserValueC%d>\n", clock_index);
                output += buff;
            }
        }
        output += "<DisableCompression>";
        output += psetup->GetDisableCompression(main_row) ? "on" : "off";
        output += "</DisableCompression>\n";
    }
    output += "</MainRow>\n";

    return(rtval);
}

Boolean ClockSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                   Boolean isCellOp, SHUndoEvent * doEvent)
{
    bool isSuccess = false;
    bool needsRefresh = false; // to tell if this effects the browser or not
    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if( got == NULL && text && strlen(text) == 0 ) // object string is NULL, 
    {
        return(True); // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) {
            return True; // just return, there is no change, do not tell the object.
        }
    }
    // set up the context of the edit here
   
    ClockViewData * view = getClockViewData();
    if(view == NULL){return(True);}

    TimingRowContext *timeRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timeRowCxt);
    if(psetup == NULL) {return(True);}

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    int wf_index = m_adapter->SSRowToObj(ss_row);
    int sub_row = SSRowToSubRow(ss_row);

    SharedMemory::lock shmLock;

    if(ss_col == CLOCK_WAVEFORMREF_NAME_COL)
    {
        psetToolApp->SetWatchCursor(True);

        // we should never use the default ss entry undo for this column.
        if (doEvent) 
        {
            doEvent->SetDone(True);
        }

        int num_ts_rows = psetup->GetNumWaveformRefs();
        Boolean isNewRow = (wf_index >= num_ts_rows);

        // make sure that either the waveformref doesn't exist
        //BaseSymbol * obj = TR_FindSymbol(text);
        //if(obj && obj->GetType() != EV_TIMESET)
        if(isWaveformRefExists(text))
        {
            // if the object exists, then report the error and return without
            // closing the dialog.
            EV_String msg;
            msg.sprintf("The Waveform Ref named \"%s\" already exists.", text);

            // show error because this isn't already handled by the ErrorTool
            EV_MessageBox( main_window, EV_MB_ERROR, EV_MB_OK_STYLE, 
                           "Error", msg.getSafeString(), NULL, NULL);
        }
        else
        {
            EV_String * undoData = serialize(ss_row, wf_index);

            // are we adding or changing?
            if(text && *text != '\0')
            {
                if(isNewRow)
                {
                    InsertRows(5, ss_row, False, -1, NULL, True);
                    insertRows(ss_row, ss_row+1);// if I use modifyData I have to use the ss tab delimit data 
                                                 // which doesn't account for the 2 ss rows for each 1 data row
                }
    
                psetup->SetWaveformRef (wf_index, text);
                isSuccess = true; // BSB. Temp solution
                //isSuccess = psetup->SetWaveformRef (wf_index, text);
                //if(!isSuccess)
                //{
                //    EV_String msg;
                //    if(isNewRow){
                //        msg.sprintf("Failed to add \"%s\" to the WaveformRef.", text);
                //    }
                //    else{
                //        msg.sprintf("Failed to set \"%s\" in the WaveformRef.", text);
                //    }
                //    UpdateStatus(msg.getSafeString());
                //
                //    if(isNewRow)
                //    {
                //        deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data
                //        DeleteRows(2, ss_row, False, -1, NULL, True);
                //    }
                //}
                //else
                {
                    // tasatrya, SPR159053, 2015/08/21
                    if (TR_FindSymbol (text, EV_UWAVEFORM_TABLE) == NULL)
                    {
                        isSuccess = psetup->SetWaveformTable(wf_index, 0, text);

                        if(!isSuccess)
                        {
                            EV_String msg;
                            msg.sprintf("Waveform Ref operation: Failed to set WaveformTable to \"%s\"", text);
                            UpdateStatus(msg.getSafeString());
                        }
                        else
                        {
                            needsRefresh = true;
                        }
                    }
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, wf_index, -1, undoData, groupId, label));
                    undoData = NULL;

                    zapCache();

                    // SetWaveformRef sends EVP_PS_Clocking_Changed event
                    // browser will be refreshed automatically
                    //needsRefresh = true;
                }
            }
            // else we're cutting this...
            else
            {
                // in order to recover, we may need to first insert a row and then use the undo data
                // we need to know in advance what it's going to be. So, figure it out here and then
                // have serialize encode it.
                Boolean bInsertToRecover = (wf_index == num_ts_rows-1)? False: True;
                if(!psetup->RemoveWaveformRef(wf_index))
                {
                    if(safe_got)
                    {
                        EV_String msg;
                        msg.sprintf("Failed to remove \"%s\" from the Waveform Ref.", safe_got);
                        UpdateStatus(msg.getSafeString());
                    }
                }
                else
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND, 
                                                       this, wf_index, -1, undoData, groupId, label));
                    undoData = NULL;

                    DeleteRows(5, ss_row, False, -1, NULL, True); // if I use modifyData I have to use the ss tab delimit data

                    zapCache();
                    UpdateDisplay();
                    RedrawAll();
                    isSuccess = true;
                    // RemoveWaveformRef sends EVP_PS_Clocking_Deleted event
                    // browser will be refreshed automatically
                    //needsRefresh = true;
                }
            }
            // we didn't do anything... don't add an undo then
            if(undoData)
            {
                delete undoData;
                undoData = NULL;
            }
         }

            psetToolApp->SetWatchCursor(False);
    }
    else if(ss_col == CLOCK_PRIMARY_COL)
    {
        if(strcmp(text, "on") == 0 || strcmp(text, "off") == 0)
        {
            psetup->SetClockPrimaryPeriod(Clocking::Clock(Clocking::T0 + sub_row),
                                          wf_index, strcmp(text, "on") == 0);
            zapCache();
            isSuccess = true;
        }
    }
    else if(ss_col == CLOCK_USER_VALUE_COL)
    {
        isSuccess = psetup->SetWaveformRefClockUserString(wf_index,
                                                          Clocking::Clock(Clocking::T0 + sub_row),
                                                          text);

        if(!isSuccess)
        {
            EV_String msg;
            msg.sprintf("Failed to set User Value to \"%s\"", text);
            UpdateStatus(msg.getSafeString());
        }
        else 
        {
            zapCache();
        }
    }
    else if(ss_col == CLOCK_DISABLECOMPRESSION_COL)  //SPR161328 Add Disable Compression field to the PatternSetup Timing panel
    {
        isSuccess = psetup->SetDisableCompression(wf_index, strcmp(text, "on") == 0);
        if(!isSuccess)
        {
            EV_String msg;
            msg.sprintf("Failed to set User Value to \"%s\"", text);
            UpdateStatus(msg.getSafeString());
        }
        else 
        {
            zapCache();
        }
    }
    else if(ss_col >= CLOCK_WAVEFORMTABLES_COL)
    {
        int num_tables = psetup->GetNumWaveformTables(wf_index);
        int table_index = ss_col - CLOCK_WAVEFORMTABLES_COL;
        bool bNewTable = ( table_index == num_tables );

        if(text && *text != '\0')
        {
            // sbadalya 151085 02-19-2014
            // make sure that the object exists and it is a WaveformTable object
            bool go = ( TR_FindSymbol (text, EV_UWAVEFORM_TABLE) != NULL );
            if(!go)
            {
                EV_String msg;
                msg.sprintf("\"%s\" does not exist. Do you want to create it?", text);
                extern int AskQuestion (Widget, const char *);
                go = ( AskQuestion(GetWidget(), msg.getSafeString()) == 1 );
            }
            if(go)
            {
                isSuccess = psetup->SetWaveformTable(wf_index, table_index, text);

                if(!isSuccess)
                {
                    EV_String msg;
                    msg.sprintf("Failed to set WaveformTable to \"%s\"", text);
                    UpdateStatus(msg.getSafeString());
                }
                else
                {
                    needsRefresh = true;
                    zapCache();
                    UpdateDisplay();
                    RedrawAll();
                }
            }
        }
        else if(!bNewTable)
        {
            if(psetup->RemoveWaveformTable(wf_index, table_index, false))
            {
                isSuccess = true;
                needsRefresh = true;
                zapCache();
                UpdateDisplay();
                RedrawAll();
            }
            else
            {
                UpdateStatus("Failed to set WaveformTable to \"\"");
            }
        }
    }

    ClockEditor * ed = (ClockEditor*)GetEditor();
    if(ed && isSuccess)
    {
        // updates the controls by default we'llupdate the sheets
        ed->ShowContents();
        RedrawAll();

        // if we've changed the structure of the patternSetup object (i.e., add/delete WaveformRef)
        // then make sure we tell the browser to do something.
        if(needsRefresh)
        {
            EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
            ed->sendEvent(event);

            delete event;
            event = NULL;
        }
    }

    delete [] safe_got;
    safe_got = NULL;

    return(True);
}

int ClockSheet::SSRowToSubRow(int ss_row)
{
    return ( ( ss_row - 1 ) % 5 );
}

Boolean ClockSheet::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                     int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;

    // row spanning here
    if ( m_adapter && (ss_col == CLOCK_WAVEFORMREF_NAME_COL || ss_col >= CLOCK_DISABLECOMPRESSION_COL)  //SPR161328 Add Disable Compression field to the PatternSetup Timing panel
         && ss_row > 0 && ss_row < NRows() )
    {
        // row 0 - title
        int sub_row = SSRowToSubRow(ss_row);

        if (sub_row == 0)
        {
            toRow = ss_row + 4;
            toCol = ss_col;
        }
        else
        {
            hideit = True;
            obscuringRow = ss_row - sub_row;
            obscuringCol = ss_col;
        }
    }
    // column spanning here
    else if (ss_row == 0 && ss_col >= CLOCK_WAVEFORMTABLES_COL && ss_col < NCols())
    {
        if(ss_col == CLOCK_WAVEFORMTABLES_COL)
        {
            toRow = ss_row;
            toCol = NCols() - 1;
        }
        else
        {
            hideit = True;
            obscuringRow = ss_row;
            obscuringCol = CLOCK_WAVEFORMTABLES_COL;
        }
    }

    return hideit;
}

const char* ClockSheet::getCellObjectText(int ss_row, int ss_col, 
                                          ev_ExprDisplayMode displayMode,
                                          Boolean autoCreateOK )
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so 
 *              that we can do the appropriate thing for a Browser MouseEvent. 
 *              That is, do we need to simply expand the tree or do we need to 
 *              change editors?
 */
Boolean ClockSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) 
    {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) 
                {
                    if(is_double_click(ss_row, ss_col, event->xbutton.time))
                    {
                        // for a double click, we need to pull the name of the row context
                        // and then push it to the browser.
                        if( (ss_col == CLOCK_USER_VALUE_COL || ss_col >= CLOCK_WAVEFORMTABLES_COL) &&
                            ss_row > 0 && ss_row < NRows() - 1 )
                        {
                            const char * name = NULL;
                            PSetupToolApp * app = (PSetupToolApp *)GetApplication();

                            if(ss_col == CLOCK_USER_VALUE_COL)
                            {
                                name = GetWaveformTableNameByRow(ss_row);
                            }
                            else
                            {
                                name = GetCellText(ss_row, ss_col);
                            }

                            if(name && app)
                            {
                                // rather than going directly to the browser which would require
                                // the clock editor to know intimat delails about the browser,
                                // app->UpdateEditorView which wouldn't select the entry in the 
                                // browser, I'm using this specialty service from the application
                                app->BrowseToEditor(name, EW_CLOCK_EDITOR);
                            }
                        }
                    }
                }
            }
            break;
    }
    return TRUE;
}

void ClockSheet::AbortDialogs()
{
    if(m_object_finder)
    {
        m_object_finder->Hide();
    }
}

void ClockSheet::DisableDialogs(Boolean enable)
{
    if(m_object_finder)
    {
       Widget wid = m_object_finder->GetSelectionBoxChild( XmDIALOG_APPLY_BUTTON );
       if(wid && XtIsManaged(wid))
       {
           XtSetSensitive(wid, enable);
       }

       wid = m_object_finder->GetSelectionBoxChild( XmDIALOG_OK_BUTTON );
       if(wid && XtIsManaged(wid))
       {
           XtSetSensitive(wid, enable);
       }

       wid = m_object_finder->GetSelectionBoxChild( XmDIALOG_LIST );
       if(wid && XtIsManaged(wid))
       {
//           XtSetSensitive(wid, enable);
       }
    }
}

const char *ClockSheet::GetWaveformTableNameByRow(int ss_row)
{
    EVO_PatSetup *psetup = GetPSetupObject(getRowContext(0));

    if(psetup && m_adapter)
    {
        int wf_index = m_adapter->SSRowToObj(ss_row);
        Clocking::Clock clock = Clocking::Clock(Clocking::T0 + SSRowToSubRow(ss_row));

        SharedMemory::lock shmLock;
        return psetup->GetWaveformTableByClock(wf_index, clock);
    }

    return NULL;
}

// BSB. temp solution
bool ClockSheet::isWaveformRefExists(const char* wfr)
{
    // for empty string return false
    if(wfr && strlen(wfr) == 0)
        return false;

    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);

    SharedMemory::lock shmLock;

    int num = 0;

    if(psetup)
        num = psetup->GetNumWaveformRefs();

    for(int index = 0; index < num; index++)
    {
        const char* name = psetup->GetWaveformRef(index);
        if(name && strcmp(name, wfr) == 0)
            return true;
    }

    return false;
}

int ClockSheet::getMaxWFTablesByRow()
{
    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);

    int retValue = 0;

    if(psetup)
    {
        SharedMemory::lock shmLock;

        int row_count = psetup->GetNumWaveformRefs();
        int val;

        for (int wf_index = 0; wf_index < row_count; wf_index++)
        {
            val = psetup->GetNumWaveformTables(wf_index);

            if(val > retValue)
            {
                retValue = val;
            }
        }
    }

    return retValue;
}
// node is just the cachetable row
// cachetable is akin to a fully expanded spreadsheet
/**********************************************************
* *
* *
* *       S Y N C   S H E E T  I N T E R F A C E
* *
* *
**********************************************************/

SyncSheet::SyncSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, 
                     int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, SYNC_INSTR_NUM_COLUMNS), 
    m_adapter(NULL)
{
    // synchronize to the menu settings
    m_adapter = new  SyncSheetAdapter();

    SetColMinWidth(50);

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[SYNC_INSTR_NUM_COLUMNS] = 
    {80,  // Timeset Name
        40,   // Primary Check box
        50,   // Clk Type
        50,   // User Value 
        50,   // Actual 
        50};  // Error
    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(CLOCK_DEFAULT_FREEZE_COL); // default freeze column

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

SyncSheet::~SyncSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;
}
Boolean SyncSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "SyncSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    else if (!EntryCell(fromRow, fromCol))
    {
        return False; // set an entry cell first
    }
    else
    {
        // entry cell set this
        toRow = fromRow;
        toCol = fromCol;
    }
    // single cell selection or no selection
    if(selection_type == SH_NO_SELECTION || 
       (fromRow == toRow && fromCol == toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "SyncSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "SyncSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    if(!(spare1 & PS_IS_EMPTY) 
       && (entry_id == COPY_MENU_ID || entry_id == CUT_MENU_ID))
    {
        return True;
    }

    if(!(spare1 & PS_IS_READ_ONLY) && entry_id == PASTE_MENU_ID)
    {
        return True;
    }
    return False;
}

void SyncSheet::EntryCellChange(int row, int col)
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    ClockEditor * ed = (ClockEditor*)GetEditor();
    if(ed == NULL){return;}

    // sbadalya 151315 02-12-2014
    if (col == CLOCK_USER_VALUE_COL && ed->isSpecParamFinderManaged())
    {
        ed->invokeSpecParamFinder(GetCellString(row, col, ev_ShowExpr));
    }

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager== NULL)  {return;}

    EW_EntryValue value;
    memset(&value, 0, sizeof(EW_EntryValue));

    value._entry_id = COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)COPY_MENU_ID, value._sensistive, True);

    value._entry_id = CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)CUT_MENU_ID, value._sensistive, True);

    value._entry_id = PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)PASTE_MENU_ID, value._sensistive, True);
}

void SyncSheet::DrawCell(int ss_row, int ss_col)
{
    if(m_adapter == NULL) return;

    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 
    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0;
    GetCellClipping(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell == NULL) return;
}
Expr * SyncSheet::getCellExpr( int ss_row, int )
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return NULL;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return NULL;}

    SharedMemory::lock shmLock;
    int wf_index = m_adapter->SSRowToObj(ss_row);
    if(wf_index < 0){return NULL;}

    //const Expr *UserA0Expr = NULL;
    //psetup->GetSyncTimeSetUserExpr(wf_index, UserA0Expr);
    //return (Expr *)UserA0Expr;
    return NULL; // BSB. ???
}


void SyncSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return;}

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if(GetCellLocation(rr, CLOCK_WAVEFORMREF_NAME_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    minWidths[CLOCK_WAVEFORMREF_NAME_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = CLOCK_WAVEFORMREF_NAME_COL; cc < num_cols; cc++  )
    {
        int textWidth = 45;// by default I'm not going smaller than this
        Boolean last_chance = False; // in case we are spanning a row
        // for what ever reason, we didn't find something visible in the pin name columns
        // this can happen if the user has dragged the columns to hide it. we will automatically set 
        // everything to the default
        if(first_visible_row >= 0)

        {
            for(rr = first_visible_row; rr < num_rows; rr++)
            {
                int rowWidth = -1;
                int left= 0, top=0, right=0, bottom=0;
                if(!GetCellLocation(rr, cc, left, top, right, bottom))
                {
                    if(last_chance)
                    {
                        break; // stop when we get to non visible
                    }
                    last_chance = True;
                }
    
                last_chance = False;
                SHStyleData style;
                style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc,&style);
    
                const char* text = getCellObjectText(rr, cc, mode);
                if(text)
                {
                    rowWidth = XTextWidth(style.font, text, strlen(text));
                    if(style.baseStyle == SH_STY_COMBO_BOX)  { 
                        rowWidth += LEVEL_QUANTA;
                    }
                }
                textWidth = maxWidth(rowWidth,textWidth);
            }
        }
        if(cc == CLOCK_WAVEFORMREF_NAME_COL) {
            textWidth += LEVEL_QUANTA;
        }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

// zap the cache
void SyncSheet::zapCache()
{
    if(m_adapter) m_adapter->Zap();
}

// returns the number of rows in the object. returns 0 if no
// object found. 
int SyncSheet::GetNumOfObjectRows()
{
    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);
    if(psetup)
    {
        SharedMemory::lock shmLock;
        return(psetup->GetNumSyncTimeSets());
    }
    return(0);
}

int SyncSheet::GetNumOfDisplayRows()
{
    return(GetNumOfObjectRows() +2);
}

// returns the number of columns in the object. returns 0 if no object found;
int SyncSheet::GetNumOfObjectCols()
{
    return(SYNC_INSTR_NUM_COLUMNS);
}

int SyncSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols());
}

void SyncSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

// how many categories do we have?
Boolean SyncSheet::calculate_internals()
{
    return(True);
}


void SyncSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        const SHStyleData * cell_style = cell->FetchCellStyle();
        if( cell_style )
        {
            *style = *cell_style;
        }
    }
}
/**
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 7 Append
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Freeze 
*/
void SyncSheet::do_name_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SyncSheet *page = ( SyncSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }
     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         case 2: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 3: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         case 4: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;

         case 6: // Insert a row
             page->InsertSyncRows();
             break;
         case 7: // Append a row
             page->AppendSyncRows();
              break;
         case 8: // Delete a row
             page->DeleteSyncRows();
              break;
         case 10: // Freeze
               page->Freeze();
               break;

    }
}


// does not include toRow
void SyncSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return;}

    psetToolApp->SetWatchCursor(True);


    SharedMemory::lock shmLock;
    bool succeeded = true;
    int wf_index = m_adapter->SSRowToObj(fromRow);
    if(atEnd) wf_index++;

    // only do this on main rows
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = psetup->InsertSyncTimeSet(wf_index);
    }
    psetToolApp->SetWatchCursor(False);
}
void SyncSheet::InsertSyncRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
    }
    toRow++;

    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);

    int wf_index = m_adapter->SSRowToObj(fromRow);

    // only do this on main rows
    if(wf_index > -1)
    {
        insertRows(fromRow, toRow);
    }
    Unselect();
    UpdateDisplay();
    FlushContents();
}
void SyncSheet::AppendSyncRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
    }
    toRow++;

    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);

    int wf_index = m_adapter->SSRowToObj(fromRow)+1;

    // only do this on main rows
    // only do this on main rows
    if(wf_index > -1)
    {
        InsertRows(toRow-fromRow, fromRow, False, -1, NULL, True);
        insertRows(fromRow, toRow, True);
        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();
    }
    Unselect();
    UpdateDisplay();
    FlushContents();
}

void SyncSheet::InsertMainRow(int wf_index)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return;}

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "SyncSheet::InsertMainRow(%d)", wf_index);

    psetup->InsertSyncTimeSet(wf_index);
}

// does not include toRow
void SyncSheet::deleteRows(int fromRow, int toRow)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;
    bool succeeded = true;
    int wf_index = m_adapter->SSRowToObj(fromRow);

    psetToolApp->SetWatchCursor(True);

    // we don't need to do this in reverse b/c we keep deleteing
    // the same row over and over since there is no relevant ss row data
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        psetup->RemoveSyncTimeSet(wf_index);
    }
    psetToolApp->SetWatchCursor(False);
}

void SyncSheet::DeleteSyncRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
    }
    toRow++;

    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);

    // do the delete backwards b/c it squishes
    DeleteRows(toRow - fromRow, fromRow, False, -1, NULL, True);
    deleteRows(fromRow, toRow);
    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
    Unselect();
  
    UpdateDisplay();
    FlushContents();
}

/**
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze
*/
void SyncSheet::do_primary_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SyncSheet *page = ( SyncSheet *)evm_get_info_pointer ( w );
    if (page == NULL) { return;}

    switch (item_no)
    {
        case 2:
        case 3:
            page->SetSelectedPrimary(item_no == 2); 
            break;
        case 5:
            page->Freeze();
             break;
    }
}
void SyncSheet::SetSelectedPrimary(Boolean enable)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow; // make it inclusive
    }
    for(int rr = fromRow; rr <= toRow; rr++)
    {
        SharedMemory::lock shmLock;
        SetCellText(rr, CLOCK_PRIMARY_COL, enable?"on":"off");// SetCellText already did the UpdateHeader
    }
    Unselect();
    FlushContents();//zapcache and by default, will redraw all
}

/**
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Expr...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 5 Cut
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Copy
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 8 Paste
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 10 Freeze
*/
void SyncSheet::do_user_value_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SyncSheet *page = ( SyncSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }

     // sbadalya 151315 02-12-2014
     ClockEditor *editor = (ClockEditor *) page->GetEditor();

     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         // sbadalya 151315 02-12-2014
         case 2: // Find Spec Param...
             if ( editor )
             {
                 editor->invokeSpecParamFinder(page->GetCellString(ss_row, ss_col, ev_ShowExpr));
             }
             break;

         // sbadalya 151315 02-12-2014
         case 3: // Expr...
             if ( editor )
             {
                 editor->spawnExprTool(page->GetCellString(ss_row, ss_col, ev_ShowExprName));
             }
             break;

         case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

         case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         // sbadalya 151315 02-12-2014
         case 7: // copy Entry Cell
            if ( editor )
            {
                editor->CopyExprNameToClipboard(page->GetCellString(ss_row, ss_col, ev_ShowExprName));
            }
            break;

         case 8: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;

         case 10: // Freeze
               page->Freeze();
               break;

    }

}

int SyncSheet::columnToSyncMenu(int ss_col)
{
    if(ss_col == CLOCK_WAVEFORMREF_NAME_COL){
        return(CLOCK_NAME_MENU);
    }
    if(ss_col == CLOCK_PRIMARY_COL) {
        return(CLOCK_PP_MENU);
    }
    if(ss_col == CLOCK_USER_VALUE_COL){
        return(CLOCK_EXPR_MENU);
    }
    return(MULTIMENU_DEFAULT);
}

/// \todo SyncSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo SyncSheet::PostBGMenu for now, menus only work on individual columns
void SyncSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if(mouse_row >= 0 && mouse_col >= 0 && mouse_row < NRows() && mouse_col < NCols())
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {         
            int selection_type = HasSelection();

            // There is a selection, is our point in the selection?
            if ( ( (mouse_row < fromRow || mouse_row > toRow) && selection_type != SH_COL_SELECTION )
                 || ( (mouse_col < fromCol || mouse_col > toCol) && selection_type != SH_ROW_SELECTION ) )
            {
                // Either no selection exists or the mouse click was not in the 
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;              
                }
           }
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && fromCol != mouse_col)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
            }
        }
        else
        {
            fromRow = toRow = mouse_row;
            fromCol = toCol = mouse_col;
        }

        // for now until we get a final answer, the column must match 
        if(fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToSyncMenu(mouse_col);
        switch(menu_to_use)
        {
            case CLOCK_PP_MENU:
                setupPPMenu(mouse_row, mouse_col);
                break;
            case CLOCK_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case CLOCK_EXPR_MENU:
                setupExprMenu(mouse_row, mouse_col);
                break;
        }
    }

    if(m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

/**
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze
*/
void SyncSheet::setupPPMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_PP_MENU;
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Set
    m_popup_menu->disable_menu_entry(menu,3); // Clear
    m_popup_menu->disable_menu_entry(menu,5); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,5); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Set
        m_popup_menu->enable_menu_entry(menu,3); // Clear
    }
}

/**
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Expr...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 5 Cut
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Copy
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 8 Paste
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 10 Freeze
*/
void SyncSheet::setupExprMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_EXPR_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep

    // sbadalya 151315 02-12-2014
    m_popup_menu->enable_menu_entry(menu,4); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep

    // sbadalya 151315 02-12-2014
    m_popup_menu->disable_menu_entry(menu,2); // 2 Find Spec Param...
    m_popup_menu->disable_menu_entry(menu,3); // 3 Expr...
    m_popup_menu->disable_menu_entry(menu,7); // 7 Copy Expr Name

    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,8); // Paste
    m_popup_menu->disable_menu_entry(menu,10); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,10); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,5); // Cut
        m_popup_menu->enable_menu_entry(menu,6); // Copy
    }
    if(!(spare1 & PS_IS_READ_ONLY))
    {
        // sbadalya 151315 02-12-2014
        if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find Spec Param...

            if(!(spare1 & PS_IS_EMPTY))
            {
                m_popup_menu->enable_menu_entry(menu,3); // Expr...
                m_popup_menu->enable_menu_entry(menu,7); // Copy Expr Name
            }
        }

        m_popup_menu->enable_menu_entry(menu,8); // Paste
    }
}


/**
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Freeze
*/
void SyncSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_NAME_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,6); // Insert
    m_popup_menu->disable_menu_entry(menu,7); // Append
    m_popup_menu->disable_menu_entry(menu,8); // Delete
    m_popup_menu->disable_menu_entry(menu,10); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,10); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow;
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Cut
        m_popup_menu->enable_menu_entry(menu,3); // Copy
        m_popup_menu->enable_menu_entry(menu,6); // Insert

        // 150074 10-11-2013 BSB
        if(m_adapter->SSRowToObj(ss_row) < GetNumOfObjectRows() - 1)
        {
            m_popup_menu->enable_menu_entry(menu,7); // Append
        }
    }

    // right now, Sync Name cells can be empty
    if(spare1 & PS_IS_MAIN_ROW)
    {
        m_popup_menu->enable_menu_entry(menu,8); // Delete
    }

    m_popup_menu->enable_menu_entry(menu,4); // Paste
}


evm_multimenu * SyncSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 4 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( CLOCK_NAME_MENU, "syncNameMenu", (XtCallbackProc)SyncSheet::do_name_menu);
    menu_control->add_menu( CLOCK_PP_MENU, "syncPrimaryMenu", (XtCallbackProc)SyncSheet::do_primary_menu);
    menu_control->add_menu( CLOCK_EXPR_MENU, "syncExprMenu", (XtCallbackProc)SyncSheet::do_user_value_menu);

    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 7 Append
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Freeze 

    menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze 

    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    // sbadalya 151315 02-12-2014
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 8 Paste
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 10 Freeze

    return(menu_control);
}

/// Get the applications browser view data
ClockViewData * SyncSheet::getClockViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){
        return(ClockViewData * )app->GetViewData(EW_CLOCK_EDITOR, NULL);
    }
    return(NULL);
}

Boolean SyncSheet::getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow)
{
    if(m_adapter == NULL) { return False; }

    fromMainRow = m_adapter->SSRowToObj(fromRow);
    toMainRow = m_adapter->SSRowToObj(toRow);

    return (fromMainRow > -1 && toMainRow >= fromMainRow);
}

Boolean SyncSheet::DoCustomCut()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if(!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
        {
            return False; // we'll not do anything w/ this
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;
    toCol++;

    // reverseDeleteSelected will recalculate the selected.
    if ( fromCol == CLOCK_WAVEFORMREF_NAME_COL && toCol >= CLOCK_WAVEFORMREF_NAME_COL)
    {
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name and flag for each selected row. this
        // creates the needed undo records.

        int groupId = undoList->GetUndoGroupID();

        if(m_adapter == NULL) { return True; } // shouldn't even have made it here...

        int fromMainRow = -1, toMainRow = -1;
        if(getSelectRegion(fromRow, toRow - 1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;
            for (int i = 0; i < num_rows; i++)
            {
                SetCellText(fromRow, CLOCK_WAVEFORMREF_NAME_COL, "", groupId, "Cut" ,True);
            }
        }

        RedrawAll();

        return True; // don't let it do the standard cut!!
    }

    return False; // don't let it do the standard cut!!
}

const char * SyncSheet::getColumnHeading(int ss_col)
{
    if(ss_col >= CLOCK_WAVEFORMREF_NAME_COL && ss_col <= CLOCK_ERROR_COL) {
        return(sync_headings[ss_col]);
    }
    return(NULL);
}

EV_TS_DisplayFields SyncSheet::getDataField(int, int ss_col)
{
    switch(ss_col)
    {
        case CLOCK_USER_VALUE_COL: 
            return(EV_TS_USER);
        case CLOCK_ACTUAL_COL: 
            return(EV_TS_ACTUAL);
        case CLOCK_ERROR_COL: 
            return(EV_TS_ERROR);
        default:
            break;
    }
    return(EV_TS_DISPLAY_LAST_FIELD);
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void SyncSheet::makeCell(int ss_row, int ss_col)
{
    shAlignType eAlignType = SH_TOP_ALIGN;

    if(  m_adapter == NULL ){
        return;
    }
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return;
    }

    shJustifyType eJustType = (ss_row == 0 || ss_col == CLOCK_PRIMARY_COL) ? SH_CENTER_JUSTIFY : SH_LEFT_JUSTIFY;
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application

    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    // is this the heading row?
    if(ss_row == 0)
    {
        eAlignType = SH_BOTTOM_ALIGN;

        const char * heading = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        spare_1 |= PS_IS_HEADING;
    }
    else if(psetup && ss_row < NRows()-1)
    {
        spare_1 |= PS_IS_MAIN_ROW;

        SharedMemory::lock shmLock;

        if(ss_col == CLOCK_TYPE_COL)
        {
            const char * label = "A0";
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(label)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(label)));
            spare_1 |= PS_IS_LABEL_ROW;

        }
        else if(ss_col == CLOCK_WAVEFORMREF_NAME_COL)
        {
            int wf_index = m_adapter->SSRowToObj(ss_row);
            const char * name = psetup->GetSyncTimeSetName(wf_index);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
        }
        else if(ss_col == CLOCK_PRIMARY_COL)
        {
            eAlignType = SH_CENTER_ALIGN;

            const char * isSet = "off";
            int wf_index = m_adapter->SSRowToObj(ss_row);
            if(psetup->GetA0PrimaryPeriod(wf_index)) { isSet = "on";}

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(isSet)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(isSet)));

            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TOGGLE_BUTTON));
        }
        else
        {
            int wf_index = m_adapter->SSRowToObj(ss_row);
            EV_TS_DisplayFields field = getDataField(ss_row, ss_col);

            ev_ExprDisplayMode mode = app->GetDisplayMode();
            const char * display_string = psetup->GetSyncTimeSetCellString(wf_index, field, mode);
            const char * cmd_string = display_string;
            const char * val_string = display_string;

            if(mode != ev_ShowExpr)
            {
                cmd_string = psetup->GetSyncTimeSetCellString(wf_index, field, ev_ShowExpr);
            }
            if(mode != ev_ShowValue)
            {
                val_string = psetup->GetSyncTimeSetCellString(wf_index, field, ev_ShowValue);
            }
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));
        }
    }

    builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(eJustType));
    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));

    const char * cmd_string = NULL;
    builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
    if(ss_row >= NRows()-1 || cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= PS_IS_EMPTY;
    }

    // now look if this is the very last row in which case we need to set all non timeset name
    // cells to readonly
    if( (ss_row >= NRows()-1 && ss_col != CLOCK_WAVEFORMREF_NAME_COL) 
        || (ss_row > 0 && (ss_col == CLOCK_TYPE_COL || ss_col > CLOCK_USER_VALUE_COL )))
    {
        spare_1 |= PS_IS_READ_ONLY;

        Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
    }
    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

PSetXMLEvtHandler * SyncSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new SyncTimeSetXmlParser(this);
}

EV_String * SyncSheet::serialize(int ss_row, int main_row, int mode)
{
    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    PSetupToolApp *app = (PSetupToolApp*) GetApplication();

    if (main_row < 0 || app == NULL){ return rtval;}

    ClockViewData * view = getClockViewData();
    if(view == NULL){return(rtval);}

    TimingRowContext *timeRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timeRowCxt);
    if(psetup == NULL) {return(rtval);}

    const char * wfString = (main_row >= psetup->GetNumSyncTimeSets()) ? "" :  psetup->GetSyncTimeSetName(main_row);

    char buff[24];
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n<SyncName>";
    output += wfString;
    output += "</SyncName>\n";
    if(wfString && *wfString != '\0')
    {
        output += "<A0Primary>";
        output += psetup->GetA0PrimaryPeriod(main_row)?"on":"off";
        output += "</A0Primary>\n";
        wfString = psetup->GetSyncTimeSetCellString(main_row, EV_TS_USER, app->GetDisplayMode());
        if(wfString && *wfString != '\0')
        {
            output += "<UserVal>";
            output += wfString;
            output += "</UserVal>\n";
        }
    }
    output += "</MainRow>\n";
    return(rtval);
}

Boolean SyncSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                  Boolean isCellOp, SHUndoEvent * doEvent)
{
    bool needsRefresh = false; // to tell if this effects the browser or not
    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if( got == NULL && text && strlen(text) == 0 ) // object string is NULL, 
    {
        return(True); // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    // set up the context of the edit here
    ClockViewData * view = getClockViewData();
    if(view == NULL){return(True);}

    TimingRowContext *timeRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timeRowCxt);
    if(psetup == NULL) {
        return(True);
    }
    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    int wf_index = m_adapter->SSRowToObj(ss_row);
    SharedMemory::lock shmLock;

    if(ss_col == CLOCK_WAVEFORMREF_NAME_COL)
    {
        psetToolApp->SetWatchCursor(True);

        // we should never use the default ss entry undo for this column.
        if (doEvent) 
        {
            doEvent->SetDone(True);
        }

        int num_ts_rows = psetup->GetNumSyncTimeSets();
        Boolean isNewRow = (wf_index >= num_ts_rows);

        EV_String * undoData = serialize(ss_row, wf_index);
        if(text == NULL || *text == '\0')
        {
            // in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            // have serialize encode it.
            Boolean bInsertToRecover = (wf_index == num_ts_rows-1)? False: True;

            if(!psetup->RemoveSyncTimeSet(wf_index))
            {
                EV_String msg;
                msg.sprintf("Failed to remove \"%s\" to the sync.", safe_got);
                UpdateStatus(msg.getSafeString());
            }
            else
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND, 
                                                   this, wf_index, -1, undoData, groupId, label));
                undoData = NULL;

                DeleteRows(1, ss_row, False, -1, NULL, True); // if I use modifyData I have to use the ss tab delimit data

                zapCache();
                UpdateDisplay();
                RedrawAll();
                needsRefresh = true;
            }
        }
        else 
        {

            if(isNewRow)
            {
                InsertRows(1, ss_row, False, -1, NULL, True);
                insertRows(ss_row, ss_row+1);// if I use modifyData I have to use the ss tab delimit data 
                                             // which doesn't account for the 2 ss rows for each 1 data row
            }

            if(!psetup->SetSyncTimeSet(wf_index, text))
            {
                EV_String msg;
                if(isNewRow){
                    msg.sprintf("Failed to add \"%s\" to the sync.", text);
                }
                else{
                    msg.sprintf("Failed to set \"%s\" in the sync.", text);
                }
                UpdateStatus(msg.getSafeString());

                if(isNewRow)
                {
                    deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data 
                    DeleteRows(1, ss_row, False, -1, NULL, True);
                }
            }
            else 
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, wf_index, -1, undoData, groupId, label));
                undoData = NULL;

                zapCache();
                needsRefresh = true;
            }
        }
        // we didn't do anything... don't add an undo then
        if(undoData)
        {
            delete undoData;
            undoData = NULL;
        }
        psetToolApp->SetWatchCursor(False);
    }
    else if(ss_col == CLOCK_PRIMARY_COL)
    {
        if(strcmp(text, "on") == 0 || strcmp(text, "off") == 0)
        {
            bool isPrimary = (strcmp(text, "on") == 0);
            psetup->SetA0PrimaryPeriod(wf_index, isPrimary);
            m_adapter->ZapCell(ss_row, ss_col);
        }
    }
    else if(ss_col == CLOCK_USER_VALUE_COL)
    {
        bool isSuccess = psetup->SetSyncTimeSetA0UserString(wf_index, text);
        if(!isSuccess)
        {
            EV_String msg;
            msg.sprintf("Failed to set User Value to \"%s\"", text);
            UpdateStatus(msg.getSafeString());
        }
        zapCache();
    }

    ClockEditor * ed = (ClockEditor*)GetEditor();
    if(ed)
    {
        // updates the controls by default we'll update the sheets
        ed->ShowContents();
        RedrawAll();

        // if we've changed the structure of the patternSetup object (i.e., add/delete TimeSets)
        // then make sure we tell the browser to do something.
        if(needsRefresh)
        {
            EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
            ed->sendEvent(event);

            delete event;
            event = NULL;
        }
    }
    delete [] safe_got;
    safe_got = NULL;

    return(True);
}

const char* SyncSheet::getCellObjectText(int ss_row, int ss_col, 
                                         ev_ExprDisplayMode displayMode,
                                         Boolean autoCreateOK )
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

// sbadalya 151315 02-12-2014
const char *SyncSheet::GetCellString(int row, int col, ev_ExprDisplayMode mode)
{
    // clocking sheet only has 1 context
    TimingRowContext *timingRowCxt = (TimingRowContext *) getRowContext(0);
    EVO_PatSetup *psetup = GetPSetupObject(timingRowCxt);

    if (psetup && m_adapter)
    {
        int index = m_adapter->SSRowToObj(row);
        EV_TS_DisplayFields field = getDataField(row, col);

        if (index >= 0 && field != EV_TS_DISPLAY_LAST_FIELD)
        {
            SharedMemory::lock shmLock;
            return psetup->GetSyncTimeSetCellString(index, field, mode);
        }
    }

    return NULL;
}

void ClockEditor::PushContext(EW_Context *cxt)
{
    if(cxt )
    {
    }
}

void ClockEditor::ApplyControlWidget(Widget w, Boolean value)
{
    if(w == NULL) {
        return;
    }

    EW_Context * cxt = GetContext();
    EVO_PatSetup * psetup = NULL;
    SharedMemory::lock shmLock;

    // create a node for our top object... is it a psetup or timeset
    if(cxt){ 
        psetup = GetPSetupObject(cxt);
    }
    if(psetup == NULL){
        return;
    }

    if(w == _autoCompute)
    { 
        psetup->SetAutoComputeBasePeriod((bool)value);
        // update the widget
        Boolean auto_compute_base = psetup->GetAutoComputeBasePeriod();
        XmToggleButtonSetState(_autoCompute, auto_compute_base, False);

    }
    else if(w == _periodRadio ||  w == _frequencyRadio)
    {
        // If 'val = false', it sets to Frequency mode (default setting).
        Boolean isFrequency = False;

        // If the active widget is period and 'val = true',  it sets to Period    mode.
        if(w == _periodRadio && value != False) {
            isFrequency = True;
        }
        psetup->SetClockingDisplayMode(isFrequency);

        Boolean isPeriodDisplay = psetup->GetClockingDisplayMode();

        // make sure each widget is appropriately set
        XmToggleButtonSetState(_periodRadio, isPeriodDisplay, False);
        XmToggleButtonSetState(_frequencyRadio, !isPeriodDisplay, False);
    }

    // now update the spreadsheet
    ClockSheet * sheet = (ClockSheet *)GetSheet();
    if(sheet) sheet->FlushContents();

    InstrumentSheet* instrSheet = (InstrumentSheet*)GetInstrumentSheet();
    if(instrSheet) 
        instrSheet->FlushContents();

    SyncSheet * syncSheet = GetSyncSheet();
    if(syncSheet) {
        syncSheet->FlushContents();
    }
}

void ClockEditor::AbortDialogs()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }

    sheet = GetInstrumentSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }

    sheet = GetSyncSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }

    // sbadalya 151315 02-12-2014
    if(specParamFinder)
    {
        Widget dlog = specParamFinder->GetWidget(spec_finder::FINDER_DLOG);
        if(dlog)
        {
            XtUnmanageChild(dlog);
        }
    }
}

void ClockEditor::DisableDialogs(Boolean enable)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->DisableDialogs(enable);
    }

    // sbadalya 151315 02-12-2014
    if(specParamFinder)
    {
        Widget dlog = specParamFinder->GetWidget(spec_finder::FINDER_DLOG);
        if(dlog)
        {
            XtSetSensitive( XmSelectionBoxGetChild( dlog, XmDIALOG_OK_BUTTON), enable);
            XtSetSensitive( XmSelectionBoxGetChild( dlog, XmDIALOG_APPLY_BUTTON), enable);
        }
    }
}

void ClockEditor::timing_control_cb(Widget w, XtPointer client_data, XtPointer call_data)
{
    ClockEditor * ed = (ClockEditor*)client_data;
    XmToggleButtonCallbackStruct * tcbs = (XmToggleButtonCallbackStruct *)call_data;

    if(ed)  ed->ApplyControlWidget(w, tcbs->set);
}

void ClockEditor::ResetInternals(Boolean suppressRedraw)
{
    // all three sheets that make up this editor must be zapped and flapped
    ClockSheet * clksheet = (ClockSheet*)GetSheet();
    if(clksheet)
    {
        clksheet->FlushContents(True); // suppress the redraw before the restructure
        clksheet->SetObject(suppressRedraw); 
    }

    InstrumentSheet* instrSheet = GetInstrumentSheet();
    if(instrSheet)
    {
        instrSheet->FlushContents(True); // suppress the redraw before the restructure
        instrSheet->SetObject(suppressRedraw); 
    }

    SyncSheet * syncSheet = GetSyncSheet();
    if (syncSheet)
    { 
        syncSheet->FlushContents(True); // suppress the redraw before the restructure
        syncSheet->SetObject(suppressRedraw); 
    }
}

ClockEditor::ClockEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_CLOCK_EDITOR), _control_form(NULL), m_pane_manager(NULL),
_instrHSB(NULL), _instrVSB(NULL), _syncHSB(NULL), _syncVSB(NULL),
specParamFinder(NULL), specFinderExpr(NULL) // sbadalya 151315 02-12-2014
{
    //  SetTitle(1);
    Cardinal ac = 0;
    Arg      args[256];

    ac = 0;
    XtSetArg(args[ac], XmNx, 11); ac++;
    XtSetArg(args[ac], XmNy, 173); ac++;
    XtSetArg(args[ac], XmNwidth, 256); ac++;

    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;

    _editorWid = XmCreateForm(parent,(String)"clockForm",args, ac);
    XtManageChild(_editorWid);


    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "TimingTitle", this);
        SetTitleString(CLOCK_TITLE);
    }

    if(!HasTitle()&& _titleBarWid)
        XtUnmanageChild(_titleBarWid);

    ac = 0;
    XtSetArg(args[ac], XmNheight, TIMING_CONTROL_HEIGHT); ac++;

    XtSetArg(args[ac],XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac],XmNbottomAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNtopOffset, HasTitle()?TITLE_BAR_HEIGHT:0 ); ac++;

    _control_form = XmCreateForm(_editorWid,(String)"timingControlForm",args, ac);
    XtManageChild(_control_form);


//////////////////////////////////////////////////////////////////////////////////
//////////////////  add timing_control's buttons and stuff here //////////////////
//////////////////////////////////////////////////////////////////////////////////
    // put the auto compute base toggle here
    ac = 0;
    XmString tmp = XmStringCreateLocalized((char*)"Auto Compute Base" );
    XtSetArg(args[ac], XmNlabelString, tmp); ac++;
    XtSetArg(args[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
    XtSetArg(args[ac], XmNspacing, 2); ac++;
    XtSetArg(args[ac], XmNindicatorType, XmN_OF_MANY); ac++;
    XtSetArg(args[ac], XmNindicatorSize, 16); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftOffset, 5); ac++;
    _autoCompute = XmCreateToggleButton(_control_form,(String)"autoToggle",args,ac);
    XtManageChild(_autoCompute);
    XmStringFree((XmString)tmp);

    XtAddCallback(_autoCompute, XmNvalueChangedCallback, timing_control_cb, (XtPointer)this);

    ac = 0;
    tmp = XmStringCreateLocalized((char*)"Period" );
    XtSetArg(args[ac], XmNlabelString, tmp); ac++;
    XtSetArg(args[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
    XtSetArg(args[ac], XmNindicatorSize, 16); ac++;
    XtSetArg(args[ac], XmNsensitive, True); ac++;
    XtSetArg(args[ac], XmNindicatorType, XmONE_OF_MANY_ROUND); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNwidth, 75); ac++;
    XtSetArg(args[ac], XmNrightOffset, 5); ac++;
    _periodRadio = XmCreateToggleButton(_control_form,(String)"periodRadio",args, ac);
    XtManageChild(_periodRadio);
    XmStringFree((XmString)tmp);

    XtAddCallback(_periodRadio, XmNvalueChangedCallback, timing_control_cb, (XtPointer)this);

    ac = 0;
    tmp = XmStringCreateLocalized((char*)"Frequency" );
    XtSetArg(args[ac], XmNlabelString, tmp); ac++;
    XtSetArg(args[ac], XmNalignment, XmALIGNMENT_BEGINNING); ac++;
    XtSetArg(args[ac], XmNindicatorSize, 16); ac++;
    XtSetArg(args[ac], XmNsensitive, True); ac++;
    XtSetArg(args[ac], XmNindicatorType, XmONE_OF_MANY_ROUND); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_NONE); ac++;
    XtSetArg(args[ac], XmNwidth, 100); ac++;
    XtSetArg(args[ac], XmNrightOffset, 5); ac++;
    XtSetArg(args[ac], XmNrightWidget, _periodRadio); ac++;
    _frequencyRadio = XmCreateToggleButton(_control_form,(String)"frequencyRadio",args, ac);
    XtManageChild(_frequencyRadio);
    XmStringFree((XmString)tmp);

    XtAddCallback(_frequencyRadio, XmNvalueChangedCallback, timing_control_cb, (XtPointer)this);

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// pain manager goes here ////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_WIDGET); ac++;
    XtSetArg(args[ac], XmNtopWidget, _control_form); ac++;
    XtSetArg(args[ac], XmNtopOffset, 5); ac++;
    XtSetArg(args[ac], XmNbottomOffset,HasResize()?5:0); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;

    Widget paneForm = XmCreateForm(_editorWid,(String)"paneForm",args, ac);
    XtManageChild(paneForm);

    m_pane_manager = new evm_pane_manager(paneForm, EVM_PANE_HORIZONTAL);
    Widget managerForm = m_pane_manager->get_pane(); // Is NOT the paneForm we just gave it.

    XtVaSetValues( managerForm,
                   XmNtopAttachment, XmATTACH_FORM, 
                   XmNrightAttachment, XmATTACH_FORM, 
                   XmNbottomAttachment, XmATTACH_FORM, 
                   XmNleftAttachment, XmATTACH_FORM,  
                   NULL);

    //////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget sheetForm = XmCreateForm(managerForm,(String)"sheetForm",args, ac);
    XtManageChild(sheetForm);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget scrolledSheetWindow = XmCreateScrolledWindow(sheetForm,(String)"scrolledSheetWindow",args, ac);
    XtManageChild(scrolledSheetWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("clockSpreadsheet", spreadsheetWidgetClass,
                                        scrolledSheetWindow,args, ac);    
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    Widget vscrollBar = XmCreateScrollBar(scrolledSheetWindow,(String)"clockVSB",args, ac);
    XtManageChild(vscrollBar);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    Widget  hscrollBar = XmCreateScrollBar(scrolledSheetWindow,(String)"clockHSB",args, ac);
    XtManageChild(hscrollBar);

    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledSheetWindow, args, ac);

    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    Widget formulaWidget = NULL;
    if(app)
    {
        EW_MotifForumlabarManager * formulabarManager = (EW_MotifForumlabarManager*)app->GetFormulabarManager();
        formulaWidget = formulabarManager?formulabarManager->GetFormulaWidget():NULL;
    }

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, hscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, vscrollBar); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, NULL); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_clock_sheet = new ClockSheet(this, args, ac, spreadsheet, g_gcm, 2);
    // insert the sheetForm into the pane manager
    m_pane_manager->set_pane_child(CLOCK_SHEET_SIDE, sheetForm);

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////// instrument spreadsheet widgets here ///////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget instrForm = XmCreateForm(managerForm,(String)"instrForm",args, ac);
    XtManageChild(instrForm);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget scrolledInstrWindow = XmCreateScrolledWindow(instrForm,(String)"scrolledInstrWindow",args, ac);
    XtManageChild(scrolledInstrWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("instrSpreadsheet", spreadsheetWidgetClass,
                                        scrolledInstrWindow,args, ac);    

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 16); ac++;
    _instrVSB = XmCreateScrollBar(scrolledInstrWindow,(String)"instrVSB",args, ac);
    XtManageChild(_instrVSB);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    _instrHSB = XmCreateScrollBar(scrolledInstrWindow,(String)"instrHSB",args, ac);
    XtManageChild(_instrHSB);


    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledInstrWindow, args, ac);

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, _instrHSB); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, _instrVSB); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_instr_sheet = new InstrumentSheet(this, args, ac, spreadsheet, g_gcm, 2);
    // insert the sheetForm into the pane manager
    m_pane_manager->set_pane_child(CLOCK_INSTR_SIDE, instrForm);

    // sbadalya 151315 02-12-2014
    XtAddCallback ( spreadsheet, XmNfocusCallback, (XtCallbackProc)focusChangedCb, (XtPointer) m_instr_sheet );

    /////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////// sync spreadsheet widgets here /////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////
    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget syncForm = XmCreateForm(managerForm,(String)"syncForm",args, ac);
    XtManageChild(syncForm);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNnavigationType, XmEXCLUSIVE_TAB_GROUP); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    Widget scrolledSyncWindow = XmCreateScrolledWindow(syncForm,(String)"scrolledSyncWindow",args, ac);
    XtManageChild(scrolledSyncWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("syncSpreadsheet", spreadsheetWidgetClass,
                                        scrolledSyncWindow,args, ac);    

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 16); ac++;
    _syncVSB = XmCreateScrollBar(scrolledSyncWindow,(String)"syncVSB",args, ac);
    XtManageChild(_syncVSB);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    _syncHSB = XmCreateScrollBar(scrolledSyncWindow,(String)"synHSB",args, ac);
    XtManageChild(_syncHSB);


    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledSyncWindow, args, ac);

    ac = 0;
    XtSetArg(args[ac], (String)spreadsheetNhScrollBar, _syncHSB); ac++;
    XtSetArg(args[ac], (String)spreadsheetNvScrollBar, _syncVSB); ac++;
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_sync_sheet = new SyncSheet(this, args, ac, spreadsheet, g_gcm, 2);
    // insert the sheetForm into the pane manager
    m_pane_manager->set_pane_child(CLOCK_SYNC_SIDE, syncForm);

    // sbadalya 151315 02-12-2014
    XtAddCallback ( spreadsheet, XmNfocusCallback, (XtCallbackProc)focusChangedCb, (XtPointer) m_sync_sheet );
}

ClockEditor::~ClockEditor()
{
    if(m_clock_sheet)
    {
        Widget wid = m_clock_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_clock_sheet;
        m_clock_sheet = NULL;
    }

    // sbadalya 151315 02-12-2014
    if (specParamFinder)
    {
        delete specParamFinder;
    }
    if (specFinderExpr)
    {
        SharedMemory::lock shmLock;
        delete specFinderExpr;
    }
}
void ClockEditor::Unhide()
{
    if(m_pane_manager)
    {
        m_pane_manager->set_pane_percentage(CLOCK_SHEET_SIDE, DEFAULT_INSTR_PERCENTAGE);
        m_pane_manager->set_pane_percentage(CLOCK_INSTR_SIDE, DEFAULT_CLOCK_PERCENTAGE - DEFAULT_INSTR_PERCENTAGE);
    }

    ClockSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->Unhide();
    }

    InstrumentSheet* instrSheet = GetInstrumentSheet();
    if(instrSheet)
    {
        instrSheet->Unhide();
    }

    SyncSheet * syncSheet = GetSyncSheet();
    if(syncSheet)
    {
        syncSheet->Unhide();
    }
}

void ClockEditor::FlushContents(Boolean suppressRedraw)
{
    //update the controls, but don't automatically update the view. do it separately (don't need to restructure)
    ShowContents(True);

    ClockSheet * sheet = GetSheet();
    if(sheet == NULL){
        return;
    }
    sheet->FlushContents(suppressRedraw);

    // this editor has more than one sheet
    InstrumentSheet* instrSheet = GetInstrumentSheet();
    if(instrSheet == NULL)
        return;
    instrSheet->FlushContents(suppressRedraw);

    SyncSheet * syncSheet = GetSyncSheet();
    if(syncSheet == NULL) {
        return;
    }
    syncSheet->FlushContents(suppressRedraw);
}

void ClockEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);
    ClockSheet * sheet = GetSheet();
    if(sheet == NULL){
        return;
    }
    sheet->UpdateDisplay();

    // this editor has a secondary sheet
    InstrumentSheet* instrSheet = GetInstrumentSheet();
    if(instrSheet == NULL)
        return;
    instrSheet->UpdateDisplay();


    SyncSheet * syncSheet = GetSyncSheet();
    if(syncSheet == NULL) {
        return;
    }

    syncSheet->UpdateDisplay();
}


Boolean ClockEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    Boolean isAllowed = False;

    EditorSheet * sheet = GetLastSheet( );
    ClockSheet * clockSheet = (ClockSheet *)GetSheet();
    SyncSheet * syncSheet = GetSyncSheet();    
    InstrumentSheet* instrSheet = GetInstrumentSheet();
    
    if(sheet == clockSheet)
    {
        return clockSheet->IsAllowed(entry_id);
    }

    if(sheet == instrSheet)
    {
        return instrSheet->IsAllowed(entry_id);
    }

    if(sheet == syncSheet)
    {
        return syncSheet->IsAllowed(entry_id);
    }

    return False;
}

void ClockEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == COPY_MENU_ID ||
       value->_entry_id == CUT_MENU_ID ||
       value->_entry_id == PASTE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }
}

void ClockEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_ToolbarManager * toolbarManager = (EW_ToolbarManager*)from_element->ToToolbarManager();
        if(toolbarManager== NULL) { 
            return;
        }

        PSetupToolApp * appTool = (PSetupToolApp*)toolbarManager->GetApplication();
        if(appTool == NULL){
            return;
        }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){
            return;
        }

        ClockSheet * sheet = GetSheet();
        if(sheet == NULL){
            return;
        }

        ViewSheetAdapter * adapter = sheet->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "ClockEditor::onToolbarSelect got event %d", entry_id);
            //fprintf(stderr, "ClockEditor::onToolbarSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;            
            }
        }
    }
}

void ClockEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL) { 
            return;
        }

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL){
            return;
        }

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){
            return;
        }

        ClockSheet * sheet = GetSheet();
        if(sheet == NULL){
            return;
        }

        ViewSheetAdapter * adapter =sheet->GetSheetAdapter();

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "ClockEditor::onMenuSelect got event %d", entry_id);
        //    fprintf(stderr, "ClockEditor::onMenuSelect got event %d\n", entry_id);

            switch(entry_id)
            {
                case VALUE_MENU_ID:
                    SetDisplayMode(ev_ShowValue);
                    break;
                case EXPR_MENU_ID:
                    SetDisplayMode(ev_ShowExpr);
                    break;
                case MVALUE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiValue);
                    break;
                case MRANGE_MENU_ID:
                    SetDisplayMode(ev_ShowMultiRange);
                    break;            
            }
        }
    }
}

void ClockEditor::ShowContents(Boolean suppressUpdates)
{
    ClockSheet * sheet = (ClockSheet*)GetSheet();

    InstrumentSheet* instrSheet = GetInstrumentSheet();
    SyncSheet * syncSheet = GetSyncSheet();

    if(sheet)
    {
        if(!suppressUpdates)
        {
            sheet->UpdateDisplay();
            sheet->FlushContents();
            if(instrSheet != NULL) 
            {
                instrSheet->UpdateDisplay();
                instrSheet->FlushContents();
            }
            if(syncSheet != NULL) 
            {
                syncSheet->UpdateDisplay();
                syncSheet->FlushContents();
            }
        }

        EW_Context * cxt = GetContext();
        EVO_PatSetup * psetup = NULL;
        SharedMemory::lock shmLock;

        // create a node for our top object... is it a psetup or timeset
        if(cxt){ 
            psetup = GetPSetupObject(cxt);
        }
        if(psetup == NULL){
            return;
        }

        Boolean auto_compute_base = psetup->GetAutoComputeBasePeriod();
        Boolean isPeriodDisplay = psetup->GetClockingDisplayMode();
        XmToggleButtonSetState(_autoCompute, auto_compute_base, False);
        XmToggleButtonSetState(_periodRadio, isPeriodDisplay, False);
        XmToggleButtonSetState(_frequencyRadio, !isPeriodDisplay, False);
    }
}

// sbadalya 151315 02-12-2014
void ClockEditor::spawnExprTool(const char *exprName)
{
    if(exprName)
    {
        if(expr_comm)
        {
            expr_comm->set_opt_uif1(exprName);
            expr_comm->examine_object();
            psetToolApp->SetWatchCursor(True);
        }
    }
    else
    {
        EV_String evs;
        evs.sprintf("No expression name was found.");
        psetToolApp->UpdateStatus(evs.getSafeString());
    }
}

// sbadalya 151315 02-12-2014
void ClockEditor::CopyExprNameToClipboard(const char *exprName)
{
    EV_String evs;
    if (exprName  && *exprName)
    {
        evs.sprintf("ExprName = %s", exprName);

        // Use the XmClipboard routines to copy the text to the clipboard.
        // If errors occur, just give up.
        long itemID = 0;
        XmString s;
        int stat = XmClipboardStartCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()),
                                        s=XmStringCreateSimple((char*)"enVisionSpreadsheet"),
                                        XtLastTimestampProcessed(XtDisplay(GetWidget())), (Widget)GetWidget(), NULL,
                                        &itemID);
        XmStringFree(s);

        if (stat != ClipboardSuccess) return;
        if (XmClipboardCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID, (char *)"STRING",
                            (XtPointer)exprName, strlen(exprName), 0, NULL) != ClipboardSuccess)
        {
            return;
        }
        XmClipboardEndCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID);
    }
    else
    {
        evs.sprintf("No expression was found.");
    }

    psetToolApp->UpdateStatus(evs.getSafeString());
}

// sbadalya 151315 02-12-2014
void ClockEditor::invokeSpecParamFinder(const char *exprString)
{
    if ( specParamFinder == NULL )
    {
        specParamFinder = new spec_finder;
    }

    {
        SharedMemory::lock shmLock;

        if ( specFinderExpr == NULL )
        {
            specFinderExpr =  new(BASE_SHMINFO) Expr();
        }
        
        specFinderExpr->Change(exprString ? exprString : "");
    }

    specParamFinder->manage (GetWidget(), specFinderExpr, (XtCallbackProc) specFinderCb);
}

// sbadalya 151315 02-12-2014
bool ClockEditor::isSpecParamFinderManaged()
{
    if(specParamFinder)
    {
        Widget dlog = specParamFinder->GetWidget(spec_finder::FINDER_DLOG);
        return dlog && XtIsManaged(dlog);
    }

    return false;
}

// sbadalya 151315 02-12-2014
void ClockEditor::specFinderCb( Widget, XtPointer client, XtPointer )
{
    PSetupEditor *activeEd = (PSetupEditor *) psetToolApp->GetActiveEditor();
    if(activeEd == NULL || activeEd->GetEditorType() != EW_CLOCK_EDITOR)
    {
        psetToolApp->AlertStatus("The current editor does not support adding parameters to Timing Workspace.");
        return; // do nothing
    }
    ClockEditor *editor = (ClockEditor *) activeEd;
    EditorSheet *sheet = editor->GetLastSheet();
    if(sheet == NULL) { return; /* internal error and means something is corrupt... should never happen */ }

    spec_finder *sf = (spec_finder *) client;
    char *specValue = sf->get_spec_value();

    char param[OBJECT_NAME_LENGTH*2], junk[OBJECT_NAME_LENGTH*2];
    memset( param, 0, sizeof(param));
    memset( junk, 0, sizeof(junk));    

    if ( specValue && *specValue )
    {
        // break the string into its composite parts
        TR_DEBUG1 ( PSET_TOOL, BIT_22, 0, " specFinderCb() = %s", specValue);
        sscanf ( specValue, "%1023s %1023s", param, junk );
    }

    int ss_row = 0, ss_col = 0;
    if(!sheet->EntryCell(ss_row, ss_col))
    {
        sheet->UpdateStatus("No cell is selected.");
    }
    else
    {
        sheet->SetCellText(ss_row, ss_col, param);
    }
    if ( specValue )
    {
        XtFree(specValue);
    }
}

// sbadalya 151315 02-12-2014
void ClockEditor::focusChangedCb(Widget w, XtPointer clientData, XtPointer)
{
    if (clientData)
    {
        EditorSheet *sheet = (EditorSheet *) clientData;
        int row, col;
        if (sheet->EntryCell(row, col) &&
            !sheet->ChangeEntryCell(row, col))
        {
            // reset the current cell, if we were already on it, then the sheet doesn't
            // call our EntryCellChange for us... recall it
            sheet->EntryCellChange(row, col);
        }
    }
}

EW_Editor * clockBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget) toolkit_data;
    // allows the ClockEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if(parent && context && context->m_editor_type == EW_CLOCK_EDITOR && molo && gcm)
    {         
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {
            return(NULL);
        }

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){
            return(NULL);
        }

        ClockEditor * ed = new ClockEditor(molo,parent, context, gcm);

        ClockSheet * sheet = ed->GetSheet();
        sheet->SetUndoList(appTool->GetUndoList());

        InstrumentSheet* instrSheet = ed->GetInstrumentSheet();
        instrSheet->SetUndoList(appTool->GetUndoList());

        SyncSheet * syncSheet = ed->GetSyncSheet();
        syncSheet->SetUndoList(appTool->GetUndoList());

        // initial display of things, by default we'll update the sheets
        ed->ShowContents();

        menuManager->addListener(new EW_Observer(EW_Event::EW_MENU_SELECT_ID, (EW_Element*)ed));

        EW_ToolbarManager * toolbarManager =appTool->GetToolbarManager();
        if(toolbarManager)
        {
            toolbarManager->addListener(new EW_Observer(EW_Event::EW_TOOLBAR_SELECT_ID, (EW_Element*)ed));
        }

        return(ed);    
    }

    return(NULL);
}



ClockViewData::ClockViewData(PSetupToolApp *app)
  : EditorViewData(app), m_current_context(NULL), 
    m_instrSheet_vsb(0), m_instrSheet_hsb(0), m_instrSheet_entry_row(-1), 
    m_instrSheet_entry_col(-1), m_instrSheet_row_heights(NULL), m_instrSheet_col_widths(NULL),
    m_syncSheet_vsb(0), m_syncSheet_hsb(0), m_syncSheet_entry_row(-1), 
    m_syncSheet_entry_col(-1), m_syncSheet_row_heights(NULL),
    m_syncSheet_col_widths(NULL), m_sash_position(DEFAULT_CLOCK_PERCENTAGE), m_sash2_position(DEFAULT_INSTR_PERCENTAGE)
{
    m_num_sheet_rows = m_num_syncSheet_rows = m_num_instrSheet_rows = 1;
    m_num_sheet_cols = CLOCK_NUM_COLUMNS;
    m_num_syncSheet_cols = m_num_instrSheet_cols = SYNC_INSTR_NUM_COLUMNS;
}

ClockViewData::~ClockViewData()
{
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
}

void  ClockViewData::clearView()
{
    m_sash_position = DEFAULT_CLOCK_PERCENTAGE;
    m_sash2_position = DEFAULT_INSTR_PERCENTAGE;

    // scrollbar settings
    m_syncSheet_vsb = m_syncSheet_hsb = 0;
    m_instrSheet_vsb = m_instrSheet_hsb = 0;

    m_num_sheet_rows = m_num_syncSheet_rows = m_num_instrSheet_rows = 1;
    m_num_sheet_cols = CLOCK_NUM_COLUMNS;
    m_num_syncSheet_cols = m_num_instrSheet_cols = SYNC_INSTR_NUM_COLUMNS;

    // entry cell settings
    m_syncSheet_entry_row = m_syncSheet_entry_col = -1;
    m_instrSheet_entry_row = m_instrSheet_entry_col = -1;

    if (m_instrSheet_row_heights)
    {
        delete [] m_instrSheet_row_heights;
        m_instrSheet_row_heights = NULL;
    }
    if (m_instrSheet_col_widths)
    {
        delete [] m_instrSheet_col_widths;
        m_instrSheet_col_widths = NULL;
    }

    if (m_syncSheet_row_heights)
    {
        delete [] m_syncSheet_row_heights;
        m_syncSheet_row_heights = NULL;
    }
    if (m_syncSheet_col_widths)
    {
        delete [] m_syncSheet_col_widths;
        m_syncSheet_col_widths = NULL;
    }
}

EW_Context * ClockViewData::MakeEditorContext() 
{
    return(new TimingRowContext(GetContextName(), this));
}

/// helper function to get the pattern setup name from the tree
const char * ClockViewData::GetContextName()
{
    if(m_current_context) {
        return(m_current_context->m_name);
    }
    return(NULL);
}



// this is the application's browser data source. So we make our own copy
void ClockViewData::ContextChanged(const EW_Context * cxt)
{
    SharedMemory::lock shmLock;

    /// \todo probably could check that this isn't equal
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
    if(cxt) m_current_context = new TimingRowContext(cxt->m_name, this);
}

void ClockViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_CLOCK_EDITOR){
        return;
    }
    ClockEditor * clockEd = (ClockEditor*)ed;

    ClockSheet * sheet = (ClockSheet*)clockEd->GetSheet();
    if(sheet == NULL){
        return;
    }

    m_vsb = m_hsb = m_syncSheet_vsb = m_syncSheet_hsb = m_instrSheet_vsb = m_instrSheet_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_syncSheet_entry_row = m_syncSheet_entry_col = -1;
    m_instrSheet_entry_row = m_instrSheet_entry_col = -1;
    m_num_sheet_rows = m_num_syncSheet_rows = m_num_instrSheet_rows = 1;
    m_num_sheet_cols = CLOCK_NUM_COLUMNS;
	m_num_syncSheet_cols = m_num_instrSheet_cols = SYNC_INSTR_NUM_COLUMNS;
    m_sash_position = DEFAULT_CLOCK_PERCENTAGE;
    m_sash2_position = DEFAULT_INSTR_PERCENTAGE;

    if(clockEd)
    {
        Widget vsb = clockEd->GetVSB();
        if(vsb) {
            XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
            if(m_vsb) ++m_vsb;
        }
        Widget hsb = clockEd->GetHSB();
        if(hsb){
            XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
        }

        sheet->EntryCell(m_current_entry_row, m_current_entry_col);
        m_num_sheet_rows = sheet->NRows();
        if(m_row_heights)
        {
            delete [] m_row_heights;
            m_row_heights = NULL;
        }
        if(m_num_sheet_rows > 0)
        {
            m_row_heights = new int[m_num_sheet_rows + 1];
            memset(m_row_heights, 0, sizeof(int)* m_num_sheet_rows);
            sheet->GetRowHeights(m_row_heights);
        }
        m_num_sheet_cols = sheet->NCols();
        if(m_col_widths)
        {
            delete [] m_col_widths;
            m_col_widths = NULL;
        }

        // we have to wait for the context to be loaded before
        // we can best guess
        if(m_num_sheet_cols > 0 && !NeedsApply())
        {
            m_col_widths = new int[m_num_sheet_cols + 1];
            memset(m_col_widths, 0, sizeof(int)* m_num_sheet_cols);
            sheet->GetColWidths(m_col_widths);
        }

        InstrumentSheet* instrSheet = (InstrumentSheet*)clockEd->GetInstrumentSheet();
        if(instrSheet)
        {
            vsb = clockEd->GetInstrVSB();
            if(vsb) { 
                XtVaGetValues(vsb, XmNvalue, &m_instrSheet_vsb, NULL);
                if(m_instrSheet_vsb) ++m_instrSheet_vsb;
            }


            hsb = clockEd->GetInstrHSB();
            if(hsb){ 
                XtVaGetValues(hsb, XmNvalue, &m_instrSheet_hsb, NULL);
            }

            instrSheet->EntryCell(m_instrSheet_entry_row, m_instrSheet_entry_col);
            m_num_instrSheet_rows = instrSheet->NRows();
            if(m_instrSheet_row_heights)
            {
                delete [] m_instrSheet_row_heights;
                m_instrSheet_row_heights = NULL;
            }
            if(m_num_instrSheet_rows > 0)
            {
                m_instrSheet_row_heights = new int[m_num_instrSheet_rows + 1];
                memset(m_instrSheet_row_heights, 0, sizeof(int)* m_num_instrSheet_rows);
                instrSheet->GetRowHeights(m_instrSheet_row_heights);
            }
            m_num_instrSheet_cols = instrSheet->NCols();
            if(m_instrSheet_col_widths)
            {
                delete [] m_instrSheet_col_widths;
                m_instrSheet_col_widths = NULL;
            }
            // we have to wait for the context to be loaded before
            // we can best guess
            if(m_num_instrSheet_cols > 0 && !NeedsApply())
            {
                m_instrSheet_col_widths = new int[m_num_instrSheet_cols + 1];
                memset(m_instrSheet_col_widths, 0, sizeof(int)* m_num_instrSheet_cols);
                instrSheet->GetColWidths(m_instrSheet_col_widths);
            }

            evm_pane_manager *pane = clockEd->GetPaneManager();
            if(pane)
            {
                m_sash2_position = pane->get_pane_percentage(CLOCK_SHEET_SIDE);
            }
        }

        SyncSheet * syncSheet = (SyncSheet*)clockEd->GetSyncSheet();
        if(syncSheet == NULL){
            return;
        } // we're done

        vsb = clockEd->GetSyncVSB();
        if(vsb) { 
            XtVaGetValues(vsb, XmNvalue, &m_syncSheet_vsb, NULL);
            if(m_syncSheet_vsb) ++m_syncSheet_vsb;
        }


        hsb = clockEd->GetSyncHSB();
        if(hsb){ 
            XtVaGetValues(hsb, XmNvalue, &m_syncSheet_hsb, NULL);
        }

        syncSheet->EntryCell(m_syncSheet_entry_row, m_syncSheet_entry_col);
        m_num_syncSheet_rows = syncSheet->NRows();
        if(m_syncSheet_row_heights)
        {
            delete [] m_syncSheet_row_heights;
            m_syncSheet_row_heights = NULL;
        }
        if(m_num_syncSheet_rows > 0)
        {
            m_syncSheet_row_heights = new int[m_num_syncSheet_rows + 1];
            memset(m_syncSheet_row_heights, 0, sizeof(int)* m_num_syncSheet_rows);
            syncSheet->GetRowHeights(m_syncSheet_row_heights);
        }
        m_num_syncSheet_cols = syncSheet->NCols();
        if(m_syncSheet_col_widths)
        {
            delete [] m_syncSheet_col_widths;
            m_syncSheet_col_widths = NULL;
        }
        // we have to wait for the context to be loaded before
        // we can best guess
        if(m_num_syncSheet_cols > 0 && !NeedsApply())
        {
            m_syncSheet_col_widths = new int[m_num_syncSheet_cols + 1];
            memset(m_syncSheet_col_widths, 0, sizeof(int)* m_num_syncSheet_cols);
            syncSheet->GetColWidths(m_syncSheet_col_widths);
        }

        evm_pane_manager *pane = clockEd->GetPaneManager();
        if(pane)
        {
            if(instrSheet)
                m_sash_position = m_sash2_position + pane->get_pane_percentage(CLOCK_INSTR_SIDE);
            else
                m_sash_position = pane->get_pane_percentage(CLOCK_SHEET_SIDE);
        }
    }
}


// this view covers 3 sheets 1) the main sheet, 2) the sync sheet, 3) the hsio sheet
void ClockViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_CLOCK_EDITOR){
        return;
    }
    ClockEditor * clockEd = (ClockEditor*)ed;

    ClockSheet * sheet = (ClockSheet*)clockEd->GetSheet();
    if(sheet == NULL){
        return;
    }

    unsigned int cntColumnsWidthAdjusted = 0; 

    // there is a sequencing hidden in here. If you restore the scrollbars
    // before restoring the current entry cell, then you end up loosing their
    // settings when you finally do restore the current entry cell. So restore
    // the entry cell first.
    if(m_current_entry_row != -1 && m_current_entry_col != -1)
    {
        //sheet->ChangeEntryCell(m_current_entry_row, m_current_entry_col);
    }
    if(m_num_sheet_rows == sheet->NRows() && m_num_sheet_rows > 0 && m_row_heights != NULL)
    {
        sheet->SetRowHeights(m_row_heights, True, 0, m_num_sheet_rows-1, False, True);
    }

    Boolean finishApply = NeedsApply();
    if(!finishApply && m_col_widths  && m_num_sheet_cols == sheet->NCols() && m_num_sheet_cols > 0 )
    {
        sheet->SetColMinWidths(m_col_widths, True, 0, m_num_sheet_cols-1, False, True);
    }
    else
    {
        sheet->SetBestGuessColWidths();
        //SetNeedsApply(False);
        ++cntColumnsWidthAdjusted;

        // clear this out since we didn't use it.
        if (m_col_widths != NULL)
        {
            delete [] m_col_widths;
            m_col_widths = NULL;
        }
    }
    if(m_vsb >= 0)
    {
        if(m_num_sheet_rows != sheet->NRows()) m_vsb = 0; // by default
        sheet->ScrollVertically(m_vsb);
    }
    if(m_hsb >= 0)
    {
        if(m_num_sheet_cols != sheet->NCols()) m_hsb = 0; // by default
        sheet->ScrollHorizontally(m_hsb);
    }

    // now update the instrument sheet

    InstrumentSheet* instrSheet = (InstrumentSheet*)clockEd->GetInstrumentSheet();
    if(instrSheet != NULL)
    {
        // there is a sequencing hidden in here. If you restore the scrollbars
        // before restoring the current entry cell, then you end up loosing their
        // settings when you finally do restore the current entry cell. So restore
        // the entry cell first.
        if(m_instrSheet_entry_row != -1 && m_instrSheet_entry_col != -1)
        {
            //instrSheet->ChangeEntryCell(m_instrSheet_entry_row, m_instrSheet_entry_col);
        }
        if(m_num_instrSheet_rows == instrSheet->NRows() && m_num_instrSheet_rows > 0 
           && m_instrSheet_row_heights != NULL)
        {
            instrSheet->SetRowHeights(m_instrSheet_row_heights, True, 0, m_num_instrSheet_rows-1, False, True);
        }
    
        if(!finishApply && m_instrSheet_col_widths  
           && m_num_instrSheet_cols == instrSheet->NCols() && m_num_instrSheet_cols > 0 )
        {
            instrSheet->SetColMinWidths(m_instrSheet_col_widths, True, 0, m_num_instrSheet_cols-1, False, True);
        }
        else
        {
            instrSheet->SetBestGuessColWidths();
            //SetNeedsApply(False);  // ??? Not sure why it is called (aararaty 126633)
            ++cntColumnsWidthAdjusted;
    
            // clear this out since we didn't use it.
            if (m_instrSheet_col_widths != NULL)
            {
                delete [] m_instrSheet_col_widths;
                m_instrSheet_col_widths = NULL;
            }
        }
    
        if(m_instrSheet_vsb >= 0)
        {
            if(m_num_instrSheet_rows != instrSheet->NRows()) m_instrSheet_vsb = 0; // by default
            instrSheet->ScrollVertically(m_instrSheet_vsb);
        }
        if(m_instrSheet_hsb >= 0)
        {
            if(m_num_instrSheet_cols != instrSheet->NCols()) m_instrSheet_hsb = 0; // by default
            instrSheet->ScrollHorizontally(m_instrSheet_hsb);
        }
        evm_pane_manager *pane = clockEd->GetPaneManager();
        if(pane) 
            pane->set_pane_percentage(CLOCK_SHEET_SIDE, m_sash2_position);
    }
    
    // now update the sync sheet

    SyncSheet * syncSheet = (SyncSheet*)clockEd->GetSyncSheet();
    if(syncSheet != NULL)
    {
        // there is a sequencing hidden in here. If you restore the scrollbars
        // before restoring the current entry cell, then you end up loosing their
        // settings when you finally do restore the current entry cell. So restore
        // the entry cell first.
        if(m_syncSheet_entry_row != -1 && m_syncSheet_entry_col != -1)
        {
            //syncSheet->ChangeEntryCell(m_syncSheet_entry_row, m_syncSheet_entry_col);
        }
        if(m_num_syncSheet_rows == syncSheet->NRows() && m_num_syncSheet_rows > 0 
           && m_syncSheet_row_heights != NULL)
        {
            syncSheet->SetRowHeights(m_syncSheet_row_heights, True, 0, m_num_syncSheet_rows-1, False, True);
        }
    
        if(!finishApply && m_syncSheet_col_widths  && m_num_syncSheet_cols == syncSheet->NCols() && m_num_syncSheet_cols > 0 )
        {
            syncSheet->SetColMinWidths(m_syncSheet_col_widths, True, 0, m_num_syncSheet_cols-1, False, True);
        }
        else
        {
            syncSheet->SetBestGuessColWidths();
            //SetNeedsApply(False);
            ++cntColumnsWidthAdjusted;
    
            // clear this out since we didn't use it.
            if (m_syncSheet_col_widths != NULL)
            {
                delete [] m_syncSheet_col_widths;
                m_syncSheet_col_widths = NULL;
            }
        }
    
        if(m_syncSheet_vsb >= 0)
        {
            if(m_num_syncSheet_rows != syncSheet->NRows()) m_syncSheet_vsb = 0; // by default
            syncSheet->ScrollVertically(m_syncSheet_vsb);
        }
        if(m_syncSheet_hsb >= 0)
        {
            if(m_num_syncSheet_cols != syncSheet->NCols()) m_syncSheet_hsb = 0; // by default
            syncSheet->ScrollHorizontally(m_syncSheet_hsb);
        }
        evm_pane_manager *pane = clockEd->GetPaneManager();
        if(pane)
        {
            if(instrSheet)
                pane->set_pane_percentage(CLOCK_INSTR_SIDE, m_sash_position - m_sash2_position);
            else
                pane->set_pane_percentage(CLOCK_SHEET_SIDE, m_sash_position);
        }
    }

    if(cntColumnsWidthAdjusted == 3)
        SetNeedsApply(False);

    // update the auto toggle and the freq-period radio buttons, by default we'll update the sheets
    clockEd->ShowContents();
}


//******************************************************************************
//
//     T I M I N G   R O W   C O N T E X T 
//
//******************************************************************************
// this designates the row context for the timing List 
TimingRowContext::TimingRowContext(const char * name, ClockViewData* sharedTimingView)
: EW_Context(name, EV_PAT_SETUP, EW_CLOCK_EDITOR), _sharedTimingView(sharedTimingView)
{
}

TimingRowContext::~TimingRowContext()
{
}

//******************************************************************************
//
//     ClockingXmlParser
//
//******************************************************************************

ClockingXmlParser::ClockingXmlParser(ClockSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_waveformRef_string(NULL)
{
}

ClockingXmlParser::~ClockingXmlParser()
{
    _sheet = NULL;
    if(m_waveformRef_string)
    {
        delete [] m_waveformRef_string;
        m_waveformRef_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void ClockingXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
{
    static unsigned int m_status = 0;

    if ( _sheet == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }
  
    SetElement ( name ); // capture name

    if ( m_element.compare ( "Rows" ) ==  0 )  
    {   
        m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        // this will be the case if we are doing undo/redo operation
        if (m_main_row < 0) m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "WfRef" ) ==  0 )  
    {
        if(m_waveformRef_string)
        {
            delete [] m_waveformRef_string;
            m_waveformRef_string = NULL;
        }
    }    
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
    }
    else if (m_element.compare("Section") == 0)
    {
    }
    else if (m_element.compareNChar("WaveformTable_", 14) == 0)
    {
    }
    else if (m_element.compareNChar("PrimaryC", 8)  ==  0)
    {
    }
    else if (m_element.compareNChar("UserValueC", 10)  ==  0)
    {
    }
    else if (m_element.compareNChar("DisableCompression", 18)  ==  0)
    {
    }
}

/**  
    @param name  element tag name
 */
void ClockingXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;

    if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        if (m_main_row >= 0)m_main_row++;

        nextElement = "Rows";

        // prepare for the next main row
        ClockSheet * csheet = (ClockSheet*)_sheet;
        // I'm not using the MoveCursorDown as that is for pastes only. we don't do deep pastes
        // in the clocking sheet. However, I'm putting this here commented out in the event there
        // is some desire in the future.... this way at least we'll have an easier chance of 
        // understanding the subtlties.
//        if (m_mode == 1) csheet->MoveCursorDown(); // advance the selection for pastes only
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "WfRef" ) ==  0 )  
    {
        if(m_waveformRef_string == NULL)
        {
            ClockSheet * csheet = (ClockSheet*)_sheet;

            csheet->SetCellText(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL, "", m_group_id, m_label);
            psetToolApp->SetWatchCursor(True);
        }
        nextElement = "MainRow";
    }    
    else if (m_element.compareNChar("WaveformTable_", 14) == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compareNChar("PrimaryC", 8)  ==  0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compareNChar("UserValueC", 10)  ==  0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compareNChar("DisableCompression", 18)  ==  0)
    {
        nextElement = "MainRow";
    }
    SetElement (nextElement); // clear the element name
}

/**  
    @param data  element data buffer, it will be a potentially a big 
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data
     
    And note, it will need white space removed. 
*/
void ClockingXmlParser::OnCharacterData(const XML_Char* data, int len)
{
  int nn = 0;
  char *tbuff = new char[len+1];
  for ( nn=0; nn<len+1; nn++ ) tbuff[nn] = '\0';
  strncpy (tbuff, data, len); // capture the data


  removeWhiteSpace (tbuff); // remove what we dont need ...

  if (strlen (tbuff) == 0 ) 
  {
      delete [] tbuff;
     return;
    }

    // if there is anything left, process it.
    if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        m_mode = atoi(tbuff); // insert a row??
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        m_sheet_row = atoi(tbuff);

        // if this is a paste, then use the ss_row that is currently selected.
        if(m_mode == 1)
        {
            getSelectionRow( m_sheet_row );
        }
        m_main_row = getMainRow(m_sheet_row);
    }
    else if ( m_element.compare ( "Rows" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "WfRef" ) ==  0 )  
    {
        ClockSheet* cSheet = (ClockSheet*)_sheet;
        if(m_waveformRef_string)
        {
            delete [] m_waveformRef_string;
            m_waveformRef_string = NULL;
        }
        m_waveformRef_string = SHStrDup(tbuff);

        cSheet->SetCellText(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL, tbuff, m_group_id, m_label);
        psetToolApp->SetWatchCursor(True);

        // reset the entry cell incase SetCellText changes the row numbers
        cSheet->ChangeEntryCell(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL);// reset to the currently active cell
    }
    else if (m_element.compareNChar("WaveformTable_", 14) == 0)
    {
        EV_String str = m_element;
        str.removeHead(14);
        int table_index = atoi(str.getSafeString());

        ClockSheet* cSheet = (ClockSheet*)_sheet;
        if(m_sheet_row > 0 && table_index >= 0) 
        {
            cSheet->SetCellText(m_sheet_row, CLOCK_WAVEFORMTABLES_COL + table_index, tbuff, m_group_id, m_label);
        }
    }
    else if (m_element.compareNChar("PrimaryC", 8)  ==  0)
    {
        EV_String str = m_element;
        str.removeHead(8);
        int clk_index = atoi(str.getSafeString());

        ClockSheet* cSheet = (ClockSheet*)_sheet;
        if(m_sheet_row > 0 && clk_index >= 0) 
        {
            cSheet->SetCellText(m_sheet_row + clk_index, CLOCK_PRIMARY_COL, tbuff, m_group_id, m_label);
        }
    }
    else if (m_element.compareNChar("UserValueC", 10)  ==  0)
    {
        EV_String str = m_element;
        str.removeHead(10);
        int clk_index = atoi(str.getSafeString());

        ClockSheet* cSheet = (ClockSheet*)_sheet;
        if(m_sheet_row > 0 && clk_index >= 0) 
        {
            cSheet->SetCellText(m_sheet_row + clk_index, CLOCK_USER_VALUE_COL, tbuff, m_group_id, m_label);
        }
    }
    else if (m_element.compareNChar("DisableCompression", 18)  ==  0)
    {
        EV_String str = m_element;
        str.removeHead(8);

        ClockSheet* cSheet = (ClockSheet*)_sheet;
        if(m_sheet_row > 0) 
        {
            cSheet->SetCellText(m_sheet_row, CLOCK_DISABLECOMPRESSION_COL, tbuff, m_group_id, m_label);
        }
    }

    delete [] tbuff;
    tbuff = NULL;
}

//******************************************************************************
//
//     SyncTimeSetXmlParser
//
//******************************************************************************

SyncTimeSetXmlParser::SyncTimeSetXmlParser(SyncSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_tset_string(NULL)
{
}

SyncTimeSetXmlParser::~SyncTimeSetXmlParser()
{
    _sheet = NULL;
    if(m_tset_string)
    {
        delete [] m_tset_string;
        m_tset_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void SyncTimeSetXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
{
    static unsigned int m_status = 0;

    if ( _sheet == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }
  
    SetElement ( name ); // capture name

    if ( m_element.compare ( "Rows" ) ==  0 )  
    {   
        m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        // this will be the case if we are doing undo/redo operation
        if (m_main_row < 0) m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "SyncName" ) ==  0 )  
    {
        if(m_tset_string)
        {
            delete [] m_tset_string;
            m_tset_string = NULL;
        }
    }    
//    else if ( m_element.compare ( "Mode" ) ==  0 )  
//    {
//    }
//    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
//    {
//    }
//    else if (m_element.compare("Section") == 0)
//    {
//    }
//    else if (m_element.compare("A0Primary") == 0)
//    {
//    }
//    else if (m_element.compare("UserVal") == 0)
//    {
//    }
}

/**  
    @param name  element tag name
 */
void SyncTimeSetXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;

    if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        if (m_main_row >= 0)m_main_row++;

        nextElement = "Rows";

        // prepare for the next main row
        SyncSheet * ssheet = (SyncSheet*)_sheet;
        // I'm not using the MoveCursorDown as that is for pastes only. we don't do deep pastes
        // in the sync sheet. However, I'm putting this here commented out in the event there
        // is some desire in the future.... this way at least we'll have an easier chance of 
        // understanding the subtlties.
//        if (m_mode == 1) csheet->MoveCursorDown(); // advance the selection for pastes only
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SyncName" ) ==  0 )  
    {
        if(m_tset_string == NULL)
        {
            SyncSheet * csheet = (SyncSheet*)_sheet;

            csheet->SetCellText(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL, "", m_group_id, m_label);
            psetToolApp->SetWatchCursor(True);
        }
        nextElement = "MainRow";
    }    
    else if (m_element.compare("A0Primary") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("UserVal") == 0)
    {
        nextElement = "MainRow";
    }
    SetElement (nextElement); // clear the element name
}

/**  
    @param data  element data buffer, it will be a potentially a big 
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data
     
    And note, it will need white space removed. 
*/
void SyncTimeSetXmlParser::OnCharacterData(const XML_Char* data, int len)
{
  int nn = 0;
  char *tbuff = new char[len+1];
  for ( nn=0; nn<len+1; nn++ ) tbuff[nn] = '\0';
  strncpy (tbuff, data, len); // capture the data

  removeWhiteSpace (tbuff); // remove what we dont need ...

  if (strlen (tbuff) == 0 ) 
  {
      delete [] tbuff;
     return;
    }

    // if there is anything left, process it.
    if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        m_mode = atoi(tbuff); // insert a row??
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        m_sheet_row = atoi(tbuff);

        // if this is a paste, then use the ss_row that is currently selected.
        if(m_mode == 1)
        {
            getSelectionRow( m_sheet_row );
        }
        m_main_row = getMainRow(m_sheet_row);
    }
//    else if ( m_element.compare ( "Rows" ) ==  0 )
//    {
//    }
//    else if ( m_element.compare ( "MainRow" ) ==  0 )  
//    {
//    }
    else if ( m_element.compare ( "SyncName" ) ==  0 )  
    {
        SyncSheet* cSheet = (SyncSheet*)_sheet;
        if(m_tset_string)
        {
            delete [] m_tset_string;
            m_tset_string = NULL;
        }
        m_tset_string = SHStrDup(tbuff);

        cSheet->SetCellText(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL, tbuff, m_group_id, m_label);
        psetToolApp->SetWatchCursor(True);

        // reset the entry cell incase SetCellText changes the row numbers
        cSheet->ChangeEntryCell(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL);// reset to the currently active cell
    }    
    else if (m_element.compare("A0Primary") == 0)
    {
        // if we don't have a pin string, then we've deleted the row. So we don't
        // want to change the tag on the row.
        SyncSheet* cSheet = (SyncSheet*)_sheet;
        if (m_main_row >= 0 && m_tset_string != NULL && *m_tset_string != '\0') 
        {
           // cSheet->SetPrimary(0, m_main_row, tbuff);
            cSheet->SetCellText(m_sheet_row, CLOCK_PRIMARY_COL, tbuff, m_group_id, m_label);
        }
    }
    else if ( m_element.compare ( "UserVal" ) ==  0 )  
    {
        // if we don't have a pin string, then we've deleted the row. So we don't
        // want to change the tag on the row.
        SyncSheet* cSheet = (SyncSheet*)_sheet;
        if (m_main_row >= 0 && m_tset_string != NULL && *m_tset_string != '\0') 
        {
            cSheet->SetCellText(m_sheet_row, CLOCK_USER_VALUE_COL, tbuff, m_group_id, m_label);
        }
    }

    delete [] tbuff;
    tbuff = NULL;
}


//**********************************************************
//   I N S T R U M E N T    S H E E T   I N T E R F A C E
//**********************************************************

InstrumentSheet::InstrumentSheet(EW_Editor* ed,Arg args[], Cardinal ac, 
                                      Widget sheet, Gcm *gcm, int numRows)
      : EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, SYNC_INSTR_NUM_COLUMNS)
//      m_adapter(NULL)
{
    // synchronize to the menu settings
    m_adapter = new  InstrumentSheetAdapter();

    SetColMinWidth(50);

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[SYNC_INSTR_NUM_COLUMNS] = 
    {
        80,  // Instrument Pins
        40,  // Primary Check box
        50,  // 
        50,  // User Value 
        50,  // Actual 
        50   // Error
    };
    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(CLOCK_DEFAULT_FREEZE_COL); // default freeze column

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();
}

InstrumentSheet::~InstrumentSheet()
{
    if( m_adapter ) 
        delete m_adapter;

    m_adapter = NULL;
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void InstrumentSheet::makeCell(int ss_row, int ss_col)
{
    shAlignType eAlignType = SH_TOP_ALIGN;

    if(  m_adapter == NULL ){
        return;
    }
    PSetupToolApp* app = (PSetupToolApp*) GetApplication();
    if(app == NULL){
        return;
    }

    shJustifyType eJustType = (ss_row == 0 || ss_col == CLOCK_PRIMARY_COL) ? SH_CENTER_JUSTIFY : SH_LEFT_JUSTIFY;
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application

    TimingRowContext* timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup* psetup = GetPSetupObject(timingRowCxt);

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    // is this the heading row?
    if(ss_row == 0)
    {
        eAlignType = SH_BOTTOM_ALIGN;

        const char * heading = getColumnHeading(ss_col);
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
           SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
           SH_NO_SELECT | SH_READ_ONLY |
           SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

        Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        spare_1 |= PS_IS_HEADING;
    }
    else if(psetup && ss_row < NRows()-1)
    {
        spare_1 |= PS_IS_MAIN_ROW;

        ev_ExprDisplayMode mode = app->GetDisplayMode();

        SharedMemory::lock shmLock;

        if(ss_col == CLOCK_WAVEFORMREF_NAME_COL)
        {
            int row_index = m_adapter->SSRowToObj(ss_row);
            const char * name = psetup->GetInstrumentRowCellString(row_index, EV_IR_PINS, mode);

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
        }
        else if(ss_col == CLOCK_PRIMARY_COL)
        {
            eAlignType = SH_CENTER_ALIGN;

            const char * isSet = "off";
            int row_index = m_adapter->SSRowToObj(ss_row);

            if(psetup->GetInstrumentRowCellBool(row_index, EV_IR_PRIMARY))
            { 
                isSet = "on";
            }

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(isSet)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(isSet)));
            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TOGGLE_BUTTON));
        }
//        else if(ss_col == CLOCK_TYPE_COL)
//        {
//            // Not applicable for instrument pins, right? (aararaty 126633)
//        }
        else
        {
            int row_index = m_adapter->SSRowToObj(ss_row);
            EV_IR_DataFields field = getDataField(ss_row, ss_col);

            const char * name = psetup->GetInstrumentRowCellString(row_index, field, mode);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
        }
    }

    builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(eJustType));
    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));

    const char * cmd_string = NULL;
    builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
    if(ss_row >= NRows()-1 || cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= PS_IS_EMPTY;
    }

    // now look if this is the very last row in which case we need to set all non timeset name
    // cells to readonly
    if( (ss_row >= NRows()-1 && ss_col != CLOCK_WAVEFORMREF_NAME_COL) 
        || (ss_row > 0 && (ss_col == CLOCK_TYPE_COL || ss_col > CLOCK_USER_VALUE_COL )))
    {
        spare_1 |= PS_IS_READ_ONLY;

        Pixel newColor = gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
    }
    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

/// Get the applications browser view data
ClockViewData * InstrumentSheet::getClockViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){
        return(ClockViewData * )app->GetViewData(EW_CLOCK_EDITOR, NULL);
    }
    return(NULL);
}

Boolean InstrumentSheet::getSelectRegion(int fromRow, int toRow, int& fromMainRow, int& toMainRow)
{
    if(m_adapter == NULL) { return False; }

    fromMainRow = m_adapter->SSRowToObj(fromRow);
    toMainRow = m_adapter->SSRowToObj(toRow);

    return (fromMainRow > -1 && toMainRow >= fromMainRow);
}

Boolean InstrumentSheet::DoCustomCut()
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    if(!SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
        {
            return False; // we'll not do anything w/ this
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;
    toCol++;

    // reverseDeleteSelected will recalculate the selected.
    if ( fromCol == CLOCK_WAVEFORMREF_NAME_COL && toCol >= CLOCK_WAVEFORMREF_NAME_COL)
    {
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name and flag for each selected row. this
        // creates the needed undo records.

        int groupId = undoList->GetUndoGroupID();

        if(m_adapter == NULL) { return True; } // shouldn't even have made it here...

        int fromMainRow = -1, toMainRow = -1;
        if(getSelectRegion(fromRow, toRow - 1, fromMainRow, toMainRow))
        {
            toMainRow++;
            int num_rows = toMainRow - fromMainRow;
            for (int i = 0; i < num_rows; i++)
            {
                SetCellText(fromRow, CLOCK_WAVEFORMREF_NAME_COL, "", groupId, "Cut" ,True);
            }
        }

        RedrawAll();

        return True; // don't let it do the standard cut!!
    }

    return False; // don't let it do the standard cut!!
}

const char* InstrumentSheet::getColumnHeading(int ss_col)
{
    if(ss_col >= CLOCK_WAVEFORMREF_NAME_COL && ss_col <= CLOCK_ERROR_COL) {
        return(instr_headings[ss_col]);
    }
    return(NULL);
}

Expr* InstrumentSheet::getCellExpr( int ss_row, int ss_col)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return NULL;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return NULL;}

    SharedMemory::lock shmLock;
    int row_index = m_adapter->SSRowToObj(ss_row);
    if(row_index < 0)
        return NULL;

    //return (Expr *)psetup->GetInstrumentRowCellExpr(row_index, getDataField(ss_row, ss_col));
    return NULL; // BSB. ???

}

Boolean InstrumentSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "InstrumentSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    else if (!EntryCell(fromRow, fromCol))
    {
        return False; // set an entry cell first
    }
    else
    {
        // entry cell set this
        toRow = fromRow;
        toCol = fromCol;
    }
    // single cell selection or no selection
    if(selection_type == SH_NO_SELECTION || 
       (fromRow == toRow && fromCol == toCol))
    {
        ss_row = fromRow;
        ss_col = fromCol;
    }
    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "InstrumentSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "InstrumentSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    if(!(spare1 & PS_IS_EMPTY) 
       && (entry_id == COPY_MENU_ID || entry_id == CUT_MENU_ID))
    {
        return True;
    }

    if(!(spare1 & PS_IS_READ_ONLY) && entry_id == PASTE_MENU_ID)
    {
        return True;
    }
    return False;
}

void InstrumentSheet::EntryCellChange(int row, int col)
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL)
        return;

    // look for pin finder, if they switch cells, re-map it.
    if (col == CLOCK_WAVEFORMREF_NAME_COL && app->IsPinFinderEnabled())
    {
        invokePinFinder();
    }

    ClockEditor * ed = (ClockEditor*)GetEditor();
    if(ed == NULL)
        return;

    // sbadalya 151315 02-12-2014
    if (col == CLOCK_USER_VALUE_COL && ed->isSpecParamFinderManaged())
    {
        ed->invokeSpecParamFinder(GetCellString(row, col, ev_ShowExpr));
    }

    EW_MotifMenubarManager*menubarManager = (EW_MotifMenubarManager*)app->GetMenubarManager();
    if(menubarManager== NULL)
        return;

    EW_EntryValue value;
    memset(&value, 0, sizeof(EW_EntryValue));

    value._entry_id = COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)COPY_MENU_ID, value._sensistive, True);

    value._entry_id = CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)CUT_MENU_ID, value._sensistive, True);

    value._entry_id = PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)PASTE_MENU_ID, value._sensistive, True);
}


void InstrumentSheet::DrawCell(int ss_row, int ss_col)
{
    if(m_adapter == NULL)
        return;

    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 
    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0;
    GetCellClipping(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell == NULL)
        return;
}


EV_String* InstrumentSheet::serialize(int ss_row, int main_row, int mode)
{
    // mode = 0 for undo/redo, 1 for cut/copy/paste
    EV_String * rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    if (main_row < 0){ return rtval;}

    ClockViewData * view = getClockViewData();
    if(view == NULL){return(rtval);}

    TimingRowContext *timeRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timeRowCxt);
    if(psetup == NULL) {return(rtval);}

    int num_ts_rows = psetup->GetNumInstrumentRows();
    const char * wfString = (main_row >= num_ts_rows) ? "" :  psetup->GetInstrumentRowCellString(main_row, EV_IR_PINS, ev_ShowExpr);
    char buff[24];

    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row); // if mode is 1, then ss_row is incorrect
    output += buff;
    output += "</SheetRow>\n<InstPin>";
    output += wfString;
    output += "</InstPin>\n";

    if(wfString && *wfString != '\0')
    {
        output += "<Primary>";
        output += psetup->GetInstrumentRowCellBool(main_row, EV_IR_PRIMARY) ? "on" : "off";
        output += "</Primary>\n";

        wfString = psetup->GetInstrumentRowCellString(main_row, EV_IR_T0_USER, ev_ShowExpr);
        if(wfString && *wfString != '\0')
        {
            output += "<UserVal>";
            output += wfString;
            output += "</UserVal>\n";
        }
    }
    output += "</MainRow>\n";
    return(rtval);
}

Boolean InstrumentSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                  Boolean isCellOp, SHUndoEvent * doEvent)
{
    bool needsRefresh = false; // to tell if this effects the browser or not
    UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if( got == NULL && text && strlen(text) == 0 ) // object string is NULL, 
    {
        return(True); // and the entered string == "", just return, dont tell the object
    }

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    // set up the context of the edit here
    ClockViewData * view = getClockViewData();
    if(view == NULL){return(True);}

    TimingRowContext *timeRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timeRowCxt);
    if(psetup == NULL) {
        return(True);
    }
    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, sizeof(label));

    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        MakeLabel(doEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    int row_index = m_adapter->SSRowToObj(ss_row);
    SharedMemory::lock shmLock;

    if(ss_col == CLOCK_WAVEFORMREF_NAME_COL)
    {
        psetToolApp->SetWatchCursor(True);

        // we should never use the default ss entry undo for this column.
        if (doEvent) 
        {
            doEvent->SetDone(True);
        }

        int num_ts_rows = psetup->GetNumInstrumentRows();
        Boolean isNewRow = (row_index >= num_ts_rows);

        EV_String * undoData = serialize(ss_row, row_index);
        if(text == NULL || *text == '\0')
        {
            // in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            // have serialize encode it.
            Boolean bInsertToRecover = (row_index == num_ts_rows-1) ? False: True;

            if(!psetup->RemoveInstrumentRow(row_index))
            {
                EV_String msg;
                msg.sprintf("Failed to remove \"%s\" to the instrument.", safe_got);
                UpdateStatus(msg.getSafeString());
            }
            else
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(bInsertToRecover ? DEEP_CLEAR_COMMAND : DEEP_REPLACE_COMMAND, 
                                                   this, row_index, -1, undoData, groupId, label));
                undoData = NULL;

                DeleteRows(1, ss_row, False, -1, NULL, True); // if I use modifyData I have to use the ss tab delimit data

                zapCache();
                UpdateDisplay();
                RedrawAll();
                needsRefresh = true;
            }
        }
        else 
        {

            if(isNewRow)
            {
                InsertRows(1, ss_row, False, -1, NULL, True);
                insertRows(ss_row, ss_row+1);// if I use modifyData I have to use the ss tab delimit data 
                                             // which doesn't account for the 2 ss rows for each 1 data row
            }

            if(!psetup->SetInstrumentRowCell(row_index, EV_IR_PINS, text))
            {
                EV_String msg;
                if(isNewRow){
                    msg.sprintf("Failed to add \"%s\" to the instr.", text);
                }
                else{
                    msg.sprintf("Failed to set \"%s\" in the instr.", text);
                }
                UpdateStatus(msg.getSafeString());

                if(isNewRow)
                {
                    deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data 
                    DeleteRows(1, ss_row, False, -1, NULL, True);
                }
            }
            else 
            {
                // undo owns the undoData now...
                undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, row_index, -1, undoData, groupId, label));
                undoData = NULL;

                zapCache();
                needsRefresh = true;
            }
        }
        // we didn't do anything... don't add an undo then
        if(undoData)
        {
            delete undoData;
            undoData = NULL;
        }
        psetToolApp->SetWatchCursor(False);
    }
    else if(ss_col == CLOCK_PRIMARY_COL)
    {
        if(strcmp(text, "on") == 0 || strcmp(text, "off") == 0)
        {
            bool isPrimary = (strcmp(text, "on") == 0);
            psetup->SetInstrumentRowCell(row_index, EV_IR_PRIMARY, isPrimary);
            m_adapter->ZapCell(ss_row, ss_col);
        }
    }
    else if(ss_col == CLOCK_USER_VALUE_COL)
    {
        if(!psetup->SetInstrumentRowCell(row_index, EV_IR_T0_USER, text))
        {
            EV_String msg;
            msg.sprintf("Failed to set User Value to \"%s\"", text);
            UpdateStatus(msg.getSafeString());
        }
        zapCache();
    }

    ClockEditor * ed = (ClockEditor*)GetEditor();
    if(ed)
    {
        // updates the controls by default we'll update the sheets
        ed->ShowContents();
        RedrawAll();

        // if we've changed the structure of the patternSetup object (i.e., add/delete TimeSets)
        // then make sure we tell the browser to do something.
        if(needsRefresh)
        {
            EW_Event * event = new EW_Event(EW_Event::EW_REFRESH_NEEDED, EW_NULL_DATA_TYPE, NULL);
            ed->sendEvent(event);

            delete event;
            event = NULL;
        }
    }
    delete [] safe_got;
    safe_got = NULL;

    return(True);
}


const char* InstrumentSheet::getCellObjectText(int ss_row, 
                                               int ss_col, 
                                               ev_ExprDisplayMode displayMode,
                                               Boolean autoCreateOK )
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}

PSetXMLEvtHandler * InstrumentSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new InstrumentTimeSetXmlParser(this);
}

EV_IR_DataFields InstrumentSheet::getDataField(int, int ss_col)
{
    switch(ss_col)
    {
        case CLOCK_USER_VALUE_COL: 
            return(EV_IR_T0_USER);
        case CLOCK_ACTUAL_COL: 
            return(EV_IR_T0_ACTUAL);
        case CLOCK_ERROR_COL: 
            return(EV_IR_T0_ERROR);
        case CLOCK_WAVEFORMREF_NAME_COL:
            return(EV_IR_PINS);
        default:  ;
    }
    return(EV_IR_LAST_FIELD);
}


void InstrumentSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if(mouse_row >= 0 && mouse_col >= 0 && mouse_row < NRows() && mouse_col < NCols())
    {
        if ( SelectedCells(fromRow, fromCol, toRow, toCol) )
        {         
            int selection_type = HasSelection();

            // There is a selection, is our point in the selection?
            if ( ( (mouse_row < fromRow || mouse_row > toRow) && selection_type != SH_COL_SELECTION )
                 || ( (mouse_col < fromCol || mouse_col > toCol) && selection_type != SH_ROW_SELECTION ) )
            {
                // Either no selection exists or the mouse click was not in the 
                // selected region. We need to adjust the current selection and the
                // entry cell as appropriate.
                // mouse click was in an everyday cell. move the entry cell
                Unselect();
                ChangeEntryCell(mouse_row, mouse_col);
                EntryCell(fromRow, fromCol);
                if(mouse_row != fromRow && mouse_col != fromCol)
                {
                    // this should cause the default menu to popup
                    fromRow = toRow = mouse_row = -1;
                    fromCol = toCol = mouse_col = -1;              
                }
           }
        }
        else if ( !EntryCell(fromRow, fromCol) )
        {
            // there is no entry cell yet, so make one
            ChangeEntryCell(mouse_row, mouse_col);
            EntryCell(fromRow, fromCol);
            if(mouse_row != fromRow && fromCol != mouse_col)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
            }
        }
        else
        {
            fromRow = toRow = mouse_row;
            fromCol = toCol = mouse_col;
        }

        // for now until we get a final answer, the column must match 
        if(fromCol != toCol)
        {
            mouse_col = -1;
        }

        menu_to_use = columnToInstrumentMenu(mouse_col);
        switch(menu_to_use)
        {
            case CLOCK_PP_MENU:
                setupPPMenu(mouse_row, mouse_col);
                break;
            case CLOCK_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case CLOCK_EXPR_MENU:
                setupExprMenu(mouse_row, mouse_col);
                break;
        }
    }

    if(m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

/**
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze
*/
void InstrumentSheet::setupPPMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_PP_MENU;
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Set
    m_popup_menu->disable_menu_entry(menu,3); // Clear
    m_popup_menu->disable_menu_entry(menu,5); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,5); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Set
        m_popup_menu->enable_menu_entry(menu,3); // Clear
    }
}

/**
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Expr...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 5 Cut
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Copy
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 8 Paste
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 10 Freeze
*/
void InstrumentSheet::setupExprMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_EXPR_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep

    // sbadalya 151315 02-12-2014
    m_popup_menu->enable_menu_entry(menu,4); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep

    // sbadalya 151315 02-12-2014
    m_popup_menu->disable_menu_entry(menu,2); // 2 Find Spec Param...
    m_popup_menu->disable_menu_entry(menu,3); // 3 Expr...
    m_popup_menu->disable_menu_entry(menu,7); // 7 Copy Expr Name

    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,8); // Paste
    m_popup_menu->disable_menu_entry(menu,10); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,10); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,5); // Cut
        m_popup_menu->enable_menu_entry(menu,6); // Copy
    }
    if(!(spare1 & PS_IS_READ_ONLY))
    {
        // sbadalya 151315 02-12-2014
        if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find Spec Param...

            if(!(spare1 & PS_IS_EMPTY))
            {
                m_popup_menu->enable_menu_entry(menu,3); // Expr...
                m_popup_menu->enable_menu_entry(menu,7); // Copy Expr Name
            }
        }

        m_popup_menu->enable_menu_entry(menu,8); // Paste
    }
}

/**
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Paste
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Insert
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 9 Append
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Delete
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 12 Freeze
*/
void InstrumentSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = CLOCK_NAME_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,3); // sep
    m_popup_menu->enable_menu_entry(menu,7); // sep
    m_popup_menu->enable_menu_entry(menu,11); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Find
    m_popup_menu->disable_menu_entry(menu,4); // Cut
    m_popup_menu->disable_menu_entry(menu,5); // Copy
    m_popup_menu->disable_menu_entry(menu,6); // Paste
    m_popup_menu->disable_menu_entry(menu,8); // Insert
    m_popup_menu->disable_menu_entry(menu,9); // Append
    m_popup_menu->disable_menu_entry(menu,10); // Delete
    m_popup_menu->disable_menu_entry(menu,12); // Freeze

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 1)
    {
        return;
    }
    m_popup_menu->enable_menu_entry(menu,12); // Freeze

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if (SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow;
    }
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Cut
        m_popup_menu->enable_menu_entry(menu,5); // Copy
        m_popup_menu->enable_menu_entry(menu,8); // Insert

        // 150074 10-11-2013 BSB
        if(m_adapter->SSRowToObj(ss_row) < GetNumOfObjectRows() - 1)
        {
            m_popup_menu->enable_menu_entry(menu,9); // Append
        }
    }

    // right now, Instrument Pins cells can be empty
    if(spare1 & PS_IS_MAIN_ROW)
    {
        m_popup_menu->enable_menu_entry(menu,10); // Delete
    }

    if( (HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol)) &&
        (spare1 & PS_IS_MAIN_ROW || spare1 & PS_IS_EMPTY) )
    {
        m_popup_menu->enable_menu_entry(menu,2); // Find...
    }

    m_popup_menu->enable_menu_entry(menu,6); // Paste
}


evm_multimenu* InstrumentSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 4 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( CLOCK_NAME_MENU, "instrPinMenu", (XtCallbackProc)InstrumentSheet::do_name_menu);
    menu_control->add_menu( CLOCK_PP_MENU,   "instrPrimaryMenu", (XtCallbackProc)InstrumentSheet::do_primary_menu);
    menu_control->add_menu( CLOCK_EXPR_MENU, "instrExprMenu", (XtCallbackProc)InstrumentSheet::do_user_value_menu);

    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 4 Cut
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 5 Copy
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 6 Paste
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 8 Insert
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 9 Append
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 10 Delete
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_NAME_MENU, XmPUSHBUTTON ); // 12 Freeze 

    menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze 

    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    // sbadalya 151315 02-12-2014
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Expr...
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 8 Paste
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 10 Freeze

    return(menu_control);
}

int InstrumentSheet::columnToInstrumentMenu(int ss_col)
{
    if(ss_col == CLOCK_WAVEFORMREF_NAME_COL){
        return(CLOCK_NAME_MENU);
    }
    if(ss_col == CLOCK_PRIMARY_COL) {
        return(CLOCK_PP_MENU);
    }
    if(ss_col == CLOCK_USER_VALUE_COL){
        return(CLOCK_EXPR_MENU);
    }
    return(MULTIMENU_DEFAULT);
}


void InstrumentSheet::do_name_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    InstrumentSheet* page = ( InstrumentSheet*)evm_get_info_pointer ( w );

    int ss_row = 0, ss_col = 0, to_row, to_col;
    if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
    {
        if(!page->EntryCell(ss_row, ss_col))
        {
            page->UpdateStatus("No cell is selected.");
            return;
        }
    }
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // find...
                page->invokePinFinder();
            break;

        case 4: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

        case 5: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

        case 6: // Paste into Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste_cb(NULL, NULL, NULL);
            break;

        case 8: // Insert a row
            page->InsertInstrRows();
            break;
        case 9: // Append a row
            page->AppendInstrRows();
             break;
        case 10: // Delete a row
            page->DeleteInstrRows();
            break;
        case 12: // Freeze
            page->Freeze();
            break;
    }
}

/**
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmTITLE  ); // 0 Primary Operations
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 2 Set
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 3 Clear
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_PP_MENU, XmPUSHBUTTON ); // 5 Freeze
*/
void InstrumentSheet::do_primary_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    InstrumentSheet *page = ( InstrumentSheet *)evm_get_info_pointer ( w );
    if (page == NULL) { return;}

    switch (item_no)
    {
        case 2:
        case 3:
            page->SetSelectedPrimary(item_no == 2); 
            break;
        case 5:
            page->Freeze();
             break;
    }
}

void InstrumentSheet::SetSelectedPrimary(Boolean enable)
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow; // make it inclusive
    }
    for(int rr = fromRow; rr <= toRow; rr++)
    {
        SharedMemory::lock shmLock;
        SetCellText(rr, CLOCK_PRIMARY_COL, enable?"on":"off");// SetCellText already did the UpdateHeader
    }
    Unselect();
    FlushContents();//zapcache and by default, will redraw all
}

/**
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmTITLE  ); // 0 User Value Operations
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 2 Find Spec Param...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 3 Expr...
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 5 Cut
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 6 Copy
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 7 Copy Expr Name
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 8 Paste
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmSEPARATOR );
* menu_control->add_menu_entry( CLOCK_EXPR_MENU, XmPUSHBUTTON ); // 10 Freeze
*/
void InstrumentSheet::do_user_value_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    InstrumentSheet *page = ( InstrumentSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0, to_row, to_col;
     if (!page->SelectedCells(ss_row, ss_col, to_row, to_col))
     {
         if(!page->EntryCell(ss_row, ss_col))
         {
             page->UpdateStatus("No cell is selected.");
             return;
         }
     }

     // sbadalya 151315 02-12-2014
     ClockEditor *editor = (ClockEditor *) page->GetEditor();

     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         // sbadalya 151315 02-12-2014
         case 2: // Find Spec Param...
             if ( editor )
             {
                 editor->invokeSpecParamFinder(page->GetCellString(ss_row, ss_col, ev_ShowExpr));
             }
             break;

         case 3: // Expr...
             if ( editor )
             {
                 editor->spawnExprTool(page->GetCellString(ss_row, ss_col, ev_ShowExprName));
             }
             break;

         case 5: // cut Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut_cb(NULL, NULL, NULL);
            break;

         case 6: // copy Entry Cell
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy_cb(NULL, NULL, NULL);
            break;

         // sbadalya 151315 02-12-2014
         case 7: // copy Entry Cell
            if ( editor )
            {
                editor->CopyExprNameToClipboard(page->GetCellString(ss_row, ss_col, ev_ShowExprName));
            }
            break;

         case 8: // Paste into Entry Cell
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_paste_cb(NULL, NULL, NULL);
             break;

         case 10: // Freeze
               page->Freeze();
               break;

    }

}

void InstrumentSheet::InsertInstrRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
    }
    toRow++;

    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);

    int wf_index = m_adapter->SSRowToObj(fromRow);

    // only do this on main rows
    if(wf_index > -1)
    {
        insertRows(fromRow, toRow);
    }
    Unselect();
    UpdateDisplay();
    FlushContents();
}


void InstrumentSheet::AppendInstrRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
    }
    toRow++;

    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);

    int wf_index = m_adapter->SSRowToObj(fromRow)+1;

    // only do this on main rows
    if(wf_index > -1)
    {
        InsertRows(toRow-fromRow, fromRow, False, -1, NULL, True);
        insertRows(fromRow, toRow, True);
        UndoList * ulist = getUndoList();
        if (ulist) ulist->Clear();
    }
    Unselect();
    UpdateDisplay();
    FlushContents();
}

void InstrumentSheet::InsertMainRow(int row_index)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL)
        return;

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL)
        return;

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "InstrumentSheet::InsertMainRow(%d)", row_index);

    psetup->InsertInstrumentRow(row_index);
}

// does not include toRow
void InstrumentSheet::deleteRows(int fromRow, int toRow)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    SharedMemory::lock shmLock;
    bool succeeded = true;
    int row_index = m_adapter->SSRowToObj(fromRow);

    psetToolApp->SetWatchCursor(True);

    // we don't need to do this in reverse b/c we keep deleteing
    // the same row over and over since there is no relevant ss row data
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        psetup->RemoveInstrumentRow(row_index);
    }
    psetToolApp->SetWatchCursor(False);
}

void InstrumentSheet::DeleteInstrRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
    }
    toRow++;

    ClockViewData * view = getClockViewData();
    if(view == NULL){return;}

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);

    // do the delete backwards b/c it squishes
    DeleteRows(toRow - fromRow, fromRow, False, -1, NULL, True);
    deleteRows(fromRow, toRow);
    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
    Unselect();
  
    UpdateDisplay();
    FlushContents();
}


void InstrumentSheet::SetBestGuessColWidths()
{
    int num_rows = NRows();
    int num_cols = NCols();

    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL)
        return;

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;

    // Make column widths always calculated the very first time regardless of visibility
    static bool bIsFirstTime = true;
    if(bIsFirstTime)
        first_visible_row = 0;

    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
        int left= 0, top=0, right=0, bottom=0;
        if(GetCellLocation(rr, CLOCK_WAVEFORMREF_NAME_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    minWidths[CLOCK_WAVEFORMREF_NAME_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = CLOCK_WAVEFORMREF_NAME_COL; cc < num_cols; cc++  )
    {
        int textWidth = 45;// by default I'm not going smaller than this
        Boolean last_chance = False; // in case we are spanning a row
        // for what ever reason, we didn't find something visible in the pin name columns
        // this can happen if the user has dragged the columns to hide it. we will 
        // automatically set everything to the default
        if(first_visible_row >= 0)
        {
            for(rr = first_visible_row; rr < num_rows; rr++)
            {
                int rowWidth = -1;
                int left= 0, top=0, right=0, bottom=0;
                if(!GetCellLocation(rr, cc, left, top, right, bottom))
                {
                    if(last_chance)
                    {
                        break; // stop when we get to non visible
                    }
                    last_chance = True;
                }
    
                last_chance = False;
                SHStyleData style;
                style.baseStyle = SH_STY_PLAIN;
                GetCellStyleData(rr, cc,&style);
    
                const char* text = getCellObjectText(rr, cc, mode);
                if(text)
                {
                    rowWidth = XTextWidth(style.font, text, strlen(text));
                    if(style.baseStyle == SH_STY_COMBO_BOX)  { 
                        rowWidth += LEVEL_QUANTA;
                    }
                }
                textWidth = maxWidth(rowWidth,textWidth);
            }
        }
        if(cc == CLOCK_WAVEFORMREF_NAME_COL) {
            textWidth += LEVEL_QUANTA;
        }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

// returns the number of rows in the object. returns 0 if no
// object found. 
int InstrumentSheet::GetNumOfObjectRows()
{
    TimingRowContext *timingRowCxt = (TimingRowContext*)getRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(timingRowCxt);
    if(psetup)
    {
        SharedMemory::lock shmLock;
        return(psetup->GetNumInstrumentRows());
    }
    return(0);
}

int InstrumentSheet::GetNumOfDisplayRows()
{
    return(GetNumOfObjectRows() + 2);
}

// returns the number of columns in the object. returns 0 if no object found;
int InstrumentSheet::GetNumOfObjectCols()
{
    return(SYNC_INSTR_NUM_COLUMNS);
}

int InstrumentSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols());
}

void InstrumentSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

// how many categories do we have?
Boolean InstrumentSheet::calculate_internals()
{
    return(True);
}

void InstrumentSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        const SHStyleData * cell_style = cell->FetchCellStyle();
        if( cell_style )
        {
            *style = *cell_style;
        }
    }
}


void InstrumentSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    ClockViewData * view = getClockViewData();
    if(view == NULL)
        return;

    // clocking sheet only has 1 context
    const EW_Context *rootCxt = view->GetRowContext(0);
    EVO_PatSetup * psetup = GetPSetupObject(rootCxt);
    if(psetup == NULL)
        return;

    psetToolApp->SetWatchCursor(True);


    SharedMemory::lock shmLock;
    bool succeeded = true;
    int row_index = m_adapter->SSRowToObj(fromRow);
    if(atEnd) row_index++;

    // only do this on main rows
    for(int rr = fromRow; rr < toRow && succeeded != false; rr++)
    {
        succeeded = psetup->InsertInstrumentRow(row_index);
    }

    psetToolApp->SetWatchCursor(False);
}

// sbadalya 151315 02-12-2014
const char *InstrumentSheet::GetCellString(int row, int col, ev_ExprDisplayMode mode)
{
    // clocking sheet only has 1 context
    TimingRowContext *timingRowCxt = (TimingRowContext *) getRowContext(0);
    EVO_PatSetup *psetup = GetPSetupObject(timingRowCxt);

    if (psetup && m_adapter)
    {
        int index = m_adapter->SSRowToObj(row);
        EV_IR_DataFields field = getDataField(row, col);

        if (index >= 0 && field != EV_IR_LAST_FIELD)
        {
            SharedMemory::lock shmLock;
            return psetup->GetInstrumentRowCellString(index, field, mode);
        }
    }

    return NULL;
}

//******************************************************************************
//
//     InstrumentTimeSetXmlParser
//
//******************************************************************************

InstrumentTimeSetXmlParser::InstrumentTimeSetXmlParser(InstrumentSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_pinName_string(NULL)
{
}

InstrumentTimeSetXmlParser::~InstrumentTimeSetXmlParser()
{
    _sheet = NULL;
    if(m_pinName_string)
    {
        delete [] m_pinName_string;
        m_pinName_string = NULL;
    }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void InstrumentTimeSetXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
{
    static unsigned int m_status = 0;

    if ( _sheet == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }
  
    SetElement ( name ); // capture name

    if ( m_element.compare ( "Rows" ) ==  0 )  
    {   
        m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        // this will be the case if we are doing undo/redo operation
        if (m_main_row < 0) m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "TSet" ) ==  0 )  
    {
        if(m_pinName_string)
        {
            delete [] m_pinName_string;
            m_pinName_string = NULL;
        }
    }
}

/**  
    @param name  element tag name
 */
void InstrumentTimeSetXmlParser::OnEndElement(const XML_Char* )
{
    const char * nextElement = NULL;

    if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        if (m_main_row >= 0)m_main_row++;

        nextElement = "Rows";
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "InstPin" ) ==  0 )  
    {
        if(m_pinName_string == NULL)
        {
            InstrumentSheet * csheet = (InstrumentSheet*)_sheet;

            csheet->SetCellText(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL, "", m_group_id, m_label);
            //psetToolApp->SetWatchCursor(True);
        }
        nextElement = "MainRow";
    }    
    else if (m_element.compare("Primary") == 0)
    {
        nextElement = "MainRow";
    }
    else if (m_element.compare("UserVal") == 0)
    {
        nextElement = "MainRow";
    }
    SetElement (nextElement); // clear the element name
}

/**  
    @param data  element data buffer, it will be a potentially a big 
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data
     
    And note, it will need white space removed. 
*/
void InstrumentTimeSetXmlParser::OnCharacterData(const XML_Char* data, int len)
{
    int nn = 0;
    char *tbuff = new char[len+1];
    for ( nn=0; nn<len+1; nn++ ) tbuff[nn] = '\0';
    strncpy (tbuff, data, len); // capture the data

    removeWhiteSpace (tbuff); // remove what we dont need ...

    if (strlen (tbuff) == 0 ) 
    {
       delete [] tbuff;
       return;
    }

    // if there is anything left, process it.
    if ( m_element.compare ( "Mode" ) ==  0 )  
    {
        m_mode = atoi(tbuff); // insert a row??
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
        m_sheet_row = atoi(tbuff);

        // if this is a paste, then use the ss_row that is currently selected.
        if(m_mode == 1)
        {
            getSelectionRow( m_sheet_row );
        }
        m_main_row = getMainRow(m_sheet_row);
    }
    else if ( m_element.compare ( "Rows" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "InstPin" ) ==  0 )  
    {
        //Is this applicable for hsio sheet? (aararaty 126633)
        InstrumentSheet* cSheet = (InstrumentSheet*)_sheet;
        if(m_pinName_string)
        {
            delete [] m_pinName_string;
            m_pinName_string = NULL;
        }
        m_pinName_string = SHStrDup(tbuff);

        cSheet->SetCellText(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL, tbuff, m_group_id, m_label);
 //       psetToolApp->SetWatchCursor(True);

        // reset the entry cell incase SetCellText changes the row numbers
        cSheet->ChangeEntryCell(m_sheet_row, CLOCK_WAVEFORMREF_NAME_COL);// reset to the currently active cell
    }    
    else if (m_element.compare("Primary") == 0)
    {
        // if we don't have a pin string, then we've deleted the row. So we don't
        // want to change the tag on the row.
        InstrumentSheet* cSheet = (InstrumentSheet*)_sheet;
        if (m_main_row >= 0 && m_pinName_string != NULL && *m_pinName_string != '\0') 
        {
            cSheet->SetCellText(m_sheet_row, CLOCK_PRIMARY_COL, tbuff, m_group_id, m_label);
        }
    }
    else if ( m_element.compare ( "UserVal" ) ==  0 )  
    {
        // if we don't have a pin string, then we've deleted the row. So we don't
        // want to change the tag on the row.
        InstrumentSheet* cSheet = (InstrumentSheet*)_sheet;
        if (m_main_row >= 0 && m_pinName_string != NULL && *m_pinName_string != '\0') 
        {
            cSheet->SetCellText(m_sheet_row, CLOCK_USER_VALUE_COL, tbuff, m_group_id, m_label);
        }
    }    

    delete [] tbuff;
    tbuff = NULL;
}


