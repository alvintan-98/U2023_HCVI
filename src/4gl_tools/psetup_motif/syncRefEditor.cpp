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
#include <Xm/CutPaste.h>
#include <Xm/Scale.h>

#ifndef DEVICE_HXX
#endif

#ifndef _tool_frames_hxx_
#endif

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif


extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
extern XmString ComboBoxGetSelectedItem( Widget combobox );
extern void ComboBoxDeleteAllItems( Widget combobox );

// sync ref's column number defines -- order is important!
const char SREF_NAME_COL = 0;
const char SREF_TYPE_COL = SREF_NAME_COL+1;
const char SREF_PINS_COL = SREF_TYPE_COL+1;
const char SREF_DEST_COL = SREF_PINS_COL+1;
const char SREF_GLB_FLAG_COL = SREF_DEST_COL+1;
const char SREF_GROUP_ID_COL = SREF_GLB_FLAG_COL+1;


const char SREF_NUM_COL = 6; // if this value changes, update the array we send SetColMinWidths 

const int SREF_DEFAULT_FREEZE_COL = SREF_NAME_COL;

static PSET_CHOICE_STRING *gSOURCE_TYPE_STR = NULL;
const char *SYNC_REF_TITLE = "SyncTable";

const char * sync_ref_headings[] =
{
    "Sync Name", "Sync Type", "Source Pin", "Destination Pins", "Global Flag", "Group ID"
};


        
int SyncRefAdapter::SSRowToObj(int ss_row) { return ss_row - 1;}

/**********************************************************
* *
* *
* *       S  Y  N  C   R  E  F   S H E E T  I N T E R F A C E
* *
* *
**********************************************************/

SyncRefSheet::SyncRefSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, SREF_NUM_COL), m_adapter(NULL), 
_ABnameList(NULL),_ABnameLabel(NULL), _pinStringFinderDlog(NULL), _pin_group_finder(NULL)
{
    // synchronize to the menu settings
    m_adapter = new  SyncRefAdapter();

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[SREF_NUM_COL] = 
            {45,   // Name
            45,   // Source Type
            45,   // Source Pins
            45,   // Destination
            45};    // Global Flag
    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    // this sheet allows multiple row pastes
    EnableMultiRowPaste( True );

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(SREF_DEFAULT_FREEZE_COL); // default freeze column

    // call it to create it.
    getSyncRefChoice(SREF_TYPE_COL);
}

SyncRefSheet::~SyncRefSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;
}

void SyncRefSheet::SetBestGuessColWidths()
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
        if (GetCellLocation(rr, SREF_NAME_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    TR_DEBUG1 ( PSET_TOOL, BIT_15, 0, "SyncRefSheet::SetBestGuessColWidths starting row(%d)", first_visible_row);
  //  fprintf( stderr, "SyncRefSheet::SetBestGuessColWidths starting row(%d)\n",   first_visible_row);

    minWidths[SREF_NAME_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = SREF_NAME_COL; cc < num_cols; cc++  )
    {
        int textWidth = PSET_DEFAULT_MIN_COL_WIDTH;// by default I'm not going smaller than this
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
                if (!GetCellLocation(rr, cc, left, top, right, bottom))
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
                    if(style.baseStyle == SH_STY_COMBO_BOX)  { rowWidth += LEVEL_QUANTA; }
                }
                textWidth = maxWidth(rowWidth,textWidth);
    
                TR_DEBUG3( PSET_TOOL, BIT_16, 0, "SyncRefSheet::SetBestGuessColWidths (%d, %d) = %d",  rr, cc, textWidth);   
               // fprintf(stderr, "(%d, %d) = %d\n", rr, cc, textWidth);
            }
        }
        if(cc == SREF_NAME_COL) 
        {
            textWidth += LEVEL_QUANTA;
            textWidth =  textWidth > PSET_MAX_PIN_COL_WIDTH ? PSET_MAX_PIN_COL_WIDTH : textWidth;
        }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

/// Get the applications browser view data
SyncRefViewData * SyncRefSheet::getSyncRefViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){return (SyncRefViewData * )app->GetViewData(EW_SYNC_REF_EDITOR, NULL);}
    return NULL;
}

void SyncRefSheet::DrawCell(int ss_row, int ss_col)
{
    if (m_adapter == NULL) return;
    PSetupEditor * ed = (PSetupEditor*)GetEditor();
    if(ed == NULL){return;}

    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True); 

    int width = 0, height = 0; 
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if (cell == NULL) return;

    char node_type = getRowNodeType(ss_row);
    EW_TYPE editor_type = getRowEditorType(ss_row);
    char folder_state = getRowFolderState(ss_row);
    // since we've got a tree model, what level is this row at, but we abandon
    // the root level -- hence the -1
    int level = getRowNodeLevel(ss_row);
    level = level < 0? 0: level;

   // fprintf(stderr, "drawcell::string(%d) @ level(%d) = %s\n", 
   //         ss_row,level, EV_NS(cell->FetchCellDisplayStr()));
    TR_DEBUG3 ( PSET_TOOL, BIT_6, 0,"drawcell::string(%d) @ level(%d) = %s", 
            ss_row, level, EV_NS(cell->FetchCellDisplayStr()));

    // erase the current background
    Pixel bg;
    XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,NULL); 

    // set up our line drawing stuff
    XSetLineAttributes ( display, gc, 1, LineSolid, CapProjecting, JoinMiter );
    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) );

    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
    getToggleArea(ss_row, ss_col, from_x,  from_y,  to_x, to_y);
    int v_center_pt = top + LEVEL_QUANTA/2;

    // ignore the otheres... we'll come here if the pin is inside a group. We had to
    // make the cell mixed in order to indent the text.
}

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so 
 *              that we can do the appropriate thing for a the pins editor. 
 *              That is, do we need to simply expand the tree or do we need to 
 *              change editors?
 */
Boolean SyncRefSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) {

                    int didit = toggle_folder_state ( ss_row, ss_col, event );
                    switch(didit)
                    {
                        case WAS_TOGGLED:
                                Unselect(); // clear any selection
                                // we have to dump the cache and redraw
                                UpdateDisplay(); // we want to see the new structure
                                FlushContents(); // we need new data in the cache
                            break;
                        case WAS_DOUBLE_CLICKED:
                            break;
                        case WAS_SELECTED:
                         break;
                        default:
                            break;
    
                    }
                }
            }
            break;
    }
    return TRUE;
}


/** CanAutoAddRow: virtual function that allows the concrete spreadsheet to 
 * say whether or not it can automatically add a row.
 */
Boolean SyncRefSheet::CanAutoAddRow(int row, int )
{
    return (row <= NRows()-1);
}


// returns the number of rows in the object. returns 0 if no
// object found. 
int SyncRefSheet::GetNumOfObjectRows()
{
    SyncRefRowContext *syncRefRowCxt = (SyncRefRowContext*)getRowContext(0);
    EVO_SyncReference * sref = GetSyncRefObject(syncRefRowCxt);
    if(sref)
    {
        SharedMemory::lock shmLock;
        return(sref->NumSyncRefRows());
    }
    return(0);
}

/// Adds 3 to the number of visible rows in the sheet
/// these additional rows are for the heading (2) and for the extra/auto add row
int SyncRefSheet::GetNumOfDisplayRows()
{
    return(GetNumOfObjectRows()+2);
}


