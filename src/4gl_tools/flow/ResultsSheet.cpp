////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////

#include <Xm/ScrolledW.h>
#include <Xm/ScrollBar.h>
#include <Xm/CutPaste.h>
#include <Xm/Scale.h>
#include <Xm/MessageB.h>



#ifndef _ResultsSheet_hxx_
#include "ResultsSheet.hxx"
#endif

#ifndef _motif_common_hxx_
#endif

#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include <stdio.h>
#include <Xm/Xm.h>
#include "tool_frames.hxx"

#include "bfWindow.hxx"

extern bfWindow* graphicsObj;

extern void AlertStatus ( const char* string );
extern ev_type getFlowNodeExecType( EVO_FlowNode *flownode );
extern char_list *test_semicon, *icon_semicon;  // list of test, icon (ph) names
extern Pixmap get_icon_for (BaseSymbol *);
extern bfNode *get_known_flownode (); // caching mechanism 19-8-2013 LM

extern EVO_SubFlow* get_selected_subflow();

extern ShapeType getFlownodeShapeType( EVO_FlowNode *flownode, int&, int& );

inline int maxWidth(int a, int b) { return a >= b ? a : b; }

extern int text_toggles[ITXT_LAST];  // 19-8-2013 LM

enum ResultsTable
{
    RS_IS_DEFAULT = 0,
    RS_IS_MAIN_ROW = (1 << 0),      // if 0, then it's a sub row unless row 0 (heading row)
    RS_IS_LABEL_ROW = (1 << 1),     // if 0, then it's data
    RS_IS_DRIVE_TYPE = (1 << 2),    // if 0, then it's a compare
    RS_IS_READ_ONLY = (1 << 3),     // if 0, then writable
    RS_IS_EMPTY = (1 << 4),         // row or column headings
    RS_IS_HEADING = (1 << 5),
    RS_IS_EXPR_BASED = (1 << 6),      // if 0, then not a expression based
    RS_IS_INHERITED = (1 << 7)      // if 0, then not a inherited
};

extern int_resource *ViewState;
extern CalObjectDlog *calSelectionDialog;
extern MajorIdDlog * majorIdDlog;

extern EV_Comm *ide_comm;
extern EV_Comm *bin_comm;

extern void manage_area(int number);

// bin
const char *cell_bin_xpm1[] = {
"16 16 3 1",
". c None",
"# c #000000",
"a c #a0a0a0",
"................",
"................",
"................",
"................",
".##############.",
".##############.",
".##############.",
"..############a.",
"..############a.",
"..############a.",
"...##########a..",
"...##########a..",
"....aaaaaaaaa...",
"................",
"................",
"................"};

//x  test_pix 		GCM_BLACK,		GCM_WHITE
const char *cell_test_xmp1[]={
"16 16 2 1",
". c None",
"# c #000000",
"................",
".......##.......",
"......####......",
".....######.....",
"....########....",
"....########....",
".....######.....",
"......####......",
".......##.......",
"................",
".###.##..##.###.",
"..#..#..#....#..",
"..#..##..#...#..",
"..#..#....#..#..",
"..#..##.##...#..",
"................"};

const char *ctest_xpm1[]={
"16 16 122 2",
"#H c #090000",
".Z c #2980aa",
".6 c #2c80ab",
".T c #2c8aae",
"#R c #332e31",
".X c #3598b2",
".0 c #3670a6",
".S c #377692",
".Y c #3c9cb3",
".V c #3daebc",
".U c #3fa6b7",
"#s c #4682b4",
"#I c #474747",
".W c #48b4bc",
"#S c #4b4f4c",
"#q c #4b73ac",
"#j c #4d75aa",
"#a c #547783",
"#t c #558ab6",
"#b c #587182",
"#A c #595b5a",
"#w c #5f7399",
"#x c #606e96",
"#n c #6392b9",
"#l c #648eb0",
".# c #6874b4",
"#G c #696a69",
"#W c #6c6dd9",
"#T c #717371",
"#E c #717373",
"#o c #729abc",
"#m c #7396b3",
"#p c #7397b3",
"#F c #757676",
"#D c #757c7c",
"Qt c #7878e4",
"#f c #788cb4",
"#g c #7987b1",
"#2 c #7e7ebf",
"#k c #81a2be",
"## c #829da6",
".J c #836873",
".9 c #83828a",
"#d c #858787",
".y c #895f69",
"#Y c #898bcc",
".O c #8a8aa3",
".N c #8a8e95",
".M c #8a908e",
"#e c #8a98c2",
"#v c #8b99c1",
"#3 c #8d8ece",
".a c #8d91d2",
".I c #90404b",
"#c c #906d6f",
"#X c #9193d4",
".A c #925b69",
"#u c #989898",
"#V c #9898d9",
"#Z c #9898dc",
"#K c #9a9ddd",
".H c #9c4b5a",
"#. c #9d9dde",
"#y c #9f9f9d",
"#0 c #9f9fe0",
"#1 c #a2a2e3",
".5 c #a2a3e3",
".p c #a3605e",
".c c #a36761",
".m c #a47b7c",
".4 c #a6a4b4",
".l c #a84a48",
".P c #a8a8c2",
"#i c #a8a9e9",
"#M c #a9acab",
"#U c #aaaaa9",
"#N c #aaabae",
".x c #ab5652",
"#r c #ababa8",
".b c #aeaeef",
".B c #b66579",
".C c #b76678",
".w c #b84d51",
".E c #b86678",
".D c #b86778",
".k c #b93e3f",
".G c #b96777",
"#B c #b9b6b9",
".F c #ba6877",
".2 c #bd7f85",
"#Q c #c2c2c1",
".Q c #c5c5df",
".L c #c5cbcb",
"#O c #c6c6c6",
".K c #cacac8",
".t c #cb868e",
".z c #cccccc",
".1 c #ce656f",
".v c #d07e87",
"#P c #d2d2d2",
".r c #d3838c",
"#L c #d6d7d8",
".8 c #d76f79",
".h c #d77a76",
".q c #d97882",
".u c #d97a80",
".g c #d97b7b",
".s c #da717d",
"#z c #dbdbdb",
".d c #dc7c76",
".i c #dc8281",
".7 c #dd6570",
".j c #dd716f",
".3 c #de646f",
".f c #de6766",
".e c #df7b73",
"#J c #e0e2e2",
".n c #e6e5e6",
".R c #ededf3",
"#h c #eeeeee",
"#C c #efeeef",
".o c #ffffff",
"Qt.#.#.#.#.#.#.#.#.#.#.a.b.b.bQt",
".b.c.d.e.f.g.h.i.j.k.l.m.n.o.o.b",
".b.p.q.r.s.t.u.t.v.w.x.y.z.o.o.b",
".b.A.B.C.D.E.E.F.G.H.I.J.K.o.o.b",
".b.L.M.M.M.M.M.M.M.M.N.O.P.Q.R.b",
".b.S.T.U.V.W.X.Y.Z.Z.0.1.2.3.4.5",
".b.S.Z.Z.6.Z.Z.Z.Z.Z.0.7.8.3.9#.",
".b###a#a#a#a#a#a#a#a#b#c#c#c#d#.",
".b#e#f#f#f#f#f#f#f#f#f#f#g#h#h#i",
".b#j#k#l#m#n#k#o#p#n#n#n#q#r.o.b",
".b#q#s#t#s#s#s#s#s#s#s#s#q#u.o.b",
".b#v#w#w#w#w#w#w#w#w#w#w#x#y.o.b",
".b.o#h#h#h#h#h#h#h#h#z#A#B#C.o.b",
".5#D#E#F#F#F#F#F#F#F#G#H#H#I#J.b",
"#K#L#M#N#O#P#P#P#P#P#Q#R#S#T#U#V",
"#W#X#Y#Z#0.b.b.b.b.b.b#1#2#3#1Qt"};

