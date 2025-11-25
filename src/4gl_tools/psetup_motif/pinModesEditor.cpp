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


#ifndef _tool_frames_hxx_
#endif

#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);

const char *PIN_MODES_TITLE = "PinModes";

// pattern list's column number defines -- order is important!
const char PMODE_ROW_NUMBER_COL = 0;
const char PMODE_PINS_COL = PMODE_ROW_NUMBER_COL+1;

const char PMODE_FIRST_MODE_COL = PMODE_PINS_COL+1;
const char PMODE_DRIVE_COL = PMODE_FIRST_MODE_COL;
const char PMODE_CMP_COL = PMODE_DRIVE_COL+1;
const char PMODE_TERM_COL = PMODE_CMP_COL+1;
const char PMODE_MUX_COL = PMODE_TERM_COL+1;
const char PMODE_DIFF_COL = PMODE_MUX_COL+1;
const char PMODE_CLOCK_COL = PMODE_DIFF_COL+1;

const char PMODE_SRCSYNC_COL = PMODE_CLOCK_COL+1;     // 146075 MEM 12-06-2012 for Tornado work
// sbadalya 152478 04-03-2014
const char PMODE_INSTR_COL = PMODE_SRCSYNC_COL+1;
const char PMODE_LAST_MODE_COL = PMODE_INSTR_COL;
const char PMODE_NUM_COL = 10; // if this value changes, update the array we send SetColMinWidths 

const int PMODE_DEFAULT_FREEZE_COL = 2;

static PSET_CHOICE_STRING * gPIN_MUX_STR = NULL;
static PSET_CHOICE_STRING * gPIN_DIFF_STR = NULL;
static PSET_CHOICE_STRING * gPIN_DRIVE_STR = NULL;
static PSET_CHOICE_STRING * gPIN_COMPARE_STR = NULL;
static PSET_CHOICE_STRING * gPIN_TERMINATION_STR = NULL;
static PSET_CHOICE_STRING * gPIN_CLK_SOURCE_STR = NULL;

// node is just the cachetable row
// cachetable is akin to a fully expanded spreadsheet

PinModesAdapter::PinModesAdapter()
{
} 

PinModesAdapter::~PinModesAdapter()
{   
}             

/**********************************************************
* *
* *
* *       P I N   M O D E S    S H E E T  I N T E R F A C E
* *
* *
**********************************************************/

PinModesSheet::PinModesSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm *gcm, 
                     int numRows)
:EditorSheet(ed, args, ac, sheet, gcm,  NULL, numRows, PMODE_NUM_COL), m_adapter(NULL), instrModesDlg(NULL) // sbadalya 152478 04-03-2014
{
    // synchronize to the menu settings
    m_adapter = new  PinModesAdapter();

    // to get past the internals of the spreadsheet otherwise you'll never change the 
    // column widths
    int minWidths[PMODE_NUM_COL] = 
            {30,  // #
            45,   // Pins
            45,   // Mux 
            45,   // Differential
            45,   // Drive
            45,   // Compare
            45,   // Termination
            45,   // Clock
            45,   // SrcSync  146075 MEM 12-06-2012 for Tornado
            45};  // Instr // sbadalya 152478 04-03-2014
    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    // this sheet allows multiple row pastes
    EnableMultiRowPaste( True );

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

    m_popup_menu = create_popup_menu();

    SetScrollRow(2); // so that the column drag cursors show up properly
    SetScrollCol(PMODE_DEFAULT_FREEZE_COL); // default freeze column

    // guarantee that the global pin mode choice strings are created:
    for(int col = PMODE_FIRST_MODE_COL; col <= PMODE_LAST_MODE_COL; col++)
    {
        getPinModeChoice(-1, col);
    }
}

PinModesSheet::~PinModesSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;

    // sbadalya 152478 04-03-2014
    delete instrModesDlg;
}

void PinModesSheet::SetBestGuessColWidths()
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
        if (GetCellLocation(rr, PMODE_PINS_COL, left, top, right, bottom))
        {
            first_visible_row = rr;
            break;
        }
    }

    ev_ExprDisplayMode mode = app->GetDisplayMode();

    TR_DEBUG1 ( PSET_TOOL, BIT_15, 0, "PinModesSheet::SetBestGuessColWidths starting row(%d)", first_visible_row);
  //  fprintf( stderr, "PinModesSheet::SetBestGuessColWidths starting row(%d)\n",   first_visible_row);

    minWidths[PMODE_ROW_NUMBER_COL] = PSET_DEFAULT_MIN_COL_WIDTH;
    for(int cc = PMODE_ROW_NUMBER_COL; cc < num_cols; cc++  )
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
                if(rr == 1 && (cc == PMODE_FIRST_MODE_COL) ) // spanning cols (headers)
                {
                    textWidth = rowWidth;
                }
                else
                {
                    textWidth = maxWidth(rowWidth,textWidth);
                }
    
                TR_DEBUG3( PSET_TOOL, BIT_16, 0, "PinModesSheet::SetBestGuessColWidths (%d, %d) = %d",  rr, cc, textWidth);   
               // fprintf(stderr, "(%d, %d) = %d\n", rr, cc, textWidth);
            }
        }
        if(cc == PMODE_PINS_COL || cc == PMODE_INSTR_COL) // sbadalya 152478 04-03-2014
        {
            textWidth += (LEVEL_QUANTA + 2);
            textWidth =  textWidth > PSET_MAX_PIN_COL_WIDTH ? PSET_MAX_PIN_COL_WIDTH : textWidth;
        }
        minWidths[cc] = textWidth;
    }
    SetColMinWidths((const int*)minWidths, True, 0,INT_MAX, False,True);
}

void PinModesSheet::MoveCursorDown()
{
    int ss_row = -1, ss_col = -1;

    // ss_row, ss_col will remain -1 if no entry cell is set
    EntryCell(ss_row, ss_col);
    if(ss_row >= 1)
    {
        int toRow = ss_row, toCol = -1, obscuringRow = -1, obscuringCol = -1;

        FetchCellOverlap(ss_row, PMODE_PINS_COL, toRow, toCol, obscuringRow, obscuringCol);
        ss_row = toRow +1;
        ChangeEntryCell( toRow +1, PMODE_PINS_COL);
        SelectCells(toRow+1, PMODE_PINS_COL, toRow+1, PMODE_PINS_COL);
    }
}

void PinModesSheet::SearchPins(boolean bGoToFirst, boolean bWrapOk, boolean bGoDown, EV_Pgid pgid)
{
    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PinModesRowContext *pinRootCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pinRootCxt);

    if (psetup == NULL) {
        return;      //don't report, this would be a programming error  
    }

    SharedMemory::lock shmLock;
    EVM_PinModes * pm_pointer = psetup->GetPinModesControl();
    if (pm_pointer == NULL) {
        return;      //don't report, this would be a programming error  
    }

    const EVM_PinModesRow * pmRow = NULL;
    int main_row = 0;

    // We're only looking for the first occurance of the pgid.
    if (bGoToFirst) {
        
        // get row which contains at least one pin of Pgid passed 
        // in and return that row position (start the find from
        // 'row_index')             
        pmRow = pm_pointer->FindRow (pgid, main_row, TRUE);  
    }
    else {
        int ignore_col = 0;
        int inc = bGoDown ? +1 : -1;
        int ss_row = 0;

        // in the invokation, I verify that the sheet has had an entrycell set. If I'm wrong, then 
        // we'll go to row = 0, col = 0. so EVS
        EntryCell(ss_row, ignore_col);

        // figure out where do we go from here?
        ss_row+= inc; // increment past were we are now
        if (bWrapOk && (ss_row >= NRows()-1)) {
            ss_row = 0;
            UpdateStatus("Search wrapped around to the top.");
        }
        else if (bWrapOk && (ss_row < 0)) {
            ss_row = NRows()-1;
            UpdateStatus("Search wrapped around to the bottom.");
        }

        // set up the context of the edit here, if NULL, then we're on the empty row
        PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(ss_row);
        if(pinRowCxt != NULL)
        {
            main_row = pinRowCxt->GetMainRow();
        }
        
        // get row which contains at least one pin of Pgid passed 
        // in and return that row position (start the find from
        // 'main_row')
        pmRow = pm_pointer->FindRow (pgid, main_row, bGoDown); 

        if ((pmRow == NULL) && (bWrapOk)) 
        {
            // if we didn't find it, wrap and try again
            // figure out where do we go from here?
            if (inc == 1) {
                main_row = 0;
                UpdateStatus("Search wrapped around to the top.");
            }
            else  {
                main_row = psetup->GetNumPinModesRows()-1;
                UpdateStatus("Search wrapped around to the bottom.");
            }
            pmRow = pm_pointer->FindRow (pgid, main_row, bGoDown); 
        }
    }
    // if we found something, then highlight it for the user
    if (pmRow != NULL) 
    {
        int ss_row = 0;

        Unselect();
        // main_row will be pointing at a main row where it was found
        for(ss_row = 0; ss_row < NRows()-1; ss_row++)
        {
            PinModesRowContext *tmpCxt = (PinModesRowContext*)getRowContext(ss_row);
            if(tmpCxt != NULL && main_row == tmpCxt->GetMainRow())
            {
                break;
            }
        }

        SelectCells(ss_row, PMODE_PINS_COL, ss_row, PMODE_PINS_COL);
        ChangeEntryCell(ss_row, PMODE_PINS_COL);
        ScrollVertically(ss_row, False);
        UpdateStatus("Found pin or pin group.");
    }
    else {
        Unselect();
        AlertStatus("Pin or pin group not found.");
    }
}

void PinModesSheet::getCellToggleOffset(int ss_row, int ss_col, int& fromOffset, int& toOffset)
{
  int level = getRowNodeLevel(ss_row);
  level = level<0?0:level;

  fromOffset = (LEVEL_QUANTA * level) + 1;
  toOffset = LEVEL_QUANTA - 2;
}

/// Get the applications browser view data
PinModesViewData * PinModesSheet::getPinModesViewData()
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){return (PinModesViewData * )app->GetViewData(EW_PIN_MODES_EDITOR, NULL);}
    return NULL;
}

void PinModesSheet::DrawCell(int ss_row, int ss_col)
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

    // sbadalya 152478 04-03-2014
    if (ss_col == PMODE_INSTR_COL)
    {
        int spare1 = PS_IS_EMPTY;
        if(cell)
        {
            spare1 = cell->GetSpare1();
        }

        if (!(spare1 & PS_IS_EMPTY))
        {
            Pixmap instrPixmap = ed->GetPixmap(INSTR_PMODES_ICON);
            if (getIconDimensions(instrPixmap, (unsigned int *)&width, (unsigned int *)&height))
            {
                width = height = 16;
            }

            // we'll have to draw the icon here
            if (instrPixmap != None)
            {
                XCopyArea( display, instrPixmap, window,  gc, 0, 0, width, height, left, top);  // do icon
            }
        }

        return;
    }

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

    if(node_type == TF_TREE_FOLDER)
    {

        XDrawRectangle( display, window, gc,  
                        from_x, from_y, to_x - from_x, to_y - from_y);

        if(folder_state == TF_TREE_FOLDER_OPENED)
        {
            XDrawString(display, window, gc, 
                        left + 5 + (LEVEL_QUANTA * level), 
                        v_center_pt+3, "-", strlen("-"));      

        }
        else if(folder_state == TF_TREE_FOLDER_CLOSED)
        {
            XDrawString(display, window, gc, 
                        left + 5 + (LEVEL_QUANTA * level),
                        v_center_pt+3, "+", strlen("+"));          
        }
    }
    // ignore the otheres... we'll come here if the pin is inside a group. We had to
    // make the cell mixed in order to indent the text.
}

int PinModesSheet::getMaxMainRows()
{
    // set up the context of the edit here
    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return -1;}

    // find out what object from our root... incase we don't have any rows yet
    PinModesRowContext *pinRootCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pinRootCxt);

    if (psetup == NULL) {
        return -1;      //don't report, this would be a programming error  
    }

    SharedMemory::lock shmLock;

    // What are we operating on?
    return psetup->GetNumPinModesRows(); // if we're on an empty row, then we'll append
}


int PinModesSheet::getMainRow(int ss_row)
{
    PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(ss_row);
    if(pinRowCxt)
    {
        return pinRowCxt->GetMainRow();
    }
    return -1;
}

void PinModesSheet::setMainRow(int main_row)
{
    for(int ss_row = 0; ss_row < NRows()-1; ss_row++)
    {
        PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(ss_row);
        if(pinRowCxt && pinRowCxt->GetMainRow() == main_row)
        {
            ChangeEntryCell(ss_row, PMODE_PINS_COL);
            break;
        }
    }
}

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so 
 *              that we can do the appropriate thing for a the pins editor. 
 *              That is, do we need to simply expand the tree or do we need to 
 *              change editors?
 */