// returns the number of columns in the object. returns 0 if no object found;
int SyncRefSheet::GetNumOfObjectCols()
{
    return(SREF_NUM_COL);
}

int SyncRefSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols());
}

// how many categories do we have?
Boolean SyncRefSheet::calculate_internals()
{
    return True;
}


void SyncRefSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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

            PSET_CHOICE_STRING * choices = getSyncRefChoice(ss_col);
            if(choices && choices->num_strings > 0 && choices->strings)
            {
                style->changeChoiceList((const char**)choices->strings, 
                                        choices->num_strings, 
                                        False);
            }
        }
    }
}


/**
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmTITLE  ); // 0 s
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 4 Paste
*/
void SyncRefSheet::do_ccp_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SyncRefSheet *page = ( SyncRefSheet *)evm_get_info_pointer ( w );

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( page->SelectedCells(fromRow, fromCol, toRow, toCol) != SH_ROW_SELECTION)
     {
         page->UpdateStatus("No rows are selected.");
         return;
    }
    toRow++;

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
    }
    page->Unselect();
}
void SyncRefSheet::FlushContents(Boolean suppressRedraw) 
{
    zapCache();
    if( !suppressRedraw ){RedrawAll();}
}

/**
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
*/
void SyncRefSheet::do_name_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SyncRefSheet *page = ( SyncRefSheet *)evm_get_info_pointer ( w );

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
             page->InsertSyncRefRows();
             break;
         case 7: // Append a row
             page->AppendSyncRefRows();
              break;
         case 8: // Delete a row
             page->DeleteSyncRefRows();
              break;
    }
}

void SyncRefSheet::InsertSyncRefRows()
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
        InsertRows(toRow - fromRow, fromRow, True, 0, "Insert Row(s)",True);
    }

}
void SyncRefSheet::AppendSyncRefRows()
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
        InsertRows(toRow - fromRow, fromRow+1, True, 0, "Append Row(s)",True);
    }
    UpdateDisplay();
    FlushContents();
}

void SyncRefSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    FlushContents();
}

void SyncRefSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    FlushContents();
}

void SyncRefSheet::insertRows(int fromRow, int toRow)
{
    SyncRefViewData * view = getSyncRefViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    SyncRefRowContext *syncRowCxt = (SyncRefRowContext*)getRowContext(fromRow);
    EVO_SyncReference * sref = GetSyncRefObject(syncRowCxt);
    if(sref == NULL){return;}

    SharedMemory::lock shmLock;

    int objRow = m_adapter->SSRowToObj(fromRow);
    objRow = (objRow < 0 > objRow >= sref->NumSyncRefRows())?sref->NumSyncRefRows():objRow;

    for(int row = fromRow; row < toRow; row++)
    {
        TR_DEBUG3( PSET_TOOL, BIT_11, 0, "SyncRefSheet::insertRows(%d, %d) objRow = (%d)", 
                   fromRow, toRow, objRow);   
        sref->InsertSyncRefRow(objRow);
    }
}

void SyncRefSheet::deleteRows(int fromRow, int toRow)
{
    SyncRefViewData * view = getSyncRefViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    SyncRefRowContext *syncRowCxt = (SyncRefRowContext*)getRowContext(fromRow);
    EVO_SyncReference * sref = GetSyncRefObject(syncRowCxt);

    if(sref == NULL){return;}

    // only do this on main rows
    SharedMemory::lock shmLock;

    int objRow = m_adapter->SSRowToObj(fromRow);
    if(objRow >= 0 && objRow < sref->NumSyncRefRows())
    {
        for(int row = fromRow; row < toRow; row++)
        {
            TR_DEBUG3( PSET_TOOL, BIT_11, 0, "SyncRefSheet::deleteRows(%d, %d) objRow = (%d)", fromRow, toRow, objRow);   
            sref->DeleteSyncRefRow(objRow);
        }
    }
}

void SyncRefSheet::DeleteSyncRefRows()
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
        DeleteRows(toRow - fromRow, fromRow, True, 0, "Delete Row(s)", True);
    }
    UpdateDisplay();
    FlushContents();
}


Expr * SyncRefSheet::getCellExpr( int ss_row, int ss_col )
{
    if(  m_adapter == NULL ){return NULL;}
    int sync_ref_index = m_adapter->SSRowToObj(ss_row);

    SyncRefViewData * view = getSyncRefViewData();
    if(view == NULL){return NULL;}

    // find out what object from our root... incase we don't have any rows yet
    SyncRefRowContext *syncRefRootCxt = (SyncRefRowContext*)view->GetRowContext(0);
    EVO_SyncReference *sref = GetSyncRefObject(syncRefRootCxt);
    if(sref == NULL){ return NULL; }

    EV_SR_Col_DataFields field = getSyncRefColumn(ss_col);     
    if(field == EV_SR_COL_LAST_DATA_FIELD){return NULL;}

    SharedMemory::lock shmLock;
    return (Expr*)sref->GetCellExpr( sync_ref_index, field);    
}

/**
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmTITLE  ); // 0 Source Pin Operations
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 2 Find Pin...
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 6 Paste
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
*/
void SyncRefSheet::do_pins_menu( Widget w, XtPointer client_data, XtPointer )
{
     intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
     SyncRefSheet *page = ( SyncRefSheet *)evm_get_info_pointer ( w );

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
         case 2: // Find Pin...
             {   
                 if(ss_col == SREF_PINS_COL)
                 {
                     char * seed = page->FetchCellText(ss_row, ss_col, True, False);
                     page->invokePinStringFinder(seed);
                     if(seed)
                     {
                         delete [] seed;
                         seed = NULL;
                     }
                 }
             }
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
    }
}


/**
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmTITLE  ); // 0 Destination Pins Operations
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 2 Find Pins...
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 6 Paste
*/
void SyncRefSheet::do_dest_menu( Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SyncRefSheet *page = ( SyncRefSheet *)evm_get_info_pointer ( widget );
    if(page == NULL){return;}

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 2: // find pins... 
            {   
                page->invokePinFinder();
            }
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
    }
}

/**
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmTITLE  ); // 0 Global Flag Operations
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmPUSHBUTTON ); // 2 Set
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmPUSHBUTTON ); // 3 Clear
*/
void SyncRefSheet::do_gbl_flag_menu( Widget widget, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SyncRefSheet *page = ( SyncRefSheet *)evm_get_info_pointer ( widget );
    if (page == NULL) { return;}
   
    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );

    switch (item_no)
    {
        case 2:
        case 3:
            page->SetSelectedGlobalFlag(item_no == 2); 
            break;
    }
}

int SyncRefSheet::columnToSyncRefMenu(int ss_col)
{
    if(ss_col == SREF_NAME_COL){return SREF_NAME_MENU;}
    if(ss_col == SREF_TYPE_COL) {return SREF_TYPE_MENU;}
    if(ss_col == SREF_PINS_COL){return SREF_PINS_MENU;}
    if(ss_col == SREF_DEST_COL) {return SREF_DEST_MENU;}
    if(ss_col == SREF_GLB_FLAG_COL) {return SREF_GLB_FLAG_MENU;}
    if(ss_col == SREF_GROUP_ID_COL){return SREF_GROUP_ID_MENU;}
    return MULTIMENU_DEFAULT;
}