const int BIN_ICON = 0;
const int TEST_ICON = BIN_ICON+1;
const int CTEST_ICON = TEST_ICON+1;

const int RES_INITIAL_COLUMNS = 13; // initial value (can increase)
const int FSET_DEFAULT_FREEZE_COL = 1;
#define WAS_NOTHING  0
#define EW_BROWSER_EDITOR ((int)EW_BLANK_EDITOR+1)

const int RES_NAME_MENU = 0;

#define ICON_WH 48
#define IOFF 9

const int RES_DEFAULT_MIN_COL_WIDTH = DEFAULT_COLUMN_WIDTH*3; // minimum column width we start with. Really want some
														       // thing other than the spreadsheet's default. otherwise
															   // you can't set it to something else
                                                               // DEFAULT_COLUMN_WIDTH is defined as 10

const char * results_headings[] =
{
    "FlowNode Name", "Type", "Execute Object Name", "MajorId", "Exited Port", "CumulativeTime", "State", "Bin Count", "SW Bin", "HW Bin", "InternalTime", "CalMode", "ExitExpr", "Port 0 Count", "Port 1 Count", "Port 2 Count"
};


#define FT_COL_NAME              -1
#define FT_COL_NODE_TYPE         0
#define FT_COL_MAJOR_ID          1
#define FT_COL_CUM_TIME          2
#define FT_COL_EXITED_PORT       3
#define FT_COL_METHOD            4
#define FT_COL_SW_BIN            5
#define FT_COL_HW_BIN            6
#define FT_COL_COUNT             7
#define FT_COL_CAL_MODE          8
#define FT_COL_CAL_STATE         9
#define FT_COL_CAL_FILE          10
#define FT_COL_CAL_ID            11
#define FT_COL_EXIT_PORTS        12
#define FT_COL_SPECS             13
//SPR152088 11.03.2014 Lidia
#define FT_COL_EPORT_SITECOUNT   14
#define FT_COL_EPORT_INTERVAL    15
#define FT_COL_EPORT_ACTION      16
#define FT_COL_EPORT_LOCAL_RUN   17
#define FT_COL_ENTRY_TYPE        18
#define FT_COL_STATE             19
#define FT_COL_INTERNAL_TIME     20
#define FT_COL_BIN_NAME          21
#define FT_COL_FLOWNODE_NAME     22
#define FT_COL_OBJECT_NAME       23
#define FT_COL_FLOWNODE_EXIT_EXPR  24
#define FT_COL_ENABLE_ID          25

const int RES_FLOWNODE_NAME_COL = 0;
const int RES_TYPE_COL = RES_FLOWNODE_NAME_COL + 1;
const int RES_EXECOBJ_COL = RES_TYPE_COL+1;
const int RES_MAJORID_COL = RES_EXECOBJ_COL+1;
const int RES_EXITPORT_COL = RES_MAJORID_COL+1;
const int RES_CUMULATIVETIME_COL = RES_EXITPORT_COL+1;
const int RES_STATE_COL = RES_CUMULATIVETIME_COL+1;
const int RES_BINCOUNT_COL = RES_STATE_COL+1;
const int RES_SWBIN_COL = RES_BINCOUNT_COL+1;
const int RES_HWBIN_COL = RES_SWBIN_COL+1;
const int RES_INTERNALTIME_COL = RES_HWBIN_COL+1;
const int RES_CALMODE_COL = RES_INTERNALTIME_COL+1;
const int RES_EXITEXPR_COL = RES_CALMODE_COL+1;
const int RES_PORT0_COL = RES_EXITEXPR_COL+1;
const int RES_PORT1_COL = RES_PORT0_COL+1;
const int RES_PORT2_COL = RES_PORT1_COL+1;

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
EditorSSheet::~EditorSSheet()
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


EditorSSheet::EditorSSheet(Arg args[], Cardinal ac, Widget sheet, Gcm* gcm,
                         const char ** headings, int numRows, int numCols,
                         shHeadings row_heading_type)
:m_lastClick(0),m_clickRow(-1), m_clickCol(-1),  m_last_system_tc(0), m_popup_menu(NULL),
m_setRow(-1), m_setCol(-1), _gcm(gcm), m_paste_handler(NULL), m_freeze_col(0)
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

    // associate the UI widgets with our column editor
    XtSetValues( sheet,args, ac);

    XtVaSetValues( sheet,
                   spreadsheetNheadingFont, _gcm->get_font (GCM_CELL_FONT),
                   spreadsheetNboldHeadingFont, _gcm->get_font (GCM_CELL_FONT),
                   NULL);
}

// make sure that the data fits into the boundary
// this means that we are not adding columns
Boolean EditorSSheet::CanPasteClipboard()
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

void EditorSSheet::EntryCellChange(int, int)
{
    UpdateStatus("");
}


Boolean EditorSSheet::SetObject(int suppressRedraw)
{
    // Need to report if the structure has changed.
    Boolean structure_changed = calculate_internals(); // causes any internal data structures to be recalculated

    int num_obj = GetNumOfDisplayRows();
    int num_ss = NRows();

    // Need to report if the structure has changed.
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

    // Need to report if the structure has changed.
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

    // Need to report if the structure has
    // changed.
    return(structure_changed);
}
/*
 * FUNCTION:    AdvanceSeekCell
 * PURPOSE:     advances the seek position based upon the value of the search
 *              direction. This function interacts with NextSeekPosition to
 *              properly skip multiple finds in a single cell.
 */
void EditorSSheet::AdvanceSeekCell( int dir )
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
void EditorSSheet::ResetSeekPosition()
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


void EditorSSheet::SetDisplayMode(int suppressRedraw)
{
    if( !suppressRedraw )
    {
        RedrawAll();
    }
}

// returns True if the cell has been clicked on again
// within the double click time
Boolean EditorSSheet::is_double_click(int row, int col, Time currentTime)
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


void EditorSSheet::DrawCell(int row, int col)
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


Pixmap EditorSSheet::GetPixMap(ExprFundementalType )
{
#if 0 // FIXME: will these sheets have pixmaps?
    switch( etype )
    {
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
Pixmap EditorSSheet::GetPixMap(ev_type )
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
        case EV_WAVEFORM_TABLE:
            return(wav_object_pix);
        case EV_MEMORY_BITMAP:
            return(mem_bitmap_pix);

        case EV_THREAD:
            return(thread_pix);
    }
#endif

    return(None);
}

int EditorSSheet::getIconDimensions(Pixmap pm, unsigned int *width, unsigned int *height)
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

Boolean EditorSSheet::MouseEvent (int row, int col, XEvent *event)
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


void EditorSSheet::SpawnTool(int row,int col)
{
    Expr * expr_ptr = getCellExpr(row,col);
    if( expr_ptr && expr_comm )
    {
        expr_comm->examine_object( expr_ptr );
    }
    else AlertStatus("There is no expression in this cell to examine.");
}

Boolean EditorSSheet::IsCellWriteable(int row, int col)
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
Boolean EditorSSheet::IsCellSelectable(int row, int col)
{
    Boolean is_selectable = False;
    SHStyleData style;
    memset(reinterpret_cast<void*>(&style), 0, sizeof(SHStyleData));

    FetchCellStyle( row, col, &style);

    return(!((Boolean)(style.flagsToSet & (SH_READ_ONLY | SH_NO_SELECT))
             || (style.baseStyle == (int)SH_STY_READ_ONLY)));
}

char *EditorSSheet::FetchCellText(int row, int col, Boolean useValue, Boolean) /*isCellOp*/
{
    return(SHStrDup(getCellObjectText(row, col,ev_ShowExpr)));
}