Boolean PinModesSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) {

                    // sbadalya 152478 04-03-2014
                    if (ss_col == PMODE_INSTR_COL)
                    {
                        if (is_double_click(ss_row, ss_col, event->xbutton.time))
                        {
                            InvokeInstrModesDlg(ss_row, ss_col);
                        }

                        return TRUE;
                    }

                    int main_row = getMainRow(ss_row);

                    int didit = toggle_folder_state ( ss_row, ss_col, event );
                    switch(didit)
                    {
                        case WAS_TOGGLED:
                                Unselect(); // clear any selection
                                // we have to dump the cache and redraw
                                UpdateDisplay(); // we want to see the new structure
                                FlushContents(); // we need new data in the cache
                                setMainRow(main_row);                       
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
Boolean PinModesSheet::CanAutoAddRow(int row, int )
{
    return (row <= NRows()-1);
}


// returns the number of rows in the object. returns 0 if no
// object found. 
int PinModesSheet::GetNumOfObjectRows()
{
    PinModesViewData * viewData = getPinModesViewData();
    if(viewData){ return viewData->GetNumVisible();}
    return(0);
}
int PinModesSheet::GetNumMainRows()
{
    PinModesViewData * viewData = getPinModesViewData();
    if(viewData){ return viewData->GetNumRootRows();}
    return(0);
}
/// Adds 3 to the number of visible rows in the sheet
/// these additional rows are for the heading (2) and for the extra/auto add row
int PinModesSheet::GetNumOfDisplayRows()
{
    return(GetNumOfObjectRows()+2);
}


// returns the number of columns in the object. returns 0 if no object found;
int PinModesSheet::GetNumOfObjectCols()
{
    return(PMODE_NUM_COL);
}

int PinModesSheet::GetNumOfDisplayCols()
{
    return(GetNumOfObjectCols());
}

// how many categories do we have?
Boolean PinModesSheet::calculate_internals()
{
    return True;
}


void PinModesSheet::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style)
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

            if(!(cell_style->flagsToSet & SH_READ_ONLY))
            {
                PSET_CHOICE_STRING * choices = getPinModeChoice(ss_row, ss_col);
                if(choices && choices->num_strings > 0 && choices->strings)
                {
                    style->changeChoiceList((const char**)choices->strings, 
                                            choices->num_strings, 
                                            False);
                }
            } // !SH_READ_ONLY
        } // cell_style
    } // cell
}

void PinModesSheet::Unhide()
{
    SetRowHeight(ROWS_DEFAULT_HEIGHT, True, 0, INT_MAX, True, True);
    SetBestGuessColWidths();
    RedrawAll();
}

/**
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmTITLE  ); // 0 Row Operations
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 6  Outline Cut
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 7 Outline Copy
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 8 Outline Paste
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 10 Insert
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 11 Append
*     menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 12 Delete
*/
void PinModesSheet::do_number_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PinModesSheet *page = ( PinModesSheet *)evm_get_info_pointer ( w );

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

         case 6: // Outline Cut             
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_outline_cut_cb(NULL, NULL, NULL);
              break;
          case 7: // Outline Copy              
              XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
               edit_outline_copy_cb(NULL, NULL, NULL);
               break;
          case 8: // Outline Paste              
              XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
               edit_outline_paste_cb(NULL, NULL, NULL);
               break;
         case 10: // Insert a row
             page->InsertPinModesRows();
             break;
         case 11: // Append a row
             page->AppendPinModesRows();
              break;
         case 12: // Delete a row
             page->DeletePinModesRows();
              break;
    }
    page->Unselect();
}

/**
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmTITLE  ); // 0 Name Operations
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 3 Examine...
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 7 Paste
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 9  Outline Cut
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 10 Outline Copy
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 11 Outline Paste
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 13 Insert
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 14 Append
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 15 Delete
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 17 Locate...
*     menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 18 Freeze
*/
void PinModesSheet::do_name_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PinModesSheet *page = ( PinModesSheet *)evm_get_info_pointer ( w );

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
         case 2: // Find...
             page->invokePinFinder();
             break;

          case 3: // Examine...
             {
                 int mouserRow = -1;
                 int mouserCol = -1;
                 page->GetBGMouseCoords(mouserRow, mouserCol);
                 ss_row = mouserRow >= 0 ? mouserRow : ss_row;
                 ss_col = mouserCol >= 0 ? mouserCol : ss_col;
             page->spawnPackageTool(ss_row, ss_col);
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


         case 9: // Outline Cut             
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
              edit_outline_cut_cb(NULL, NULL, NULL);
              break;
          case 10: // Outline Copy              
              XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
               edit_outline_copy_cb(NULL, NULL, NULL);
               break;
          case 11: // Outline Paste              
              XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
               edit_outline_paste_cb(NULL, NULL, NULL);
               break;

         case 13: // Insert a row
             page->InsertPinModesRows();
             break;
         case 14: // Append a row
             page->AppendPinModesRows();
              break;
         case 15: // Delete a row
             page->DeletePinModesRows();
              break;
         case 17: // Locate...
             {
                 int mouserRow = -1;
                 int mouserCol = -1;
                 page->GetBGMouseCoords(mouserRow, mouserCol);
                 ss_row = mouserRow >= 0 ? mouserRow : ss_row;
                 ss_col = mouserCol >= 0 ? mouserCol : ss_col;
                 const char * seed = page->getCellObjectText(ss_row, ss_col, ev_ShowValue, False);
                 page->invokePinSearch(seed);
             }
             break;
         case 18: // Freeze
               page->Freeze();
               break;

    }

}


/**
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmTITLE  ); // 0 SrcSync
*     Operation
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 2 Find...
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 3 Examine...
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 5 Cut
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 6 Copy
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 7 Paste
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 9 Freeze
*/
void PinModesSheet::do_srcsync_menu( Widget w, XtPointer client_data, XtPointer ) // 146075 12-06-2012 MEM for Tornado
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PinModesSheet *page = ( PinModesSheet *)evm_get_info_pointer ( w );

     int ss_row = 0, ss_col = 0;
     if(!page->EntryCell(ss_row, ss_col))
     {
         page->UpdateStatus("No cell is selected.");
         return;
     }
     SharedMemory::lock shmLock;
     TR_DEBUG1 ( PSET_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
     switch ( item_no )
     {
         case 2: // Find...
             page->invokePinFinder();
             break;

          case 3: // Examine...
             {
                 int mouserRow = -1;
                 int mouserCol = -1;
                 page->GetBGMouseCoords(mouserRow, mouserCol);
                 ss_row = mouserRow >= 0 ? mouserRow : ss_row;
                 ss_col = mouserCol >= 0 ? mouserCol : ss_col;
             page->spawnPackageTool(ss_row, ss_col);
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
         case 9: // Freeze
               page->Freeze();
               break;
    }

}

void PinModesSheet::reverseDeleteSelected()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if (! SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        if(!EntryCell(fromRow, fromCol))
    {
        UpdateStatus("No rows are selected");
        return;
    }
        toRow = fromRow;
        toCol = fromCol;
    }
    
    // make inclusive
    toRow++;
    toCol++;

    if((fromCol <= PMODE_ROW_NUMBER_COL && toCol > PMODE_ROW_NUMBER_COL) || fromCol == PMODE_PINS_COL)
    {
        clearDeepSelection(fromRow, toRow-1, "Cut" );
    }
    else 
    {
    int groupId = undoList->GetUndoGroupID();

        for(int rr = fromRow; rr < toRow; rr++)
        {
            for (int cc = fromCol; cc < toCol; cc++)
        {
                SetCellText(rr, cc, "", groupId, "Cut" ,True);
            }
        }
    }
    RedrawAll();
}

// pinmodes rows get squished so reverse the delete, we only
// use this for row cut NOT for cell cuts
Boolean PinModesSheet::DoCustomCut()
{
    int row = 0, col = 0, tr=0, tc=0;
    if(!SelectedCells(row, col, tr, tc))
    {
        if(!EntryCell(row, col))
        {
            return False; // we'll not do anything w/ this
        }
        tr = row;
        tc = col;
    }

    // reverseDeleteSelected will recalculate the selected.
    if ( col <= PMODE_PINS_COL && tc >= PMODE_PINS_COL)  
    {
        // because the section table squeezes, we can't use the standard cut, so
        edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb
        reverseDeleteSelected(); // deletes in reverse
        return True; // don't let it do the standard cut!!
    }
    return False; // don't let it do the standard cut!!
}

const char * PinModesSheet::getCellExprName( int ss_row, int ss_col )
{
    if( m_adapter == NULL) { return NULL; }

    PinModesViewData * view = getPinModesViewData();
    if(view == NULL) { return NULL; }

    // find out what object from our root... incase we don't have any rows yet
    PinModesRowContext *pinRootCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pinRootCxt);
    if(psetup == NULL) { return NULL; }

    // set up the context of the edit here, if NULL, then we're on the empty row
    PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(ss_row);
    if(pinRowCxt == NULL) {return NULL; }

    evPM_pin_modes_col field = getPinModeColumn(ss_col);
    if(field == EV_PM_LAST){return NULL;}

    SharedMemory::lock shmLock;

    int main_row = pinRowCxt->GetMainRow();
    int sub_row = pinRowCxt->GetSubRow();

    return psetup->GetPinModesRowCell( main_row, sub_row, field, ev_ShowExprName);
}

void PinModesSheet::spawnPackageTool(int ss_row, int ss_col)
{
    const char *expr_name = getCellExprName( ss_row, ss_col );

    if(expr_name)
    {
        EV_Comm *comm = get_ev_comm (EV_LOADBOARD);
        if ( comm != NULL )
        {
            comm->set_opt_uif1(expr_name);
            comm->examine_object();
            psetToolApp->SetWatchCursor(True);
        }
    }
    else
    {
        EV_String evs;
        evs.sprintf("No expression name was found.");
        UpdateStatus(evs.getSafeString());
    }
}

extern void ManageDialogCenteredOnPointer(Widget dialogChild);
/**
 * Creates and displays the Locate Pin dialog (do not confuse
 * this with its sub Pin Finder dialog.... sheesh
 * 
 * @param seed   String to start searching for.
 */
void PinModesSheet::invokePinSearch(const char * seed)
{
    Widget searchPinsBox = psetToolApp->GetPinSearchDlog(seed);
    if (searchPinsBox) ManageDialogCenteredOnPointer(searchPinsBox);
}


/**
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 6 Freeze
*/
void PinModesSheet::do_pinModes_menu( Widget w, XtPointer client_data, XtPointer )
{
    intptr_t item_no = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    PinModesSheet *page = ( PinModesSheet *)evm_get_info_pointer ( w );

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
         case 6: // Freeze
             page->Freeze();
             break;
    }

}

void PinModesSheet::InsertPinModesRows()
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
        InsertRows(toRow - fromRow, fromRow, False, -1, NULL,True);
        ProcessInsertRows(toRow-fromRow, fromRow);
    }
    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
    Unselect();
}
void PinModesSheet::AppendPinModesRows()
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

    int nRowsToProcess = toRow - fromRow;
    if(nRowsToProcess > 0)
    {
        InsertRows(nRowsToProcess, NRows()-1, False, -1, NULL,True);
        insertRows(fromRow, fromRow+nRowsToProcess, True);
        UpdateDisplay();
        FlushContents();
    }
    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
    Unselect();
}

// can not include toRow
void PinModesSheet::insertRows(int fromRow, int toRow, Boolean atEnd)
{
    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PinModesRowContext *pinRootCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pinRootCxt);

    // set up the context of the edit here, if NULL, then we're on the empty row
    PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(fromRow);
    if(pinRowCxt == NULL){return;}

    // only do this on main rows
    if(pinRowCxt->GetSubRow() == -1)
    {
        int fromMainRow = -1, toMainRow = -1;

        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            SharedMemory::lock shmLock;
            toMainRow++;
            int atRow = fromMainRow;
            if(atEnd) atRow++;
            for(int row = fromMainRow; row < toMainRow; row++)
            {
                TR_DEBUG4( PSET_TOOL, BIT_11, 0, "PinModesSheet::insertRows(%d, %d, %d) main_row = (%d)", 
                           fromRow, toRow, atEnd, atRow);   
                psetup->InsertPinModesRow(atRow);
            }
        }
    }
    view->ReBuildViewData(psetup);
}

// can not include toRow
void PinModesSheet::deleteRows(int fromRow, int toRow)
{
    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PinModesRowContext *pinRootCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pinRootCxt);

    // set up the context of the edit here, if NULL, then we're on the empty row
    PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(fromRow);
    if(pinRowCxt == NULL){return;}

    psetToolApp->SetWatchCursor(True);

    // only do this on main rows
    if(pinRowCxt->GetSubRow() == -1)
    {
        SharedMemory::lock shmLock;

        int fromMainRow = -1, toMainRow = -1;
        if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
        {
            // make sure that we get a least 1 main row
            toMainRow++;

            // we don't need to do this in reverse b/c we keep deleteing
            // the same row over and over since there is no relevant ss row data
            for(int row = fromMainRow; row < toMainRow; row++)
            {
                TR_DEBUG3( PSET_TOOL, BIT_11, 0, "PinModesSheet::deleteRows(%d, %d) main_row = (%d)", fromRow, toRow, fromMainRow);   
                psetup->DeletePinModesRow(fromMainRow);
            }
        }
    }

    view->ReBuildViewData(psetup);
    psetToolApp->SetWatchCursor(False);
}