void SyncRefSheet::SetSelectedGlobalFlag(Boolean enable)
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

    int groupId = undoList->GetUndoGroupID();
    for(int rr = fromRow; rr <= toRow; rr++)
    {
        SharedMemory::lock shmLock;
        SetCellText(rr, SREF_GLB_FLAG_COL, enable?"on":"off", groupId, enable?"Set Flag":"Clear Flag");// SetCellText already did the UpdateHeader
    }
    Unselect();
    FlushContents();//zapcache and by default, will redraw all
}

void SyncRefSheet::EntryCellChange(int , int col)
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    // look for pin finder, if they switch cells, re-map it.
    if (col == SREF_DEST_COL && app->IsPinFinderEnabled())
    {
        invokePinFinder();
    }
//  else if (col == SREF_PINS_COL && _pin_group_finder)
//  {
//      Widget w = _pin_group_finder->GetDialog();
//      if (w && XtIsManaged(w))
//      {
//          char *seed = GetEntryCellText();
//          invokePinStringFinder(seed);
//
//          if(seed)
//          {
//              delete [] seed;
//          }
//      }
//  }

    SyncRefEditor * ed = (SyncRefEditor*)GetEditor();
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

Boolean SyncRefSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "SyncRefSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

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
    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "SyncRefSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "SyncRefSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    
    if(!(spare1 & PS_IS_EMPTY) &&  entry_id == COPY_MENU_ID)
    {
        return True;
    }
    if (entry_id == CUT_MENU_ID && (!(spare1 & PS_IS_EMPTY) || !(spare1 & PS_IS_READ_ONLY)))
    {
        return True;
    }
    if (entry_id == PASTE_MENU_ID && ((spare1 & PS_IS_EMPTY) || !(spare1 & PS_IS_READ_ONLY)))
    {
        return True;
    }
    return False;
}


/**
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmTITLE  ); // 0 Row Operations
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 4 Paste
*/
void SyncRefSheet::setupCCPMenu(int menu, int ss_row, int ss_col)
{
    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste

    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,2); // Cut
    m_popup_menu->enable_menu_entry(menu,3); // Copy
    m_popup_menu->enable_menu_entry(menu,4); // Paste

    int selection_type = HasSelection();
    if(spare1 & PS_IS_READ_ONLY)
    {
        // you can copy a read only cell, but you can't cut or Paste
        m_popup_menu->disable_menu_entry(menu,2); // Cut
        m_popup_menu->disable_menu_entry(menu,4); // Paste
    }
    if (spare1 & PS_IS_EMPTY || spare1 & PS_IS_HEADING)
    {
        m_popup_menu->disable_menu_entry(menu,2); // Cut
        m_popup_menu->disable_menu_entry(menu,3); // Copy
    }
}

/**
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 7 Append
*     menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
*/
void SyncRefSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = SREF_NAME_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
    m_popup_menu->disable_menu_entry(menu,5); // sep
    m_popup_menu->disable_menu_entry(menu,6); // Insert
    m_popup_menu->disable_menu_entry(menu,7); // Append
    m_popup_menu->disable_menu_entry(menu,8); // Delete
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);

        // 150074 10-11-2013 BSB
        ss_row = fromRow; // for Append
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "SyncRefEditor::setupNameMenu got spare1 %0X", spare1);


    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Cut
        m_popup_menu->enable_menu_entry(menu,3); // Copy
        m_popup_menu->enable_menu_entry(menu,6); // Insert

        if(m_adapter->SSRowToObj(ss_row) < GetNumOfObjectRows() - 1)
        {
            m_popup_menu->enable_menu_entry(menu,7); // Append
        }
    }

    if(spare1 & PS_IS_MAIN_ROW)
    {
        m_popup_menu->enable_menu_entry(menu,8); // Delete
    }

    m_popup_menu->enable_menu_entry(menu,4); // Paste
}

/**
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmTITLE  ); // 0 Source Pin Operations
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 2 Find Pin...
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 6 Paste
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
*/
void SyncRefSheet::setupPinsMenu(int ss_row, int ss_col)
{
    int menu = SREF_PINS_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,3); // sep
    m_popup_menu->enable_menu_entry(menu,7); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Find Pin...

    m_popup_menu->disable_menu_entry(menu,4); // Cut
    m_popup_menu->disable_menu_entry(menu,5); // Copy
    m_popup_menu->disable_menu_entry(menu,6); // Paste

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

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

    if ((HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol))
         && !(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Find Pin...
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY) && !(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Cut
        m_popup_menu->enable_menu_entry(menu,5); // Copy
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,6); // Paste
    }}

/**
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmTITLE  ); // 0 Destination Pins Operations
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 2 Find Pins...
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 4 Cut
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 5 Copy
*     menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 6 Paste
*/
void SyncRefSheet::setupDestMenu(int ss_row, int ss_col)
{
    int menu = SREF_DEST_MENU;

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,3); // sep
    m_popup_menu->enable_menu_entry(menu,7); // sep

    m_popup_menu->disable_menu_entry(menu,2); // Find Pins...

    m_popup_menu->disable_menu_entry(menu,4); // Cut
    m_popup_menu->disable_menu_entry(menu,5); // Copy
    m_popup_menu->disable_menu_entry(menu,6); // Paste

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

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

    if ((HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol))
         && !(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,2); // Find Pins...
    }

    // if you're not empty
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,4); // Cut
        m_popup_menu->enable_menu_entry(menu,5); // Copy
    }

    if(!(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,6); // Paste
    }
}

/**
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmTITLE  ); // 0 Global Flag Operations
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmPUSHBUTTON ); // 2 Set
*     menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmPUSHBUTTON ); // 3 Clear
*/
void SyncRefSheet::setupGblFlagMenu(int ss_row, int ss_col)
{
    int menu = SREF_GLB_FLAG_MENU;
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Set
    m_popup_menu->disable_menu_entry(menu,3); // Clear

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row == 0)
    {
        return;
    }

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

/// \todo SyncRefSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo SyncRefSheet::PostBGMenu for now, menus only work on individual columns
void SyncRefSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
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
        menu_to_use = columnToSyncRefMenu(mouse_col);
        switch(menu_to_use)
        {
            case SREF_TYPE_MENU:
            case SREF_GROUP_ID_MENU:
                setupCCPMenu(menu_to_use, mouse_row, mouse_col);
                break;
            case SREF_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
            case SREF_PINS_MENU:
                setupPinsMenu(mouse_row, mouse_col);
                break;
            case SREF_DEST_MENU:
                setupDestMenu(mouse_row, mouse_col);
                break;
            case SREF_GLB_FLAG_MENU:
                setupGblFlagMenu(mouse_row, mouse_col);
                break;
            default:
                break;
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}
// select a new adapterboard to view pins from 8-4-03 VG
void SyncRefSheet::ABnameListSelectionCB(Widget, XtPointer client, XtPointer calldata)
{
  XmComboBoxCallbackStruct *acs = (XmComboBoxCallbackStruct *)calldata ;
  SyncRefSheet * sheet = (SyncRefSheet*)client;
  char *abname = NULL;
  if (sheet && acs->item_or_text && 
      XmStringGetLtoR ( acs->item_or_text, XmSTRING_DEFAULT_CHARSET, &abname )) // cvt to string
  {
      sheet->AdapterNameListSelected(abname);
      if (abname) XtFree(abname);
  }
}

/**
 * Based upon the supplied adapter board name, clears the cached list and the
 * list widgets contents. Then walks through the adapter board and puts all
 * the pin names in the list widget and the cached array.
 * 
 * @param abname Name of adapterboard to dig from
 */
