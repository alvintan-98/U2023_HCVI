////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1995 by TSETX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  TSETX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <X11/Xresource.h>
#include <Xm/MainW.h>
#include <Xm/CutPaste.h>

#ifndef _tool_frames_hxx_
#endif
#ifndef _PSETUP_TOOL_HXX
#include "psetup.hxx"
#endif
#ifndef _BROWSER_HXX_
#endif
#ifndef _motif_common_hxx_
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#endif

extern void init_trans_map();  // tag physical characteristics of the states in order to create transition zone
extern char trans_map[];
extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
const int LEVEL_QUANTA = 16;// size of our "folder" boxes
const int PSET_DEFAULT_MIN_COL_WIDTH = DEFAULT_COLUMN_WIDTH*3; // minimum column width we start with. Really want some
														       // thing other than the spreadsheet's default. otherwise
															   // you can't set it to something else
                                                               // DEFAULT_COLUMN_WIDTH is defined as 10
const int PSET_MAX_PIN_COL_WIDTH = 155; // approx 18 characters + the levels quanta


const char * get_value_string(Expr * ee)
{
    return ee ? ee->DisplayCell(ev_ShowValue) : "";
}
const char * get_expr_string(Expr * ee)
{
    return ee ? ee->DisplayCell(ev_ShowExpr) : "";
}

/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************
             
      C O N T E X T   S T U F F ------------ S t a r t s   H e r e !
             
**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/

/*
 * FUNCTION:    context_node 
 * PURPOSE:     provides means to delete the contents of the tree node properly
 */
context_node::context_node( char ntype, void* ndata, int weight )
: tree_node( ntype, ndata ), m_weight(weight)
{
}

/*
 * FUNCTION:    ~context_node 
 * PURPOSE:     provides means to delete the contents of the tree node properly
 *              without this, we can't delete the stuff inside the graybox!
 */
context_node::~context_node()
{  level = 0;
  folder_state = TF_TREE_FOLDER_NONE;
  selection=TF_SELECT_NO;
  style_set = 0;
  if ( data ) delete (EW_Context*)data;  data = NULL;
  data = NULL; 
  child = NULL;
  next = NULL;
  parent = NULL;
}

/*
 * FUNCTION:    report 
 * PURPOSE:     provides means to report the contents of the tree node properly
 */
void context_node::report()
{  
  fprintf ( stderr, "Node data = 0x%tX , TYp%c, LeV%d, STa%d SEL%d ", 
	    reinterpret_cast<uintptr_t>(data),  // 32_to_64_porting
	    (node_type == TF_TREE_FILE) ? 'n' : 'F',
	    level, 
	    folder_state, selection );

  if ( parent ) fprintf ( stderr, "Pa=0x%tX, ", reinterpret_cast<uintptr_t>(parent->get_data()) );  // 32_to_64_porting
  else  fprintf ( stderr, "Pa=NULL, " );
  if ( next )   fprintf ( stderr, "Nx=0x%tX, ", reinterpret_cast<uintptr_t>(next->get_data()) );   // 32_to_64_porting
  else  fprintf ( stderr, "Nx=NULL, " );
  if ( child )  fprintf ( stderr, "Ch=0x%tX", reinterpret_cast<uintptr_t>(child->get_data()) );   // 32_to_64_porting
  else  fprintf ( stderr, "Ch=NULL" );

  if ( data )
    {
      EW_Context *cxt = (EW_Context *)data;
      fprintf ( stderr, "\t Context 0x%tX, ", reinterpret_cast<uintptr_t>(cxt) );  // 32_to_64_porting
      cxt->DebugDump();
    }

  fprintf ( stderr, "\n" );
}

/*
 * FUNCTION:    create_node 
 * PURPOSE:     provides means to create a context_node in the tree house
 */
tree_node *context_tree_house::create_node ( char ntype, void* ndata )
{
  context_node *tn = new context_node ( ntype, ndata );  
  add_folder ( (tree_node*)tn ); // add it to the pile.
  return (tree_node*)tn;
}

// this is a special case where we want to unravel one of the weighted
void context_tree_house::unravel_weighted ( tree_node *what ) 
{
    tree_node *paren = get_parent_folder (what);
    if ( what != NULL )
    {
        if ( paren ) what->set_level ( paren->get_level() + 1 );
        else what->set_level ( 0 );
        append_visible (what);
    }
}

void context_tree_house::unravel ( tree_node *what ) 
{
    tree_node *paren = get_parent_folder (what);
    while ( what != NULL )
    {
        if ( paren ) what->set_level ( paren->get_level() + 1 );
        else what->set_level ( 0 );
        append_visible (what);

        // here's where we find out what the weight of this node is
        // this is sort of like a sheet overlay
        context_node * what_if = (context_node*)what;
        int weight = what_if->get_weight();
        tree_node * hidden = what;

        for(int nn = 1; nn < weight && hidden != NULL; nn++)
        {
            // first do the next n nodes as if they belong to 
            // this should put the overlayed nodes right next to the
            // main row
            if ( hidden->get_next() != NULL )
            {
                hidden = hidden->get_next();
                unravel_weighted ( hidden );
            }
        }

        // NOWwwww do the node's children
        if ( what_if->get_state() == TF_TREE_FOLDER_OPENED ) // walk into children 
        {
            tree_node *ch = what_if->get_child();
            if ( ch != NULL ) unravel ( ch );
        }

        // if the weight was 1, then what_if is still the what we came into
        // this loop iteration with. Otherwise it will be the last hidden.
        what = hidden->get_next();
    }
}



// cachetable is akin to a fully expanded spreadsheet
ViewSheetAdapter::ViewSheetAdapter()
{
} 

ViewSheetAdapter::~ViewSheetAdapter()
{ 
}             

void ViewSheetAdapter::ZapRow(int ss_row, int from_col, int to_col)
{
	int view_row = SSRowToView(ss_row);

	for(int col = from_col; col <= to_col; col++) 
	{
		ZapCell(view_row, col);
	}
}

//******************************************************************************
//
//      E   D   I   T   O   R   S   H   E   E   T
//
//******************************************************************************
void set_focused_cb(Widget w, XtPointer, XtPointer)
{
    if( w && XtIsSubclass( w, spreadsheetWidgetClass ) )
    {
        EditorSheet * sheet = NULL;
        XtVaGetValues(w, spreadsheetNinterface, &sheet, NULL);

        // FIXME: need to deal with loosing the focus... probably register an observer
        if (sheet == NULL)
        {
            return;
        }
        PSetupEditor * ed = (PSetupEditor *) sheet->GetEditor();
        if(ed == NULL)
        {
            return;
        }

        ed->SetLastSheet(sheet);
    }
}

EditorSheet::~EditorSheet()
{
    if( m_popup_menu )
    {
        delete m_popup_menu;
        m_popup_menu = NULL;
    }
    if( m_paste_handler )
    {
        delete m_paste_handler;
        m_paste_handler = NULL;
    }
}
int EditorSheet::CustomUndoPreApply(UndoOperation *uox)
{
    if ( uox )
    {
        // before we can apply the undo operation, make sure that the
        // following is true:
        PSetupEditor * ed = (PSetupEditor *)psetToolApp->GetActiveEditor();
        PSetupEditor * me = (PSetupEditor *)GetEditor();
        if(ed == NULL)
        {
            return (-1); // you don't have a visible editor so what 
                          // this is a programming error
        }

        // this will work for all but the timeset editor which needs to know if it needs to change context
        if(ed != me)
        {
            psetToolApp->BrowseToEditor(me->GetEditorType());
            if(psetToolApp->GetActiveEditor() != me)
            {
                return (-1); // can do this if we can be viewed.
            }
        }
        XmProcessTraversal( GetWidget(), XmTRAVERSE_CURRENT); // and sit in the corret widget
    }
    return (0); // let the operation continue

}

BaseSymbol * EditorSheet::GetEnvisionObject()
{
    SharedMemory::lock shmLock;
    EW_Context * cxt = _ew->GetContext();
    if( cxt == NULL )
    {
        return(NULL);
    }
    return(cxt->GetEnvisionObject());
}

ev_ExprDisplayMode EditorSheet::getDisplayMode()
{
    EW_Editor * ed = GetEditor();
    if(ed)
    {
        return ed->GetDisplayMode();
    }
    return ev_ShowValue;
}