void PinModesSheet::DeletePinModesRows()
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
        DeleteRows(toRow - fromRow, fromRow, False,-1, NULL, True);
        ProcessDeleteRows(toRow - fromRow, fromRow);
    }
    UndoList * ulist = getUndoList();
    if (ulist) ulist->Clear();
}

int PinModesSheet::columnToPModeMenu(int ss_col)
{
    if(HasSelection() == SH_ROW_SELECTION)
    {
        return PMODE_NUM_MENU;
    }

    if(ss_col == PMODE_ROW_NUMBER_COL){return PMODE_NUM_MENU;}
    if(ss_col == PMODE_PINS_COL) {return PMODE_NAME_MENU;}
	if(ss_col == PMODE_SRCSYNC_COL) {return PMODE_SRCSYNC_MENU;}  // 146075 MEM Tornado support
    if(ss_col <= PMODE_LAST_MODE_COL && ss_col > -1){return PMODE_MODES_MENU;}
    return MULTIMENU_DEFAULT;
}


void PinModesSheet::EntryCellChange(int row, int col)
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    // look for pin finder, if they switch cells, re-map it.
    if (col == PMODE_PINS_COL && app->IsPinFinderEnabled())
    {
        invokePinFinder();
    }
    // sbadalya 152478 04-03-2014
    else if (col == PMODE_INSTR_COL && instrModesDlg && instrModesDlg->IsManaged())
    {
        InvokeInstrModesDlg(row, col);
    }

    PinModesEditor * ed = (PinModesEditor*)GetEditor();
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

    value._entry_id = (EW_ENTRY_ID)OUTLINE_COPY_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_COPY_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_CUT_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_CUT_MENU_ID, value._sensistive, True);

    value._entry_id = (EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID;
    value._sensistive = False;
    ed->SetEditorMenus(&value);
    menubarManager->SetEntry(EW_EDIT_BAR, (EW_ENTRY_ID)OUTLINE_PASTE_MENU_ID, value._sensistive, True);
}

Boolean PinModesSheet::IsAllowed(EW_ENTRY_ID entry_id)
{
    int ss_row = 0, ss_col = 0;     
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;     

    int selection_type = HasSelection();
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "PinModesSheet::IsAllowed(%d) selection mode = %d", entry_id, selection_type);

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
    TR_DEBUG3 ( PSET_TOOL, BIT_17, 0, "PinModesSheet::IsAllowed(%d) entryRow = (%d, %d)", entry_id, ss_row, ss_col);

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    TR_DEBUG2 ( PSET_TOOL, BIT_17, 0, "PinModesSheet::IsAllowed(%d) spare1 = %08X", entry_id, spare1);

    
    if(!(spare1 & PS_IS_EMPTY) && entry_id == COPY_MENU_ID)
    {
        return True;
    }

    if (entry_id == CUT_MENU_ID || entry_id == OUTLINE_CUT_MENU_ID  || entry_id == OUTLINE_COPY_MENU_ID)
    {
        // this column is a little special 
        if(ss_col == PMODE_PINS_COL || selection_type == SH_ROW_SELECTION)       
        {
            if(!(spare1 & PS_IS_EMPTY) && (spare1 & PS_IS_MAIN_ROW))
            {
                return True;
            }
        }
        else if(ss_col != PMODE_PINS_COL && entry_id == CUT_MENU_ID && !(spare1 & PS_IS_EMPTY))
        {
            return True;
        }
    }

    if (entry_id == OUTLINE_PASTE_MENU_ID)
    {
        // this column is a little special 
        if(ss_col == PMODE_PINS_COL || selection_type == SH_ROW_SELECTION)       
        {
            if((spare1 & PS_IS_EMPTY) || (spare1 & PS_IS_MAIN_ROW))
            {
                return True;
            }
        }
    }    

    if (entry_id == PASTE_MENU_ID)
    {
        if((spare1 & PS_IS_EMPTY) || !(spare1 & PS_IS_READ_ONLY))
        {
            return True;
        }
    }
    return False;
}

// sbadalya 152478 04-03-2014
void PinModesSheet::AbortDialogs()
{
    if (instrModesDlg)
    {
        instrModesDlg->Hide();
    }
}

// sbadalya 152478 04-03-2014
void PinModesSheet::DisableDialogs(Boolean enable)
{
    if (instrModesDlg)
    {
        instrModesDlg->Disable(enable);
    }
}

/**
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmTITLE  ); // 0 Row Operations
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 6  Outline Cut
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 7 Outline Copy
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 8 Outline Paste
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 10 Insert
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 11 Append
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 12 Delete
*/
void PinModesSheet::setupNumMenu(int , int )
{
    // although the behavior is the same as pin modes, the code
    // is different b/c we have empty row headings.
    int menu = PMODE_NUM_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,2); // Cut
    m_popup_menu->disable_menu_entry(menu,3); // Copy
    m_popup_menu->disable_menu_entry(menu,4); // Paste
                                               //
    m_popup_menu->disable_menu_entry(menu,5); // sep
                                               //
    m_popup_menu->disable_menu_entry(menu,6); // Outline Cut
    m_popup_menu->disable_menu_entry(menu,7); // Outline Copy
    m_popup_menu->disable_menu_entry(menu,8); // Outline Paste
                                               //
    m_popup_menu->disable_menu_entry(menu,9); // sep
                                              //
    m_popup_menu->disable_menu_entry(menu,10); // Insert
    m_popup_menu->disable_menu_entry(menu,11); // Append
    m_popup_menu->disable_menu_entry(menu,12); // Delete

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    SelectedCells(fromRow, fromCol, toRow, toCol);

    int selection_type = HasSelection();
    if(selection_type != SH_ROW_SELECTION)
    {
        // leave everything disabled.
        return;
    }

    // this means that there is a row selction. continue to add services
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep
    m_popup_menu->enable_menu_entry(menu,9); // sep

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(fromRow, PMODE_PINS_COL);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    bool bEmpty = spare1 & PS_IS_EMPTY;
    bool bReadOnly = spare1 & PS_IS_READ_ONLY;
    bool bMainRow = spare1 & PS_IS_MAIN_ROW;

    if(bMainRow)
    {
        if(!bEmpty)
        {
            if(!bReadOnly)
            {
                m_popup_menu->enable_menu_entry(menu,2); // Cut
                m_popup_menu->enable_menu_entry(menu,6); // Outline Cut
            }

            m_popup_menu->enable_menu_entry(menu,10); // Insert

            PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(fromRow);
            if(pinRowCxt && pinRowCxt->GetSubRow() == -1 && pinRowCxt->GetMainRow() < GetNumMainRows() - 1)
            {
                m_popup_menu->enable_menu_entry(menu,11); // Append
            }
        }

        m_popup_menu->enable_menu_entry(menu,12); // Delete
    }

    if(!bReadOnly)
    {
        m_popup_menu->enable_menu_entry(menu,4); // Paste
        m_popup_menu->enable_menu_entry(menu,8); // Outline Paste
    }

    if(!bEmpty)
    {
        m_popup_menu->enable_menu_entry(menu,3); // Copy
        m_popup_menu->enable_menu_entry(menu,7); // Outline Copy
    }
}

/**
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 3 Examine...
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 7 Paste
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 9  Outline Cut
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 10 Outline Copy
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 11 Outline Paste
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 13 Insert
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 14 Append
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 15 Delete
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 17 Locate...
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 18 Freeze 
*/
void PinModesSheet::setupNameMenu(int ss_row, int ss_col)
{
    int menu = PMODE_NAME_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Find...
    m_popup_menu->disable_menu_entry(menu,3); // Examine...
    m_popup_menu->disable_menu_entry(menu,4); // sep
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,7); // Paste
    m_popup_menu->disable_menu_entry(menu,8); // sep
    m_popup_menu->disable_menu_entry(menu,9); // Outline Cut
    m_popup_menu->disable_menu_entry(menu,10); // Outline Copy
    m_popup_menu->disable_menu_entry(menu,11); // Outline Paste
    m_popup_menu->disable_menu_entry(menu,12); // sep
    m_popup_menu->disable_menu_entry(menu,13); // Insert
    m_popup_menu->disable_menu_entry(menu,14); // Append
    m_popup_menu->disable_menu_entry(menu,15); // Delete
    m_popup_menu->disable_menu_entry(menu,16); // sep
    m_popup_menu->disable_menu_entry(menu,17); // Locate...
    m_popup_menu->disable_menu_entry(menu,18); // Freeze
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,4); // sep
    m_popup_menu->enable_menu_entry(menu,8); // sep
    m_popup_menu->enable_menu_entry(menu,12); // sep
    m_popup_menu->enable_menu_entry(menu,16); // sep

    int mouserRow = -1, mouserCol = -1;
    GetBGMouseCoords(mouserRow, mouserCol);
    if(ss_row != mouserRow || ss_col != mouserCol)
    {
        ss_row = mouserRow;
        ss_col = mouserCol;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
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

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "PinModesEditor::setupNameMenu got spare1 %0X", spare1);

    // if we are on heading row without selection
    if(HasSelection() == SH_NO_SELECTION && ss_row < 2)
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,18); // Freeze

    if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
    {
        if(!(spare1 & PS_IS_EMPTY) )
        {
            m_popup_menu->enable_menu_entry(menu,3); // Examine...       
            m_popup_menu->enable_menu_entry(menu,17); // Locate...
        }
        
        if(spare1 & PS_IS_MAIN_ROW || spare1 & PS_IS_EMPTY)
        {
            m_popup_menu->enable_menu_entry(menu,2); // Find...
        }
    }

    // if you're not empty and our selection doesn't start w/ a readonly
    if(!(spare1 & PS_IS_EMPTY)  && !(spare1 & PS_IS_READ_ONLY))
    {
        m_popup_menu->enable_menu_entry(menu,6); // Copy
    }

    // right now, pin name cells can be empty
    if(spare1 & PS_IS_MAIN_ROW)
    {
        m_popup_menu->enable_menu_entry(menu,15); // Delete
    }

    if(!(spare1 & PS_IS_EMPTY) && (spare1 & PS_IS_MAIN_ROW))
    {
        m_popup_menu->enable_menu_entry(menu,5); // Cut
        m_popup_menu->enable_menu_entry(menu,9); // Outline Cut
        m_popup_menu->enable_menu_entry(menu,10); // Outline Copy
        m_popup_menu->enable_menu_entry(menu,13); // Insert

        PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(ss_row);
        if(pinRowCxt && pinRowCxt->GetSubRow() == -1 && pinRowCxt->GetMainRow() < GetNumMainRows() - 1)
        {
            m_popup_menu->enable_menu_entry(menu,14); // Append
        }
    }

    if((spare1 & PS_IS_EMPTY) || (spare1 & PS_IS_MAIN_ROW))
    {
        m_popup_menu->enable_menu_entry(menu,7); // Paste
        m_popup_menu->enable_menu_entry(menu,11); // Outline Paste
    }
}

// 146075 12-06-2012 MEM for Tornado support
void PinModesSheet::setupSrcSyncMenu(int ss_row, int ss_col)
{
    int menu = PMODE_SRCSYNC_MENU;

    m_popup_menu->disable_menu_entry(menu,0); // title
    m_popup_menu->disable_menu_entry(menu,1); // sep
    m_popup_menu->disable_menu_entry(menu,2); // Find...
    m_popup_menu->disable_menu_entry(menu,3); // Examine...
    m_popup_menu->disable_menu_entry(menu,4); // sep
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->disable_menu_entry(menu,7); // Paste
    m_popup_menu->disable_menu_entry(menu,8); // sep
    m_popup_menu->disable_menu_entry(menu,9); // Freeze
                                               
    if(ss_row < 0 || ss_col < 0 )
    {
        return;
    }

    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,2); // Find...
    m_popup_menu->disable_menu_entry(menu,3); // Examine...
    m_popup_menu->enable_menu_entry(menu,4); // sep
    m_popup_menu->disable_menu_entry(menu,5); // Cut
    m_popup_menu->disable_menu_entry(menu,6); // Copy
    m_popup_menu->enable_menu_entry(menu,7); // Paste
    m_popup_menu->enable_menu_entry(menu,8); // sep
    m_popup_menu->enable_menu_entry(menu,9); // Freeze

    int mouserRow = -1, mouserCol = -1;
    GetBGMouseCoords(mouserRow, mouserCol);
    if(ss_row != mouserRow || ss_col != mouserCol)
    {
        ss_row = mouserRow;
        ss_col = mouserCol;
    }

    // if the mouseCell doesn't equal the EntryCell, then get the mouseCell
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);

    // overridde the entry cell or mouse cell if we've got a selection
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    if(SelectedCells(fromRow, fromCol, toRow, toCol))
    {
        cell = m_adapter->GetCell(fromRow, fromCol);
    }

    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "PinModesEditor::setupNameMenu got spare1 %0X", spare1);


    if ( HasSelection() == SH_NO_SELECTION || (fromRow == toRow && fromCol == toCol) )
    {
        if(!(spare1 & PS_IS_EMPTY) )
        {
            m_popup_menu->enable_menu_entry(menu,3); // Examine...       
        }
        
        m_popup_menu->enable_menu_entry(menu,2); // Find...
    }

    // if you're not empty and our selection doesn't start w/ a readonly
    if(!(spare1 & PS_IS_EMPTY))
    {
        m_popup_menu->enable_menu_entry(menu,6); // Copy
        m_popup_menu->enable_menu_entry(menu,5); // Cut
    }

    m_popup_menu->enable_menu_entry(menu,7); // Paste
}