void SyncRefSheet::AdapterNameListSelected(const char * abname)
{
  char_list_xt *Items = NULL;
  int count=0;

  if(_pin_group_finder == NULL){return;}
  Widget pinList = _pin_group_finder->GetSelectionBoxChild(XmDIALOG_LIST);
  if(pinList == NULL){return;}

  _pin_group_finder->ClearList();
  if(abname && *abname)
  {
      SharedMemory::lock shmLock;

      // this is what forces us into stage 3
      Loadboard *my_ab = ( Loadboard *) TR_FindSymbol ( abname, EV_LOADBOARD ); 
      if ( my_ab ) // unpack adapterboard
      {
          PackagePin *lp = NULL;
          int nn=0, npins = my_ab->NumOfPins();
          Items = new char_list_xt ( 1, 80 ); // create data container
          for (nn=0; nn<npins; nn++)
          {
              lp = my_ab->GetPin ( nn ); // get the pins
              if ( lp  && lp->GetPinName() ) // add names if any
              {
                  Items->set_entry ( count, lp->GetPinName() );
                  count++;
              }
          }
          Items->sort_list();
          _pin_group_finder->SetCachedArray(Items, True); // this belongs to the pin_group_finder now!
          XmListAddItems ( pinList, Items->create_string_table(), count, 0 );  
        }
    }
}  

void SyncRefSheet::pin_group_mapCB( Widget, XtPointer client_data, XtPointer ) 
{
  int num = 0;                 // number of objects found in symbol table
  Widget object_names = None;  // Widget ID in selection box dialog
  ev_object_finder * cntxt = (ev_object_finder*)client_data; // object passed from 
                                                             // enVision_object_list()
  if ( cntxt == NULL ) return;
  SyncRefSheet * sheet = (SyncRefSheet*)cntxt->GetApplicationData();
  if(sheet)
  {
      sheet->pin_group_map();
  }
}

/// common access point for refreshing the display of the list
void SyncRefSheet::pin_group_map()
{
    if(_pin_group_finder == NULL){return;}

    char_list_xt* charList = _pin_group_finder->GetCachedArray();
  
    // go to the trough 
    if ( charList == NULL || charList->list_length() == 0 ) 
    {
        // draw the abname callback
        if(_pin_group_finder->GetEvType() == EV_PIN)
        {
            XmString selectedItem = ComboBoxGetSelectedItem( _ABnameList );
            if(selectedItem)
            {
                char *abname = NULL;
                if (XmStringGetLtoR ( selectedItem, XmSTRING_DEFAULT_CHARSET, &abname )) // cvt to string
                {
                    AdapterNameListSelected(abname);
                    if (abname) XtFree(abname);
                }
                XmStringFree(selectedItem);
            }
        }
    } 

    // initialize text field widget
    Widget text = _pin_group_finder->GetSelectionBoxChild( XmDIALOG_TEXT ); 
    XmTextSetString( text, (char *)"" );
}