EditorSheet::EditorSheet(EW_Editor* ed,Arg args[], Cardinal ac, Widget sheet, Gcm* gcm,
                         const char ** headings, int numRows, int numCols,
                         shHeadings row_heading_type)
:m_lastClick(0),m_clickRow(-1), m_clickCol(-1),  m_last_system_tc(0), m_popup_menu(NULL), 
m_setRow(-1), m_setCol(-1), _gcm(gcm), _ew(ed), m_paste_handler(NULL), m_freeze_col(0)
{
    Dimension width = 0;
    // determine the size of the sheet. That will be our initial column size
    // if this is too big or we have more than one column, then we'll update it
    // later when we know more. Of course, this measurement is in pixels.
    XtVaGetValues( sheet, XmNwidth, &width, NULL );
    SetDimensions(numRows,numCols);
    SetRowHeading( row_heading_type );

    ScrollHorizontally(0);
    if( headings )
    {
        SetColHeadings(headings);
    }
    else
    {
        SetColHeading( SH_NO_HEADING );
    }

    // first associate the spreadsheet interface (this object) 
    // with the sheet widget
    XtVaSetValues( sheet, spreadsheetNinterface, this,  NULL );

    // add the focus call back which will set the last spreadsheet
    // used for reference by the find string dialog and allow the main menus to determine 
    // which sheet to query for a particular editor (some editors have >1 sheets)
    XtAddCallback ( sheet, spreadsheetNfocusCallback, (XtCallbackProc)set_focused_cb, NULL );

    // associate the UI widgets with our column editor
    XtSetValues( sheet,args, ac);

    XtVaSetValues( sheet,  
                   spreadsheetNheadingFont, _gcm->get_font (GCM_CELL_FONT),
                   spreadsheetNboldHeadingFont, _gcm->get_font (GCM_CELL_FONT),
                   NULL);

    // add M2 mouse wheel support if vertical scrollbar is defined
    Widget vscrollBar = None;
    XtVaGetValues(sheet, spreadsheetNvScrollBar, &vscrollBar, NULL); 
    if(vscrollBar)
    {
       xmAddMouseEventHandler( sheet );
    }
}


void EditorSheet::ExpandAll(Boolean expand)
{
    EditorViewData * view = getViewData();
    if(view)
    {
        view->ExpandAll(expand);
        zapCache();
        SetObject();
    }
}


// make sure that the data fits into the boundary
// this means that we are not adding columns
Boolean EditorSheet::CanPasteClipboard() 
{
    int nrows = 0, ncols = 0;
    if( m_paste_handler )
    {
        if( m_paste_handler->ClipboardStats ( &nrows, &ncols ) )
        {
            int fromRow = -1, fromCol = -1, toRow = -1, toCol= -1;
            if( m_paste_handler->GetPasteBoundaries(nrows,ncols,fromRow, fromCol, 
                                                    toRow, toCol) )
            {
                // we're checking it here so we have a contextual user message 
                // note that these will be the number of rows selected when done. It
                // may not be the currently selected rows as we may have to added rows
                int num_rows_selected = (toRow - fromRow)+1;// convert from indices to count
                int num_cols_selected = (toCol - fromCol)+1;// convert from indices to count

                if( nrows != num_rows_selected || ncols != num_cols_selected )
                {
                    char msg[256];
                    sprintf(msg, "The clipboard data of %d row%s and %d column%s is not the same size or shape as the paste area.",
                            nrows, nrows>1?"s":"", 
                            ncols, ncols>1?"s":"");
                    AlertStatus(msg);
                }
                else if (( toRow >= NRows() && !CanAutoAddRow(fromRow, fromCol))
                        || ( toCol >= NCols()&& !CanAutoAddCol(fromRow, fromCol) ))
                {
                    AlertStatus("The adjusted paste area cannot extend beyond the borders of the spreadsheet.");
                }
                else
                {
                    return(True);
                }
            }
            else
            {
                AlertStatus("No paste area has been selected.");
            }
        }
        else
        {
            AlertStatus("There is no data in the clipboard to paste.");
        }     
    }
    return(False);
}

/// call the tool's pin finder dialog
void EditorSheet::invokePinFinder()
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app == NULL){return;}

    EW_Editor * ed = GetEditor();

    char *seed = GetEntryCellText();    
    app->ShowPinFinder(ed, seed);

    if(seed)
    {
        delete [] seed;
        seed = NULL;
    }    
}
void EditorSheet::UpdateStatus(const char * msg)
{
    EW_Application *  app = GetApplication();
    if(app){app->UpdateStatus(msg);}
}
void EditorSheet::AlertStatus(const char * msg)
{
    EW_Application *  app = GetApplication();
    if(app){app->AlertStatus(msg);}
}
EW_Application *  EditorSheet::GetApplication()
{
    EW_Editor * ed = GetEditor();
    if(ed){return ed->GetApplication();}
    return NULL;
}


// 100464 11-15-2005 MEM
void EditorSheet::EntryCellChange(int, int)
{
    UpdateStatus("");
}

Boolean EditorSheet::SetObject(int suppressRedraw)
{
    // 100903 06-09-2005 MEM need to report if the structure has changed.
    Boolean structure_changed = calculate_internals(); // causes any internal data structures to be recalculated

    int num_obj = GetNumOfDisplayRows();
    int num_ss = NRows();

    // 100903 06-09-2005 MEM need to report if the structure has changed.
    if( num_obj != num_ss )
    {
        structure_changed = True;
    }

    if( num_obj > num_ss )
    {
        // we must grow by adding rows at the end
        int nInsertedRows = num_obj - num_ss;
        InsertRows(nInsertedRows, num_ss, False, 0, NULL, True);
    }
    else if( num_obj < num_ss )
    {
        // we must shrink 
        int nDeletedRows = num_ss - num_obj;

        // be sure to leave at LEAST 1 row:
        nDeletedRows -= (num_obj == 0)?1:0;

        if( nDeletedRows > 0 )
        {
            DeleteRows(nDeletedRows, 0, False, 0, NULL, True);
        }
    }
    // otherwise, there is no need to adjust the spreadsheet
    num_obj = GetNumOfDisplayCols();
    num_ss = NCols();

    // 100903 06-09-2005 MEM need to report if the structure has changed.
    if( num_obj != num_ss )
    {
        structure_changed = True;
    }

    if( num_obj > num_ss )
    {
        // we must grow by adding cols at the end
        int nInsertedCols = num_obj - num_ss;
        InsertCols(nInsertedCols, num_ss, False, 0, NULL, True);
    }
    else if( num_obj < num_ss )
    {
        // we must shrink
        int nDeletedCols = num_ss - num_obj;

        // be sure to leave at LEAST 1 col:
        nDeletedCols -= (num_obj == 0)?1:0;

        if( nDeletedCols > 0 )
        {
            DeleteCols(nDeletedCols, 0, False, 0, NULL, True);
        }
    }
    // otherwise, there is no need to adjust the spreadsheet

    // allow the derived classes to make updates to their
    // column widths if desired.
    adjustColumns(suppressRedraw);
    adjustRows(suppressRedraw);

    // now do the redraw unless we've chosen not to
    if( !suppressRedraw )
    {
        RedrawAll();
    }

    // 100903 06-09-2005 MEM need to report if the structure has
    // changed.
    return(structure_changed);
}
/*
 * FUNCTION:    AdvanceSeekCell
 * PURPOSE:     advances the seek position based upon the value of the search 
 *              direction. This function interacts with NextSeekPosition to 
 *              properly skip multiple finds in a single cell.
 */
void EditorSheet::AdvanceSeekCell( int dir )
{
    if( seek_right != INT_MAX )
    {
        if( !dir )
        {
            seek_pos = SEARCH_CELL_END;
        }
        else
        {
            seek_pos = SEARCH_CELL_BEGIN;
        }
    }
}
/*
 * FUNCTION:    ResetSeekPosition
 * PURPOSE:     overrides the spreadsheet interface's ResetSeekPosition so
 *              that the start position is at the entry cell.
 */