// Heres where the work gets done. This function is responsible
// for adding the text to the object and updating the spreadsheet dimensions using the
// sheet's storeCellText function (same one that StoreCellText calls. In addition, this
// function must create a custom undo.
void EditorSSheet::got_object_string(int , int , char * , ev_type )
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
// one place
Boolean EditorSSheet::StoreCellText(int row, int col, const char *text, Boolean isCellOp,
                                   SHUndoEvent* shEvent)
{
    Boolean rval = False;
    int previous_rows = GetNumOfDisplayRows();
    int previous_cols = GetNumOfDisplayCols();

    const char *got = getCellObjectText(row, col, ev_ShowExpr);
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
Boolean EditorSSheet::getVisibleBoundary(int &fromRow, int &fromCol, int &toRow, int &toCol,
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


BaseSymbol * EditorSSheet::findProposedObject(const char * name)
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


const char * EditorSSheet::getName(BaseSymbol *bs)
{
    const char * name = NULL;
    if( bs ){name = bs->GetName();}
    return(name);
}

void EditorSSheet::Freeze()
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

    if(fromCol >= m_freeze_col)
    {
        SetScrollCol(fromCol+1);
    }
}

void EditorSSheet::UpdateDisplay()
{
    SetObject(True);
}

// zap the cache
void EditorSSheet::zapCache()
{
    ViewSheetAdapter * adapter = GetSheetAdapter();
    if(adapter == NULL){return;}

    adapter->Zap();
}
void EditorSSheet::FlushContents(Boolean suppressRedraw)
{
    zapCache();
    if( !suppressRedraw ){RedrawAll();}
}

//******************************************************************************
//
//     RESULTS   S H E E T   A D A P T E R
//
//******************************************************************************
/// remove the heading row (decrement 1) and then each formatset index spans 5 rows
/// returns -1 on error
int ResultsSheetAdapter::SSRowToObj(int ss_row)
{
    int normalized_row = ss_row-1;

    if(normalized_row >= 0)
    {
        normalized_row = normalized_row / 5;
    }

    return normalized_row;
}

//******************************************************************************
//
//      RESULTS   S H E E T
//
//******************************************************************************

ResultsSheet::ResultsSheet(Widget sheet, Gcm *gcm, Arg args[], Cardinal ac)
:EditorSSheet(args, ac, sheet, gcm, NULL, 15, RES_INITIAL_COLUMNS) , m_adapter(NULL), sort(NULL), expr_display(0), m_row(0), m_col(0), changed(false) //SPR152032 24.02.2014 Lidia
{
	m_adapter = new  ResultsSheetAdapter();

	m_content_provider = new StringList();

	LargestPortCount = 1;
	site_num = 1;
	ViewPort = 0;

	m_icon_bin = new pm_cache(sheet);
    m_icon_bin->load_xpm_data ((char**) cell_bin_xpm1, BIN_ICON );

	m_icon_test = new pm_cache(sheet);
    m_icon_test->load_xpm_data ((char**) cell_test_xmp1, TEST_ICON );

	m_icon_ctest = new pm_cache(sheet);
    m_icon_ctest->load_xpm_data ((char**) ctest_xpm1, CTEST_ICON );

    // to get past the internals of the spreadsheet otherwise you'll never change the
    // column widths
    int minWidths[RES_INITIAL_COLUMNS] =
    {
		100,	// FlowNode Name
        60,	// Type
        80,	// Execute Object Name
        60,	// MajorId
        50,	// Exited Port
        80,	// CumulativeTime
		30,	// State
		40,	// Bin Count
		30, // SW Bin
		30,	// HW Bin
		50,	// InternalTime
		50,	// CalMode
		50	// ExitExpr
	};

    SetColMinWidths((const int*)&minWidths, True, 0,INT_MAX, False,True);

    SetScrollRow(1); // so that the column drag cursors show up properly
    SetScrollCol(FSET_DEFAULT_FREEZE_COL); // default freeze column

    m_paste_handler = new SHPasteExpandedHandler(this);
    SetPasteHandler(m_paste_handler);

	current_view = new header_array();
	init_header ();

    m_popup_menu = create_popup_menu();

	sort = new int[14];
	for (int i = 0; i < 14; ++i) {
		sort[i] = 0;
	}
}

void ResultsSheet::set_site_num ( int number ) { site_num = number; }

ResultsSheet::~ResultsSheet()
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;

	if (m_content_provider) delete m_content_provider;
	m_content_provider = NULL;

	if( m_icon_bin ) delete m_icon_bin;
    m_icon_bin = NULL;

	if( m_icon_test ) delete m_icon_test;
    m_icon_test = NULL;

	if( m_icon_ctest ) delete m_icon_ctest;
    m_icon_ctest = NULL;
}

evm_multimenu * ResultsSheet::create_popup_menu()
{
	evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), FT_MENU_SS_LAST );
	menu_control->set_info_pointer ( (XtPointer)this );

	menu_control->add_menu( FT_MENU_SS_GENERIC, "sheetGenericMenu", (XtCallbackProc)ResultsSheet::do_sheet_menu );
	menu_control->add_menu_entry( FT_MENU_SS_GENERIC, XmTITLE  );
	menu_control->add_menu_entry( FT_MENU_SS_GENERIC, XmSEPARATOR );
	menu_control->add_menu_entry( FT_MENU_SS_GENERIC, XmPUSHBUTTON ); // cut
	menu_control->add_menu_entry( FT_MENU_SS_GENERIC, XmPUSHBUTTON ); // copy
	menu_control->add_menu_entry( FT_MENU_SS_GENERIC, XmPUSHBUTTON ); // paste
	menu_control->add_menu_entry( FT_MENU_SS_GENERIC, XmPUSHBUTTON ); // clear

	menu_control->add_menu( FT_MENU_SS_EXAMINE, "sheetExamineMenu", (XtCallbackProc)ResultsSheet::do_name_menu );
	menu_control->add_menu_entry( FT_MENU_SS_EXAMINE, XmPUSHBUTTON  );
	menu_control->add_menu_entry( FT_MENU_SS_EXAMINE, XmPUSHBUTTON  );
	menu_control->add_menu_entry( FT_MENU_SS_EXAMINE, XmSEPARATOR );
	menu_control->add_menu_entry( FT_MENU_SS_EXAMINE, XmPUSHBUTTON ); // cut
	menu_control->add_menu_entry( FT_MENU_SS_EXAMINE, XmPUSHBUTTON ); // copy
	menu_control->add_menu_entry( FT_MENU_SS_EXAMINE, XmPUSHBUTTON ); // paste
	menu_control->add_menu_entry( FT_MENU_SS_EXAMINE, XmPUSHBUTTON ); // clear
    return(menu_control);
}

const char * ResultsSheet::getColumnHeading(int ss_col)
{
    return ( (ss_col >= RES_FLOWNODE_NAME_COL && ss_col <= RES_PORT2_COL) ?
             results_headings[ss_col] : results_headings[RES_PORT2_COL] );
}

void ResultsSheet::FetchCellStyle(int ss_row, int ss_col, SHStyleData *style)
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style
	CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
	EVO_SubFlow *cur_obj = get_selected_subflow();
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
        } // cell_style
    } // cell

}

// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void ResultsSheet::makeCell(int ss_row, int ss_col)
{
    if(m_adapter == NULL) { return; }

    int spare_1 = RS_IS_DEFAULT; // represents the status of the cell for the application

    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

    bool bTopAlignment = false;
    bool bCenterJustify = false;

    // is this the heading row?
    if(ss_row == 0)
    {
		if (ss_col >= 0 && ss_col <= RES_INITIAL_COLUMNS)
		{
			const char * heading = getColumnHeading(ss_col);
			builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(heading)));
			builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(heading)));
			builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_TRACK_SELECTION|SH_NO_TEXT_EDIT|SH_COL_SELECTION |
                                                           SH_COL_HEADING_BEHAVIOR|SH_HEADING_SHADOWS));
		}

        Pixel newColor = _gcm->get_color(GCM_CELL_HEADER);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));

        spare_1 |= RS_IS_HEADING;
        spare_1 |= RS_IS_READ_ONLY;
    }
    // look if this is the very last row in which case we need to set all
    //  non format name cells to readonly
    else
    {
        if(ss_col == RES_TYPE_COL || ss_col == RES_EXITPORT_COL || ss_col == RES_CUMULATIVETIME_COL|| ss_col == RES_STATE_COL
		   || ss_col == RES_INTERNALTIME_COL || ss_col == RES_CALMODE_COL
		   || ss_col == RES_PORT0_COL || ss_col == RES_PORT1_COL || ss_col == RES_PORT2_COL)
        {
			spare_1 |= RS_IS_READ_ONLY;
        }

        if(ss_col == RES_FLOWNODE_NAME_COL)
        {
            bTopAlignment = true;
            bCenterJustify = true;
        }

        SharedMemory::lock shmLock;

        int obj_row = m_adapter->SSRowToObj(ss_row);

        if(ss_col == RES_FLOWNODE_NAME_COL)
        {
			builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));
			int level = 0;
			int * rect = new int[4];
			rect[0] = 16 + (16*level) +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
			builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));

			builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
		}
    }

    if(spare_1 & RS_IS_READ_ONLY && !(spare_1 & RS_IS_HEADING))
    {
        Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
    }

    if(bTopAlignment)
    {
        builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
    }
    if(bCenterJustify)
    {
        builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));
    }

    const char * cmd_string = NULL;
    builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
    if(cmd_string == NULL || *cmd_string == '\0')
    {
        spare_1 |= RS_IS_EMPTY;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}

const char* ResultsSheet::getCellObjectText(int ss_row, int ss_col,
												 ev_ExprDisplayMode displayMode,
												 Boolean autoCreateOK)
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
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

void ResultsSheet::set_string ( int app_row, int app_col, const char *string )
{                                    // for use with the command line.
    int reason = current_view->get_flow_col_reason( app_col );
    int portnum = current_view->get_flow_col_portnumber( app_col );
    BaseSymbol *bs = current_view->get_flow_col_basesymbol ( app_col );
    m_content_provider->set_flow_row_string ( app_row, reason, portnum, string, bs, site_num );
}

Boolean ResultsSheet::storeCellText(int ss_row, int ss_col, const char *text,
									  Boolean isCellOp, SHUndoEvent * doEvent)
{
	Boolean rval = true; // returning anything but True causes the EntryCell not to advance
                         // this may be the right thing to do, but it confuses users.
    if (m_adapter)
    {

        // what do we have now?
        const char * got = getCellObjectText(ss_row, ss_col, (ev_ExprDisplayMode) getExprDisplay());

        // then turn off or turn on the selection.
        // text is NOT empty and got exists and they are NOT the same
        // tasatrya, SPR154738, 09/30/2014
        if (text && text[0] != '\0')
        {  
            set_string(ss_row - 1, ss_col, text);
			fillCache();
			RedrawAll();
        }
        // a cut is the same as off
        else if ((text == NULL || *text == '\0')  && (got != NULL && *got != '\0'))
        {
             // then clear out whatever was selected for this node
			set_string(ss_row - 1, ss_col, text);
			fillCache();
			RedrawAll();
        }
    }
    return rval;
}

int ResultsSheet::GetNumOfDisplayRows()
{
    // number of cal items we found when we filled the list,
    // 1 row for the heading and 1 row for the blank auto add row.

    int num = m_content_provider?m_content_provider->NumStrings():0;
    return num + 1;
}

int ResultsSheet::GetNumOfDisplayCols()
{
	return RES_INITIAL_COLUMNS + LargestPortCount;
}