/**
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 2 Cut
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 3 Copy
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 4 Paste
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmSEPARATOR );
*     menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 6 Freeze
*/
void PinModesSheet::setupModesMenu(int menu, int ss_row, int ss_col)
{
    m_popup_menu->enable_menu_entry(menu,0); // title
    m_popup_menu->enable_menu_entry(menu,1); // sep
    m_popup_menu->enable_menu_entry(menu,5); // sep

    int selection_type = HasSelection();

    if(ss_row < 0 || ss_col < 0  || (ss_row < 2 && selection_type == SH_NO_SELECTION))
    {
        m_popup_menu->disable_menu_entry(menu,2); // Cut
        m_popup_menu->disable_menu_entry(menu,3); // Copy
        m_popup_menu->disable_menu_entry(menu,4); // Paste
        m_popup_menu->disable_menu_entry(menu,6); // Freeze
        return;
    }
    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    m_popup_menu->enable_menu_entry(menu,2); // Cut
    m_popup_menu->enable_menu_entry(menu,3); // Copy
    m_popup_menu->enable_menu_entry(menu,4); // Paste
    m_popup_menu->enable_menu_entry(menu,6); // Freeze

    if(spare1 & PS_IS_READ_ONLY && selection_type != SH_COL_SELECTION)
    {
        // you can copy a read only cell, but you can't cut or Paste
        m_popup_menu->disable_menu_entry(menu,2); // Cut
        m_popup_menu->disable_menu_entry(menu,4); // Paste
    }
    if ((spare1 & PS_IS_EMPTY || spare1 & PS_IS_HEADING) 
        && selection_type != SH_COL_SELECTION)
    {
        m_popup_menu->disable_menu_entry(menu,2); // Cut
        m_popup_menu->disable_menu_entry(menu,3); // Copy
    }

    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    SelectedCells(fromRow, fromCol, toRow, toCol);
    if(fromCol != toCol)
    {
        m_popup_menu->disable_menu_entry(menu,6); // Freeze.
    }
}

/// \todo PinModesSheet::PostBGMenu setting menu availablity needs answers from Ian
/// \todo PinModesSheet::PostBGMenu for now, menus only work on individual columns
void PinModesSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;     
    int menu_to_use = MULTIMENU_DEFAULT;

    if( (mouse_row != 0 || (mouse_col == PMODE_PINS_COL)) && mouse_row < NRows() && mouse_col < NCols() )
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

                if ( mouse_col == 0  )
                {
                    SelectRows(mouse_row, mouse_row);
                }
            }
        }
        else
        {
            // EntryCell(fromRow, fromCol); already done in the else if above
            if(mouse_row != fromRow && mouse_col != fromCol &&
               mouse_row == 0 && mouse_col >= PMODE_FIRST_MODE_COL)
            {
                // this should cause the default menu to popup
                fromRow = toRow = mouse_row = -1;
                fromCol = toCol = mouse_col = -1;              
            }
            else
            {
                fromRow = toRow = mouse_row;
                fromCol = toCol = mouse_col;
                if ( mouse_col == 0  )
                {
                    SelectRows(mouse_row, mouse_row);
                }
            }
        }

        // for now until we get a final answer, the column must match - exception the row column
        if(fromCol != PMODE_ROW_NUMBER_COL && fromCol != toCol)
        {
            mouse_col = -1;
        }
        menu_to_use = columnToPModeMenu(mouse_col);
        switch(menu_to_use)
        {
            case PMODE_NUM_MENU:
                setupNumMenu(mouse_row, mouse_col);
                break;
            case PMODE_NAME_MENU:
                setupNameMenu(mouse_row, mouse_col);
                break;
          case PMODE_SRCSYNC_MENU:
                setupSrcSyncMenu(mouse_row, mouse_col); // 146075 MEM Tornado support
                break;
            case PMODE_MODES_MENU:
                setupModesMenu(menu_to_use, mouse_row, mouse_col);
                break;
            default:
                break;
        }
    }

    if (m_popup_menu)m_popup_menu->popup_menu(menu_to_use, (XButtonPressedEvent*)event);
}

evm_multimenu * PinModesSheet::create_popup_menu() 
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 11 + MULTIMENU_ARG_SIZE); // sbadalya 152167 03-10-2014
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( PMODE_NUM_MENU, "pinNumMenu", (XtCallbackProc)PinModesSheet::do_number_menu);
    menu_control->add_menu( PMODE_NAME_MENU, "pinNameMenu", (XtCallbackProc)PinModesSheet::do_name_menu);
    menu_control->add_menu( PMODE_MODES_MENU, "pinModeMenu", (XtCallbackProc)PinModesSheet::do_pinModes_menu);

    menu_control->add_menu( PMODE_SRCSYNC_MENU, "pinSrcSyncMenu", (XtCallbackProc)PinModesSheet::do_srcsync_menu); // 146075 MEM 12-06-2012 for Tornado

    menu_control->add_menu_entry( PMODE_NUM_MENU, XmTITLE  ); // 0 Row Operations
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 6 Outline Cut
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 7 Outline Copy
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 8 Outline Paste
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 10 Insert
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 11 Append
    menu_control->add_menu_entry( PMODE_NUM_MENU, XmPUSHBUTTON ); // 12 Delete

    menu_control->add_menu_entry( PMODE_NAME_MENU, XmTITLE  ); // 0 Name Operations
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 3 Examine...
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 7 Paste
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 9  Outline Cut
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 10 Outline Copy
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 11 Outline Paste
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 13 Insert
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 14 Append
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 15 Delete
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 17 Locate...
    menu_control->add_menu_entry( PMODE_NAME_MENU, XmPUSHBUTTON ); // 18 Freeze 
                                                     
    menu_control->add_menu_entry( PMODE_MODES_MENU, XmTITLE  ); // 0 Mode Operations
    menu_control->add_menu_entry( PMODE_MODES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 2 Cut
    menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 3 Copy
    menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 4 Paste
    menu_control->add_menu_entry( PMODE_MODES_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_MODES_MENU, XmPUSHBUTTON ); // 6 Freeze 

    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmTITLE  ); // 0 Sourc Sync Operations  // 146075 12-06-2012 MEM for Tornado support
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 2 Find...
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 3 Examine...
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 5 Cut
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 6 Copy
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 7 Paste
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PMODE_SRCSYNC_MENU, XmPUSHBUTTON ); // 9 Freeze 

    return menu_control;
}

const char * PinModesSheet::getColumnHeading(int ss_row, int ss_col)
{

    // special case for the two spanned regions
    if(ss_row == 0)
    {
        switch(ss_col)
        {
             case PMODE_FIRST_MODE_COL: return "Pin Modes";
        }
    }

	SharedMemory::lock shmLock;

    evPM_pin_modes_col col = getPinModeColumn(ss_col);
    return EVM_PinModes::GetPMColumnName (col);
}


evPM_pin_modes_col PinModesSheet::getPinModeColumn(int ss_col)
{
    switch(ss_col)
    {
        case PMODE_ROW_NUMBER_COL: return EV_PM_HASH_NAME;
        case PMODE_PINS_COL: return EV_PM_BUSPIN; 
        case PMODE_MUX_COL: return EV_PM_MUX;
        case PMODE_DIFF_COL: return EV_PM_DIFF;
        case PMODE_DRIVE_COL: return EV_PM_DRIVE;
        case PMODE_CMP_COL: return EV_PM_COMPARE;
        case PMODE_TERM_COL: return EV_PM_TERMINATION;
        case PMODE_CLOCK_COL: return EV_PM_CLK_SOURCE;
        case PMODE_SRCSYNC_COL: return EV_PM_SS_CLK_PIN; // 146075 MEM 12-06-2012 for Tornado work
        case PMODE_INSTR_COL: return EV_PM_INSTR_MODE; // sbadalya 152478 04-03-2014
    }
    return EV_PM_LAST; // no good
}

/// caller must release memory when done.
PSET_CHOICE_STRING * PinModesSheet::makePinModeChoice(evPM_pin_modes_col col)
{
	SharedMemory::lock shmLock;

    PSET_CHOICE_STRING * choices = new PSET_CHOICE_STRING;
    memset(choices, 0, sizeof(PSET_CHOICE_STRING));

    choices->num_strings = EVM_PinModes::GetNumTokens (col);
    if (choices->num_strings>0)
    {
        choices->strings = new char *[choices->num_strings+1];
        memset(choices->strings, 0, sizeof(char*)*(choices->num_strings+1));

        for(int ii = 0; ii < choices->num_strings; ii++)
        {
          const char * token;
            token = EVM_PinModes::GetTokenString(col, ii);
          choices->strings[ii] = SHStrDup(token);
        }
    }
    return choices;
}

Boolean PinModesSheet::getSelectRegion(int fromRow, int toRow, int &fromMainRow, int&toMainRow)
{
    // this is going to need some object info as the sub rows may not be visible
    PinModesRowContext *fromRowContext = (PinModesRowContext*)getRowContext(fromRow);
    if(fromRowContext == NULL){ return False;}

    PinModesRowContext *toRowContext = (PinModesRowContext*)getRowContext(toRow);
    fromMainRow = fromRowContext->GetMainRow();
    toMainRow = (toRowContext != NULL) ? toRowContext->GetMainRow() : GetNumMainRows()-1;

    return fromMainRow <= toMainRow;
}

// will make an undo record of the whole block. and then remove the row.
void PinModesSheet::DeepClear(int ss_row, int groupId, const char * label)
{
    SetCellText(ss_row, PMODE_PINS_COL, "", groupId, label);
}

void PinModesSheet::InsertMainRow(int main_row)
{
    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return;}

    // find out what object from our root... incase we don't have any rows yet
    PinModesRowContext *pinRootCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pinRootCxt);

    SharedMemory::lock shmLock;

    TR_DEBUG1( PSET_TOOL, BIT_11, 0, "PinModesSheet::InsertMainRow(%d)", main_row);   
    psetup->InsertPinModesRow(main_row);
    view->ReBuildViewData(psetup);
}

PSetXMLEvtHandler * PinModesSheet::GetXMLEvtHandler()
{
    return (PSetXMLEvtHandler*) new PinModesXmlParser(this);
}


EV_String* PinModesSheet::serialize(int ss_row, int main_row, int mode)
{
    EV_String* rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    // this is going to need some object info as the sub rows may not be visible
    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return rtval;}

    // find out what object from our root... incase we don't have any rows yet
    PinModesRowContext *pinRootCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pinRootCxt);
    if(psetup == NULL){ return rtval; }

    int num_sub_rows = psetup->GetNumPinModesSubRows(main_row);
    const char * pinString = psetup->GetPinModesRowCell( main_row, -1, EV_PM_BUSPIN, ev_ShowValue );
    
    char buff[24];
    sprintf(buff, "%d", ss_row);
    output = "<MainRow>\n<Mode>";
    sprintf(buff, "%d", mode);
    output += buff;
    output +="</Mode>\n<SheetRow>";
    sprintf(buff, "%d", ss_row);
    output += buff;
    output += "</SheetRow>\n";
    output += "<Pins>";
    output += pinString;
    output += "</Pins>\n";

    for(int sr = -1; sr < num_sub_rows; sr++)
    {
        char sub_row_string[32];
        sprintf(sub_row_string, "%d", sr);

        output += "<SubRow>\n<Index>";
        output += sub_row_string;
        output += "</Index>\n";

        for(int cc = PMODE_FIRST_MODE_COL; cc <= PMODE_LAST_MODE_COL; cc++)
        {
            const char * cell_string = NULL;
            evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;

            evPM_pin_modes_col column = getPinModeColumn(cc);
                cell_string = psetup->GetPinModesRowCell(  main_row, sr, column, ev_ShowExpr );
                psetup->GetPinModesRowCellChar( main_row, sr, column, &cellStatus ); // get cellStatus

            // if the mode is paste or the cell is user defined, then copy it.
            if(cell_string && (mode==1 || cellStatus & EV_PS_CELL_USER_DEFINED))
            {
                char col_id[32];
                sprintf(col_id, "<Col%d>",cc);
                output += col_id;
                output += cell_string;
                sprintf(col_id, "</Col%d>\n",cc);
                output += col_id;
            }
        }
        output += "</SubRow>\n";
    }
    output += "</MainRow>\n";

    return(rtval);
}