void EditorSheet::ResetSeekPosition()
{
    seek_row = 0;
    seek_col = 0;

    // if the entry cell is set, then seek_row and seek_col
    // will be updated with the current coordinates. Otherwise,
    // EntryCell doesn't touch them and we'll start at (0,0)
    EntryCell( seek_row, seek_col );
    seek_pos=0;    // seed current locus
    seek_top=0;    // limit range top
    seek_bottom = INT_MAX; // limit range bottom
    seek_left=0;   // limit range left side
    seek_right= INT_MAX;   // limit range right side
}


void EditorSheet::SetDisplayMode(int suppressRedraw) 
{
    if( !suppressRedraw )
    {
        RedrawAll();
    }
}

// returns True if the cell has been clicked on again
// within the double click time
Boolean EditorSheet::is_double_click(int row, int col, Time currentTime)
{
    if( currentTime <= (m_lastClick + 
                        XtGetMultiClickTime(XtDisplay(GetWidget()))) )
    {
        // find out if we clicked in the same cell before (we only 
        // get this call if it was a mixed cell) we do the double
        // click spawn
        if( m_clickRow == row && m_clickCol == col )
        {
            // we truely have a double click 
            m_lastClick = 0; // prevent a triple click!
            m_clickRow = -1;
            m_clickCol = -1;
            return(True);
        }
    }
    m_lastClick = currentTime;
    m_clickCol = col;
    m_clickRow = row;
    return(False);
}


void EditorSheet::DrawCell(int row, int col)  
{
    Widget wid = GetWidget();  
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(row, col);  
    int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
    SHStyleData stylen;
    GetCellLocation(row, col, left, top, right, bottom);
    GetCellStyleData ( row, col, &stylen );

    XSetForeground ( display, gc, stylen.background ); // clear!
    XFillRectangle ( display, window, gc, left, top, (right-left), (bottom-top));

    // determine what icon to draw for the cell
    Pixmap pm = None;
    BaseSymbol* obj = getCellObject(row, col);
    if( obj )
    {
        SharedMemory::lock shmLock;
        ev_type ty = obj->GetType();
        pm = GetPixMap(ty);
    }
    else
    {
        Expr * ee = getCellExpr(row, col);
        if( ee )
        {
            SharedMemory::lock shmLock;
            pm = GetPixMap(ee->GetFundementalType());
        }
    }
    if( pm != None && window > 0 )
    {
        XCopyArea( display, pm, window, gc,
                   0, 0, 16, 16, left, top );  // do icon
    }
}


Pixmap EditorSheet::GetPixMap(ExprFundementalType )
{
#if 0 // FIXME: will these sheets have pixmaps?
    switch( etype )
    {

        // 103463 09-21-2005 MEM
        case EXPR_PIN:
            return(pin_pix);

        case EXPR_ENUM:
            return(enum_expr_pix);

        case EXPR_BOOLEAN:
            return(boolean_expr_pix);
    }
#endif

    return(None);

}

// given the row, go find out what type the object represents
// and return the corresponding pixmap
Pixmap EditorSheet::GetPixMap(ev_type ) 
{
#if 0 // FIXME: will these sheets have pixmaps?

    switch( ty )
    {
        case EV_MASK:
            return(mask_object_pix);
        case EV_LEVELS :
            return(levels_object_pix);
        case EV_MICRO_FLOW :
            return(uflow_object_pix);
        case EV_PIN_STATE :
            return(pinstate_object_pix);
        case EV_PAT_SEQ :
            return(patseq_object_pix);
        case EV_MSD_OBJ : 
            return(msd_object_pix);
        case EV_LOADBOARD:
            return(adapter_board_pix);
        case EV_PIN_GROUP:
            return(pin_groups_pix); 
        case EV_PIN_TYPE:
            return(pin_type_pix);
        case EV_AXIS:
            return(axis_object_pix);
        case EV_CALIBRATION:
            return(calibration_pix);
        case EV_PSET:
        case EV_PARAM:
            return(spec_pix);
        case EV_PLOT:
            return(plot_pix);
        case EV_ETEST:
            return(test_pix);
        case EV_TRIGGER:
            return(trigger_pix);
        case EV_PIN:
            return(pin_pix);
        case EV_LOG:
            return(log_pix);

            // 105401 02-02-2006 MEM
        case EV_WAVEFORM_TABLE:
            return(wav_object_pix);
            // 100454 06-27-2005 MEM
        case EV_MEMORY_BITMAP:
            return(mem_bitmap_pix);

        case EV_THREAD:
            return(thread_pix);
    }
#endif

    return(None);
}

// 100454 06-27-2005 MEM
int EditorSheet::getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height)
{
    if( pm != None )
    {
        Window ignore;
        int x = 0, y = 0;
        unsigned int border = 0, depth = 0;

        // XGetGeometry returns a status of 0 on failure
        if( XGetGeometry(XtDisplay(GetWidget()),
                         pm, &ignore, &x, &y, width, height, &border, 
                         &depth ) )
        {
            return(0);
        }
    }
    return(-1);
}

Boolean EditorSheet::MouseEvent (int row, int col, XEvent *event)
{
    switch( event->type )
    {
        
        case ButtonPress:
            if( event->xbutton.button == 1 && is_double_click(row, col, event->xbutton.time) )
            {
                // we truely have a double click so we need to spawn the
                // corresponding tool
                SpawnTool(row, col);
            }
            else if( event->xbutton.button == 3 )
            {
                PostBGMenu(row, col, event );
            }
            break;
        default:
            break;
    }
    return(True);
}


void EditorSheet::SpawnTool(int row,int col)
{
    Expr * expr_ptr = getCellExpr(row,col);
    if( expr_ptr && expr_comm )
    {
        expr_comm->examine_object( expr_ptr );
        psetToolApp->SetWatchCursor(True);
    }
    else AlertStatus("There is no expression in this cell to examine.");
}

Boolean EditorSheet::IsCellWriteable(int row, int col)
{
    Boolean is_selectable = False;
    SHStyleData style;
    memset(reinterpret_cast<void*>(&style), 0, sizeof(SHStyleData));

    FetchCellStyle( row, col, &style);

    return(!((Boolean)(style.flagsToSet & (SH_READ_ONLY | SH_NO_SELECT | SH_NO_TEXT_EDIT)) 
             || (style.baseStyle == (int)SH_STY_READ_ONLY)));
}


// this works for both "selectable" and writable but may be
// a bit poorly named
Boolean EditorSheet::IsCellSelectable(int row, int col)
{
    Boolean is_selectable = False;
    SHStyleData style;
    memset(reinterpret_cast<void*>(&style), 0, sizeof(SHStyleData));

    FetchCellStyle( row, col, &style);

    return(!((Boolean)(style.flagsToSet & (SH_READ_ONLY | SH_NO_SELECT)) 
             || (style.baseStyle == (int)SH_STY_READ_ONLY)));
}

char *EditorSheet::FetchCellText(int row, int col, Boolean useValue, Boolean) /*isCellOp*/
{
    ev_ExprDisplayMode displayMode = !useValue ? ev_ShowExpr : getDisplayMode();

    if (row < 0 || col < 0)
        return(SHStrDup(NULL));

    return(SHStrDup(getCellObjectText(row, col,displayMode)));
}

// 100088 5-11-2005 MEM heres where the work gets done. This function is responsible
// for adding the text to the object and updating the spreadsheet dimensions using the
// sheet's storeCellText function (same one that StoreCellText calls. In addition, this
// function must create a custom undo. 
void EditorSheet::got_object_string(int , int , char * , ev_type )
{
#if 0 // FIXME: should work off of context
    TR_DEBUG0 ( TEST_TOOL, BIT_10, 0, "got_object_string () " );

    // you have to have something... don't you?
    EVO_Test * tobj = get_test();
    const char *oldText = getCellObjectText(row,col, ev_ShowExpr);

    // we won't be clearing text this way... We also won't go through the
    // trouble if old matches new.
    if( (object_name == NULL || *object_name == '\0')
        || (strcmp(EV_NS(oldText), EV_NS(object_name)) == 0) )
    {
        return; // don't do anything in this case
    }
    // make a copy of the oldText b/c its going away
    char * safe_got = SHStrDup(oldText);

    // send it through and let the sheet internals deal with the data
    // note that this will go into the undo buffer
    if( tobj && storeCellText(row, col, object_name, object_type) )
    {
        // ok, the string is in and any updating to the dimension has 
        // been done now we need to create an undo record. Note that  
        // we only have to go through all of this b/c we may have needed 
        // to create an object. There was no other way to do that with 
        // out having to create a custom undo operation....although,  
        // we're really just going to do the same thing that the 
        // SetCellText uses and let undo/redo take it from there

        // b/c we may have created something other than what was sent 
        // in, we have to get the new text also
        const char *newText = getCellObjectText(row,col, ev_ShowExpr);


        undoList->AddOp(new enterUndoOp((_SpreadsheetRec*)GetWidget(), 
                                        row+1, col+1, // coded w/in terms of ss internals
                                        newText, safe_got, 
                                        UndoList::GetUndoGroupID(), 
                                        LABEL_WITH_CONTENT));
    }
    delete [] safe_got;
    safe_got = NULL;
#endif
}