void ResultsSheet::qSort(StringList * sList, int low, int high, int ss_col)
{
	int reason = current_view->get_flow_col_reason( ss_col );
	int portnum = current_view->get_flow_col_portnumber( ss_col );
	BaseSymbol *bs = current_view->get_flow_col_basesymbol ( ss_col );
	int i = low;
	int j = high;
    char * t1 = NULL;
	char * t2 = NULL;
	char * n1 = NULL;
	int n = 0;
	int temp1 = 0;
	int temp2 = 0;
	if (ss_col == 0 || ss_col == 1 || ss_col == 2 || ss_col == 5 || ss_col == 10) {

		if (sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num ))
        {
			n1 = new char [strlen(sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
			strcpy(n1, sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num ));
		}
		else {
			n1 = new char[1];
			strcpy(n1,"");
		}
		do {
			if (sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ))
			{
				t1 = new char [strlen(sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
				strcpy(t1, sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ));
			}
			else {
				t1 = new char[1];
				strcpy(t1,"");
			}
			while(strcmp(t1, n1) < 0)
			{
				++i;
				if (t1) {
					delete[] t1;
					t1 = NULL;
				}
				if (sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ))
				{
					t1 = new char [strlen(sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
					strcpy(t1, sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ));
				}
				else {
					t1 = new char[1];
					strcpy(t1, "");
				}
			}
			if (t1) {
				delete[] t1;
				t1 = NULL;
			}
			if (sList->get_flow_row_string (j, ev_ShowExpr, reason, portnum, bs, site_num ))
			{
				t2 = new char [strlen(sList->get_flow_row_string (j, ev_ShowExpr, reason, portnum, bs, site_num )) + 1];
				strcpy(t2, sList->get_flow_row_string (j, ev_ShowExpr, reason, portnum, bs, site_num ));
			}
			else {
				t2 = new char[1];
				strcpy(t2, "");
			}
			while(strcmp(t2, n1) > 0)
			{
				--j;
				if (t2) {
					delete[] t2;
					t2 = NULL;
				}
				if (sList->get_flow_row_string (j, getExprDisplay(), reason, portnum, bs, site_num ))
				{
					t2 = new char[strlen(sList->get_flow_row_string (j, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
					strcpy(t2, sList->get_flow_row_string (j, getExprDisplay(), reason, portnum, bs, site_num ));
				}
				else
				{
					t2 = new char[1];
					strcpy(t2, "");
				}
			}
			if (t2) {
				delete[] t2;
				t2 = NULL;
			}
			if (i <= j) {
				sList->swap_flow_rows(i, j);
				i++; j--;
			}
		} while (i < j);
		if (n1) {
			delete[] n1;
			n1 = NULL;
		}
		if (low < j) qSort(sList, low, j, ss_col);
		if (i < high) qSort(sList, i, high, ss_col);
	}
	else
	{
		if (sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num ))
        {
			n1 = new char [strlen(sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
			strcpy(n1, sList->get_flow_row_string((low + high) / 2, getExprDisplay(), reason, portnum, bs, site_num ));
			n = atoi(n1);
		}
		else {
			n1 = new char[1];
			strcpy(n1, "");
			n = 0;
		}
		do {
			if (sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ))
			{
				t1 = new char [strlen(sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
				strcpy(t1, sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ));
				temp1 = atoi(t1);
			}
			else {
				t1 = new char[1];
				strcpy(t1, "");
				temp1 = 0;
			}
			while(temp1 < n || (temp1 == n && strcmp(t1, "") == 0 && strcmp(n1, "") != 0))
			{
				++i;
				if (t1) {
					delete[] t1;
					t1 = NULL;
				}
				if (sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ))
				{
					t1 = new char [strlen(sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
					strcpy(t1, sList->get_flow_row_string (i, getExprDisplay(), reason, portnum, bs, site_num ));
					temp1 = atoi(t1);
				}
				else {
					t1 = new char[1];
					strcpy(t1, "");
					temp1 = 0;
				}
			}
			if (t1) {
				delete[] t1;
				t1 = NULL;
			}
			if (sList->get_flow_row_string (j, ev_ShowExpr, reason, portnum, bs, site_num ))
			{
				t2 = new char [strlen(sList->get_flow_row_string (j, ev_ShowExpr, reason, portnum, bs, site_num )) + 1];
				strcpy(t2, sList->get_flow_row_string (j, ev_ShowExpr, reason, portnum, bs, site_num ));
				temp2 = atoi(t2);
			}
			else {
				t2 = new char[1];
				strcpy(t2, "");
				temp2 = 0;
			}
			while(temp2 > n || (temp2 == n && strcmp(t2, "") != 0 && strcmp(n1, "") == 0))
			{
				--j;
				if(t2) {
					delete[] t2;
					t2 = NULL;
				}
				if (sList->get_flow_row_string (j, getExprDisplay(), reason, portnum, bs, site_num ))
				{
					t2 = new char[strlen(sList->get_flow_row_string (j, getExprDisplay(), reason, portnum, bs, site_num )) + 1];
					strcpy(t2, sList->get_flow_row_string (j, getExprDisplay(), reason, portnum, bs, site_num ));
					temp2 = atoi(t2);
				}
				else
				{
					t2 = new char[1];
					strcpy(t2, "");
					temp2 = 0;
				}
			}
			if(t2) {
				delete[] t2;
				t2 = NULL;
			}
			if (i <= j) {
				sList->swap_flow_rows(i, j);
				i++; j--;
			}
		} while (i < j);
		if (n1) {
			delete[] n1;
			n1 = NULL;
		}
		if (low < j) qSort(sList, low, j, ss_col);
		if (i < high) qSort(sList, i, high, ss_col);
	}
}

void ResultsSheet::Reverse(StringList * sList, int high)
{
	int i = 0, j = high;
	for (i = 0; i <= high / 2; i++, j--) {
		sList->swap_flow_rows(i, j);
	}
}

void ResultsSheet::SelectionChange()
{
	int ss_col = 0;
	int ss_row = 0;
	if(HasSelection() == SH_COL_SELECTION)
    {
		EntryCell(ss_row, ss_col);
		if (m_content_provider)
		{
			if (sort[ss_col] == 0) {
				qSort(m_content_provider, 0, m_content_provider->NumStrings() - 1, ss_col);
				fillCache();
				RedrawAll();
				sort[ss_col] = 1;
			}
			else
			{
				qSort(m_content_provider, 0, m_content_provider->NumStrings() - 1, ss_col);
				Reverse(m_content_provider, m_content_provider->NumStrings() - 1);
				fillCache();
				RedrawAll();
				sort[ss_col] = 0;
			}
		}
	}
}

void ResultsSheet::set_flow ( PrivacyWrapper<EVO_SubFlow> floptr )
{
    local_flow = floptr;

	SharedMemory::lock shmLock;
    if ( local_flow && local_flow->IsDisplayAccessAllowed())
    {
        int count = 0;
        int nports = 0;
        EVO_FlowNode *x1 = NULL;
        const EVO_FlowNodeArray* fred = local_flow->GetFlowNodeArray();
        int node_count = (fred ? fred->GetSize() : 0);
        TR_DEBUG3 (FLOW_TOOL,BIT_1,0,"ResultsSheet::set_flow (0x%X), nodes = %d, lpt = %d",
                   (BaseSymbol *)local_flow->GetBasePointer(), node_count, LargestPortCount );
		//SPR152032 24.02.2014 Lidia
		if (!changed) {
			LargestPortCount = 0;
			m_content_provider->clear_array();
			for ( int i = 0; i<node_count; i++ )
			{
				x1 = local_flow->GetFlowNode(i);
				TR_DEBUG2(FLOW_TOOL,BIT_1,0,"ResultsSheet::set_flow(), node[%d] = 0x%X", i, x1 );
				if ( x1 )
				{
					nports = x1->NumOfChildren();
					m_content_provider->set_flow_row ( count++, x1 );
					if ( nports > LargestPortCount )
						LargestPortCount = nports;   // collect these stats
					TR_DEBUG4(FLOW_TOOL,BIT_1,0,"ResultsSheet::set_flow(), node[%d] = 0x%X, nports = %d, lpt = %d",
							  i, x1, nports, LargestPortCount );
				}
			}
		}
		init_header();
    }
    else
    {
        LargestPortCount = 0;
        m_content_provider->clear_array();
        m_content_provider->null_out_index(0);
    }
}

void ResultsSheet::fillCache()
{
	int reason, portnum, count = 0;
	BaseSymbol *bs = NULL;
	const char * name = NULL;
	int spare_1 = RS_IS_DEFAULT; // represents the status of the cell for the application

    if (m_content_provider == NULL) return; // should never happen

    int num_calItems = m_content_provider->NumStrings();

    bool bTopAlignment = false;
    bool bCenterJustify = false;

	char buffer[40];  // need a way to find the max number of ports in THIS flow...
	for (int i = 0; i < LargestPortCount; ++i)
    {
	    CacheCellBuilder builder;
		spare_1 = RS_IS_DEFAULT;
		builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
		builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
		sprintf ( buffer, "Port %d", i );
		builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(buffer)));
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(buffer)));
		builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_TRACK_SELECTION|SH_NO_TEXT_EDIT|SH_COL_SELECTION |
                                                           SH_COL_HEADING_BEHAVIOR|SH_HEADING_SHADOWS));

        Pixel newColor = _gcm->get_color(GCM_CELL_HEADER);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));

        builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));

        spare_1 |= RS_IS_HEADING;
        spare_1 |= RS_IS_READ_ONLY;
		builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

        CacheCell* cell = builder.MakeCacheCell();
        if (cell)
		    m_adapter->SetCell(cell, 0, RES_INITIAL_COLUMNS + i);
	}

    for (int rr = 0; rr < num_calItems; rr++)
    {
		for (int col = 0; col < RES_INITIAL_COLUMNS + LargestPortCount; ++col)
        {
	        CacheCellBuilder builder;
			spare_1 = RS_IS_DEFAULT;
			reason = current_view->get_flow_col_reason( col );
			portnum = current_view->get_flow_col_portnumber( col );
			bs = current_view->get_flow_col_basesymbol ( col );
			name = m_content_provider->get_flow_row_string( rr, getExprDisplay(), reason, portnum, bs, site_num );

			builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
			builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));

			if(col == RES_TYPE_COL || col == RES_EXITPORT_COL || col == RES_CUMULATIVETIME_COL|| col == RES_STATE_COL
		   || col == RES_INTERNALTIME_COL || col == RES_CALMODE_COL
		   || col == RES_PORT0_COL || col == RES_PORT1_COL || col == RES_PORT2_COL)
			{
				spare_1 |= RS_IS_READ_ONLY;
			}
			if(col == RES_FLOWNODE_NAME_COL)
			{
				bTopAlignment = true;
				bCenterJustify = true;
				if (name && *name)
				{
					builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));
					int level = 0;
					int * rect = new int[4];
					rect[0] = 16 + (16*level) +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
					builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));
				}
			}

            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

			if(spare_1 & RS_IS_READ_ONLY && !(spare_1 & RS_IS_HEADING))
			{
				Pixel newColor = _gcm->get_color(GCM_CELL_READONLY);
				builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
				builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
			}

			if(bTopAlignment)
			{
				builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
			}
			if(bCenterJustify)
			{
				builder.SetAttribute(ATTR_JUSTIFYCATION,new IntAData(SH_CENTER_JUSTIFY));
			}

			const char * cmd_string = NULL;
			builder.GetStringAttribute( ATTR_CMD_STRING, &cmd_string);
			if(cmd_string == NULL || *cmd_string == '\0')
			{
				spare_1 |= RS_IS_EMPTY;
			}

			builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

            CacheCell* cell = builder.MakeCacheCell();
            if (cell)
			    m_adapter->SetCell(cell, rr + 1, col);
		}
	}
    adjustColumns(True);
}