/// creates if no existent. Only takes care of the pin Modes -- not the
/// defaults. returns NULL if error
PSET_CHOICE_STRING * PinModesSheet::getPinModeChoice(int ss_row, int ss_col)
{
    evPM_pin_modes_col col = getPinModeColumn(ss_col);
    switch(col)
    {
        // these are static through out the life of the tool
        case EV_PM_MUX:
            if (gPIN_MUX_STR == NULL)
            {
                gPIN_MUX_STR = makePinModeChoice(col);
            }
            return gPIN_MUX_STR;
        case EV_PM_COMPARE:
            if(gPIN_COMPARE_STR == NULL)
            {
                gPIN_COMPARE_STR = makePinModeChoice(col);
            }
            return gPIN_COMPARE_STR;
        case EV_PM_DRIVE:
            if(gPIN_DRIVE_STR == NULL)
            {
                gPIN_DRIVE_STR = makePinModeChoice(col);
            }
            return gPIN_DRIVE_STR;
        case EV_PM_DIFF:
             if (gPIN_DIFF_STR == NULL)
             {
                 gPIN_DIFF_STR = makePinModeChoice(col);
             }
             return gPIN_DIFF_STR;
        case EV_PM_TERMINATION:
           if (gPIN_TERMINATION_STR == NULL)
           {
               gPIN_TERMINATION_STR = makePinModeChoice(col);
           }
           return gPIN_TERMINATION_STR;
        case EV_PM_CLK_SOURCE:
           if (gPIN_CLK_SOURCE_STR == NULL)
           {
               gPIN_CLK_SOURCE_STR = makePinModeChoice(col);
           }
           return gPIN_CLK_SOURCE_STR;
    }
    return NULL;
}



// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void PinModesSheet::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL ){return;}
    PSetupToolApp * app = (PSetupToolApp*) GetApplication();
    if(app == NULL){return;}
    int spare_1 = PS_IS_DEFAULT; // represents the status of the cell for the application

    PinModesRowContext *pinRowCxt = (PinModesRowContext*)getRowContext(ss_row);
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));  

    // plCxt contains the coordinates for the pattern list row 
    EVO_PatSetup * psetup = GetPSetupObject(pinRowCxt);
    if (ss_row >= 0  && ss_row <= 1)
    {
        // this is a heading cell
        if(ss_col >= PMODE_ROW_NUMBER_COL && ss_col < NCols())
        {
            // display string
            const char * name = getColumnHeading(ss_row, ss_col);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));
            spare_1 |= PS_IS_READ_ONLY | PS_IS_HEADING;

            // cell attributes
            if(ss_row == 1 || ss_col == PMODE_ROW_NUMBER_COL || ss_col == PMODE_PINS_COL)
            {
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
                   SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
                   SH_NO_SELECT | SH_READ_ONLY |
                   SH_COL_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));
            }
            else
            {
                // the Pin Modes and Default headings shouldn't act like heading columns
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
                   SH_HEADING_SHADOWS | SH_NO_SELECT |
                   SH_READ_ONLY | SH_NO_TEXT_EDIT));
            }

            Pixel newColor = _gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

            if(ss_row == 0)
            {
                builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));
            }

            if(ss_col == PMODE_ROW_NUMBER_COL || ss_col == PMODE_PINS_COL)
            {
               builder.SetAttribute( ATTR_ALIGNMENT, new IntAData(SH_CENTER_ALIGN));
            }
        }
    }
    // now look if this is the very last row in which case we need to set the Number and
    // reload cells to readonly
    else if(ss_row == NRows()-1 && ss_col != PMODE_PINS_COL)
    {
        if(ss_col == PMODE_ROW_NUMBER_COL)
        {
            spare_1 |= PS_IS_EMPTY;
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));

            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
               SH_TRACK_SELECTION | SH_NO_TEXT_EDIT |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_ROW_HEADING_BEHAVIOR | SH_HEADING_SHADOWS));
            Pixel newColor = _gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        }
        else 
        {
            spare_1 |= PS_IS_READ_ONLY | PS_IS_EMPTY;

            Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
        }
    }
    else if(psetup != NULL && pinRowCxt != NULL)
    {
        SharedMemory::lock shmLock;
        int main_row = pinRowCxt->GetMainRow();
        int sub_row = pinRowCxt->GetSubRow();

        Boolean checkCellStatus = False; // this just allows us to have some cleaner code...
        evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;
        spare_1 |= (sub_row == -1)? PS_IS_MAIN_ROW : spare_1;

        evPM_pin_modes_col column = getPinModeColumn(ss_col);

        if(ss_col == PMODE_ROW_NUMBER_COL)
        {
            spare_1 |= PS_IS_READ_ONLY;

            const char * name = psetup->GetPinModesRowCellChar( main_row, sub_row, column );
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(
               SH_TRACK_SELECTION | SH_ROW_HEADING_BEHAVIOR |
               SH_NO_SELECT | SH_READ_ONLY |
               SH_NO_TEXT_EDIT | SH_HEADING_SHADOWS));
            Pixel newColor = _gcm->get_color(HEADING_COLUMN_COLOR);
            builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        }
        else if(ss_col == PMODE_PINS_COL)
        {    
            checkCellStatus = True;
            psetup->GetPinModesRowCellChar( main_row, sub_row, column, &cellStatus ); // get cellStatus

            ev_ExprDisplayMode mode = app->GetDisplayMode();

            const char * display_string = psetup->GetPinModesRowCell( main_row, sub_row, column, mode );
            const char * cmd_string = display_string;
            const char * val_string = display_string;

            if(mode != ev_ShowExpr)
            {
                cmd_string = psetup->GetPinModesRowCell( main_row, sub_row, column, ev_ShowExpr );
            }
            if(mode != ev_ShowValue)
            {
                val_string = psetup->GetPinModesRowCell( main_row, sub_row, column, ev_ShowValue );
            }

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
            builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));

            if(val_string == NULL || *val_string == '\0')
            {
                spare_1 |= PS_IS_EMPTY;
            }

            // since we've got a tree model, what level is this row at, but we abandon
            // the root level -- hence the -1 (internal to the getRowNodeLevel)
            int level = getRowNodeLevel(ss_row);
            level = level < 0? 0: level;

            // we want the folders (which are level 0) and the contents of the
            // folders (which are level 1) to be indented. 
            if(getRowNodeType(ss_row) == TF_TREE_FOLDER || level > 0)
            {
                // make it a mixed so that we can draw the boxes and have the text indented
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));   

                // indentation is mod 16.
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect)); 

            }
            builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
        }
        else 
        {
            if (pinRowCxt != NULL)
            {
                checkCellStatus = True;
                    ev_ExprDisplayMode mode = app->GetDisplayMode();

                    const char * display_string = psetup->GetPinModesRowCell( main_row, sub_row, column, mode );
                    const char * cmd_string = display_string;
                    const char * val_string = display_string;

                    if(mode != ev_ShowExpr)
                    {
                        cmd_string = psetup->GetPinModesRowCell( main_row, sub_row, column, ev_ShowExpr );
                    }
                    if(mode != ev_ShowValue)
                    {
                        val_string = psetup->GetPinModesRowCell( main_row, sub_row, column, ev_ShowValue );
                    }

                    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string)));
                    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
                    builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(val_string)));

                    display_string = psetup->GetPinModesRowCellCharWithoutPrefix(main_row, sub_row, column, &cellStatus );
                    if(display_string)
                    {
                        // replace the display string
                        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string)));
                    }
					// Only SrcSync(146075 MEM 12-06-2012 for Tornado work) & Instr(SPR 152478 sbadalya) NOT a combo
                    if(ss_col != PMODE_SRCSYNC_COL && ss_col != PMODE_INSTR_COL)
                    {
                      builder.SetAttribute(ATTR_BASE_STYLE, new IntAData(SH_STY_COMBO_BOX));
                    }

                    if (ss_col == PMODE_INSTR_COL) // sbadalya 152478 04-03-2014
                    {
                        if (display_string && *display_string)
                        {
                            builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

                            int *rect = new int[4];
                            rect[0] = LEVEL_QUANTA + 2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                            builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
                        }
                    }
                }

            builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
        }

        TR_DEBUG5 ( PSET_TOOL, BIT_19, 0, 
                    "PinModesSheet::makeCell (%d, %d, %d) cellStatus (0x%08X) checkCellStatus = %s", 
                    main_row, sub_row, column, cellStatus, checkCellStatus?"True":"False");

        if(checkCellStatus)
        {
            if(ss_col != PMODE_PINS_COL)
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
            }
    
            if(cellStatus & EV_PS_CELL_NONEDITABLE)
            {                       
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT|SH_READ_ONLY));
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

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}


// Columns 0 and 1  the first row (ss_row == 0) overlaps the second row (ss_row== 1)
// Columns 2 through FIRST_DEF-1  - columns overlap
// Columns FIRST_DEF through LAST_DEF - columns overlap
Boolean PinModesSheet::FetchCellOverlap(int ss_row, int ss_col, int &toRow, int &toCol,
                                      int &obscuringRow, int &obscuringCol)
{
    Boolean hideit = False;    

    // are we in the ball park?
    if( m_adapter && ss_row >= 0 && ss_row <= 1 && ss_col >= 0 && ss_col < INT_MAX-1 )
    {
        // row spanning here
        if(ss_col == PMODE_ROW_NUMBER_COL || ss_col == PMODE_PINS_COL)
        {
            // row 0 overlaps row 1, no spanning across the columns
            if (ss_row == 0)
            {
                toRow = ss_row+1;
                toCol = ss_col;
            }
            // row 1 is overlapped by row 0, no spanning across the columns
            else {
                hideit = True;
                obscuringRow = ss_row-1;
                obscuringCol = ss_col;
            }
        }

        // column spanning here
        else if(ss_row == 0)
        {
            // column PMODE_FIRST_MODE_COL overlaps columns until PMODE_INSTR_COL
            if(ss_col == PMODE_FIRST_MODE_COL)
            {
                toRow = ss_row;
                toCol = PMODE_INSTR_COL; // sbadalya 152478 04-03-2014
            }
            // columns <= PMODE_LAST_MODE_COL are overlapped by PMODE_FIRST_MODE_COL
            else if(ss_col <= PMODE_LAST_MODE_COL)
            {
                hideit = True;
                obscuringRow = ss_row;
                obscuringCol = PMODE_FIRST_MODE_COL;
            }
        }
    }
    return(hideit);
}