// Separate out how we get to the whole setting of cell text and updating the size
// of the spreadsheet. This allows us to implement this complex set of behaviors in
// one place 100088 5-11-2005 MEM
Boolean EditorSheet::StoreCellText(int row, int col, const char *text, Boolean isCellOp, 
                                   SHUndoEvent* shEvent)
{
    Boolean rval = False;
    int previous_rows = GetNumOfDisplayRows();
    int previous_cols = GetNumOfDisplayCols();

    const char *got = getCellObjectText(row, col, ev_ShowExpr); // VG-UTT
    if( (got == NULL || *got == '\0')  && (text == NULL || *text == '\0') ) // object string is NULL, 
        return(True); // and the entered string == "", just return, dont tell the object

    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if( ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text 
        if( !isCellOp && strcmp ( got, text ) == 0 ) //have contents, current and new equal contents
            return(True); // just return, there is no change, do not tell the object.

    rval = storeCellText(row, col, text, isCellOp, shEvent);

    if( rval )
    {
        m_setRow = row; // last successful row sent to StoreCellText for enterUndoOperation
        m_setCol = col;// last successful col sent to StoreCellText for enterUndoOperation

        int post_rows = GetNumOfDisplayRows();
        int post_cols = GetNumOfDisplayCols();
        // Note that our calls are not the undo type. This is because
        // we will do this additional operation on the spreadsheet 
        // whenever/however StoreCellText gets called. Thus, the
        // insert/delete will occur under the text change editing 
        // so no need for groupid
        if( post_rows != NRows() )
        {
            // number of object rows changed
            if( NRows() > post_rows )
            {
                // we've lost milage
                // first approximation of what to delete
                int nDeletedRows = NRows() - post_rows;

                // determine where to make the cut. this is important
                // b/c ss will not delete if we don't keep the starting
                // point + nDeletedRows < total rows 
                int atRow = (row < post_rows)? row : NRows() - nDeletedRows;

                // be sure to leave at LEAST 1 row or SS goes boom boom
                nDeletedRows -= (post_rows == 0)?1:0;

                // don't try to delete 0 rows
                if( nDeletedRows > 0 )
                {
                    DeleteRows(nDeletedRows, atRow, False);
                }
            }
            else
            {
                InsertRows(post_rows - NRows(), row, False);
            }
        }

        if( post_cols != NCols() )
        {
            // number of object columns changed
            // find out how and do what you must
            // to make it right again.
            if( NCols() > post_cols )
            {
                // we've lost milage
                // first approximation of what to delete
                int nDeletedCols = NCols() - post_cols;

                // determine where to make the cut. this is important
                // b/c ss will not delete if we don't keep the starting
                // point + nDeletedCols < total columns
                int atCol = (col < post_cols)? col : NCols() - nDeletedCols;

                // be sure to leave at LEAST 1 col or SS goes boom boom
                nDeletedCols -= (post_cols == 0)?1:0;

                // don't try to delete 0 rows
                if( nDeletedCols > 0 )
                {
                    DeleteCols(nDeletedCols, atCol, False);
                }
            }
            else
            {
                InsertCols(post_cols - NCols(), col, False);
            }
        }
    }
    return(rval);
}


/*
 * FUNCTION:    getVisibleBoundary
 * PURPOSE:     returns True if something is visible and returns the from and
 *              to cell boundary coordinates. If nothing is visible, it returns
 *              False.
 */
Boolean EditorSheet::getVisibleBoundary(int &fromRow, int &fromCol, int &toRow, int &toCol,
                                        int offset_x, int offset_y)
{
    int x = 5, y = 5;
    Dimension width = 17;
    Dimension height = 17;
    Widget h_scrollBar = NULL;
    Widget v_scrollBar = NULL;

    // get height and width of the widget
    XtVaGetValues ( GetWidget(), XmNwidth, &width, XmNheight, &height, 
                    spreadsheetNhScrollBar, &h_scrollBar,
                    spreadsheetNvScrollBar, &v_scrollBar, NULL );

    // get the first xy coords
    if( !XYToCell(x+offset_x, y+offset_y, fromRow, fromCol) )
    {
        return(False);
    }

    x = width - 6;
    y = height - 6;

    // get the second xy coords
    if( !XYToCell(x, y, toRow, toCol) )
    {
        int rows = NRows()-1;
        int cols = NCols()-1;
        int left = 0, top = 0, right = 0, bottom = 0;
        int rr = 0, cc = 0;

        // check if we over extended the rows.
        if( GetCellLocation(rows, cols, left, top, right, bottom) )
        {

            // since the last row,col is visible, then we know this is
            // the end, just use these as our boundary.
            toRow = rows;
            toCol = cols;
        }
        else
        {
            int hs = 0, vs = 0;

            // put these back to the full number
            cols++;
            rows++;

            // this means that the last column OR the last row is not visible.
            // we'll have to fish out the scroll positions and then do some 
            // math

            // first get the values of the scrollbars in pixels. These are the
            // pixels in the whole world. That is, they are the pixels for our
            // spreadsheet in the parent's coordinate systme... we'll have to
            // make a mapping.
            if( h_scrollBar )
            {// sideways
                XtVaGetValues ( h_scrollBar, XmNvalue, &hs, NULL);
            }
            if( v_scrollBar )
            { // up/down
                XtVaGetValues ( v_scrollBar, XmNvalue, &vs, NULL);
            }

            // fish out the height and width arrays from our spreadsheet to help
            // us with the mapping
            int * wid_array = new int [cols];
            if( wid_array == NULL )
            {
                return(False);
            }
            for( cc = 0; cc < cols; cc++ )
            {
                wid_array[cc] = 0;
            }
            int * hgt_array = new int [rows];
            if( hgt_array == NULL )
            {
                delete [] wid_array;
                return(False);
            }
            for( rr = 0; rr < rows; rr++ )
            {
                hgt_array[rr] = 0;
            }

            // get the row heights and column width arrays so that we know the
            // dimensions for each cell
            GetRowHeights(hgt_array, 0, INT_MAX);
            GetColWidths(wid_array, 0, INT_MAX);

            // this is the beginning of making the mapping
            x = 0;
            y = 0;
            int border_offset = 3;  // 1 pixel for each side of the cell (2)
                                    // 1 pixel for the separator.

            // Locate the row where the scroll bar pixel would be.
            for( rr = 0; rr < rows && y < vs; rr++ )
            {
                y += hgt_array[rr] + border_offset;
            }
            // Locate the column where the scroll bar pixel would be.
            for( cc = 0; cc < cols && x < hs; cc++ )
            {
                x += wid_array[cc] + border_offset;
            }
            // prepare for counting
            y = 0;
            x = 0;

            // Now, this is where we start our counting. we cycle through each
            // of the remaining row heights until we have gone all the way through
            // the list (until we have a window full)
            for( ; rr < rows && (y < height - 6); rr++ )
            {
                y += hgt_array[rr] + border_offset;
            }
            // we cycle through each of the remaining column widths until we 
            // have gone all the way through the list (until we have a window 
            // full)
            for( ; cc < cols && (x < width - 6); cc++ )
            {
                x += wid_array[cc] + border_offset;
            }

            // now clean- up before we forget!
            delete [] wid_array;
            delete [] hgt_array;

            // prune off any extra to be sure to be with-in the window
            if( x > width )
            {
                x = width - 6;
            }
            if( y > height )
            {
                y = height - 6;
            }

            // now that the math is all done, ask the spreadsheet if (x,y) is in
            // it and if so, to what row and column pair does it correspond.
            if( !XYToCell(x, y, toRow, toCol) )
            {
                return(False);
            }
        }
    }
    return(True);
}


BaseSymbol * EditorSheet::findProposedObject(const char * name)
{
    BaseSymbol *bb = TR_FindSymbol(name);
    if( !bb )
    {
        char * buffer = new char[ strlen(name) 
                                  + strlen(" is not the name of a valid object name.") 
                                  + 32];
        sprintf(buffer, "%s is not the name of a valid object name. ESC to cancel.", name);
        AlertStatus( buffer ); 
        delete [] buffer;
    }
    return(bb);
}


const char * EditorSheet::getName(BaseSymbol *bs)
{
    const char * name = NULL;
    if( bs ){name = bs->GetName();}
    return(name);
}

/// Get the context for the visible spreadsheet row
const EW_Context * EditorSheet::getRowContext(int ss_row)
{
    EditorViewData * view = getViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return NULL;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){return view->GetRowContext(view_row);}
    return NULL;
}