void ResultsSheet::init_header (  )  //sets or restores original flow header
{
	current_view->clear_array(); // take out the trash ...
    current_view->set_flow_col ( 0, FT_COL_FLOWNODE_NAME, "FlowNode Name"   );
    current_view->set_flow_col ( 1, FT_COL_NODE_TYPE,    "Type"        );
    current_view->set_flow_col ( 2, FT_COL_NAME,         "Execute Object Name"  );
	current_view->set_flow_col ( 3, FT_COL_MAJOR_ID,     "MajorId"     );
    current_view->set_flow_col ( 4, FT_COL_EXITED_PORT,  "ExitedPort"  );
    current_view->set_flow_col ( 5, FT_COL_CUM_TIME,     "CumulativeTime" );
    current_view->set_flow_col ( 6, FT_COL_STATE,        "State" );
    current_view->set_flow_col ( 7, FT_COL_COUNT,        "Bin Count"  );
    current_view->set_flow_col ( 8, FT_COL_SW_BIN,       "SW Bin"      );
    current_view->set_flow_col ( 9, FT_COL_HW_BIN,       "HW Bin"      );
    current_view->set_flow_col ( 10, FT_COL_INTERNAL_TIME, "InternalTime" );
    current_view->set_flow_col ( 11, FT_COL_CAL_MODE, "CalMode" );
    current_view->set_flow_col ( 12, FT_COL_FLOWNODE_EXIT_EXPR, "ExitExpr" );
    {
		char buffer[40];  // need a way to find the max number of ports in THIS flow... ( Val )
        for ( int i = 0; i <LargestPortCount; i++ )  // fill the screen, feel the joy.
        {
			sprintf ( buffer, "Port %d Count", i );
            current_view->set_flow_col ( 13+i, FT_COL_EPORT_SITECOUNT, buffer, i   ); //SPR152088 11.03.2014 Lidia
            current_view->select_flow_col ( 13+i, 1 );  // tag as RO
        }
	}
    current_view->select_flow_col ( 1, 1 );
    current_view->select_flow_col ( 4, 1 );
    current_view->select_flow_col ( 5, 1 );
    current_view->select_flow_col ( 6, 1 );

	current_view->select_flow_col ( 10, 1 );
    current_view->select_flow_col ( 11, 1 );

}

void ResultsSheet::DrawCell(int ss_row, int ss_col)
{
	EVO_FlowNode *x1 = NULL;

	Pixmap pm;
    if (m_adapter == NULL) {return;}
    if(ss_col != RES_FLOWNODE_NAME_COL) {return;}

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if(cell == NULL) { return; }
    int spare1 = RS_IS_EMPTY;
    if(cell)
    {
        spare1 = cell->GetSpare1();
    }
    if(spare1 & RS_IS_EMPTY) { return; }

    Widget wid = GetWidget();
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True);


	x1 =m_content_provider->get_row_flownode(ss_row - 1);
	if( getFlowNodeExecType( x1 ) == EV_BIN )
	{
		pm = m_icon_bin->get_pm_at(BIN_ICON);
		int width = 0, height = 0;
		int left= 0, top=0, right=0, bottom=0;
		GetCellLocation(ss_row, ss_col, left, top, right, bottom);
		if (getIconDimensions(pm, (unsigned int *)&width,
				(unsigned int *)&height))
		{
			width = height = 16;
		}
			// we'll have to draw the icon here
		if (pm != None)
		{
			XCopyArea( display, pm, window,  gc, 0, 0, width, height, left, top );  // do icon
		}
	}
	else if (EVT_IS_TEST(getFlowNodeExecType(x1)))
	{
		pm = m_icon_test->get_pm_at(TEST_ICON);
		int width = 0, height = 0;
		int left= 0, top=0, right=0, bottom=0;
		GetCellLocation(ss_row, ss_col, left, top, right, bottom);
		if (getIconDimensions(pm, (unsigned int *)&width,
				(unsigned int *)&height))
		{
			width = height = 16;
		}
			// we'll have to draw the icon here
		if (pm != None)
		{
			XCopyArea( display, pm, window,  gc, 0, 0, width, height, left, top );  // do icon
		}
	}

	else if ( getFlowNodeExecType( x1 ) == EV_CTEST )
	{
		pm = m_icon_ctest->get_pm_at(CTEST_ICON);
		int width = 0, height = 0;
		int left= 0, top=0, right=0, bottom=0;
		GetCellLocation(ss_row, ss_col, left, top, right, bottom);
		if (getIconDimensions(pm, (unsigned int *)&width,
            (unsigned int *)&height))
		{
			width = height = 16;
		}
		// we'll have to draw the icon here
		if (pm != None)
		{
			XCopyArea( display, pm, window,  gc, 0, 0, width, height, left, top );  // do icon
		}
	}
}

/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so
 *              that we can do the appropriate thing for a Browser MouseEvent.
 *              That is, do we need to simply expand the tree or do we need to
 *              change editors?
 */
Boolean ResultsSheet::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type )
    {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 )
                {
					if(is_double_click(ss_row, ss_col, event->xbutton.time))
                    {
						spawnTool(ss_row, ss_col);
					}
                }
            }
            break;
    }
    return TRUE;
}

EVO_FlowNode *ResultsSheet::get_subflow_flownode ( int xindex )
{
    if ( local_flow ) // load in pointers into array
        return ( m_content_provider->get_row_flownode(  xindex ) );
    return NULL;
}

void ResultsSheet::spawnTool(int ss_row, int ss_col)
{
	EVO_FlowNode *x1 = NULL;
    SharedMemory::lock shmLock;
    x1 = get_subflow_flownode ( ss_row - 1 );
    if ( x1 )
	{
		if ( x1->GetExecuteObj() ) // has one
        {
			if(x1->GetExecuteObj()->GetType() == EV_UTEST ||
			   x1->GetExecuteObj()->GetType() == EV_CTEST )
            {
				if( ide_comm->examine_object( x1 ) )
					_gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_0 );
            }
            else if ( x1->GetExecuteObj()->GetType() == EV_BIN )
            {
				EVO_Bin *binn = ( EVO_Bin *)x1->GetExecuteObj();
                if ( bin_comm->examine_object( binn ) )
                {
					_gcm->change_window_cursor( XtWindow (main_window), GCM_CURSOR_0 );
                }
			}
		}
	}
}

void ResultsSheet::PostBGMenu(int mouse_row, int mouse_col, XEvent *event )
{
	int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    int menu_to_use = MULTIMENU_DEFAULT;

    if((mouse_row >= 0 || mouse_col > 0) && (mouse_row < NRows()) && (mouse_col < NCols()))
    {
        setupMenus(mouse_row, mouse_col);
    }

    m_row = mouse_row;
	m_col = mouse_col;

	if (mouse_row == 0) {
		return; }
	else if(mouse_col == RES_FLOWNODE_NAME_COL) {
		if (m_popup_menu)m_popup_menu->popup_menu(FT_MENU_SS_EXAMINE, (XButtonPressedEvent*)event); }
	else if (mouse_col == RES_EXECOBJ_COL || mouse_col == RES_MAJORID_COL || mouse_col == RES_BINCOUNT_COL ||
			 mouse_col == RES_SWBIN_COL || mouse_col == RES_HWBIN_COL || mouse_col == RES_EXITEXPR_COL) {
		if (m_popup_menu)m_popup_menu->popup_menu(FT_MENU_SS_GENERIC, (XButtonPressedEvent*)event); }
	else
		if (m_popup_menu)m_popup_menu->popup_menu(MULTIMENU_DEFAULT, (XButtonPressedEvent*)event);

}