const char * PinModesSheet::getPinModePrefix(int ss_col)
{
    SharedMemory::lock shmLock;

    evPM_pin_modes_col col = getPinModeColumn(ss_col);
    const char * prefix = EVM_PinModes::GetPrefixTokenString (col);

    TR_DEBUG2 ( PSET_TOOL, BIT_10, 0, 
                "PinModesSheet::getPinModePrefix col %d uses prefix %s", 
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
Boolean PinModesSheet::isStandardString(int ss_col, const char * text)
{
    if (text == NULL || *text == '\0'){return False;}

    PSET_CHOICE_STRING * choices = getPinModeChoice(-1, ss_col);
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
char * PinModesSheet::convertPinModeEntry(int ss_col, const char * text)
{
    if (text == NULL || *text == '\0'){return NULL;}
    const char *prefix = getPinModePrefix(ss_col);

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

void PinModesSheet::UpdateDisplay()
{
    zapCache();
    SetObject();
}

void PinModesSheet::ProcessInsertRows(int nRowsToProcess, int atRow)
{
    insertRows(atRow, atRow+nRowsToProcess);
    UpdateDisplay();
    FlushContents();
}

void PinModesSheet::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
    FlushContents();
}


void PinModesSheet::ClearBlock(int main_row)
{
     PinModesViewData * view = getPinModesViewData();
     if(view == NULL){return ;}

     // What are we operating on?
     PinModesRowContext *pmViewCxt = (PinModesRowContext*)view->GetRootContext();
     EVO_PatSetup * psetup = GetPSetupObject(pmViewCxt);
     if(psetup == NULL){return;}

     SharedMemory::lock shmLock;

     int max_sub_rows = psetup->GetNumPinModesSubRows(main_row);
     for(int sr = -1; sr < max_sub_rows; sr++)
     {
         // clear all of the other cells. we don't have the object do it
         // and we don't do this in SetCellText b/c this isn't an ordinary 
         // entry. We have intent... either paste or undo
         for(int cc = PMODE_FIRST_MODE_COL; cc <= PMODE_LAST_MODE_COL; ++cc)
         {
             // No matter how much you'd like to, we just can't use the spreadsheet's setcelltext
             // as the cells may not be visible.
             SetField(main_row, cc, sr, "");
         }
     }
}

Boolean PinModesSheet::SetField(int main_row, int ss_col, int sub_row, const char * field_string)
{
    //Boolean success = False;

    TR_DEBUG4 ( PSET_TOOL, BIT_8, 0, "PinModesSheet::SetField(%d, %d, %d, %s)\n", main_row, 
                ss_col, sub_row, EV_NS(field_string));

    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return True;}

    // What are we operating on?
    PinModesRowContext *pmViewCxt = (PinModesRowContext*)view->GetRootContext();
    EVO_PatSetup * psetup = GetPSetupObject(pmViewCxt);
    if(psetup == NULL){return True;}

    SharedMemory::lock shmLock;
    evPM_pin_modes_col col = getPinModeColumn(ss_col);

    if(ss_col >= PMODE_FIRST_MODE_COL  && ss_col <= PMODE_LAST_MODE_COL)
    {
        /*success =*/ psetup->SetPinModesRowCell(main_row, sub_row, col, field_string);
    }

    return True;
}


Boolean PinModesSheet::storeCellText( int ss_row, int ss_col, const char *text,
                                       Boolean isCellOp, SHUndoEvent * doEvent)
{
    evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;
    Boolean useDefaultValue = False;

    // we should never use the default ss entry undo for this sheet. This is b/c
    // of the conversion of expression/display strings
    if (doEvent) 
    {
        doEvent->SetDone(True);
    }
	UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowExpr ); 
    if ( got == NULL && text && *text == '\0' ) // object string is NULL, 
    {
        return True; // and the entered string == "", just return, dont tell the object
    }
    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
    {   //have contents, current and new equal contents
        if ( !isCellOp && strcmp ( got, text ) == 0 ) 
        {
            return True; // just return, there is no change, do not tell the object.
        }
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

    // set up the context of the edit here
    EVO_PatSetup * psetup = NULL;

    PinModesViewData * view = getPinModesViewData();
    if(view == NULL){return True;}

    // If pmRowCxt is NULL then, we're on the empty row
    PinModesRowContext *pmRowCxt = (PinModesRowContext*)getRowContext(ss_row);
    PinModesRowContext *pmViewCxt = (PinModesRowContext*)view->GetRootContext();
    // What are we operating on?
    SharedMemory::lock shmLock;
    psetup = GetPSetupObject(pmViewCxt);

    // set up the main row to be something useful if we are on the last row.
    int main_row = psetup ==  NULL ? 0 : psetup->GetNumPinModesRows();
    int sub_row = -1;

    if(pmRowCxt)
    {
        main_row = pmRowCxt->GetMainRow();
        sub_row = pmRowCxt->GetSubRow();
    }
    if(psetup)
    {
        if(ss_col == PMODE_PINS_COL)
        {
            psetToolApp->SetWatchCursor(True);

            // in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            // have serialize encode it.
            Boolean bInsertToRecover = (text && *text != '\0')? False: True;
            EV_String * undoData = serialize(ss_row, main_row);

            // are we adding or changing?
            if(text && *text != '\0')
            {
				Boolean isNewRow = (main_row >= psetup->GetNumPinModesRows());

                if(isNewRow)
                {
                    InsertRows(1, ss_row, False, -1, NULL, True);
                    insertRows(ss_row, ss_row+1);// if I use modifyData I have to use the ss tab delimit data 
                }
                TR_DEBUG6( PSET_TOOL, BIT_11, 0, 
                           "PinModesList::storeCellText(%d, %d, %s) data = %s groupId = %d label = %s",
                           ss_row, ss_col, text, safe_got,groupId, label);

				if(!psetup->SetPinModesRowCell (main_row, sub_row, EV_PM_BUSPIN, text)) {
					EV_String msg;
					if (isNewRow){msg.sprintf("Failed to add \"%s\" to the pin modes.", text);}
					else{msg.sprintf("Failed to set \"%s\" in the pin modes row.", text);}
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
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, main_row, -1, undoData, groupId, label));
                    undoData = NULL;

                    view->ReBuildViewData(psetup);
                    UpdateDisplay();
				}    
            }
            // text is empty or NULL. 
            else if(psetup->GetNumPinModesRows() >= main_row && sub_row <= 0)
            {
                TR_DEBUG6( PSET_TOOL, BIT_11, 0, 
                           "PinModesList::storeCellText(%d, %d, %s) data = %s groupId = %d label = %s",
                           ss_row, ss_col, "empty string", safe_got,groupId, label);

				if(!psetup->SetPinModesRowCell (main_row, sub_row, EV_PM_BUSPIN, text)) {
					EV_String msg;
					msg.sprintf("Failed to clear \"%s\" from the pin modes.", safe_got);
					UpdateStatus(msg.getSafeString());
				}    
                else
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND, 
                                                       this, main_row, -1, undoData, groupId, label));
                    undoData = NULL;

                    deleteRows(ss_row, ss_row+1); // if I use modifyData I have to use the ss tab delimit data 
                    DeleteRows(1, ss_row, False, -1, NULL, True);

                    view->ReBuildViewData(psetup);
                    UpdateDisplay();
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
        // handle the modes:
        if(ss_col >= PMODE_FIRST_MODE_COL  &&  ss_col <= PMODE_LAST_MODE_COL)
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
                full_string = convertPinModeEntry(ss_col, text);
            }
            else  { full_string = SHStrDup(text);}
            if (full_string) 
            {
                evPM_pin_modes_col col = getPinModeColumn(ss_col);
                psetup->GetPinModesRowCellChar( main_row, sub_row, col, &cellStatus ); // get cellStatus

                TR_DEBUG6( PSET_TOOL, BIT_11, 0, 
                           "PinModesList::storeCellText(%d, %d, %s) data = %s groupId = %d label = %s",
                           ss_row, ss_col, full_string, safe_got,groupId, label);

                // now deliver it...
                if (!psetup->SetPinModesRowCell(main_row, sub_row, col, full_string))
                {
                  EV_String msg;
                  if(text && *text != '\0'){msg.sprintf("Failed to change the pin mode to \"%s\"", text);}
                  else{msg.sprintf("Failed to reset the pin mode.");}

                  UpdateStatus(msg.getSafeString());
                }
                else
                {
                    // we have to do our own undo record b/c it won't put the same string in. The userdefined string
                    // equal to the default string fails to create an undo record.
                    useDefaultValue = !(cellStatus & EV_PS_CELL_USER_DEFINED);// if not user defined then you're default
                    if(full_string)
                    {
                        // if this was the default, then when we change back, it better return to being the default.
                        undoList->AddOp( new sheetUndoOp(this, ss_row, ss_col, 
                                                          full_string, useDefaultValue?"":safe_got,
                                                          groupId, label));
                    }
                    FlushContents();
                }

                if (full_string) delete [] full_string;
            }
        }
    }

    return True;
}

const char* PinModesSheet::getCellObjectText(int ss_row, int ss_col, 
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

// sbadalya 152478 04-03-2014
void PinModesSheet::InvokeInstrModesDlg(int row, int col)
{
    if (col != PMODE_INSTR_COL) { return; }

    // look at the pin names cells to see what this equates to.
    CacheCell * cell = m_adapter->GetCell(row, col);
    int spare1 = PS_IS_EMPTY | PS_IS_READ_ONLY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }

    EVO_PatSetup *psetup = NULL;
    int mainRow = -1;
    int subRow = -1;

    if (!(spare1 & PS_IS_EMPTY) && !(spare1 & PS_IS_READ_ONLY))
    {
        PinModesRowContext *pinRowCxt = (PinModesRowContext *) getRowContext(row);
        if (pinRowCxt)
        {
            psetup = GetPSetupObject(pinRowCxt);
            mainRow = pinRowCxt->GetMainRow();
            subRow = pinRowCxt->GetSubRow();
        }
    }

    if (instrModesDlg == NULL)
    {
        instrModesDlg = new InstrModesDialog(main_window, this, (XtCallbackProc) InstrModesDlgSelCallback);
    }

    instrModesDlg->Show(psetup, mainRow, subRow);
}

// sbadalya 152478 04-03-2014
void PinModesSheet::InstrModesDlgSelCallback( Widget w, XtPointer clientData, XtPointer call)
{
    PinModesSheet *sheet = (PinModesSheet *) clientData;
    if (sheet == NULL) { return; }

    InstrModesDialog *instrModesDlg = sheet->instrModesDlg;
    if (instrModesDlg == NULL) { return; }

    XmSelectionBoxCallbackStruct *scb = (XmSelectionBoxCallbackStruct *) call;
    if (scb == NULL || (scb->reason != XmCR_APPLY && scb->reason != XmCR_OK)) { return; }

    int row = -1, col = -1;
    if(!sheet->EntryCell(row, col))
    {
        sheet->UpdateStatus("No cell is selected.");
        return;
    }

    if (col != PMODE_INSTR_COL)
    {
        sheet->UpdateStatus("Select Instr cell.");
        return;
    }

    std::string str;
    if (sheet->instrModesDlg->GetInstrumentModes(str))
    {
        sheet->SetCellText(row, col, str.c_str());
    }

    sheet->ChangeEntryCell(row + 1, col);
}

//******************************************************************************
//
//      P  I  N  M  O  D  E  S    E  D  I  T  O  R
//
//******************************************************************************
PinModesEditor::PinModesEditor(EW_LayoutManager * lo, Widget parent, EW_Context * context, Gcm *g_gcm)
: PSetupEditor( lo, context, EW_PIN_MODES_EDITOR)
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

    _editorWid = XmCreateForm(parent,(String)"pinModesForm",args, ac);
    XtManageChild(_editorWid);

    EW_MotifLayout * molo = (EW_MotifLayout*)lo;
    if(molo && HasTitle())
    {
        _titleBarWid = molo->MakeTitleBar(_editorWid, "PinModesTitle", this);
        SetTitleString(PIN_MODES_TITLE);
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

    m_pin_modes_sheet = new PinModesSheet(this, args, ac, spreadsheet, g_gcm, 3);
}




PinModesEditor::~PinModesEditor()
{
    if(m_pin_modes_sheet)
    {
        Widget wid = m_pin_modes_sheet->GetWidget();
        if(wid)
        {
            XtRemoveAllCallbacks(wid, spreadsheetNfocusCallback);
            XtRemoveAllCallbacks(wid, spreadsheetNlosingFocusCallback);
            XtUnrealizeWidget(wid);
        }

        delete m_pin_modes_sheet;
        m_pin_modes_sheet = NULL;
    }
}

char * PinModesEditor::GetActivePinString()
{
    int ss_row = -1, ss_col = -1;
    if(m_pin_modes_sheet->EntryCell(ss_row, ss_col))
    {
        if(ss_row > 1 && ss_col == PMODE_PINS_COL)
        {
            return m_pin_modes_sheet->FetchCellText(ss_row, ss_col, False, False);
        }
    }
    return NULL;
}
void PinModesEditor::FlushContents(Boolean suppressRedraw)
{
    PinModesSheet * sheet = (PinModesSheet*)GetSheet();
    if(sheet == NULL){return;}

    sheet->FlushContents(suppressRedraw);
}

void PinModesEditor::SetContext(EW_Context* ctx)
{
    EW_Editor::SetContext(ctx);
    PinModesSheet * sheet = (PinModesSheet*)GetSheet();
    if(sheet == NULL){return;}
    sheet->UpdateDisplay();
}

// sbadalya 152478 04-03-2014
void PinModesEditor::AbortDialogs()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->AbortDialogs();
    }
}

// sbadalya 152478 04-03-2014
void PinModesEditor::DisableDialogs(Boolean enable)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->DisableDialogs(enable);
    }
}

void PinModesEditor::SetEditorMenus(EW_EntryValue * value)
{
    if(value->_entry_id == EXPAND_ALL_MENU_ID)
    {
        value->_sensistive = True;
    }
    else if(value->_entry_id == COLLAPSE_ALL_MENU_ID)
    {
        value->_sensistive = True;
    }
    else if(value->_entry_id == COPY_MENU_ID
            || value->_entry_id == CUT_MENU_ID
            || value->_entry_id == PASTE_MENU_ID
            || value->_entry_id == OUTLINE_COPY_MENU_ID
            || value->_entry_id == OUTLINE_CUT_MENU_ID
            || value->_entry_id == OUTLINE_PASTE_MENU_ID)
    {
        value->_sensistive = IsAllowed(value->_entry_id);
    }
}    

Boolean PinModesEditor::IsAllowed(EW_ENTRY_ID entry_id)
{
    PinModesSheet * sheet = (PinModesSheet *)GetSheet();
    if(sheet)
    {
        return sheet->IsAllowed(entry_id);
    }
    return False;
}