void EditorSheet::openFolder(int ss_row)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){view->OpenFolder(view_row);}
}

void EditorSheet::closeFolder(int ss_row)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){view->CloseFolder(view_row);}
}

/// Sets the file's selected state
void EditorSheet::setRowFileSelectState(int ss_row, char value)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){view->SetRowFileSelectState(view_row, value);}
}

/// Get whether the file is selected returns
/// TF_SELECT_NO if error
char EditorSheet::getRowFileSelectState(int ss_row)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return TF_SELECT_NO;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){return view->GetRowFileSelectState(view_row);}
    return TF_SELECT_NO;
}

/// Get whether the folder is open or closed. returns
/// TF_TREE_FOLDER_NONE if error
char EditorSheet::getRowFolderState(int ss_row)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return TF_TREE_FOLDER_NONE;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){return view->GetRowFolderState(view_row);}
    return TF_TREE_FOLDER_NONE;
}

/// Get whether the item indentation level. returns
/// -1 if error
int EditorSheet::getRowNodeLevel(int ss_row)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return -1;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){return view->GetRowNodeLevel(view_row)-1;}
    return -1;
}

/// returns EW_BLANK_EDITOR if error
EW_TYPE EditorSheet::getRowEditorType(int ss_row)
{
    EditorViewData * view = getViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return EW_BLANK_EDITOR;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view)
    {   const EW_Context * cxt = view->GetRowContext(view_row);
        if(cxt){return cxt->m_editor_type;}
    }
    return EW_BLANK_EDITOR;
}

char EditorSheet::getRowNodeType(int ss_row)
{
    TreeEditorViewData * view = getTreeViewData();
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return TF_TREE_NA;}
    int view_row = adapter->SSRowToView(ss_row);
    if(view){return view->GetRowNodeType(view_row);}
    return TF_TREE_NA;
}

void EditorSheet::Freeze()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;

    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No columns are selected.");
            return;
        }
    }

    Freeze(fromCol);
}

void EditorSheet::Freeze(int ss_col)
{
    if(ss_col >= m_freeze_col)
    {
        SetScrollCol(ss_col+1);
    }
}

void EditorSheet::UpdateDisplay()
{
    SetObject(True); 
}

// zap the cache
void EditorSheet::zapCache()
{
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return;}

    adapter->Zap();
}
void EditorSheet::FlushContents(Boolean suppressRedraw) 
{
    zapCache();
    if( !suppressRedraw ){RedrawAll();}
}
void EditorSheet::OpenAllFolders()
{
    TreeEditorViewData * view = getTreeViewData();
    if(view) {view->OpenAllFolders();}
    
    UpdateDisplay(); // we want to see the new structure
    FlushContents(); // we need new data in the cache
}
void EditorSheet::CloseAllFolders()
{
    TreeEditorViewData * view = getTreeViewData();
    if(view) {view->CloseAllFolders();}

    UpdateDisplay(); // we want to see the new structure
    FlushContents(); // we need new data in the cache
}

/// this assumes that ss_row is a main row.
Boolean EditorSheet::UndoFolderState(Boolean openIt, int ss_row)
{
    Boolean was_toggled = False;
    int folder_state = getRowFolderState(ss_row);
    if(!openIt && folder_state == TF_TREE_FOLDER_OPENED)
    {
        // if it was open, then close it
        closeFolder(ss_row);
        was_toggled = True;
    }
    else if(openIt && folder_state == TF_TREE_FOLDER_CLOSED)
    {
        // it was closed, so open it
        openFolder(ss_row);
        was_toggled = True;
    }

    if (was_toggled)
    {
        Unselect(); // clear any selection
                    // we have to dump the cache and redraw
        UpdateDisplay(); // we want to see the new structure
        FlushContents(); // we need new data in the cache

        int main_row = getMainRow(ss_row);
        setMainRow(main_row);                                             
    }
    return was_toggled;
}

UndoList * EditorSheet::getUndoList()
{
    PSetupToolApp * app = (PSetupToolApp*)GetApplication();
    if(app)
    {
        return app->GetUndoList();
    }
    return NULL;
}

/*
 * FUNCTION:    toggle_folder_state
 * PURPOSE:     Toggle the state of the folder if user clicks on it.
 * RETURNS:     WAS_NOTHING if not handled
 * RETURNS:     WAS_TOGGLED if it was a folder and was toggled
 * RETURNS:     WAS_DOUBLE_CLICKED if it was on a non folder and double clicked
 * RETURNS:     WAS_SELECTED the even was with in the hot spot, but it was a no op
 */
int EditorSheet::toggle_folder_state ( int ss_row, int ss_col, XEvent* event )
{
    int what_happened = WAS_NOTHING; // we just selected
    if(event == NULL){return what_happened;}

    int x = 0;
    int y = 0;
    Time event_time = 0L; // Time is an unsigned int

    if(event->type == ButtonPress)
    {
        x = event->xbutton.x;
        y = event->xbutton.y;
        event_time = event->xbutton.time;
    }
    else 
    {
        // all I handle right now are button events
        return what_happened;
    }
    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
    getToggleArea(ss_row, ss_col, from_x,  from_y,  to_x, to_y);

    // if inside toggle area
    if (event && is_inside(from_x, from_y, to_x, to_y, x, y))
    {
        // if toggle
        if(columnToggles(ss_col) && getRowNodeType(ss_row) == TF_TREE_FOLDER)
        {
            Boolean openIt = False;
            
            // if it was open, then close it
            if(getRowFolderState(ss_row) == TF_TREE_FOLDER_OPENED)
            {
                closeFolder(ss_row);
                openIt = False;
            }
            else 
            {
                // it was closed, so open it
                openFolder(ss_row);
                openIt = True;
            }

            UndoList * sharedUndoList = getUndoList();
            if(sharedUndoList)
            {
                editorCommandOp * op = new editorCommandOp( openIt ? ED_OP_OPEN_FOLDER:ED_OP_CLOSE_FOLDER, this, NULL, 
                                                            0, openIt ? "Open Folder":"Close Folder");
                op->SetContextInfo1(ss_row);
                sharedUndoList->AddOp(op,  False);
            }

            what_happened = WAS_TOGGLED; 
        }
        else 
        {
            // not doing the selection toggle on the double click under
            // the premise you selected on the first click
            if(is_double_click(ss_row, ss_col, event_time))
            {   
                what_happened = WAS_DOUBLE_CLICKED; 
            }
            else
            {
                // toggle the file selection
                if ( getRowFileSelectState(ss_row) == TF_SELECT_YES) 
                {
                    setRowFileSelectState(ss_row,TF_SELECT_NO);
                }
                else 
                {
                    setRowFileSelectState(ss_row,TF_SELECT_YES);
                }
                what_happened = WAS_SELECTED; 

            }
        }
    }
    return( what_happened );
}

void EditorSheet::getCellToggleOffset(int ss_row, int, int& fromOffset, int& toOffset)
{
    int level = getRowNodeLevel(ss_row);
    level = level<0?0:level;

    fromOffset = (LEVEL_QUANTA * level) + 1;
    toOffset = LEVEL_QUANTA - 2;
}