void SyncRefSheet::create_pin_group_finder()
{
    Cardinal ac = 0;
    Arg      args[256];
    Boolean  argok = False;

    // create selection dialog
    ac = 0;
    XtSetArg( args[ac], XmNresizePolicy, XmRESIZE_NONE ); ac++;
    XtSetArg(args[ac], XmNwidth, 500); ac++;
    _pinStringFinderDlog = XmCreateSelectionDialog( GetWidget(), (String)"pinListPinFinder", args, ac );

    // create our child form
    ac = 0;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_ANY); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
    Widget topForm = XmCreateForm(_pinStringFinderDlog,(String)"pinListPinTopForm",args, ac);
    XtManageChild(topForm);

    ac = 0;
    XtSetArg (args[ac], XmNcomboBoxType, XmDROP_DOWN_LIST ); ac++;
    XtSetArg (args[ac], XmNarrowSpacing, 5);  ac++;
    XtSetArg (args[ac], XmNitems, NULL ); ac++;
    XtSetArg (args[ac], XmNitemCount, 0 ); ac++;
    XtSetArg (args[ac], XmNvisibleItemCount, 10 );  ac++;
    XtSetArg (args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++;
    XtSetArg (args[ac], XmNtopAttachment, XmATTACH_FORM ); ac++;
    XtSetArg (args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++;
    XtSetArg (args[ac], XmNbottomAttachment, XmATTACH_NONE ); ac++;
    _ABnameList = XmCreateComboBox ( topForm, (String)"abnamelist", args, ac );  
    XtManageChild ( _ABnameList );

    XtVaSetValues(_pinStringFinderDlog, XmNuserData, this, NULL);
    _pin_group_finder = new ev_object_finder(GetWidget(), _pinStringFinderDlog);
    _pin_group_finder->ViewChild( XmDIALOG_APPLY_BUTTON, True );
    _pin_group_finder->ViewChild( XmDIALOG_HELP_BUTTON, False );
    _pin_group_finder->SetString( XmNtitle, "Pin Finder");

    // associate a pointer to this sheet inside the finder
    _pin_group_finder->SetApplicationData(this);

    // callbacks get set on the m_dialog inside the finder. When the callbacks are called, they
    // send a pointer to the finder in the client field
    _pin_group_finder->SetCallback( XmNapplyCallback, (XtCallbackProc) SyncRefSheet::pinStringFinderDlogCB );
    _pin_group_finder->SetCallback( XmNokCallback, (XtCallbackProc) SyncRefSheet::pinStringFinderDlogCB );
    _pin_group_finder->SetCallback( XmNmapCallback, (XtCallbackProc) SyncRefSheet::pin_group_mapCB);

    XtAddCallback( _ABnameList, XmNselectionCallback, (XtCallbackProc) ABnameListSelectionCB, (XtPointer)this);
    XtVaSetValues(_pinStringFinderDlog, XmNchildPlacement, XmPLACE_TOP, NULL);

}
void SyncRefSheet::pinStringFinderDlogCB(Widget, XtPointer client, XtPointer call )
{
    ev_object_finder *finder = (ev_object_finder*)client;
    XmSelectionBoxCallbackStruct * scb = (XmSelectionBoxCallbackStruct*)call;
    if( finder == NULL || scb == NULL){return;}

     if(scb->reason == XmCR_APPLY || scb->reason == XmCR_OK)
     {
         int ss_row = 0, ss_col=0;
         SyncRefSheet * sheet = (SyncRefSheet*)finder->GetApplicationData();
         if(sheet == NULL){return;}

         Widget text = finder->GetSelectionBoxChild(XmDIALOG_TEXT);
         if (text == NULL){return;}

         char * string = XmTextGetString(text);
         if(string == NULL || *string == '\0'){return;}

         SharedMemory::lock shmLock;

         if(sheet && sheet->EntryCell(ss_row, ss_col) && ss_col == SREF_PINS_COL)
         {
             sheet->SetCellText(ss_row, ss_col, string);
         }
         else
         {
             sheet->UpdateStatus("Source Pin cell was not selected.");
         }
         XtFree(string);

         if(scb->reason == XmCR_APPLY)
         {
             sheet->ChangeEntryCell(ss_row+1, ss_col);
             finder->SetCachedArray(NULL);
         }
     }
}

/// call the tool's pin finder dialog
void SyncRefSheet::invokePinStringFinder(char * seed)
{
    SharedMemory::lock shmLock;

    if (_pin_group_finder == NULL) 
    {
        create_pin_group_finder();
        fillABList();
    }

    _pin_group_finder->SetEvType( EV_PIN );  // map it too

    // each time we open the pin map we need to make sure we refesh the list.
    _pin_group_finder->SetCachedArray(NULL, True);// don't do the remap inside
    _pin_group_finder->Show(EV_PIN, NULL, NULL, seed);     
}
void SyncRefSheet::fillABList()
{
   // get the adapterboards too - 8-1-03 VG
   ComboBoxDeleteAllItems(_ABnameList);
   SharedMemory::lock shmLock;
   
   XmString Item = NULL;
   BaseSymbol *obj_list[100];
   int num = 0;
   for ( num = 0; num<100; num++ ) obj_list[num] = NULL;
   int objects = EV_GetObjectPtrList( obj_list, 100, EV_LOADBOARD, NULL, (boolean)FALSE );

   for ( num = 0; num< objects; num++ ) 
   {
      Item = XmStringCreate( (char *)obj_list[num]->GetName(), XmFONTLIST_DEFAULT_TAG);
       XmComboBoxAddItem(_ABnameList, Item, num+1, True);
       XmStringFree(Item);
       Item = NULL;
   }
   
   // make the active loadboard be the selected one...
   Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
   if ( lb )
   {
       if ( lb->GetName() )
	   {
         Item = XmStringCreate( (char *)lb->GetName(), XmFONTLIST_DEFAULT_TAG);
            XmComboBoxSelectItem(_ABnameList, Item);
            XmStringFree(Item);
            Item = NULL;
    	}
   }
}

evm_multimenu * SyncRefSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 11 ); 
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( SREF_NAME_MENU, "syncRefNameMenu", (XtCallbackProc)SyncRefSheet::do_name_menu);
    menu_control->add_menu( SREF_TYPE_MENU, "syncRefTypeMenu", (XtCallbackProc)SyncRefSheet::do_ccp_menu);
    menu_control->add_menu( SREF_PINS_MENU, "syncRefPinsMenu", (XtCallbackProc)SyncRefSheet::do_pins_menu);
    menu_control->add_menu( SREF_DEST_MENU, "syncRefDestMenu", (XtCallbackProc)SyncRefSheet::do_dest_menu);
    menu_control->add_menu( SREF_GLB_FLAG_MENU, "syncRefGblFlagMenu", (XtCallbackProc)SyncRefSheet::do_gbl_flag_menu);
    menu_control->add_menu( SREF_GROUP_ID_MENU, "syncRefGroupIdMenu", (XtCallbackProc)SyncRefSheet::do_ccp_menu);

    menu_control->add_menu_entry( SREF_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( SREF_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( SREF_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 6 Insert
    menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 7 Append
    menu_control->add_menu_entry( SREF_NAME_MENU, XmPUSHBUTTON ); // 8 Delete
                                                     
    menu_control->add_menu_entry( SREF_TYPE_MENU, XmTITLE  ); // 0 Source Type Operations
    menu_control->add_menu_entry( SREF_TYPE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( SREF_TYPE_MENU, XmPUSHBUTTON ); // 4 Paste
                                                                  
    menu_control->add_menu_entry( SREF_PINS_MENU, XmTITLE  ); // 0 Source Pin Operations
    menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 2 Find Pin... 
    menu_control->add_menu_entry( SREF_PINS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 4 Cut
    menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 5 Copy
    menu_control->add_menu_entry( SREF_PINS_MENU, XmPUSHBUTTON ); // 6 Paste

    menu_control->add_menu_entry( SREF_DEST_MENU, XmTITLE  ); // 0 Destination Pins Operations
    menu_control->add_menu_entry( SREF_DEST_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 2 Find Pins... 
    menu_control->add_menu_entry( SREF_DEST_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 4 Cut
    menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 5 Copy
    menu_control->add_menu_entry( SREF_DEST_MENU, XmPUSHBUTTON ); // 6 Paste

    menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmTITLE  ); // 0 Global Flag Operations
    menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmPUSHBUTTON ); // 2 Set
    menu_control->add_menu_entry( SREF_GLB_FLAG_MENU, XmPUSHBUTTON ); // 3 Clear

    menu_control->add_menu_entry( SREF_GROUP_ID_MENU, XmTITLE  ); // 0 Group ID Operations
    menu_control->add_menu_entry( SREF_GROUP_ID_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SREF_GROUP_ID_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( SREF_GROUP_ID_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( SREF_GROUP_ID_MENU, XmPUSHBUTTON ); // 4 Paste

    return menu_control;
}

const char * SyncRefSheet::getColumnHeading(int, int ss_col)
{
    if(ss_col >= SREF_NAME_COL && ss_col <= SREF_GROUP_ID_COL) {
        return(sync_ref_headings[ss_col]);
    }
    return(NULL);
}

/// caller must release memory when done.
PSET_CHOICE_STRING * SyncRefSheet::makeSyncRefChoice(EV_SR_Col_DataFields col)
{
	SharedMemory::lock shmLock;

    PSET_CHOICE_STRING * choices = new PSET_CHOICE_STRING;
    memset(choices, 0, sizeof(PSET_CHOICE_STRING));

    choices->num_strings = EVO_SyncReference::GetNumTokens (col);
    if (choices->num_strings>0)
    {
        choices->strings = new char *[choices->num_strings+1];
        memset(choices->strings, 0, sizeof(char*)*(choices->num_strings+1));

        for(int ii = 0; ii < choices->num_strings; ii++)
        {
            const char * token = EVO_SyncReference::GetTokenString(col, ii);
            choices->strings[ii] = SHStrDup(token);
        }
    }
    return choices;
}

EV_SR_Col_DataFields SyncRefSheet::getSyncRefColumn(int ss_col)
{
    switch(ss_col)
    {
        case SREF_NAME_COL: return EV_SR_COL_NAME;
        case SREF_TYPE_COL: return EV_SR_COL_SOURCE_TYPE;
        case SREF_PINS_COL: return EV_SR_COL_SOURCE_PIN;
        case SREF_DEST_COL: return EV_SR_COL_DESTINATION_PINS;
        case SREF_GLB_FLAG_COL: return EV_SR_COL_GLOBAL_FLAG;
        case SREF_GROUP_ID_COL: return EV_SR_COL_GROUP_ID;
    }
    return  EV_SR_COL_LAST_DATA_FIELD;// no good
}

/// creates if no existent. Only takes care of the pin Modes -- not the
/// defaults. returns NULL if error
PSET_CHOICE_STRING * SyncRefSheet::getSyncRefChoice(int ss_col)
{
    SharedMemory::lock shmLock;
    EV_SR_Col_DataFields col = getSyncRefColumn(ss_col);

    switch(col)
    {
        // these are static through out the life of the tool
        case EV_SR_COL_SOURCE_TYPE:
            if (gSOURCE_TYPE_STR == NULL)
            {
                gSOURCE_TYPE_STR = makeSyncRefChoice(col);
            }
            return gSOURCE_TYPE_STR;
    }
    return NULL;
}

void SyncRefSheet::zapCache()
{
    if(m_adapter)
    {
        m_adapter->Zap();
    }
}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void SyncRefSheet::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL ){return;}
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return;}
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application
    int sync_ref_index = m_adapter->SSRowToObj(ss_row);
    shAlignType eAlignType = SH_TOP_ALIGN;

    SyncRefRowContext *syncRefRowCxt = (SyncRefRowContext*)getRowContext(ss_row);
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    // plCxt contains the coordinates for the pattern list row 
    EVO_SyncReference * sref = GetSyncRefObject(syncRefRowCxt);
    if (ss_row == 0)
    {
        eAlignType = SH_BOTTOM_ALIGN;

        // this is a heading cell
        if(ss_col >= SREF_NAME_COL && ss_col < NCols())
        {
            // display string
            const char * heading = getColumnHeading(ss_row, ss_col);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
               SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));

            Pixel newColor = gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            spare_1 |= PS_IS_HEADING;

            builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));
        }
    }
    // now look if this is the very last row in which case we need to set the Number and
    // reload cells to readonly
    else if(ss_row >= NRows()-1 )
    {
        spare_1 |= PS_IS_EMPTY;

        if (ss_col != SREF_NAME_COL)
        {
            spare_1 |= PS_IS_READ_ONLY;

            Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY | SH_NO_SELECTION));
        }
    }
    else if(sref != NULL && syncRefRowCxt != NULL)
    {
        SharedMemory::lock shmLock;

        Boolean checkCellStatus = False; // this just allows us to have some cleaner code...
        evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;
        spare_1 |= PS_IS_MAIN_ROW;

        EV_SR_Col_DataFields column = getSyncRefColumn(ss_col);

        // for the syncreftable, only the source pins cell's cellStatus is checked.
        if(ss_col == SREF_NAME_COL || ss_col == SREF_GROUP_ID_COL)
        {    
            const char * name = sref->GetCellChar(sync_ref_index, column);

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            if(name == NULL || *name == '\0')
            {
                spare_1 |= PS_IS_EMPTY;
            }
         }
        else if(ss_col == SREF_GLB_FLAG_COL)
        {
            const char * toggleValue = (sref->GetCellBool(sync_ref_index, column )) ? "on" : "off";
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(toggleValue)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(toggleValue)));
            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_TOGGLE_BUTTON));
        }
        else if(ss_col == SREF_TYPE_COL)
        {            
            builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(EXPR_BUILDER));
            builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(EV_EXPR_CELL));  
            
            const Expr * ee = sref->GetCellExpr( sync_ref_index, column );
            builder.FishExpr((Expr *) ee, app->GetDisplayMode());
            const char * display = sref->GetCellCharWithoutPrefix(sync_ref_index, column );
            if(display)
            {
                 // replace the display string
                 builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display)));
            }
            builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
        }
        else if(ss_col == SREF_DEST_COL || ss_col == SREF_PINS_COL)
        {
             if (ss_col == SREF_PINS_COL)
             {
                 checkCellStatus = True;
             }
             builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(EXPR_BUILDER));
             builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(EV_EXPR_CELL));  
    
             const Expr * ee = sref->GetCellExpr( sync_ref_index, column, &cellStatus );
             builder.FishExpr((Expr *) ee, app->GetDisplayMode());
             if(ee == NULL)
             {
                 spare_1 |= PS_IS_EMPTY;
             }
         }
         TR_DEBUG4 ( PSET_TOOL, BIT_19, 0, 
                    "SyncRefSheet::makeCell (%d, %d) cellStatus (0x%08X) checkCellStatus = %s", 
                    sync_ref_index, column, cellStatus, checkCellStatus?"True":"False");

        if(checkCellStatus)
        {
            // only foreground colors are changed
            if(cellStatus & EV_PS_CELL_NONHOMOGENEOUS)
            {
                 Pixel newColor = _gcm->get_color(MIXED_FG_COLOR);
                 builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }    
            // update the colors here...
            else if(cellStatus & EV_PS_CELL_USER_DEFINED)
            {
                Pixel newColor = _gcm->get_color(USER_DEF_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }
            else
            {
                Pixel newColor = _gcm->get_color(INHERIT_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }
    
            if(cellStatus & EV_PS_CELL_NONEDITABLE)
            {                       
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY | SH_NO_SELECTION));
                spare_1 |= PS_IS_READ_ONLY;

                Pixel newColor = _gcm->get_color(EDITABLE_BG_COLOR);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            }
    
            // change both back ground and foreground for the error condition
            if(cellStatus &  EV_PS_CELL_ERROR )
            {
                Pixel newColor = _gcm->get_color(GCM_CELL_ERROR);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
    
                newColor = _gcm->get_color(CELL_ERROR_FG_COLOR);
                builder.SetAttribute(ATTR_FG_COLOR,new PixelAData(newColor));
            }
        }
    }
    else
    {
        spare_1 |= PS_IS_EMPTY;
    }

    builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(eAlignType));

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}