void PinModesEditor::onToolbarSelect(EW_Event *event, EW_Element * from_element)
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

        PinModesSheet * sheet = (PinModesSheet*)GetSheet();
        if(sheet == NULL){return;}

        PinModesAdapter * adapter = (PinModesAdapter*)sheet->GetSheetAdapter();
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( PSET_TOOL, BIT_10, 0, "PinModesEditor::onToolbarSelect got event %d", entry_id);
           // fprintf(stderr, "PinModesEditor::onToolbarSelect got event %d\n", entry_id);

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
void PinModesEditor::onMenuSelect(EW_Event *event , EW_Element * from_element)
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

        PinModesSheet * sheet = (PinModesSheet*)GetSheet();
        if(sheet == NULL){return;}

        PinModesAdapter * adapter = (PinModesAdapter *)sheet->GetSheetAdapter();

        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        if(barEntry && adapter)
        {
            EW_ENTRY_ID entry_id = barEntry->GetEntryId();

            TR_DEBUG1 ( SPEC_TOOL, BIT_10, 0, "PinModesEditor::onMenuSelect got event %d", entry_id);
           // fprintf(stderr, "PinModesEditor::onMenuSelect got event %d\n", entry_id);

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

EW_Editor * pinModesBuilder(EW_LayoutManager * molo, void * toolkit_data, EW_Context * context)
{
    Widget parent = (Widget)toolkit_data;
    // allows the PinModesEditor editor to have an empty context
    // we cannot create editors until our gcm is available!
    if (parent && context && context->m_editor_type == EW_PIN_MODES_EDITOR && molo && gcm)
    {         
        PSetupToolApp * appTool = (PSetupToolApp*)molo->GetApplication();
        if(appTool == NULL) {return NULL;}

        EW_MenubarManager * menuManager =appTool->GetMenubarManager();
        if(menuManager == NULL){return NULL;}

        PinModesEditor * ed = new PinModesEditor(molo,parent, context, gcm); 
        PinModesSheet * sheet = (PinModesSheet*)ed->GetSheet();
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
PinModesViewData::PinModesViewData(PSetupToolApp *app)
: TreeEditorViewData(app)
{
    m_num_sheet_rows = 1;
    m_num_sheet_cols = PMODE_NUM_COL;

}
PinModesViewData::~PinModesViewData()
{
}
/// helper function to get the pattern setup name from the tree
const char * PinModesViewData::GetContextName()
{
    const EW_Context* cxt = GetRootContext();
    if(cxt){return cxt->m_name;}
    return NULL;
}


const EW_Context * PinModesViewData::GetRootContext()
{
     if(m_context_datasource)
     {
        // the root is create directly by the tree house so it is really a tree_node
         tree_node * cxt_node =  m_context_datasource->get_root_node();
         if(cxt_node){return (const EW_Context*)cxt_node->get_data();}
     }
     return NULL;
}

EW_Context * PinModesViewData::MakeEditorContext() 
{
    return new PinModesRowContext(GetContextName(), this);
}



void PinModesViewData::defolder(tree_node *parent, EVO_PatSetup *psetup)
{
    // pin mode rows look like:
    //  (root) object name ===> pin mode editor  (this is our root for a psetup
    //  n  pin mode rows and pin groups

    // PatternListContext 
    if(psetup && parent && m_context_datasource)
     {
        SharedMemory::lock shmLock;

        int  num_main_rows = psetup->GetNumPinModesRows();
        for(int main_row = 0; main_row < num_main_rows; main_row++)
        {
            const char * pinString = psetup->GetPinModesRowCell( main_row, -1, EV_PM_BUSPIN, ev_ShowValue );

            if (psetup->PinModesContainsPinGroup(main_row)) // 117742 04-17-2008 AE 
            {
                tree_node * main_node = m_context_datasource->create_node ( TF_TREE_FOLDER, 
                                                   (void*)new PinModesRowContext(psetup->GetName(),this, pinString, main_row));

                m_context_datasource->into_folder_last( main_node, parent );  

                int num_sub_rows = psetup->GetNumPinModesSubRows(main_row);
                for(int sub_row = 0; sub_row < num_sub_rows; sub_row++)
                {
                    const char * sub_pinString = psetup->GetPinModesRowCell( main_row, sub_row, EV_PM_BUSPIN, ev_ShowValue );

                    tree_node * sub_node = m_context_datasource->create_node ( TF_TREE_FILE, 
                                             (void*)new PinModesRowContext(psetup->GetName(), this, sub_pinString,main_row, sub_row));

                    m_context_datasource->into_folder_last( sub_node, main_node );  
                }
            }
            else 
            {
                tree_node * main_node = m_context_datasource->create_node ( TF_TREE_FILE, 
                                         (void*)new PinModesRowContext(psetup->GetName(),this, pinString, main_row));
                m_context_datasource->into_folder_last( main_node, parent );  
            }            
        }
     }
}

void PinModesViewData::ReLoadViewData(const char *)
{
    EVO_PatSetup * psetup = NULL;
    const char * name = GetContextName();
    if(name)
    {
        psetup = (EVO_PatSetup*)TR_FindSymbol(name, EV_PAT_SETUP);
    }
    ReBuildViewData(psetup);

}


// we'll create a brand new house and load the object into that.
// when we've got the new house, we'll compare to the old house's visible list and open/close
// folders based on that.
void PinModesViewData::ReBuildViewData(EVO_PatSetup * psetup)
{
    context_tree_house * new_datasource = new context_tree_house();
    new_datasource->rebuild_visible(); // unravel threads.
    new_datasource->close_all_folders(); 

    // replace the current tree house with a new one
    context_tree_house *  old_datasource = GetDataSource();
    SetDataSource(new_datasource);
    new_datasource->Zap();

    SharedMemory::lock shmLock;
    if(psetup)
    {
        const char * name = psetup->GetName()?psetup->GetName():"";
        tree_node * parent = new_datasource->create_root (name);

        // we need this when the list is empty... other wise we don't know what the view
        // context is.
        parent->set_data((void*)new PinModesRowContext(name, this));

        if(psetup)
        {
            defolder(parent, psetup);
        }
    }
    if(old_datasource == NULL)
    {
        // this is the default
        new_datasource->close_all_folders(); 
        // make sure our object is opened it also does the rebuild
        OpenFolder(1);
    }
    else
    {
        // set it to s a known state
        new_datasource->close_all_folders(); 
        OpenFolder(1);

        int old_num = old_datasource->num_folders();
        int new_num = new_datasource->num_folders(); // how many folders are in internal cache

        if (old_num > 0 && new_num > 0) 
        {
            for(int ii = 0; ii < new_num ; ii++)
            {
                tree_node * new_folder = new_datasource->get_folder_node( ii ); // returns a folder from internal cache
                if(new_folder)
                {
                    PinModesRowContext * cxt = (PinModesRowContext*)new_folder->get_data();
                    if(cxt  == NULL)continue;
                    const char * new_pinRowStr = cxt->GetPinRowStr();
                    if(new_pinRowStr  == NULL)continue;

                    for(int jj = 0; jj < old_num; jj++)
                    {
                        tree_node * old_folder = old_datasource->get_folder_node( jj ); // returns a folder from internal cache
                        if(old_folder)
                        {
                             PinModesRowContext * old_cxt = (PinModesRowContext*)old_folder->get_data();
                             if(old_cxt  == NULL)continue;

                             const char * old_pinRowStr = old_cxt->GetPinRowStr();
                             if(old_pinRowStr  == NULL)continue;

                             // we now allow the user to have duplicates (they will be colored as an error).
                             if( strcmp(new_pinRowStr,old_pinRowStr) == 0 && cxt->GetMainRow() == old_cxt->GetMainRow())
                             {
                                 new_folder->set_state(old_folder->get_state());
                                 break; // done w/ this pattern row
                             }
                        }
                    }
                }
            }
        }
        new_datasource->rebuild_visible();

        delete old_datasource;
        old_datasource = NULL;
    }
}



// this is the application's browser data source. So we update the
// data and then tell the browser
void PinModesViewData::ContextChanged(const EW_Context * cxt)
{
    // create a node for our top object... is it a psetup or timeset
    EVO_PatSetup * psetup = NULL;
    if(cxt){ psetup = GetPSetupObject(cxt);}    
    ReBuildViewData(psetup);
}

void PinModesViewData::StoreView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_PIN_MODES_EDITOR){return;}
    PinModesEditor * pinModesEd = (PinModesEditor*)ed;

    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_num_sheet_rows = 1;
    m_num_sheet_cols = 3;

    if(pinModesEd)
    {
        Widget vsb = pinModesEd->GetVSB();
        if(vsb)
        {
            XtVaGetValues(vsb, XmNvalue, &m_vsb, NULL);
            if(m_vsb) m_vsb += 2; // header has two rows
        }
        Widget hsb = pinModesEd->GetHSB();
        if(hsb)
        {
            XtVaGetValues(hsb, XmNvalue, &m_hsb, NULL);
        }

        EditorSheet * sheet = pinModesEd->GetSheet();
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

void PinModesViewData::ApplyView(EW_Editor *ed)
{
    if(ed == NULL || ed->GetEditorType() != EW_PIN_MODES_EDITOR){return;}
    PinModesEditor * pinModesEd = (PinModesEditor*)ed;


    PinModesSheet * sheet = (PinModesSheet*)pinModesEd->GetSheet();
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
PinModesRowContext::PinModesRowContext(const char * name, PinModesViewData * sharedPinModesView,
                                       const char * pin_row_str, int main_row, int sub_row)
: TreeRowContext(name, EV_PAT_SETUP, EW_PIN_MODES_EDITOR, main_row, sub_row), 
     _sharedPinModesView(sharedPinModesView), m_pin_row_str(NULL)
{
    m_pin_row_str = SHStrDup(pin_row_str);
}

PinModesRowContext::~PinModesRowContext()
{
    if(m_pin_row_str)
    {
        delete [] m_pin_row_str;
        m_pin_row_str = NULL;
    }
}

//******************************************************************************
//
//     PinModesXmlParser
//
//******************************************************************************

PinModesXmlParser::PinModesXmlParser(PinModesSheet *sheet ) 
  : PSetXMLEvtHandler(sheet),
    m_pin_string(NULL)
{
}

PinModesXmlParser::~PinModesXmlParser()
{
  _sheet = NULL;
  if(m_pin_string)
  {
      delete [] m_pin_string;
      m_pin_string = NULL;
  }
}

/** 
    @param name  element tag name
    @param attrs  element attrbutes
*/
void PinModesXmlParser::OnStartElement(const XML_Char* name, const XML_Char** ) 
{
    if(!m_keep_going)
    {
        return;
    }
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
        m_sub_row = -1;
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
    }
    else if ( m_element.compare("Index") == 0 )
    {

    }
    else if ( m_element.compare ( "Pins" ) ==  0 )  
    {
        if(m_pin_string)
        {
            delete [] m_pin_string;
            m_pin_string = NULL;
        }
    }    
    else if ( m_element.compare ( "SubRow" ) ==  0 )  
    {
    }
}

/**  
    @param name  element tag name
 */
void PinModesXmlParser::OnEndElement(const XML_Char* )
{
   const char * nextElement = NULL;
   if(!m_keep_going)
   {
       return;
   }
    if ( m_element.compare ( "MainRow" ) ==  0 )  
    {
        m_sub_row = -1;
        if (m_main_row >= 0) m_main_row++;
        nextElement = "Rows";

        // prepare for the next main row
        PinModesSheet * pmsheet = (PinModesSheet*)_sheet;
        if (m_mode == 1) pmsheet->MoveCursorDown(); // advance the selection for pastes only
    }    
    else if ( m_element.compare ( "Mode" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )  
    {
    }
    else if ( m_element.compare ( "Pins" ) ==  0 )  
    {
        if(m_pin_string == NULL)
        {
            // then we need to zap the row
            _sheet->SetCellText(m_sheet_row, PMODE_PINS_COL, "", m_group_id, m_label);
        }
        nextElement = "MainRow";
    }    
    else if ( m_element.compare ( "SubRow" ) ==  0 )  
    {
        m_sub_row++;
        nextElement = "MainRow";
        m_sheet_row++;
    }
    else if ( m_element.compare("Index") == 0 )
    {
        nextElement = "SubRow";
    }
    else if (m_element.compareNChar("Col", 3)  ==  0)  
    {
        nextElement = "SubRow";
    }

    SetElement (nextElement); // clear the element name
}

/**  
    @param data  element data buffer, it will be a potentially a big 
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data
     
    And note, it will need white space removed. 
*/
void PinModesXmlParser::OnCharacterData(const XML_Char* data, int len)
{
  int nn = 0;
  char *tbuff = new char[len+1];
  memset(tbuff, 0, sizeof(char)*len+1);
  strncpy (tbuff, data, len); // capture the data

  removeWhiteSpace (tbuff); // remove what we dont need ...

  if (strlen (tbuff) == 0 ) 
    {
      delete [] tbuff;
      return;
    }

  if(!m_keep_going)
  {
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
    else if ( m_element.compare ( "Pins" ) ==  0 )  
    {
        if(m_pin_string)
        {
            delete [] m_pin_string;
            m_pin_string = NULL;
        }
        PinModesSheet* pmSheet = (PinModesSheet*)_sheet;
        m_pin_string = SHStrDup(tbuff);
        pmSheet->SetCellText(m_sheet_row, PMODE_PINS_COL, tbuff, m_group_id, m_label);
        pmSheet->ChangeEntryCell(m_sheet_row, PMODE_PINS_COL);// reset to the currently active cell

        psetToolApp->SetWatchCursor(True);

        // we only have to clear it on the undo as the paste set all the fields
        if (m_main_row >= 0 && m_mode == 0)pmSheet->ClearBlock(m_main_row);
    }    
    else if ( m_element.compare ( "SubRow" ) ==  0 )  
    {
    }
    else if ( m_element.compareNChar("Col", 3)  ==  0)  
    {
        EV_String id_string = m_element;
        id_string.removeHead(3);
        int col = atoi(id_string.getSafeString());

       // No matter how much you'd like to, we just can't use the spreadsheet's setcelltext
       // as the cells may not be visible. There is no specific undo record for these entries.
       // it is inferred from the SetCellText above.
       if (m_main_row >= 0)
       {
           PinModesSheet* pmSheet = (PinModesSheet*)_sheet;
           m_keep_going = pmSheet->SetField(m_main_row, col, m_sub_row, tbuff);
       }
    }

    delete [] tbuff;
    tbuff = NULL;
}

// sbadalya 152478 04-03-2014
//******************************************************************************
//
//      Instrument specefic pinmode dialog
//
//******************************************************************************
InstrModesDialog::InstrModesDialog(Widget mainWindow, EditorSheet *sheet, XtCallbackProc selCallback)
{
    CreateDialog(mainWindow);

    XtAddCallback(selectionBox, XmNokCallback, selCallback, XtPointer(sheet));
    XtAddCallback(selectionBox, XmNapplyCallback, selCallback, XtPointer(sheet));
}

InstrModesDialog::~InstrModesDialog()
{
}

void InstrModesDialog::CreateDialog(Widget parent)
{
    int ac;
    Arg args[52];

    ac = 0;
    XtSetArg(args[ac], XmNtitle, "Instrument specific pinmodes"); ac++;
    // Set min width/height
    XtSetArg(args[ac], XmNminWidth, 350); ac++;
    XtSetArg(args[ac], XmNbaseWidth, 0); ac++;
    XtSetArg(args[ac], XmNminHeight, 300); ac++;
    XtSetArg(args[ac], XmNbaseHeight, 0); ac++;
    Widget popupShell = XtCreatePopupShell("popupShell",
                                           xmDialogShellWidgetClass,
                                           parent,
                                           args,
                                           ac);

    ac = 0;
    XtSetArg(args[ac], XmNdialogType, XmDIALOG_PROMPT); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE ); ac++;
    XtSetArg(args[ac], XmNchildPlacement, XmPLACE_TOP); ac++;
    selectionBox = XmCreateSelectionBox(popupShell,
                                        (String) "selectionBox",
                                        args,
                                        ac);

    XtUnmanageChild(XmSelectionBoxGetChild(selectionBox, XmDIALOG_HELP_BUTTON));
    XtUnmanageChild(XmSelectionBoxGetChild(selectionBox, XmDIALOG_TEXT));
    XtUnmanageChild(XmSelectionBoxGetChild(selectionBox, XmDIALOG_SELECTION_LABEL));
    XtManageChild(XmSelectionBoxGetChild(selectionBox, XmDIALOG_APPLY_BUTTON));

    ac = 0;
    XtSetArg(args[ac], XmNtopAttachment,    XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNrightAttachment,  XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNleftAttachment,   XmATTACH_FORM); ac++;
    XtSetArg(args[ac], XmNshadowThickness, 0);ac++;
    XtSetArg(args[ac], XmNscrollingPolicy, XmAUTOMATIC); ac++;
    scrolledWindow = XmCreateScrolledWindow(selectionBox, (String) "scrolledWindow", args, ac);
    XtManageChild(scrolledWindow);

    ac = 0;
    rowColWidget = XmCreateRowColumn(scrolledWindow, (String) "rowColWidget", NULL, 0);
    XtManageChild(rowColWidget);

    XtAddEventHandler(selectionBox, StructureNotifyMask, False,
                      (XtEventHandler)InstrModesDialog::ResizeHandler, (XtPointer) this);
}

void InstrModesDialog::MakeComboBoxes()
{
    if (patSetupObj)
    {
        SharedMemory::lock shmLock;

        PMStrArray modes;
        bool ret = patSetupObj->GetPinModesInstrModes(mainRow, subRow, modes);
        if (ret)
        {
            Widget combo, text;
            int size = modes.size();
            int realIndex = 0;

            for (int index = 0; index < size; index++)
            {
                std::string instrument;
                std::string field;
                std::string value;

                if (UTL_InstrumentMode::ParseFullStr(modes[index], instrument, field, value))
                {
                    if (combosArray.size() <= realIndex)
                    {
                        Cardinal ac = 0;
                        Arg args[25];
                        char buf[25];

                        ac = 0;
                        XtSetArg(args[ac], XmNcomboBoxType, XmDROP_DOWN_LIST); ac++;
                        XtSetArg(args[ac], XmNarrowSpacing, 5);  ac++;
                        XtSetArg(args[ac], XmNitems, NULL); ac++;
                        XtSetArg(args[ac], XmNitemCount, 0); ac++;
                        XtSetArg(args[ac], XmNrightAttachment,  XmATTACH_FORM); ac++;
                        XtSetArg(args[ac], XmNleftAttachment,   XmATTACH_FORM); ac++;
                        sprintf(buf, "combo_%d", index);
                        combo = XmCreateComboBox(rowColWidget, (String) buf, args, ac);
                        XtAddCallback(combo, XmNselectionCallback, (XtCallbackProc) InstrModesDialog::UpdateSelectionCB, (XtPointer) NULL);

                        text = GetComboTxtWidget(combo);
                        XtVaSetValues(text, XmNuserData, realIndex, NULL );
                        XtAddCallback(text, XmNmodifyVerifyCallback, (XtCallbackProc) InstrModesDialog::SelectionChangeCB, (XtPointer) this);

                        combosArray.push_back(combo);
                    }
                    else
                    {
                        combo = combosArray[realIndex];
                    }

                    XtManageChild (combo);
                    realIndex++;

                    // init modesArray
                    InstrMode instrMode;
                    instrMode.instrument = instrument;
                    instrMode.field = field;
                    instrMode.value = value;

                    PMStrArray options;
                    if(patSetupObj->GetPinModesInstrModeValOptions(index, options))
                    {
                        for (int i = 0; i < options.size(); i++)
                        {
                            if (options[i] && *options[i])
                            {
                                instrMode.valOptions.push_back(options[i]);
                            }
                        }
                    }

                    modesArray.push_back(instrMode);
                }
            }

            InitComboBoxes();
        }
    }

    SetComboRequiredWidth();
    Disable(!modesArray.empty());
}

void InstrModesDialog::InitComboBoxes()
{
    int size = modesArray.size();
    if (size > combosArray.size()) { return; } // error

    XmString item;
    Widget comboBox;

    for (int index = 0; index < size; index++)
    {
        comboBox = combosArray[index];

        // delete all items
        XtVaSetValues(comboBox, XmNitems, NULL, XmNitemCount, 0, NULL );
        XmComboBoxUpdate(comboBox);

        int optSize = modesArray[index].valOptions.size();
        XtVaSetValues(comboBox, XmNvisibleItemCount, optSize, NULL);

        for (int optIndex = 0; optIndex < optSize; optIndex++)
        {
            item = XmStringCreate((char *) modesArray[index].valOptions[optIndex].c_str(), XmSTRING_DEFAULT_CHARSET);
            XmComboBoxAddItem(comboBox, item, optIndex + 1, True);
            XmStringFree(item);
        }

        item = XmStringCreate((char *) modesArray[index].value.c_str(), XmSTRING_DEFAULT_CHARSET);
        XmComboBoxSelectItem(comboBox, item);
        XmStringFree(item);
    }
}

void InstrModesDialog::ResetDialog()
{
    patSetupObj = NULL;
    mainRow = -1; subRow = -1;

    int size = modesArray.size();
    if (size > combosArray.size()) { return; } // error

    // hide all managed combos in array
    for (int index = 0; index < size; index++)
    {
        if (XtIsManaged(combosArray[index]))
        {
            XtUnmanageChild(combosArray[index]);
        }
    }

    modesArray.clear();
}

Widget InstrModesDialog::GetComboTxtWidget(Widget comboWidget)
{
    Widget txtWidget = NULL;
    if (XmIsComboBox(comboWidget))
    {
        XtVaGetValues(comboWidget, XmNtextField, &txtWidget, NULL);
    }

    return txtWidget;
}

void InstrModesDialog::SetComboRequiredWidth()
{
    if (combosArray.size() > 0)
    {
        static Widget clipWindow = NULL;
        if (clipWindow == NULL)
        {
            XtVaGetValues(scrolledWindow, XmNclipWindow, &clipWindow, NULL);
        }

        static const int rightOffset = 10;
        Dimension width = 0;
        XtVaGetValues(clipWindow, XmNwidth, &width, NULL);
        XtVaSetValues(combosArray[0], XmNwidth, width - rightOffset, NULL);
    }
}

Boolean InstrModesDialog::IsManaged()
{
    return XtIsManaged(selectionBox);
}

void InstrModesDialog::Show(EVO_PatSetup *psetup, int mRow, int sRow)
{
    ResetDialog();

    patSetupObj = psetup;
    mainRow = mRow;
    subRow = sRow;

    MakeComboBoxes();

    if(!IsManaged())
    {
        XtManageChild(selectionBox);
    }
}

void InstrModesDialog::Hide()
{
    if(IsManaged())
    {
        XtUnmanageChild(selectionBox);
    }
}

void InstrModesDialog::Disable(Boolean enable)
{
    XtSetSensitive(XmSelectionBoxGetChild(selectionBox, XmDIALOG_OK_BUTTON), enable);
    XtSetSensitive(XmSelectionBoxGetChild(selectionBox, XmDIALOG_APPLY_BUTTON), enable);
}

void InstrModesDialog::ResizeHandler(Widget w, XtPointer client, XEvent *event)
{
    InstrModesDialog *dlg = (InstrModesDialog *) client;
    if (dlg == NULL) { return; }

    switch( event->type )
    {
        case ConfigureNotify:
            {
                static const int minHeight = 100;
                Dimension height = 0;
                XtVaGetValues(dlg->scrolledWindow, XmNheight, &height, NULL);

                height = ((event->xconfigure.height - minHeight) > 0) ? event->xconfigure.height - minHeight : height;
                XtVaSetValues(dlg->scrolledWindow, XmNheight, height, NULL);

                if (dlg->modesArray.size() > 0)
                {
                    dlg->SetComboRequiredWidth();
                }
            }
            break;
        default:
            break;
    }
}

std::string InstrModesDialog::GetFullStr(int modeIdx, int valIdx)
{
    if (modeIdx < 0 || modeIdx > modesArray.size()) // error. out of range
    {
        return "";
    }

    std::string value;

    if (valIdx >= 0 && valIdx < modesArray[modeIdx].valOptions.size())
    {
        value = modesArray[modeIdx].valOptions[valIdx];
    }
    else
    {
        value = modesArray[modeIdx].value;
    }

    return GetFullStr(modeIdx, value.c_str());
}

std::string InstrModesDialog::GetFullStr(int modeIdx, const char *value)
{
    std::ostringstream strm;
    strm << modesArray[modeIdx].instrument << UTL_InstrumentMode::GetDelimiter()
         << modesArray[modeIdx].field << UTL_InstrumentMode::GetDelimiter() << value;

    return strm.str();
}

void InstrModesDialog::SelectionChangeCB(Widget textWidget, XtPointer clientData, XtPointer callData)
{
    XmTextVerifyCallbackStruct *cbs = (XmTextVerifyCallbackStruct *) callData;
    InstrModesDialog *dialog = (InstrModesDialog *) clientData;
    if (textWidget == NULL || dialog == NULL || cbs == NULL ||
        cbs->text == NULL || cbs->text->ptr == NULL) { return; }

    int index;
    XtVaGetValues(textWidget, XmNuserData, &index, NULL);

    std::string value;
    value.append(cbs->text->ptr, cbs->text->length);
    value = dialog->GetFullStr(index, value.c_str());

    Cardinal size = value.size();
    cbs->text->ptr = XtRealloc(cbs->text->ptr, size);
    cbs->text->length = size;
    strncpy(cbs->text->ptr, value.c_str(), size);
}

// Added to provide "RETURN" key press correct work (select item after RETURN)
void InstrModesDialog::UpdateSelectionCB(Widget comboWidget, XtPointer, XtPointer)
{
    if (comboWidget == NULL) { return; }

    char *selectedText = XmTextGetString(InstrModesDialog::GetComboTxtWidget(comboWidget));
    if (selectedText)
    {
        std::string instrument;
        std::string field;
        std::string value;

        if (UTL_InstrumentMode::ParseFullStr(selectedText, instrument, field, value))
        {
            XmString item = XmStringCreate((char *) value.c_str(), XmSTRING_DEFAULT_CHARSET);
            XmComboBoxSelectItem(comboWidget, item); // select item
            XmStringFree(item);
        }

        XtFree(selectedText);
    }
}

bool InstrModesDialog::GetInstrumentModes(std::string &str)
{
    str.clear();

    int size = modesArray.size();

    if (size > combosArray.size()) { return false; } // error

    bool changed = false;

    for (int index = 0; index < size; index++)
    {
        char *selectedText = XmTextGetString(InstrModesDialog::GetComboTxtWidget(combosArray[index]));

        if (selectedText)
        {
            if (changed == false && strcmp(selectedText, GetFullStr(index).c_str()) != 0)
            {
                changed = true;
            }

            if (!str.empty())
            {
                str += ", ";
            }

            str += selectedText;

            XtFree(selectedText);
        }
    }

    return changed;
}