// get the 2 points the define the tree's toggle rectangle for this cell
void EditorSheet::getToggleArea( int ss_row, int ss_col, int& from_x,  
                                  int& from_y,  int& to_x, int& to_y )
{
    int left = 0, top = 0, right = 0, bottom = 0, fromOffset=0, toOffset = 0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    TR_DEBUG6 ( PSET_TOOL, BIT_8, 0, 
                 "EditorSheet::getToggleArea(%d, %d) = left %d, top %d, right %d, bottom %d",
                 ss_row, ss_col, left, top, right, bottom);

    getCellToggleOffset(ss_row, ss_col, fromOffset, toOffset);

    // the old way
    from_x  = left + fromOffset;
    to_x    = from_x + toOffset;

    // to move the square around you also have to get the text and the mouse events agreeing.
    // this didn't seem high ROI
    int height = LEVEL_QUANTA; // forced to only do the old way for now

    if( height <= LEVEL_QUANTA)
    {
        to_y  = top +  LEVEL_QUANTA;
        from_y  = top;
    }
    else
    {
        int border = (height - LEVEL_QUANTA)/2;
        from_y  = top + border;
        to_y  = bottom - border;
    }
    TR_DEBUG6 ( PSET_TOOL, BIT_8, 0, 
                "EditorSheet::getToggleArea(%d, %d) = (%d,%d) to (%d, %d)",
                ss_row,ss_col, from_x, from_y, to_x, to_y);

}

EW_TYPE EditorSheet::GetEditorType()
{
    PSetupEditor * ed = (PSetupEditor *)GetEditor();
    return ed->GetEditorType();
}

/**
* First does a deep copy of the selected main rows and then clears the selected main rows by 
* calling clearDeepSelection.
* 
* @param fromRow Starting spreadsheet row.
* @param toRow   Ending spreadsheet row.INCLUDES toRow
*/
void EditorSheet::DeepCutToClipboard(int fromRow, int toRow)
{
    psetToolApp->SetWatchCursor(True);
    DeepCopyToClipboard(fromRow, toRow);
    psetToolApp->SetWatchCursor(True);

    clearDeepSelection(fromRow, toRow, "Cut");
    psetToolApp->SetWatchCursor(False);
    Unselect();
}
int EditorSheet::GetGroupId()
{
    if(undoList)
    {
        return undoList->GetUndoGroupID();
    }
    return -1;
}
/**
 * Provides the framework for a multiple row deep clear..
 * 
 * @param fromRow Starting spreadsheet row
 * @param toRow   Ending spreadsheet row. includes toRow
 * @param label   This is the undo label
 */
void EditorSheet::clearDeepSelection(int fromRow, int toRow, const char * label)
{
    int fromMainRow = -1;
    int toMainRow = -1;

    if (!getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
    {
        return;
    }

    int groupId = undoList->GetUndoGroupID();
    toMainRow++;

    // I can't actually use storecelltext here b/c the data may not be currently visible in
    // the spreadsheet -- ie, folder is collapsed. Also, do this in reverse b/c the index will
    // change on each cut.
    for(int row = toMainRow-1; row >= fromMainRow; row--)
    {
        int ss_row = fromRow;

        // find the first sheet row that matches the current main row.
        for(int rr = fromRow; rr < toRow; rr++)
        {
            if(getMainRow(rr) == row)
            {
                ss_row = rr;
                break;
            }
        }
        DeepClear(ss_row, groupId, label);
    }
}

/// provide at buffSize least MAX_UNDO_LABEL_LEN + 4
void EditorSheet::MakeLabel(const char * currentLabel, const char * newText, char * buff, int buffSize)
{ 
    if (currentLabel == NULL || currentLabel == LABEL_WITH_CONTENT) 
    {
        if (newText == NULL || newText[0] == '\0')
            strncpy(buff, "Cut", buffSize-1);
        else {
            strncpy(buff, newText, buffSize-1);

            if (strlen(newText) > MAX_UNDO_LABEL_LEN + 4)
            strcpy(&buff[MAX_UNDO_LABEL_LEN], "...");
        }
    }    
    else 
    {
        strncpy(buff, currentLabel, buffSize-1);
    }
}
/**
 * Takes the STRING_IS_XML_TABLE text from the xclipboard and pastes it into the selected rows.
 * 
 * @param fromRow Starting spreadsheet row.
 * @param toRow   Ending spreadsheet row.
 */
void EditorSheet::DeepPasteFromClipboard(int /* fromRow */, int /*toRow*/)
{

   if ( XmClipboardStartRetrieve(XtDisplay(GetWidget()), XtWindow(GetWidget()),  
                                XtLastTimestampProcessed(XtDisplay(GetWidget()))) != ClipboardSuccess)
    {
        return;
    }
    // Fetch clipboard contents
    unsigned long length, retLength;
    if (XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING_IS_XML_TABLE",  &length) 
        != ClipboardSuccess || length == 0)
	{
        return;
    }
    long itemID = 0;
    char *string = new char[length+1];
    if (XmClipboardRetrieve(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING_IS_XML_TABLE", string,
                            length, &retLength, &itemID) 
        != ClipboardSuccess || retLength == 0) 
    {
        XmClipboardEndRetrieve (XtDisplay(GetWidget()), XtWindow(GetWidget()));
    	delete [] string;
    	return;
    }
    string[retLength] = '\0';

    XmClipboardEndRetrieve (XtDisplay(GetWidget()), XtWindow(GetWidget()));

    // CanPasteData(fromRow, toRow, string);
    psetToolApp->SetWatchCursor(True);

    PSetXMLEvtHandler * handler = GetXMLEvtHandler();
    if(handler)
    {
        // causes the window notify to send the clear command to the EditTimeYesToAll cache.
        // however, then the Continue All, Yes To All, and No To All buttons will work.
        WNQueue noq;

        handler->SetLabel("Paste");
        handler->SetGroupId(GetGroupId());

        // Stuff it into the spreadsheet
        XMLParser parser(handler);
        parser.Create( NULL, "|" ); // yo! this wasn't in the help! create parser here... VG
        parser.EnableElementHandler();
        parser.EnableCharacterDataHandler();

        parser.Parse(string, retLength, True);

        delete handler;
        handler = NULL;

        FlushContents();
    }
    delete [] string;    
    psetToolApp->SetWatchCursor(False); 
    Unselect();
}

/**
 * Copies the deep selection string onto the xclipboard
 * 
 * @param fromRow Starting spreadsheet row
 * @param toRow   Ending spreadsheet row.
 */
void EditorSheet::DeepCopyToClipboard(int fromRow, int toRow)
{
    psetToolApp->SetWatchCursor( True );

    // Get a deep version of the data designated by the fromRow, toRow
    EV_String* selString = makeDeepSelectionString(fromRow, toRow);
    if (selString == NULL || selString->isEmpty() || selString->isNull())
	{
        if(selString)
        {
            delete selString;
            selString = NULL;
        }
        psetToolApp->SetWatchCursor(False);
        return;
    }
    // Use the XmClipboard routines to copy the text to the clipboard.
    // If errors occur, just give up.
    long itemID = 0;
    XmString s;
    int stat = XmClipboardStartCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()),
                                    s=XmStringCreateSimple((char*)"enVisionSpreadsheet"),
                                    XtLastTimestampProcessed(XtDisplay(GetWidget())), 
                                    (Widget)GetWidget(), (XmCutPasteProc)NULL, &itemID);
    XmStringFree(s);

    if (stat != ClipboardSuccess)
    {
        if(selString)
        {
            delete selString;
            selString = NULL;
        }
        psetToolApp->SetWatchCursor(False);
        return;
    }

    if (XmClipboardCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID, (String)"STRING_IS_XML_TABLE",
    	    (char*)selString->getSafeString(), selString->length(), 0, NULL) != ClipboardSuccess) {
        if(selString)
        {
            delete selString;
            selString = NULL;
        }
        XmClipboardEndCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID);
        psetToolApp->SetWatchCursor(False);
        return;
    }
    delete selString;
    selString = NULL;

    XmClipboardEndCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID);
    psetToolApp->SetWatchCursor(False);
}

/// default virtual function... I should probably turn this into a pure
EV_String* EditorSheet::serialize(int ss_row, int main_row, int mode)
{
    //ss_row; main_row; mode;
    return NULL;
}

/**
 * Makes an XML string representing the selected rows in serialized form.
 * Selected rows are interpreted by the derived sheet. Caller is
 * responsible for deleting the returned string.
 * 
 * @param fromRow Starting spreadsheet row
 * @param toRow   Ending spreadsheet row including toRow
 * 
 * @return allocatedString
 */