const char * SyncRefSheet::getSyncRefPrefix(int ss_col)
{
    SharedMemory::lock shmLock;

    EV_SR_Col_DataFields col = getSyncRefColumn(ss_col);
    const char * prefix = EVO_SyncReference::GetPrefixTokenString (col);

    TR_DEBUG2 ( PSET_TOOL, BIT_10, 0, 
                "SyncRefSheet::getSyncRefPrefix col %d uses prefix %s", 
                ss_col, prefix?prefix:"not found");
    return prefix;
}


/**
 * Checks to see if the input string is one of the non-qualified (e.g. doesn't need the prefix)
 * strings. Returns True if it is, otherwise, it returns False.
 * 
 * @param ss_col
 * @param text
 * 
 * @return 
 */
Boolean SyncRefSheet::isStandardString(int ss_col, const char * text)
{
    if (text == NULL || *text == '\0'){return False;}

    PSET_CHOICE_STRING * choices = getSyncRefChoice(ss_col);
    if(choices != NULL && choices->num_strings > 0 && choices->strings != NULL)
    { 
        for(int ii = 0; ii < choices->num_strings; ii++)
        {
            if(choices->strings[ii] && strcmp(text, choices->strings[ii]) == 0 )
            {
                return True;
            }
        }
    }

    return False;
}
/// converts the entry string into a complete exprssion string acceptable for
/// the pin modes. Caller must delete any returned memory. Returns NULL if error
char * SyncRefSheet::convertSyncRefEntry(int ss_col, const char * text)
{
    if (text == NULL || *text == '\0'){return NULL;}
    const char *prefix = getSyncRefPrefix(ss_col);

    SharedMemory::lock shmLock;
    char *full_string = NULL;

    // if this is a standard entry, then prefix it with the appropriate
    // expression type
    if ( prefix != NULL && strncmp(prefix, text, strlen(prefix)) != 0 && isStandardString(ss_col, text)) 
    {
        // allocate a buffer for this string
        int string_length = strlen(EV_NS(text)) + strlen(prefix) + 25; 
        full_string = new char[string_length];
        sprintf(full_string, "%s:%s", prefix, EV_NS(text));
    }
    else  {
      // otherwise, this is a pin or the user is typing in an expression
      full_string = SHStrDup( text );
    }
    return full_string;
}

void SyncRefSheet::UpdateDisplay()
{
    zapCache();
    SetObject();
}

void SyncRefSheet::AbortDialogs()
{
    if(_pin_group_finder)
    {
        _pin_group_finder->Hide();
    }
}

void SyncRefSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