EditorSSheet * get_sheet_interface( Widget thisSheet )
{
    EditorSSheet *interface = NULL;
    if ( thisSheet && XtIsSubclass( thisSheet, spreadsheetWidgetClass ) )
    {
        XtVaGetValues( thisSheet, spreadsheetNinterface, &interface, NULL );
        return(interface);
    }
    return(NULL);
}

void edit_cut_cb( Widget, XtPointer, XtPointer )
{
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( main_window );
    EditorSSheet * sheet = get_sheet_interface( focused_w );

    if ( focused_w && sheet)
    {
        if (sheet->DoCustomCut())
        {
            return;
        }
        // the spreadsheet's ccp works off of the selected cells
        if ( !sheet->SelectedCells( row, col, tr, tc ) )
        {
            // no one is selected... try to select the entry cell
            if ( sheet->EntryCell ( row, col ) )
            {
                sheet->SelectCells( row, col, row, col );
            }
            // otherwise nothing is selected
        }
    }
    // now do the cut
    evm_cut(main_window);
}

void edit_copy_cb( Widget, XtPointer, XtPointer )
{
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( main_window );
    EditorSSheet * sheet = get_sheet_interface( focused_w );

    if ( focused_w && sheet)
    {
        // the spreadsheet's ccp works off of the selected cells
        if ( !sheet->SelectedCells( row, col, tr, tc ) )
        {
            // no one is selected... try to select the entry cell
            if ( sheet->EntryCell ( row, col ) )
            {
                sheet->SelectCells( row, col, row, col );
            }
            // otherwise nothing is selected
        }
    }
    // now do the copy
    evm_copy(main_window);
}

Boolean ResultsSheet::DoCustomCut()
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


    if ( fromCol == RES_FLOWNODE_NAME_COL)
    {
		edit_copy_cb(GetWidget(), NULL, NULL); // uses the same selection process as the edit_cut_cb

        // now send the empty string for the name.
		SetCellText(fromRow, fromCol, "");
		return True; // don't let it do the standard cut!!
    }

    return False; // don't let it do the standard cut!!
}

void edit_paste_cb( Widget, XtPointer, XtPointer )
{
    int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( main_window );
    EditorSSheet *sheet = get_sheet_interface( focused_w );

    if ( focused_w && sheet)
    {
        if ( !sheet->CanPasteClipboard() )
        {
            return;
        }
    }

    if(sheet) { sheet->EnablePaste(); } // BSB

    // now do the paste
    evm_paste(main_window);

    // BSB
    if(sheet && !sheet->GetEnablePasteFlag()) { sheet->SelectReallyPastedCells(); }
}

void edit_clear_cb(Widget, XtPointer, XtPointer)
{
	int row = 0, col = 0, tr=0, tc=0;

    // first set up the selection area if the focused widget is
    // a spreadsheet. Note that if there is already a selection,
    // we leave it alone.
    Widget focused_w = XmGetFocusWidget ( main_window );
    EditorSSheet * sheet = get_sheet_interface( focused_w );

    if ( focused_w && sheet)
    {

		// no one is selected... try to select the entry cell
        if ( sheet->EntryCell ( row, col ) )
        {

			// now send the empty string for the name.
			sheet->SetCellText(row, col, "");

        }
    }

}

void ResultsSheet::GoTo()
{
    int row = m_row, col = m_col, tr = 0, tc = 0;
	SharedMemory::lock shmLock;
	EVO_FlowNode *x1 = NULL;
	int reason, portnum, count = 0;
	BaseSymbol *bs = NULL;
	const char * name = NULL;
	bfNode *bn = NULL;
	auto canvas = graphicsObj->canvas();
	x1 = m_content_provider->get_row_flownode(row - 1);
	reason = current_view->get_flow_col_reason( 0 );
	portnum = current_view->get_flow_col_portnumber( 0 );
	bs = current_view->get_flow_col_basesymbol ( 0 );
	name = m_content_provider->get_flow_row_string( row - 1, getExprDisplay(), reason, portnum, bs, site_num );
	for (int i = 0; i < x1->GetSubFlowParent()->GetNumberOfNodes(); ++i) {
		if (strcmp(name, graphicsObj->getNodeFromIndex(i)->flownode()->GetDisplayName()) == 0) {
			bn = graphicsObj->getNodeFromIndex(i);
		}
	}
	int old_mode = ViewState->GetValue();
	ViewState->SetValue ( GRAPHICS_FRAME );
	XtSetSensitive(countMenu, False);
	XtSetSensitive(displayMenu, False);
	manage_area(0);
	EVM_set_option ( viewingMenu, ViewState->GetValue() );

	if (old_mode != ViewState->GetValue() && calSelectionDialog)
	{
				   // won't do anything if we've closed the dlog
		calSelectionDialog->RefreshAll();
		majorIdDlog->RefreshAll();
	}
	if (bn) {
		bn->updateText(&text_toggles[0]);
		canvas->delSelectGroup();
		canvas->selectObj(bn->group(),false);
		reason = current_view->get_flow_col_reason( 0 );
		portnum = current_view->get_flow_col_portnumber( 0 );
		bs = current_view->get_flow_col_basesymbol ( 0 );
		name = m_content_provider->get_flow_row_string( row - 1, getExprDisplay(), reason, portnum, bs, site_num );
		XmTextSetString( commandText,(char*) EV_NS(name));
	}
}

void ResultsSheet::do_name_menu(Widget widget, XtPointer client_data, XtPointer )
{
   int row = 0, col = 0, tr = 0, tc = 0;
   std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
   EVO_FlowNode *x1 = NULL;
   ResultsSheet *page = ( ResultsSheet *)evm_get_info_pointer ( widget );

   if(page == NULL) { return; }
   if ( !page->SelectedCells( row, col, tr, tc ) )
   {
	   // no one is selected... try to select the entry cell
       if (page->EntryCell ( row, col ) )
       {
		   page->SelectCells( row, col, row, col );
       }
            // otherwise nothing is selected
    }

   switch ( number )
   {
      case 0 :  /*Examine*/
         {
			page->spawnTool(page->getRow(), page->getCol());
         }
         break;
	  case 1: /*Go To*/
		 {
			page->GoTo();
		 }
		  break;
      case 3 :  /* cut */
         {
			 XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
			 edit_cut_cb(NULL, NULL, NULL);
         }
         break;
      case 4 :  /* copy */
         {
			 XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
			 edit_copy_cb(NULL, NULL, NULL);
			 break;
         }
         break;
      case 5 :  /* paste */
         {
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
			 edit_paste_cb(NULL, NULL, NULL);
			 break;
         }
         break;
      case 6 :  /* clear */
         {
			 XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_clear_cb(NULL, NULL, NULL);
         }
         break;
     default:
       break;
   }
}