EV_String* EditorSheet::makeDeepSelectionString( int fromRow, int toRow )
{
    EV_String* rtval = new EV_String(8196);
    EV_String& output = *rtval;

    int fromMainRow = -1;
    int toMainRow = -1;

    if (!getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
    {
        return NULL;
    }

    // make sure that we get a least 1 main row
    toMainRow++;
    output += "<Rows>\n";
    for(int row = fromMainRow; row < toMainRow; row++)
    {
        // this is a complete copy so the fromRow is irrelevant.
        EV_String* string = serialize(fromRow, row,1);
        if(string)
        {
            TR_DEBUG0 ( PSET_TOOL, BIT_9, 0, "EditorSheet::makeDeepSelectionString  serialize:");
            TR_DEBUG1 ( PSET_TOOL, BIT_9, 0, "%s", string);

            output += *string;
            delete string;
            string = NULL;
        }
    }
    output += "</Rows>\n";

    return rtval;
}


EditorViewData::EditorViewData(PSetupToolApp * app)
: _appTool(app), m_vsb(0), m_hsb(0),m_current_entry_row(-1),
m_current_entry_col(-1), m_row_heights(NULL), m_col_widths(NULL), m_num_sheet_rows(0), 
m_num_sheet_cols(0), m_needs_apply(True)
{
}

EditorViewData::~EditorViewData()
{
    ClearView();
}


// do this when the connection to the object is completely gone 
void EditorViewData::ClearView()
{
    // clear the EditorViewData's pieces
    m_vsb = m_hsb = 0;
    m_current_entry_row = m_current_entry_col = -1;
    m_num_sheet_rows = 1;
    m_num_sheet_cols = 3;

    if(m_row_heights)
    {
        delete [] m_row_heights;
        m_row_heights = NULL;
    }
    if(m_col_widths)
    {
        delete [] m_col_widths;
        m_col_widths = NULL;
    }
    m_needs_apply = True;

    // now clear the class specific clearing
    clearView();
}
/********************************************************************************
*
*             TreeEditorViewData
*
********************************************************************************/
TreeEditorViewData::TreeEditorViewData(PSetupToolApp * app)
: EditorViewData(app)
{
     m_context_datasource = new context_tree_house();
     m_context_datasource->rebuild_visible(); // unravel threads.
     m_context_datasource->close_all_folders(); 
}

void TreeEditorViewData::ExpandAll(Boolean expand)
{
    if(expand)
    {
        OpenAllFolders();
    }
    else
    {
        CloseAllFolders();
    }
}


/// called from ClearView to allow derived classes to clear their personal reserves
void TreeEditorViewData::clearView()
{
    if(m_context_datasource)
    {
        delete m_context_datasource;

    }     
    m_context_datasource = new context_tree_house();
    m_context_datasource->rebuild_visible(); // unravel threads.
    m_context_datasource->close_all_folders(); 
}

TreeEditorViewData::~TreeEditorViewData()
{
    if (m_context_datasource)
    {
        delete m_context_datasource;
        m_context_datasource = NULL;
    }
}

int TreeEditorViewData::GetRowNodeLevel(int view_row)
{
    if(m_context_datasource)
     {
         context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
         if(cxt_node){return cxt_node->get_level();}
     }
     return -1;
}

char TreeEditorViewData::GetRowFolderState(int view_row)
{
    if(m_context_datasource)
     {
         context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
         if(cxt_node){return cxt_node->get_state();}
     }
     return TF_TREE_FOLDER_NONE;
}

char TreeEditorViewData::GetRowNodeType(int view_row)
{
    if(m_context_datasource)
     {
         context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
         if(cxt_node){return cxt_node->get_type();}
     }
     return TF_TREE_NA;
}
int TreeEditorViewData::GetNumRootRows()
{
    if(m_context_datasource)
      {
         // the root is create directly by the tree house so it is really a tree_node
          tree_node * cxt_node =  m_context_datasource->get_root_node();
          if(cxt_node){return m_context_datasource->num_folder_children(cxt_node);}
      }
      return 0;
}

const EW_Context* TreeEditorViewData::GetRootContext()
{
    if(m_context_datasource)
     {
        // the root is create directly by the tree house so it is really a tree_node
         tree_node * cxt_node =  m_context_datasource->get_root_node();
         if(cxt_node){return (const EW_Context*)cxt_node->get_data();}
     }
     return NULL;
}

void TreeEditorViewData::OpenAllFolders()
{
    if(m_context_datasource)
    {        
        m_context_datasource->open_all_folders();        
        m_context_datasource->rebuild_visible();
    }
}

void TreeEditorViewData::OpenFolder(int view_row)
{
    if(m_context_datasource)
    {
        context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
        if(cxt_node)m_context_datasource->folder_open(cxt_node);

        m_context_datasource->rebuild_visible();
    }
}

void TreeEditorViewData::CloseAllFolders()
{
    if(m_context_datasource)
    {        
        m_context_datasource->close_all_folders();        
        m_context_datasource->rebuild_visible();
    }
}

void TreeEditorViewData::CloseFolder(int view_row)
{
    if(m_context_datasource)
    {
        context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
        if(cxt_node)m_context_datasource->folder_close(cxt_node);

        m_context_datasource->rebuild_visible();
    }
}
void TreeEditorViewData::SetRowFileSelectState(int view_row, char value)
{
    if(m_context_datasource)
    {
        context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
        if(cxt_node) { cxt_node->set_sel(value); }
    }
}

char TreeEditorViewData::GetRowFileSelectState(int view_row)
{
    if(m_context_datasource)
    {
        context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
        if(cxt_node){ return cxt_node->get_sel();}
    }
    return TF_SELECT_NO;
}

const EW_Context * TreeEditorViewData::GetRowContext(int view_row)
{
    if(m_context_datasource)
    {
        context_node * cxt_node = (context_node*) m_context_datasource->get_visible(view_row);
        if(cxt_node){return (const EW_Context*) cxt_node->get_data();}
    }
    return NULL;
}

int TreeEditorViewData::GetNumVisible()
{
    if(m_context_datasource){return m_context_datasource->num_visible();}
    return 0;
}


/**********************************************************
* *
* *
* *              T R E E   R O W   C O N T E X T
* *
* *
**********************************************************/
// this designates the row context for the sheets with tree columns
TreeRowContext::TreeRowContext(const char * context_name, ev_type context_type,int editor_type, 
                               int main_row, int sub_row)
: EW_Context(context_name, context_type, editor_type), m_main_row(main_row), m_sub_row(sub_row)
{
}

TreeRowContext::~TreeRowContext()
{
}


/********************************************************************************
*
*             PSetupEditor
*
********************************************************************************/
PSetupEditor::PSetupEditor(EW_LayoutManager * lo, EW_Context * context, EW_TYPE editor_type)
: EW_MotifEditor( lo, NULL,context, editor_type), m_last_sheet(NULL)
{
}
void PSetupEditor::ExpandAll(Boolean expand)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->ExpandAll(expand);
    }
}
void PSetupEditor::Unhide()
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->Unhide();
    }
}