Boolean SyncRefSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent)
{
	UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if ( got == NULL && text && strlen(text) == 0 ) // object string is NULL, 
    {
        return True; // and the entered string == "", just return, dont tell the object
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

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    const char *label = NULL;
    if (doEvent) 
    {
        groupId = doEvent->GetGroupId();
        label = doEvent->GetLabel();
        if (label == LABEL_WITH_CONTENT) { label = NULL;}
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    // set up the context of the edit here
    EVO_SyncReference * sref = NULL;

    SyncRefViewData * view = getSyncRefViewData();
    if(view == NULL){return True;}

    // If pmRowCxt is NULL then, we're on the empty row
    SyncRefRowContext *pmViewCxt = (SyncRefRowContext*)getRowContext(0);
    if(pmViewCxt== NULL){return True;}

    // What are we operating on?
    SharedMemory::lock shmLock;
    sref = GetSyncRefObject(pmViewCxt);

    // set up the main row to be something useful if we are on the last row.
    int sync_ref_index = m_adapter->SSRowToObj(ss_row);
    EV_SR_Col_DataFields col = getSyncRefColumn(ss_col);

    if(sref)
    {
        if(ss_col == SREF_NAME_COL)
        {
            // are we adding or changing?
            if(text && *text != '\0')
            {
				Boolean isNewRow = (sync_ref_index >= sref->NumSyncRefRows());

                if(isNewRow)
                {
                    InsertRows(1, ss_row, True, groupId, label, True);
                }
  //              fprintf(stderr, "SyncRefSheet::storeCellText(%d, %d, %s) data = %s groupId = %d label = %s\n",
  //                      ss_row, ss_col, text, safe_got,groupId, label?label:"LABEL_WITH_CONTENT");
                TR_DEBUG6( PSET_TOOL, BIT_11, 0, 
                           "SyncRefSheet::storeCellText(%d, %d, %s) data = %s groupId = %d label = %s",
                           ss_row, ss_col, text, safe_got,groupId, label?label:"LABEL_WITH_CONTENT");

				if(!sref->SetCellChar (sync_ref_index, EV_SR_COL_NAME, text)) {
					EV_String msg;
					if (isNewRow){msg.sprintf("Failed to add \"%s\" to the sync reference.", text);}
					else{msg.sprintf("Failed to set \"%s\" in the sync reference row.", text);}
					UpdateStatus(msg.getSafeString());
				}    
            }
            // text is empty or NULL. 
            else if(sref->NumSyncRefRows() >= sync_ref_index)
            {
                TR_DEBUG6( PSET_TOOL, BIT_11, 0, 
                           "SyncRefSheet::storeCellText(%d, %d, %s) data = %s groupId = %d label = %s",
                           ss_row, ss_col, "empty string", safe_got,groupId, label?label:"LABEL_WITH_CONTENT");

				if(!sref->SetCellChar (sync_ref_index, EV_SR_COL_NAME, text)) {
					EV_String msg;
					msg.sprintf("Failed to clear \"%s\" from the sync reference.", safe_got);
					UpdateStatus(msg.getSafeString());
				}    
            }
        }
        // handle the modes:
        else if(ss_col == SREF_GLB_FLAG_COL)
        {
            bool setOn = (text && *text  && (strcasecmp(text, "on")== 0 || strcasecmp(text, "yes")== 0
                                                || strcasecmp(text, "true")== 0));

            if (!sref->SetCellBool(sync_ref_index, col, setOn))
            {
                EV_String msg;
                msg.sprintf("Failed to change the global flag to \"%s\"", (text && *text)?text:"off");
                UpdateStatus(msg.getSafeString());
            }
            else
            {
                m_adapter->ZapCell(ss_row, ss_col);
            }
        }
        else if(ss_col == SREF_PINS_COL || ss_col == SREF_DEST_COL || ss_col == SREF_GROUP_ID_COL)
        {
            if (!sref->SetCellChar(sync_ref_index, col, text))
            {
                EV_String msg;
                if (text && *text) msg.sprintf("Failed to change the field to \"%s\"", text);
                else msg.sprintf("Failed to clear the field");
                UpdateStatus(msg.getSafeString());
            }
            else
            {
                m_adapter->ZapCell(ss_row, ss_col);
            }

        }
        else if(ss_col == SREF_TYPE_COL)
        {
            // watch out for error tool, not doing so will bring you the grab
            // of death! This means ungrab the pointer and make sure the request
            // is granted before continuing on. Note that if this is being called
            // as a result of the PostBGMenu (i.e., completeEntry), then when 
            // we call the menu popup, the pointer will be re-grabbed on our 
            // behalf.
            XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);      
            XtUngrabKeyboard(GetWidget(), CurrentTime);
            XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
            XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
                                                    
            char * full_string = NULL;
            if(text && *text != '\0')
            {
                full_string = convertSyncRefEntry(ss_col, text);
            }
            else  { full_string = SHStrDup(text);}
            if (full_string) 
            {             
                TR_DEBUG6( PSET_TOOL, BIT_11, 0, 
                           "SyncRefSheet::storeCellText(%d, %d, %s) data = %s groupId = %d label = %s",
                           ss_row, ss_col, full_string, safe_got,groupId, label?label:"LABEL_WITH_CONTENT");

                if (!sref->SetCellChar(sync_ref_index, col, full_string))
                {
                  EV_String msg;
                  if(text && *text != '\0'){msg.sprintf("Failed to change the field to \"%s\"", text);}
                  else{msg.sprintf("Failed to reset the field.");}

                  UpdateStatus(msg.getSafeString());
                }
                else
                {
                    m_adapter->ZapRow(ss_row, SREF_NAME_COL, SREF_GLB_FLAG_COL);
                }

                if (full_string) delete [] full_string;
            }
        }
    }
    SetObject(True);
    UpdateDisplay();
    return True;
}

const char* SyncRefSheet::getCellObjectText(int ss_row, int ss_col, ev_ExprDisplayMode displayMode,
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



SyncRefEditor::SyncRefEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_SYNC_REF_EDITOR)
{
 //   SetTitle(1);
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

    _editorWid = XmCreateForm(parent,(String)"syncRefEditorForm",args, ac);
    XtManageChild(_editorWid);

    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "SyncRefTable", this);
        SetTitleString(SYNC_REF_TITLE);
    }

    if (!HasTitle() && _titleBarWid)
         XtUnmanageChild(_titleBarWid);

    ac = 0;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAPPLICATION_DEFINED); ac++;
    XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNtopOffset, HasTitle()?TITLE_BAR_HEIGHT:0 ); ac++;
    XtSetArg(args[ac], XmNbottomOffset,HasResize()?5:0); ac++;
    Widget scrolledWindow = XmCreateScrolledWindow(_editorWid,(String)"scrolledWindow",args, ac);
    XtManageChild(scrolledWindow);

    ac = 0;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 471); ac++;
    spreadsheet = XtCreateManagedWidget("spreadsheet", spreadsheetWidgetClass,
                                               scrolledWindow,args, ac);    
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 15); ac++;
    Widget vscrollBar = XmCreateScrollBar(scrolledWindow,(String)"vscrollBar",args, ac);
    XtManageChild(vscrollBar);

    ac = 0;
    XtSetArg(args[ac], XmNorientation, XmHORIZONTAL); ac++;
    XtSetArg(args[ac], XmNwidth, 649); ac++;
    XtSetArg(args[ac], XmNheight, 16); ac++;
    Widget  hscrollBar = XmCreateScrollBar(scrolledWindow,(String)"hscrollBar",args, ac);
    XtManageChild(hscrollBar);

    // associate the spreadsheet to the scrollwindow
    ac = 0;
    XtSetArg(args[ac], XmNworkWindow, spreadsheet); ac++;
    XtSetValues(scrolledWindow, args, ac);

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
    XtSetArg(args[ac], (String)spreadsheetNtextEntryWidget, formulaWidget); ac++;

    m_sheet = new SyncRefSheet(this, args, ac, spreadsheet, g_gcm, 3);
}