void ResultsSheet::do_sheet_menu(Widget widget, XtPointer client_data, XtPointer )
{
   int row = 0, col = 0, tr = 0, tc = 0;
   std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
   EVO_FlowNode *x1 = NULL;
   ResultsSheet *page = ( ResultsSheet *)evm_get_info_pointer ( widget );

   if(page == NULL) { return; }
   if ( !page->SelectedCells( row, col, tr, tc ) )
   {
	   // no one is selected... try to select the entry cell
       if (page->EntryCell ( row, col ) )
       {
		   page->SelectCells( row, col, row, col );
       }
            // otherwise nothing is selected
    }

   switch ( number )
   {
      case 2 :  /* cut */
         {
			 XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
			 edit_cut_cb(NULL, NULL, NULL);
         }
         break;
      case 3 :  /* copy */
         {
			 XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
			 edit_copy_cb(NULL, NULL, NULL);
			 break;
         }
         break;
      case 4 :  /* paste */
         {
             XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
			 edit_paste_cb(NULL, NULL, NULL);
			 break;
         }
         break;
      case 5 :  /* clear */
         {
			 XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
             edit_clear_cb(NULL, NULL, NULL);
         }
         break;
     default:
       break;
   }
}

void ResultsSheet::setupMenus(int ss_row, int ss_col)
{
    int menu = 5;
    EVO_FlowNode *x1 = m_content_provider->get_row_flownode(ss_row - 1);
    m_popup_menu->disable_menu_entry(menu, 0 );
    m_popup_menu->disable_menu_entry(menu, 1 );
    m_popup_menu->disable_menu_entry(menu, 3 );
    m_popup_menu->disable_menu_entry(menu, 4 );
    m_popup_menu->disable_menu_entry(menu, 5 );
	m_popup_menu->disable_menu_entry(menu, 6 );

    // nothing if the heading row or if not in the cal name column
    if (ss_row > 0 && ss_col == 0)
    {
        //SPR150702 6.11.2013 Lidia
		BaseSymbol *object = x1->GetExecuteObj();
		ev_type xtype = EV_BEGIN_TYPES;
		if ( object ) xtype = object->GetType();
		if (xtype == EV_UTEST
				|| xtype == EV_CTEST
				|| xtype == EV_BIN) {
			 m_popup_menu->enable_menu_entry(menu, 0 );
			 m_popup_menu->show_menu_entry(menu, 0 );
		}
		else {
			 m_popup_menu->hide_menu_entry(menu, 0 );
		}
		m_popup_menu->enable_menu_entry(menu, 1 );
		m_popup_menu->enable_menu_entry(menu, 3 );
		m_popup_menu->enable_menu_entry(menu, 4 );
		m_popup_menu->enable_menu_entry(menu, 5 );
		m_popup_menu->enable_menu_entry(menu, 6 );
        return;
    }

	menu = 0;
	m_popup_menu->disable_menu_entry(menu, 2 );
    m_popup_menu->disable_menu_entry(menu, 3 );
    m_popup_menu->disable_menu_entry(menu, 4 );
	m_popup_menu->disable_menu_entry(menu, 5 );

	if (ss_row > 0 && (ss_col == 2 || ss_col == 3 || ss_col == 7 || ss_col == 8 || ss_col == 9 || ss_col == 12))
    {
		m_popup_menu->enable_menu_entry(menu, 2 );
		m_popup_menu->enable_menu_entry(menu, 3 );
		m_popup_menu->enable_menu_entry(menu, 4 );
		m_popup_menu->enable_menu_entry(menu, 5 );
        return;
    }
}

const char *ResultsSheet::get_string ( int app_row, int app_col, int ExprMode )
{  // for use with the command line.
    if ( app_row == -1 )
        return ( current_view->get_flow_col_title ( app_col) );
    int reason = current_view->get_flow_col_reason( app_col);
    int portnum = current_view->get_flow_col_portnumber( app_col);
    BaseSymbol *bs = current_view->get_flow_col_basesymbol ( app_col);
    return ( m_content_provider->get_flow_row_string ( app_row, ExprMode, reason, portnum, bs, site_num ) ); // exprdisplay
}

void ResultsSheet::adjustColumns(Boolean suppressRedraw)
{
    int num_rows = NRows();
    int num_cols = NCols();

    int * minWidths = new int[num_cols+1];
    memset(minWidths, 0, sizeof(int)*(num_cols+1));

    int first_visible_row = -1;
    int rr = 0;
    for(rr = 0; rr < num_rows; rr++)
    {
		int left= 0, top=0, right=0, bottom=0;
        if(GetCellLocation(rr, RES_FLOWNODE_NAME_COL, left, top, right, bottom))
        {
			first_visible_row = rr;
			break;
		}
	}


    minWidths[RES_FLOWNODE_NAME_COL] = RES_DEFAULT_MIN_COL_WIDTH;
    for(int cc = RES_FLOWNODE_NAME_COL; cc < num_cols; cc++  )
    {
		int textWidth = 68;// by default I'm not going smaller than this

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

				const char* text = getCellObjectText(rr, cc, (ev_ExprDisplayMode)getExprDisplay());
				if(text)
				{
					rowWidth = XTextWidth(style.font, text, strlen(text));
				}
				textWidth = maxWidth(rowWidth,textWidth);
			}
		}
		if(cc == RES_FLOWNODE_NAME_COL) {
			textWidth += 80;
		}

		minWidths[cc] = textWidth;
	}

    // resize the columns, but don't override the user
    SetColMinWidths(minWidths, True, 0, INT_MAX, suppressRedraw,False);
}

void ResultsSheet::ReDimension(Boolean suppressRedraw)
{
    int num_obj = GetNumOfDisplayRows(); // number of rows in the cache
    int num_ss = NRows();

    if (num_obj > num_ss)
    {
        // we must grow by adding rows at the end
        int nInsertedRows = num_obj - num_ss;
        InsertRows(nInsertedRows, num_ss, False, 0, NULL, False);
    }
    else if (num_obj < num_ss)
    {
        // we must shrink
        int nDeletedRows = num_ss - num_obj;

        // be sure to leave at LEAST 1 row:
        nDeletedRows -= (num_obj == 0)?1:0;

        if (nDeletedRows > 0)
        {
            DeleteRows(nDeletedRows, 0, False, 0, NULL, False);
        }
    }
    // otherwise, there is no need to adjust the spreadsheet
    num_obj = GetNumOfDisplayCols();
    num_ss = NCols();

    if (num_obj > num_ss)
    {
        // we must grow by adding cols at the end
        int nInsertedCols = num_obj - num_ss;
        InsertCols(nInsertedCols, num_ss, False, 0, NULL, False);
    }
    else if (num_obj < num_ss)
    {
        // we must shrink
        int nDeletedCols = num_ss - num_obj;

        // be sure to leave at LEAST 1 col:
        nDeletedCols -= (num_obj == 0)?1:0;

        if (nDeletedCols > 0)
        {
            // delete from the end so that we don't lose the columnwidths
            DeleteCols(nDeletedCols, 0, num_ss-nDeletedCols, 0, NULL, False);
        }
    }
    // otherwise, there is no need to adjust the spreadsheet

    // allow the derived classes to make updates to their
    // column widths if desired.
    adjustColumns(suppressRedraw);
}

// wrapper to cause BOTH sheets to re-fill their cache,
// recalculate their dimensions, and then redraw everything
void ResultsSheet::RefreshAll(EVO_SubFlow *floptr)
{
      // Removed the check for selected flownode. We don't really care at this point.

      TR_DEBUG0( FLOW_TOOL,BIT_12,0,"ResultsSheet::RefreshAll() managed " );

      set_flow(floptr);

        // dump and reread the data
      fillCache();

      // resize based upon the size of the tables
      ReDimension(True);

      // redraw all of the cells in the tables
      RedrawAll();
}

// how many categories do we have?
Boolean ResultsSheet::calculate_internals()
{
    return(True);
}

void ResultsSheet::set_port_view ( int view )
{
    ViewPort = view;
    RedrawAll();
}