void PSetupEditor::HandleEvent(EW_Event::EW_EVENT_ID eventId, EW_Element * from_element)
{
    if(eventId == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
}

void PSetupEditor::PrepareUnmanage()
{
	// BSB. When delete the object, Busy cursor is still on the sheet
	// and cursor is in busy state if we reopen another object (so set false)
	SetWatchCursor(False);
}

void PSetupEditor::FlushContents(Boolean suppressRedraw)
{
    EditorSheet * sheet = (EditorSheet*)GetSheet();
    if(sheet == NULL){return;}

    sheet->FlushContents(suppressRedraw);
}

void PSetupEditor::ResetInternals(Boolean suppressRedraw)
{
    EditorSheet * sheet = (EditorSheet*)GetSheet();
    if(sheet == NULL){return;}

    sheet->FlushContents(True);
    sheet->SetObject(suppressRedraw);
}

Pixmap PSetupEditor::GetPixmap(int which )
{
    PSetupToolApp * app = (PSetupToolApp *)GetApplication();
    if(app){return app->GetPixmap(which);}
    return None;
}

// when we get an event that we registered for, we go and do it
void PSetupEditor::HandleEvent(EW_Event * event, EW_Element * from_element )
{
    if(event && event->GetEventId() == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
    if(event && event->GetDataType() == EW_BAR_ENTRY && from_element)
    {
       if (event->GetEventId() == EW_Event::EW_MENU_SELECT_ID)
       {
           onMenuSelect(event, from_element);
       }
       else if(event->GetEventId() == EW_Event::EW_TOOLBAR_SELECT_ID)
       {
           onToolbarSelect(event, from_element);
       }
    }
}

Widget PSetupEditor::GetHSB()
{
    Widget hscrollBar = None;
    EditorSheet * sheet = GetSheet();

    if (sheet && sheet->GetWidget())
    {
        XtVaGetValues(sheet->GetWidget(), spreadsheetNhScrollBar, &hscrollBar, NULL); 
    }
    return hscrollBar;
}
Widget PSetupEditor::GetVSB()
{
    Widget vscrollBar = None;
    EditorSheet * sheet = GetSheet();

    if (sheet && sheet->GetWidget())
    {
        XtVaGetValues(sheet->GetWidget(), spreadsheetNvScrollBar, &vscrollBar, NULL); 
    }
    return vscrollBar;
}

void PSetupEditor::SetWatchCursor(Boolean setIt)
{
    EditorSheet * sheet = GetSheet();
    if(sheet)
    {
        sheet->SheetBusy(setIt);
    }
}

/****************************************** Parser Wrapper Implementation **/
/** Remove the white space (blanks and tabs) from a string
 from /vobs/src/4gl_tools/pattern_motif/patData.cxx, modified
 to also remove newline characters
*/
void removeWhiteSpace(char *string)
{
    char *outPtr = string;
    while (TRUE) {
    	if (*string == 0) {
	    *outPtr = 0;
	    return;
    	} else if (*string != ' ' && *string != '\t' && *string != '\n')
	    *(outPtr++) = *(string++);
	else
	    string++;
    }
}

#if 0
#ifndef XMLPARSER_H_INCLUDED
#include "XMLParser.h"
#endif
#endif

#ifndef XmlParse_INCLUDED
#include "expat.h"
#endif
#ifndef  _ASSERT_H
#include <assert.h>
#endif
#ifndef _STRING_H
#include <string.h>
#endif

/********************************************** Internal Parser Callbacks **/

extern "C" {

static void StartElementHandler(void* pUserData, const XML_Char* name, const XML_Char** attrs)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnStartElement(name, attrs);
}

static void EndElementHandler(void* pUserData, const XML_Char* name)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnEndElement(name);
}

static void CharacterDataHandler(void* pUserData, const XML_Char* data, int len)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnCharacterData(data, len);
}
}// end of "C" decl


XMLParser::XMLParser(XMLEvtHandler* pHandler)
{
	m_parser   = NULL;
	m_pHandler = pHandler;
}

XMLParser::~XMLParser()
{
	Destroy();
}

bool XMLParser::Create(const XML_Char* encoding, const XML_Char* sep)
{
	// Destroy the old parser.
	Destroy();

	// If the encoding or seperator are empty, then NULL.
	if (encoding != NULL && *encoding == '\0')
		encoding = NULL;
	if (sep != NULL && *sep == '\0')
		sep = NULL;

	// Create the new one, if possible, and initialise.
	m_parser = XML_ParserCreate_MM(encoding, NULL, sep);
	if (m_parser == NULL)
		return false;
	m_pHandler->OnPostCreate();

	// Set the user data used in callbacks.
	XML_SetUserData(m_parser, (void*) m_pHandler);
	return true;
}

void XMLParser::Destroy()
{
	if (m_parser != NULL)
		XML_ParserFree(m_parser);
	m_parser = NULL;
}

bool XMLParser::Parse(const char* buf, size_t len, bool isFinal)
{
	if (m_parser == NULL) return False;
	return XML_Parse(m_parser, buf, len, isFinal) != 0;
}


/******************************** Parser callback enable/disable methods **/

void XMLParser::EnableStartElementHandler(bool enable)
{
	if (m_parser == NULL) return;
	XML_SetStartElementHandler(m_parser, enable ? StartElementHandler : NULL);
}

void XMLParser::EnableEndElementHandler(bool enable)
{
	if (m_parser == NULL) return;
	XML_SetEndElementHandler(m_parser, enable ? EndElementHandler : NULL);
}

void XMLParser::EnableElementHandler(bool enable)
{
	if (m_parser == NULL) return;
	EnableStartElementHandler(enable);
	EnableEndElementHandler(enable);
}

void XMLParser::EnableCharacterDataHandler(bool enable)
{
	if (m_parser == NULL) return;
	XML_SetCharacterDataHandler(m_parser, enable ? CharacterDataHandler : NULL);
}


/*********************************** Event Handler Default Implementation **/

XMLEvtHandler::XMLEvtHandler()
{
}

void XMLEvtHandler::OnPostCreate(void)
{
}

void XMLEvtHandler::OnStartElement(const XML_Char* , const XML_Char** )
{
}

void XMLEvtHandler::OnEndElement(const XML_Char* )
{
}

void XMLEvtHandler::OnCharacterData(const XML_Char* , int )
{
}

void XMLEvtHandler::OnProcessingInstruction(const XML_Char* , const XML_Char* )
{
}

void XMLEvtHandler::OnComment(const XML_Char* )
{
}

void XMLEvtHandler::OnStartCdataSection(void)
{
}

void XMLEvtHandler::OnEndCdataSection(void)
{
}

void XMLEvtHandler::OnDefault(const XML_Char* , int )
{
}

bool XMLEvtHandler::OnUnknownEncoding(const XML_Char* , XML_Encoding* )
{
	return false;
}

void XMLEvtHandler::OnStartNamespaceDecl(const XML_Char* , const XML_Char* )
{
}

void XMLEvtHandler::OnEndNamespaceDecl(const XML_Char* )
{
}

void XMLEvtHandler::OnXmlDecl(const XML_Char* , const XML_Char* , bool )
{
}

void XMLEvtHandler::OnStartDoctypeDecl(const XML_Char* , const XML_Char* , const XML_Char* , bool )
{
}

void XMLEvtHandler::OnEndDoctypeDecl(void)
{
}


PSetXMLEvtHandler::PSetXMLEvtHandler(EditorSheet * sheet)  
  : XMLEvtHandler(),
    _sheet(sheet),
    m_element(),
    m_main_row(-1),
    m_sub_row(-1),
    m_sheet_row(-1),
    m_mode(0),
    m_keep_going(True), 
    m_label(NULL), 
    m_group_id(0)
{
    if(_sheet)
    {
        SetGroupId(_sheet->GetGroupId());
    }
}

PSetXMLEvtHandler::~PSetXMLEvtHandler()
{
    SetLabel(NULL);
}
void PSetXMLEvtHandler::SetLabel(const char * label)
{
    if(m_label)
    {
        delete [] m_label;
        m_label = NULL;
    }
    if(label)
    {           
        m_label = SHStrDup(label);
    }
}
void PSetXMLEvtHandler::SetElement( const char *str ) {  m_element = str; }

int PSetXMLEvtHandler::getSelectionRow()
{
   if(_sheet == NULL){return -1;}

    int fr = 0;
    int tr = 0;
    int fc = 0;
    int tc = 0;
    if(!_sheet->SelectedCells(fr, fc, tr, tc))
    {
        if(!_sheet->EntryCell(fr, fc))
        {
            return -1;
        }
        tr = fr;
    }
    int main_row = getMainRow(fr);
    return main_row;
}

int PSetXMLEvtHandler::getMainRow(int ss_row)
{
     int main_row = _sheet->getMainRow(ss_row);
     if(main_row == -1)
     {
         main_row = _sheet->getMaxMainRows();
     }
     return main_row;
}
int PSetXMLEvtHandler::getSelectionRow(int& ss_row)
{
    ss_row = -1;
    if(_sheet == NULL){return 0;}

    int fr = 0;
    int tr = 0;
    int fc = 0;
    int tc = 0;
    if(!_sheet->SelectedCells(fr, fc, tr, tc))
    {
        if(!_sheet->EntryCell(fr, fc))
        {
            return 0;
        }
        tr = fr;
    }
    ss_row = fr;
    return 1;
}