SyncRefEditor::~SyncRefEditor()
{
    if(m_sheet)
    {
        Widget wid = m_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_sheet;
        m_sheet = NULL;
    }
}
void SyncRefEditor::FlushContents(Boolean suppressRedraw)
{
    SyncRefSheet * sheet = (SyncRefSheet*)GetSheet();
    if(sheet == NULL){return;}

    sheet->FlushContents(suppressRedraw);
}

void SyncRefEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);
    SyncRefSheet * sheet = (SyncRefSheet*)GetSheet();
    if(sheet == NULL){return;}
    sheet->UpdateDisplay();
}

void SyncRefEditor::AbortDialogs()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }
}

void SyncRefEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == COPY_MENU_ID
            || value->_entry_id == CUT_MENU_ID
            || value->_entry_id == PASTE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }
}    

Boolean SyncRefEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    SyncRefSheet * sheet = (SyncRefSheet *)GetSheet();
    if(sheet)
    {
        return sheet->IsAllowed(entry_id);
    }
    return False;
}


void SyncRefEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_ToolbarManager * toolbarManager = (EW_ToolbarManager*)from_element->ToToolbarManager();
        if(toolbarManager== NULL) { return;}

        PSetupToolApp * appTool = (PSetupToolApp*)toolbarManager->GetApplication();
        if(appTool == NULL){return;}

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){return;}

        SyncRefSheet * sheet = (SyncRefSheet*)GetSheet();
        if(sheet == NULL){return;}

        SyncRefAdapter * adapter = (SyncRefAdapter*)sheet->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "SyncRefEditor::onToolbarSelect got event %d", entry_id);
           // fprintf(stderr, "SyncRefEditor::onToolbarSelect got event %d\n", entry_id);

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
void SyncRefEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_SELECT_ID 
       && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
        EW_MenubarManager * menuManager = (EW_MenubarManager*)from_element->ToMenubarManager();
        if(menuManager== NULL) { return;}

        PSetupToolApp * appTool = (PSetupToolApp*)menuManager->GetApplication();
        if(appTool == NULL){return;}

        EW_MotifLayout * molo = (EW_MotifLayout*)appTool->GetLayoutManager();
        if(molo == NULL){return;}

        SyncRefSheet * sheet = (SyncRefSheet*)GetSheet();
        if(sheet == NULL){return;}

        SyncRefAdapter * adapter = (SyncRefAdapter *)sheet->GetSheetAdapter();

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( SPEC_TOOL, BIT_10, 0, "SyncRefEditor::onMenuSelect got event %d", entry_id);
           // fprintf(stderr, "SyncRefEditor::onMenuSelect got event %d\n", entry_id);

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

EW_Editor * syncRefBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget)toolkit_data;
    // allows the SyncRefEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if (parent && context && context->m_editor_type == EW_SYNC_REF_EDITOR && molo && gcm)
    {         
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {return NULL;}

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){return NULL;}

        SyncRefEditor * ed = new SyncRefEditor(molo,parent, context, gcm); 
        SyncRefSheet * sheet = (SyncRefSheet*)ed->GetSheet();
        sheet->SetUndoList(appTool->GetUndoList());
        sheet->UpdateDisplay();
        sheet->FlushContents();

        menuManager->addListener(new EW_Observer(EW_Event::EW_MENU_SELECT_ID, (EW_Element*)ed));

        EW_ToolbarManager * toolbarManager =appTool->GetToolbarManager();
        if(toolbarManager)
        {
            toolbarManager->addListener(new EW_Observer(EW_Event::EW_TOOLBAR_SELECT_ID, (EW_Element*)ed));
        }

        return ed;    
    }
   
    return NULL;
}


/**********************************************************
* *
* *
* *               P I N   M O D E S  V I E W   D A T A
* *
* *
**********************************************************/
SyncRefViewData::SyncRefViewData(PSetupToolApp *app)
: EditorViewData(app), m_current_context(NULL)
{
    m_num_sheet_rows = 1;
    m_num_sheet_cols = SREF_NUM_COL;
}

SyncRefViewData::~SyncRefViewData()
{
}

void  SyncRefViewData::clearView()
{
    m_num_sheet_rows = 1;
    m_num_sheet_cols = SREF_NUM_COL;
}

/// helper function to get the pattern setup name from the tree
const char * SyncRefViewData::GetContextName()
{
    if(m_current_context) {
        return(m_current_context->m_name);
    }
    return NULL;
}


EW_Context * SyncRefViewData::MakeEditorContext() 
{
    return new SyncRefRowContext(GetContextName(), this);
}



// this is the application's browser data source. So we update the
// data and then tell the browser
void SyncRefViewData::ContextChanged(const EW_Context * cxt)
{
    SharedMemory::lock shmLock;

    /// \todo probably could check that this isn't equal
    if(m_current_context) {
        delete m_current_context;
        m_current_context = NULL;
    }
    if(cxt) m_current_context = new SyncRefRowContext(cxt->m_name, this);

}

void SyncRefViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_SYNC_REF_EDITOR){return;}
    SyncRefEditor * syncRefEd = (SyncRefEditor*)ed;

    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_num_sheet_rows = 1;
    m_num_sheet_cols = 3;

    if(syncRefEd)
    {
        Widget vsb = syncRefEd->GetVSB();
        if(vsb)
        {
            XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
            if(m_vsb) ++m_vsb;
        }
        Widget hsb = syncRefEd->GetHSB();
        if(hsb)
        {
            XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
        }

        EditorSheet * sheet = syncRefEd->GetSheet();
        if(sheet)
        {
            sheet->EntryCell(m_current_entry_row, m_current_entry_col);
        }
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
    }
}

void SyncRefViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_SYNC_REF_EDITOR){return;}
    SyncRefEditor * syncRefEd = (SyncRefEditor*)ed;


    SyncRefSheet * sheet = (SyncRefSheet*)syncRefEd->GetSheet();
    if(sheet == NULL){return;}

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


    if(!NeedsApply() && m_col_widths  && m_num_sheet_cols == sheet->NCols() && m_num_sheet_cols > 0 )
    {
        if (m_col_widths != NULL)
        {
            sheet->SetColMinWidths(m_col_widths, True, 0, m_num_sheet_cols-1, False, True);
        }
    }
    else
    {
        sheet->SetBestGuessColWidths();
        SetNeedsApply(False);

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
}


/**********************************************************
* *
* *
* *              P I N   M O D E S   R O W   C O N T E X T
* *
* *
**********************************************************/
// this designates the row context for the pin modes sheet  and provides the mapping of
// sheet rows to pin mode rows so when we toggle the tree we know.
SyncRefRowContext::SyncRefRowContext(const char * name, SyncRefViewData * sharedSyncRefView)
: EW_Context(name, EV_SYNC_REFERENCE, EW_SYNC_REF_EDITOR), _sharedSyncRefView(sharedSyncRefView)
{
}

SyncRefRowContext::~SyncRefRowContext()
{
}

