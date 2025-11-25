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

#define ICON_SIDE_SIZE 26
#define GUESSED_MAX 80

#include <tool_globals.hxx>

#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#include <DoubleClick.hxx>

#include <spec_finder.hxx>
#include "globalWid.hxx"
#include "include/EVO_ExprVariance.hxx"
#include "include/EVO_ParameterVariance.hxx"
#include "include/EVO_RelativeVariance.hxx"
#include "include/EVO_SpecVariance.hxx"
#include "include/motif_common.hxx"
#include "UtlObjectFinder.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

static char paste_buffer[4096];
static BaseSymbol *paste_object = NULL;
Time delta_click = 200;

extern ev_ExprDisplayMode ExprMode;
extern EV_Comm *device_comm; // 10-14-95 VG
extern EV_Comm *econ_comm; // 10-14-95 VG
extern EV_Comm *expr_comm;
extern EV_Comm *spec_comm;
extern EV_Comm *axis_comm;
extern EV_Comm *plot_comm; // 10-4-95 VG
extern Gcm *gcm;
extern int show_tracking;
extern Widget findPlotFinder, clonePlotFinder, cloneAxisFinder;  // 10-4-95 VG
extern Widget insertPlotFinder, iclonePlotFinder, icloneAxisFinder;  // 10-4-95 VG
extern Widget findParamFinder, insertParamFinder, econFinder; // 10-4-95 VG
extern utlObjectFinderDialog *findShmooFinder, *insertShmooFinder;

extern margin_frame *margin_matrix;
spec_finder *finder = NULL;

void set_watch_cursor();
void validate_margin_context(); // just do it, in callbacks.cxx 10-3-95 VG
void go_find_axis( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void go_findclone_axis( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void go_find_parameter( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void go_insert_axis( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void go_insertclone_axis( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void go_insert_parameter( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data );
void go_insert_econ( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data ); // 10-14-95 VG
void manage_findpingroup( const char *pins );  // in enVisionInit.cxx

void manage_findparam(Expr*);  // in callbacks.cxx

void manage_findecon();  // in callbacks.cxx
void remote_pspec_map( Widget selBox ); // 8-7-93 VG, in callbacks.cxx
void manage_findfilter();  //10-24-95 VG in callbacks.cxx
void set_message_text ( const char* string ); // 8-4-93 VG
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

////      #    ######  ######           #####  ####### ######  #######
////     # #   #     # #     #         #     # #     # #     # #
////    #   #  #     # #     #         #       #     # #     # #
////   #     # ######  ######          #       #     # #     # #####
////   ####### #       #               #       #     # #     # #
////   #     # #       #               #     # #     # #     # #
////   #     # #       #       #######  #####  ####### ######  #######

static inline EVO_Axis *getAxis(BaseSymbol *shmoo)
        { return static_cast<UNO_Shmoo *>(shmoo)->GetAxis(0); } // first axis

static inline EVO_Variance *getVariance(EVO_Axis *axis)
        { return (axis ? axis->GetVariance(AXIS_VARIANCE_0) : 0); }

const char *decompose_filter_left( const char* filter_string ) // returns the stuff before the '-'
{                                                  // which is the wftid name. 10-3-95 VG
    static char left_term[80];
    int len = 0, dash = 0;
    left_term[0] = '\0';
    if ( filter_string )
    {
        len = strlen ( filter_string );
        for ( dash=0; dash<len; dash++ )
        {
            if ( filter_string[dash] == '-' ) break;
            if ( filter_string[dash] == '\0' ) break;
	   left_term[dash] = filter_string[dash];
        }
        left_term[++dash] = '\0';
    }
    return ((char*)left_term);
}

const char *decompose_filter_right( const char* filter_string ) // the right side is the cpgid name ???
{
    static char right_term[80];
    int len = 0, step = 0, dash = 0;
    right_term[0] = '\0';
    if ( filter_string )
    {
        len = strlen ( filter_string );
        for ( dash=0; dash<len; dash++ )
            if ( filter_string[dash] == '-' ) break;
        dash++;
        for ( step=0; step<len-dash; step++ )
            right_term[step] = filter_string[dash+ step];
        right_term[++step] = '\0';
    }
    return ((char*)right_term);
}

const char *EnumToName ( EVO_PatSetup::PinDirection wft_dir )  // utility stuff 10-3-95 VG
{
    switch (wft_dir)
    {
      case  EVO_PatSetup::Drive: return ( "Drive" );
      case  EVO_PatSetup::Compare: return ( "Compare" );
      case  EVO_PatSetup::BiDirect: return ( "BiDirect" );
    }
    return("Unknow");
}

void vary_expression ( const Expr *expr_to_vary )  // 10-14-95 VG
{
   if ( expr_to_vary != NULL )
   {
       SharedMemory::lock shmLock;  // get semaphore
       ExprFundementalType etype = expr_to_vary->GetFundementalType ();
  	   if (expr_comm == NULL) return;
       if ( etype == EXPR_PIN ) //SPAWN THE DEVICE_TOOL TO LOOK AT PIN EXPRESSIONS
       {
  	   if ( device_comm == NULL) return;
           device_comm->set_custom_dtype (EV_PIN_GROUP_EXPR);
           device_comm->set_custom_data (expr_to_vary);
           device_comm->examine_object ();
	   set_watch_cursor();
       }
	 // EV_Comm *new_comm = new(BASE_SHMINFO) EV_Comm (WindowID); //create a new EV_Comm object
	 // new_comm->set_tool_name (EVC_vary); // changed to enum instead of name, 10-19-94 VG
	 // new_comm->set_custom_dtype (EV_EXPR);
	 // new_comm->set_custom_data (expr_to_vary);
	 // new_comm->spawn_child_no_obj ();
	 // varytool is obselete
  	   if (expr_comm == NULL) return;
           expr_comm->examine_object( expr_to_vary );
   }
}

void expr_expression ( const Expr *expr_to_vary )  // 10-14-95 VG
{
   if ( expr_to_vary != NULL )
   {
       SharedMemory::lock shmLock;  // get semaphore
        if ( expr_comm  )
	  if ( expr_comm->examine_object( expr_to_vary ) )
            set_watch_cursor();
   }
}

void showShmooFinder()
{
}

void spawn_find_axis_finder ()
{
    validate_margin_context(); // just do it 10-3-95 VG

    if (!findShmooFinder)
        findShmooFinder = utlCreateObjectFinder(main_window, gcm);
    findShmooFinder->ShowFinder(EV_SHMOO, (XtCallbackProc)go_find_axis);
}
void spawn_find_axis_clone_finder ()
{
    validate_margin_context(); // just do it 10-3-95 VG
    cloneAxisFinder = enVision_object_list( cloneAxisFinder,
                                            main_window, EV_AXIS,
                                            (XtCallbackProc) go_findclone_axis,
                                            "Clone Axis", // list
                                            "CloneAxis_enVisionObjectDialog"); //88916
}
void spawn_find_param_finder()
{
    validate_margin_context(); // just do it 10-3-95 VG
    // finder.destroy();
    if (finder == NULL)
	finder = new spec_finder;
    finder->manage (main_window, NULL, (XtCallbackProc)go_find_parameter);
 /*    if ( findParamFinder == NULL ) // create selection box if not initialized, otherwise just show it.
    {
        findParamFinder = XmCreateSelectionDialog( main_window, "FindParameter", NULL, 0 );  // create selection dialog
        XtAddCallback ( findParamFinder, XmNokCallback, (XtCallbackProc) go_find_parameter, NULL );
        XtUnmanageChild ( XmSelectionBoxGetChild ( findParamFinder, XmDIALOG_SELECTION_LABEL ));  // dump these, we dont
        XtUnmanageChild ( XmSelectionBoxGetChild ( findParamFinder, XmDIALOG_TEXT ));  // dump these, we dont
        XtUnmanageChild ( XmSelectionBoxGetChild ( findParamFinder, XmDIALOG_HELP_BUTTON ));  // dump these, we dont
        XtUnmanageChild ( XmSelectionBoxGetChild ( findParamFinder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
    }
    remote_pspec_map( findParamFinder ); // 8-7-93 VG, in support_callbacks.cxx
    XtManageChild ( findParamFinder );  // make the selection dialog box show
    // up.
    */
}
void spawn_insert_axis_finder ()
{
    validate_margin_context(); // just do it 10-3-95 VG

    if (!insertShmooFinder)
        insertShmooFinder = utlCreateObjectFinder(main_window, gcm);
    insertShmooFinder->ShowFinder(EV_SHMOO, (XtCallbackProc)go_insert_axis);
}
void spawn_insert_axis_clone_finder ()
{
    validate_margin_context(); // just do it 10-3-95 VG
    icloneAxisFinder = enVision_object_list( icloneAxisFinder,
                                             main_window, EV_AXIS,
                                             (XtCallbackProc) go_insertclone_axis,
                                             "Insert Clone Axis", // list
                                             "ICloneAxis_enVisionObjectDialog" ); //88916
}
void spawn_insert_param_finder()
{
    validate_margin_context(); // just do it 10-3-95 VG
    //finder.destroy();
    if (finder == NULL)
	finder = new spec_finder;
    finder->manage (main_window, NULL, (XtCallbackProc)go_insert_parameter);
 /*    if ( insertParamFinder == NULL ) // create selection box if not initialized, otherwise just show it.
    {
        insertParamFinder  = XmCreateSelectionDialog( main_window, "InsertParameter", NULL, 0 );  // create selection dialog
        XtAddCallback (   insertParamFinder, XmNokCallback, (XtCallbackProc)go_insert_parameter, NULL );
        XtUnmanageChild ( XmSelectionBoxGetChild (   insertParamFinder, XmDIALOG_SELECTION_LABEL ));  // dump these, we dont
        XtUnmanageChild ( XmSelectionBoxGetChild (   insertParamFinder, XmDIALOG_TEXT ));  // dump these, we dont
        XtUnmanageChild ( XmSelectionBoxGetChild (   insertParamFinder, XmDIALOG_HELP_BUTTON ));  // dump these, we dont
        XtUnmanageChild ( XmSelectionBoxGetChild (   insertParamFinder, XmDIALOG_APPLY_BUTTON )); // want to look at them!
    }
    remote_pspec_map( insertParamFinder ); // 8-7-93 VG, in support_callbacks.cxx
    XtManageChild ( insertParamFinder );  // make the selection dialog box show
    // up.
    */
}

void spawn_econ_finder()
{
    validate_margin_context(); // just do it 10-3-95 VG
    insertParamFinder = enVision_object_list( econFinder,
                                              main_window, EV_EXPR_CONTEXT, (XtCallbackProc)go_insert_econ, "ExprContext" );
}


////     #                            ######
////    # #    #    #     #     ####  #     #   ####    ####
////   #   #    #  #      #    #      #     #  #    #  #    #
////  #     #    ##       #     ####  ######   #       #    #
////  #######    ##       #         # #     #  #  ###  #    #
////  #     #   #  #      #    #    # #     #  #    #  #    #
////  #     #  #    #     #     ####  ######    ####    ####


void MarginBgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;  // unselected
   identity[AXIS_BGO_MODE] = BGO_DISPLAY_NONE;
   identity[AXIS_BGO_SPECIAL] = 0;
   identity[AXIS_BGO_OBJ_INDEX] = NON_INDEX;
   setPixmap ( None, 0, 0 );
   setColors ( 4, 0 );
   labelString ( NULL );
}

void MarginBgo::display ( int x_entry, int y_entry )
{
    if ( identity[BGO_SAFE] == False ) return;  // turn off bgo

    int icon_offset = 0;

    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
    Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

    XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted );

    if ( identity[AXIS_BGO_MODE] == BGO_DISPLAY_CHECK_SET || identity[AXIS_BGO_MODE] == BGO_DISPLAY_CHECK_RESET )
    {
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
    }
    else if ( identity[BGO_SELECT_DISABLE] > 0 )   // Its a read only cell
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( HEADING_COLOR ) );  // ro color
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_SELECT] > 0 )   // its a selected cell
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( SELECT_COLOR ) ); // invert fg/bg
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_BG] > 0 )   // its a colorized cell
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG] ) ); // mask, etc.
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else // its a uncolored cell
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

    if ( local_pixmap != None )
    {
        XCopyArea( Gcmo->get_display(), local_pixmap, Cso->swid, (GC)Gcmo->get_GC(4),
                   0, 0, ICON_SIDE_SIZE, ICON_SIDE_SIZE, x_entry+1, y_entry+3 );  // do icon
        icon_offset = ICON_SIDE_SIZE + 6;
    }

    //if ( identity[BGO_SELECT] > 0 )   // its a selected cell
    //   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG]) );  //invert fg/bg
    //else
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );  // normal text color

    Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3
    if ( buffer[0] != '\0' )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                      x_entry+4+icon_offset,
                      y_entry + Rect[0].height-Gcmo->get_font_descent( identity[BGO_FONT] ) - 3,
                      buffer, strlen(buffer) );
    }
    else if ( BGOName != NULL )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4), // X params
                      x_entry + 6+icon_offset,
                      y_entry + Rect[0].height - 6,
                      BGOName, strlen(BGOName) );  // text
    }

    if ( identity[AXIS_BGO_MODE] == BGO_DISPLAY_TRACK )  // corner triangle visual indcator... tracking ???
    {
        XPoint arrow[4];
        arrow[0].x = Rect[0].x+1;   arrow[0].y = Rect[0].y+1; // the point
        arrow[1].x = Rect[0].x+11;  arrow[1].y = Rect[0].y+1;
        arrow[2].x = Rect[0].x+1;   arrow[2].y = Rect[0].y+10;
        arrow[3].x = arrow[0].x;    arrow[3].y = arrow[0].y;
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(8) ); //special color
        XFillPolygon ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), (XPoint*)arrow, 3, Convex, CoordModeOrigin );
    }

    if ( identity[AXIS_BGO_SPECIAL] > 0 )  // "special_display" from exprTool
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(8) ); //special color
        int off = 3;
        XDrawRectangle (Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                        Rect[0].x + off,  Rect[0].y + off,  Rect[0].width - 2*off, Rect[0].height - 2*off );
    }

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(3) ); // border color
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x,
                Rect[0].y+Rect[0].height-2,
                Rect[0].x+Rect[0].width-2,
                Rect[0].y+Rect[0].height-2 );// bottom side
    XDrawLine ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                Rect[0].x+Rect[0].width-2,
                Rect[0].y,
                Rect[0].x+Rect[0].width-2,
                Rect[0].y+Rect[0].height-2 );// Right side

    if ( identity[AXIS_BGO_MODE] == BGO_DISPLAY_CHECK_SET )  // corner triangle visual indcator... tracking ???
    {
        Rect[0].x = x_entry + 4;
        Rect[0].y = y_entry + 4;
        Rect[0].width = ( Rect[0].height / 2 );  // make it square
        Rect[0].height = Rect[0].width;
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(9) ); //toggle color
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );

        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( 3 ) ); // BORDER_COLOR
        XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );  // black border, shadow
        Rect[0].width = Rect[0].width - 1;
        Rect[0].height = Rect[0].height -1;
        XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }

    if ( identity[AXIS_BGO_MODE] == BGO_DISPLAY_CHECK_RESET )  // corner triangle visual indcator... tracking ???
    {
        Rect[0].x = x_entry + 4;
        Rect[0].y = y_entry + 4;
        Rect[0].width = ( Rect[0].height / 2 );  // make it square
        Rect[0].height = Rect[0].width;
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(2) ); //RO_COLOR
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( 3 ) );
        XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );  // black border
        Rect[0].width = Rect[0].width - 1;
        Rect[0].height = Rect[0].height -1;
        XDrawRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }

}


////  ######  ####### #     #         #         ###    #####  #######
////  #     # #     # #  #  #         #          #    #     #    #
////  #     # #     # #  #  #         #          #    #          #
////  ######  #     # #  #  #         #          #     #####     #
////  #   #   #     # #  #  #         #          #          #    #
////  #    #  #     # #  #  #         #          #    #     #    #
////  #     # #######  ## ##  ####### #######   ###    #####     #
// 5-30-95 VG

row_node *row_list::alloc_node (  BaseSymbol *bsym, int header, int obj_index )
{
    TR_DEBUG3( AXIS_TOOL,BIT_11,0,"row_list::alloc_node(0x%X, %d, %d)", bsym, header, obj_index  );
    row_node *temp = new row_node (  bsym, header, obj_index );
    return ( temp );
}

void row_list::dealloc_node ( int at_index )
{
    TR_DEBUG1( AXIS_TOOL,BIT_11,0,"row_list::dealloc_node(%d)",at_index );
    if ( get_index ( at_index ) != NULL )
    {
        row_node* temp = (row_node*)get_index ( at_index );
        delete temp;
        clear_index ( at_index );
    }
}

row_list::row_list() : pointer_base ()
{
    TR_DEBUG0( AXIS_TOOL,BIT_11,0,"row_list::row_list()");
    num_selected = 0;
    local_axis_pixmap = None; // 10-6-95 VG
    local_plot_pixmap = None;
    local_null_pixmap = None;
    local_excontext_pixmap = None;
}

row_list::~row_list()
{
    TR_DEBUG0( AXIS_TOOL,BIT_11,0,"row_list::~row_list()");
    for ( int i=0; i<void_ptr_length; i++ )
        dealloc_node(i);
}

int row_list::list_len() const      // number of nodes in the list
{
   return ( get_last() + 1 );
}

void row_list::set_row ( int row, BaseSymbol *bsym, int header, int obj_index  ) // set row, replace current index contents
{
    TR_DEBUG4( AXIS_TOOL,BIT_11,0," row_list::set_row (%d, 0x%X, %d, %d)",row, bsym,header,obj_index );
    dealloc_node ( row );
    set_index ( row, (void*)alloc_node(bsym, header, obj_index) );
}

void row_list::clear_list()       // removes contents ( row_nodes ) in the list
{
    TR_DEBUG0( AXIS_TOOL,BIT_11,0,"row_list::clear_list()");
    for ( int i=0; i<void_ptr_length; i++ )
        dealloc_node(i);
    calculate_internals();
}


int row_list::get_row_object_index ( int row )
{
    TR_DEBUG1( AXIS_TOOL,BIT_11,0,"row_list::get_row_object_index(%d)", row);
    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
        return ( no1->get_object_index() );
    return NON_INDEX;
}


int row_list::get_row_status ( int row )
{
  TR_DEBUG1( AXIS_TOOL,BIT_11,0," row_list::get_row_status(%d )", row );
  row_node *no1 = (row_node *)get_index (row);
  if ( no1 )
    return( no1->get_header_type());
  return ( NON_INDEX );
}

int row_list::get_cell_status ( int  row, int col )
{
    TR_DEBUG2( AXIS_TOOL,BIT_11,0," row_list::get_cell_status(%d,%d)", row, col);
    EVO_Variance *xvar = NULL;
    UNO_Margin *margin_ptr = NULL;
    BaseSymbol *row_object = NULL;
    SharedMemory::lock shmLock;     // get semaphore
    int num = 0;

    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
    {
        if ( no1->get_header_type() == NON_INDEX ) // its a blank.
	  {
	    return CELL_MENU;
	  }
        else if ( no1->get_header_type() == NON_HEADER ) // is a data row...
        {
            if ( row_object = no1->get_object() )  // has an object
            {
                // determine this rows "type"
                if ( row_object->GetType() == EV_PLOT )
                {
		  fprintf ( stderr, "EV_PLOT  \n" );
                    if ( col == PLOT_COL_NAME ) return ( CELL_MENU );
                    if ( col == PLOT_COL_A0_PARAM || col == PLOT_COL_A1_PARAM
                         || col == PLOT_COL_A2_PARAM || col == PLOT_COL_A3_PARAM ) return (PARAM_MENU);
                    if ( col == PLOT_COL_A0_PINS ||col == PLOT_COL_A1_PINS
                         || col == PLOT_COL_A2_PINS || col == PLOT_COL_A3_PINS ) return (PINGROUP_MENU);
                    if ( col == PLOT_COL_A0_STEPS || col == PLOT_COL_A1_STEPS
                         || col == PLOT_COL_A2_STEPS || col == PLOT_COL_A3_STEPS ) return (STEPS_MENU);
                    if ( col == PLOT_COL_A0_START || col == PLOT_COL_A1_START
                         || col == PLOT_COL_A2_START || col == PLOT_COL_A3_START ) return (START_MENU);
                    if ( col == PLOT_COL_A0_STOP  || col == PLOT_COL_A1_STOP
                         || col == PLOT_COL_A2_STOP || col == PLOT_COL_A3_STOP ) return (STOP_MENU);
                    if ( col == PLOT_COL_A0_INC || col == PLOT_COL_A1_INC
                         || col == PLOT_COL_A2_INC || col == PLOT_COL_A3_INC ) return (INCR_MENU);
                }
                else if ( row_object->GetType() == EV_SHMOO )
                {
                    xvar = getVariance(getAxis(row_object));
                    if ( xvar )
                    {
                        if ( col == AXIS_COL_NAME )  return (CELL_MENU);
                        else if ( col == AXIS_COL_POST ) return (POST_MENU );
                        else if ( col == AXIS_COL_TITLE ) return (TITLE_MENU );  // 10-20-95 VG
                        else if ( col == AXIS_COL_PINS ) return (PINGROUP_MENU );
                        else if ( col == AXIS_COL_OBJECT ) return ( PARAM_MENU );
                        else if ( col == AXIS_COL_STEPS ) return (STEPS_MENU );
                        else if ( col == AXIS_COL_START ) return (START_MENU );
                        else if ( col == AXIS_COL_STOP ) return (STOP_MENU );
                        else
                        {
                            switch ( xvar->GetType() )
                            {
                              case EVO_Variance::PARAMETER:
                                if ( col == AXIS_COL_PARAM_INCR ) return (INCR_MENU );
                                break;
                              case EVO_Variance::SPEC:
                                if ( col == AXIS_COL_SPEC_START_CONTEXT ) return ( CONTEXT_MENU  );
                                if ( col == AXIS_COL_SPEC_STOP_CONTEXT ) return ( CONTEXT_MENU );
                                break;
                              case EVO_Variance::EXPRESSION:
                                if ( col == AXIS_COL_EXPR_INCR ) return (INCR_MENU );
                                if ( col == AXIS_COL_EXPR_ALGOR ) return (ALGORITHM_MENU ); //  134764
                                break;
                              case EVO_Variance::RELATIVE:
                                if ( col == AXIS_COL_RELATIVE_DIR ) return ( DIR_MENU );
                                if ( col == AXIS_COL_RELATIVE_WFTID ) return ( WFTID_MENU );
                                break;
                              case EVO_Variance::ABSOLUTE: return (AXIS_MENU);
                            }
                        }
                    }
                }
                return ( CELL_MENU ); // default to cell if you cant figure it out...
            }
	    else
	      {
		return (CELL_MENU); //  row is there, object is NULL
	      }
        }
        else // its a header
	  {
	    return -2;
	  }
    }
    if ( row >= 0 ) return ( CELL_MENU );
    return -2;
}

void row_list::set_row_string( int row, int col, const char *string ) // set string for column
{
    TR_DEBUG3( AXIS_TOOL,BIT_11,0,"row_list::set_row_string(%d,%d, %s)", row,col, string);
    SharedMemory::lock shmLock;     // get semaphore
    int header_type = NON_INDEX;
    BaseSymbol *symbol = NULL;
    EVO_Plot *xplot = NULL;
    EVO_Axis *xaxis = NULL;
    EVO_Variance *xvar = NULL;
    EVO_ParameterVariance *pv = NULL;
    EVO_SpecVariance *sv = NULL;
    EVO_ExprVariance *ev = NULL;
    EVO_Parameter *pa = NULL;
    EVO_RelativeVariance *rv = NULL;

    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
    {
        header_type = no1->get_header_type();
        if ( header_type == NON_INDEX )
        {
        }
        else if ( header_type == NON_HEADER) // it's a data bearing row !!!!!
        {
            symbol = no1->get_object();
            if ( symbol ) // got one!
            {
                switch ( symbol->GetType() )
                {
                  case EV_PLOT:
                    xplot = ( EVO_Plot*) symbol;
                    if ( col == PLOT_COL_NAME )
                    {
                        // rename or replace it ???
                    }

                    else if ( col == PLOT_COL_A0_PARAM || col == PLOT_COL_A1_PARAM
                        || col == PLOT_COL_A2_PARAM || col == PLOT_COL_A3_PARAM )
                    {
                        if ( col == PLOT_COL_A1_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                switch ( xvar->GetType() )
                                {
                                  case EVO_Variance::PARAMETER:
                                    {
                                        pv = xvar->CastToParameterVariance();
                                        pa = pv->GetParameter ( 0 );
                                        if ( pa )
                                        {
                                            if ( string == NULL ) // perform delete operation
                                            {
                                               pv->DelParameter( pa );
                                            }
                                        }
                                        else
                                        {
                                            pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM ); // find or create the param ...
                                            if ( pa )
                                            {
                                                if ( ! pv->AddParameter( pa ) )
                                                {
                                                    //   set_message_text ( "Parameter insert failed." );
                                                }
                                            }
                                        }
                                    }
                                   break;
                                  case EVO_Variance::SPEC:
                                    sv = xvar->CastToSpecVariance();
                                    pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM );
                                    if ( pa )
                                        sv->SetReferenceParameter ( pa );
                                     break;
                                  case EVO_Variance::EXPRESSION:
                                    ev = xvar->CastToExprVariance();
                                    ev->ChangeSendTo ( 0, string );
                                    break;
                                  case EVO_Variance::RELATIVE:
                                    rv = xvar->CastToRelativeVariance();
                                    pa = rv->GetParameter ();
                                    if ( pa )
                                    {
                                        if ( string == NULL ) // perform delete operation
                                            rv->SetParameter( NULL );
                                    }
                                    else
                                    {
                                        pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM ); // find or create the param ...
                                        if ( pa )
                                            rv->SetParameter( pa );
                                    }
                                    break;
                                  case EVO_Variance:: ABSOLUTE:
                                    break;
                                }
                            }
                        }
                    }
                    else if ( col == PLOT_COL_A0_PINS ||  col == PLOT_COL_A1_PINS
                              || col == PLOT_COL_A2_PINS ||  col == PLOT_COL_A3_PINS )
                    {
                        if ( col == PLOT_COL_A1_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                         if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                              xvar->SetPinFilter( string );
                            }
                        }
                    }
                    else if ( col == PLOT_COL_A0_STEPS ||  col == PLOT_COL_A1_STEPS
                       || col == PLOT_COL_A2_STEPS || col == PLOT_COL_A3_STEPS )
                    {
                        if ( col == PLOT_COL_A1_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xaxis->ChangeNumberOfSteps(string);
                        }
                    }
                    else if ( col == PLOT_COL_A0_START || col == PLOT_COL_A1_START
                              ||col == PLOT_COL_A2_START || col == PLOT_COL_A3_START  )
                    {
                        if ( col == PLOT_COL_A1_START ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_START ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_START ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);

                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            switch ( xvar->GetType() )
                            {
                              case EVO_Variance::PARAMETER:
                                pv = xvar->CastToParameterVariance();
                                pv->ChangeStart( string );
                                break;
                              case EVO_Variance::SPEC:
                                break;
                              case EVO_Variance::EXPRESSION:
                                ev = xvar->CastToExprVariance();
                                ev->ChangeStart( string );
                                break;
                              case EVO_Variance::RELATIVE:
                                rv = xvar->CastToRelativeVariance();
                                rv->ChangeStart( string );
                                break;
                              case EVO_Variance:: ABSOLUTE:
                                break;
                            }
                         }
                    }
                    else if ( col == PLOT_COL_A0_STOP ||  col == PLOT_COL_A1_STOP
                         || col == PLOT_COL_A2_STOP ||  col == PLOT_COL_A3_STOP )
                    {
                        if ( col ==  PLOT_COL_A1_STOP ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STOP  ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col ==  PLOT_COL_A3_STOP ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            switch ( xvar->GetType() )
                            {
                              case EVO_Variance::PARAMETER:
                                pv = xvar->CastToParameterVariance();
                                pv->ChangeStop( string );
                                break;
                              case EVO_Variance::SPEC:
                                break;
                              case EVO_Variance::EXPRESSION:
                                ev = xvar->CastToExprVariance();
                                ev->ChangeStop( string );
                                break;
                              case EVO_Variance::RELATIVE:
                                rv = xvar->CastToRelativeVariance();
                                rv->ChangeStop( string );
                                break;
                              case EVO_Variance:: ABSOLUTE:
                                break;
                            }
                         }
                    }
                    else if ( col == PLOT_COL_A0_INC || col == PLOT_COL_A1_INC
                            || col == PLOT_COL_A2_INC || col == PLOT_COL_A3_INC )
                    {
                        if ( col == PLOT_COL_A1_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            //    if ( xvar )
                            //        xvar->GetIncrement(display_mode) );
                         }
                    }
                    break;
                  case EV_SHMOO:
                    xaxis = getAxis(symbol);
                    xvar  = getVariance(xaxis);
                    if ( col == AXIS_COL_NAME )
                    {
                        if ( symbol->GetName() == NULL ) // allow rename of anonymous objects only.
                        {
                            symbol->Rename ( string );  // 10-20-95 VG
                        }
                    }
                    else if ( col == AXIS_COL_POST && xaxis) xaxis->SetPostProcessExpr( string ); // 3-15-02 VG
                    else if ( col == AXIS_COL_TITLE && xaxis)  xaxis->SetTitle( string ); // 10-20-95 VG
                    else if ( col == AXIS_COL_PINS && xvar )  xvar->SetPinFilter( string );
                    else if ( col == AXIS_COL_STEPS && xaxis ) xaxis->ChangeNumberOfSteps ( string );
                    else if ( col == AXIS_COL_START )
                    {
                        if ( xvar )
                            switch ( xvar->GetType() )
                            {
                              case EVO_Variance::PARAMETER:
                                pv = xvar->CastToParameterVariance();
                                pv->ChangeStart( string );
                                break;
                              case EVO_Variance::SPEC:
                                sv = xvar->CastToSpecVariance();
                                sv->SetStart( string );
                                 break;
                              case EVO_Variance::EXPRESSION:
                                ev = xvar->CastToExprVariance();
                                ev->ChangeStart( string );
                                break;
                              case EVO_Variance::RELATIVE:
                                rv = xvar->CastToRelativeVariance();
                                rv->ChangeStart( string );
                                break;
                              case EVO_Variance:: ABSOLUTE:
                                break;
                            }
                    }
                    else if ( col == AXIS_COL_STOP && xvar )
                    {
                        if ( xvar )
                            switch ( xvar->GetType() )
                            {
                              case EVO_Variance::PARAMETER:
                                pv = xvar->CastToParameterVariance();
                                pv->ChangeStop( string );
                                break;
                              case EVO_Variance::SPEC:
                                sv = xvar->CastToSpecVariance();
                                sv->SetStop( string );
                                break;
                              case EVO_Variance::EXPRESSION:
                                ev = xvar->CastToExprVariance();
                                ev->ChangeStop( string );
                                break;
                              case EVO_Variance::RELATIVE:
                                rv = xvar->CastToRelativeVariance();
                                rv->ChangeStop( string );
                                break;
                              case EVO_Variance:: ABSOLUTE:
                                break;
                            }
                    }
                    else if ( col == AXIS_COL_OBJECT && xvar )
                    {
                        switch ( xvar->GetType() )
                        {
                          case EVO_Variance::PARAMETER:
                            {
                                pv = xvar->CastToParameterVariance();
				pv->AddVariableNamed(string, col - AXIS_COL_OBJECT);
                              //   pa = pv->GetParameter (0 );  SPR 65379 unable to change parameter
//                                 if ( pa )
//                                 {
//                                     if ( string == NULL ) // perform delete operation
//                                     {
//                                         pv->DelParameter( pa );
//                                     }  // pa->Rename ( string );
//                                 }
//                                 else
//                                 {
//                                     pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM ); // find or create the param ...
//                                     if ( pa )
//                                     {
//                                         if ( ! pv->AddParameter( pa ) )
//                                         {
//                                             //   set_message_text ( "Parameter insert failed." );
//                                         }
//                                     }
//                                 }
                            }
                            break;
                          case EVO_Variance::SPEC:
                            sv = xvar->CastToSpecVariance();
                            pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM );
                            if ( pa )
                                sv->SetReferenceParameter ( pa );
                            break;
                          case EVO_Variance::EXPRESSION:
                            ev = xvar->CastToExprVariance();
                            ev->ChangeSendTo ( 0, string );
                            break;
                          case EVO_Variance::RELATIVE:
                            rv = xvar->CastToRelativeVariance();
                            pa = rv->GetParameter ();
                            if ( pa )
                            {
                                if ( string == NULL ) // perform delete operation
                                    rv->SetParameter( NULL );
                            }
                            else
                            {
                                pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM ); // find or create the param ...
                                if ( pa )
                                    rv->SetParameter( pa );
                            }
                            break;
                          case EVO_Variance:: ABSOLUTE:
                            break;
                        }
                    }
                    else if ( ( col == AXIS_COL_PARAM_INCR || col == AXIS_COL_EXPR_INCR
                              || col == AXIS_COL_SPEC_START_CONTEXT ||  col == AXIS_COL_RELATIVE_DIR ) && xvar )
                    {
                        switch ( xvar->GetType() )
                        {
                           case EVO_Variance::PARAMETER:
                             xvar->ChangeIncrement (string );
                             break;
                           case EVO_Variance::SPEC:
                             sv = xvar->CastToSpecVariance();
                             if ( string == NULL ) sv->SetStartContext( NULL );
                             else
                             {
                                EVO_ExprContext *xcon = ( EVO_ExprContext *)TR_FindSymbol ( string, EV_EXPR_CONTEXT );
                                if ( xcon == NULL ) // try to create it ...
                                {
                                   if ( TR_FindSymbol ( string ) == NULL ) // if there is no name clash
                                   {
                                      xcon = new(BASE_SHMINFO) EVO_ExprContext ( string );
                                   }
                                }
                                if ( xcon ) sv->SetStartContext( xcon );
                              }
                              break;
                           case EVO_Variance::EXPRESSION:
                             xvar->ChangeIncrement (string );
                            break;
                           case EVO_Variance::RELATIVE:
                             rv = xvar->CastToRelativeVariance();
                             if ( string )
                             {
                                 if ( string[0] == 'D' ||  string[0] == 'd' ) rv->SetDirection ( EVO_PatSetup::Drive );
                                 if ( string[0] == 'C' ||  string[0] == 'c' ) rv->SetDirection ( EVO_PatSetup::Compare );
                                 if ( string[0] == 'B' ||  string[0] == 'B' ) rv->SetDirection ( EVO_PatSetup::BiDirect );
                              }
                             break;
                          case EVO_Variance:: ABSOLUTE:
                             break;
                        }
                    }
                    else if (( col == AXIS_COL_SPEC_STOP_CONTEXT || col == AXIS_COL_RELATIVE_WFTID
                               || col ==  AXIS_COL_EXPR_ALGOR ) && xvar )
                    {
                        if ( xvar->GetType() == EVO_Variance::SPEC )
                        {
                            sv = xvar->CastToSpecVariance();
                            if ( string == NULL ) sv->SetStopContext( NULL );
                            else
                            {
                               EVO_ExprContext *xcon = ( EVO_ExprContext *)TR_FindSymbol ( string, EV_EXPR_CONTEXT );
                               if ( xcon == NULL ) // try to create it ...
                               {
                                  if ( TR_FindSymbol ( string ) == NULL ) // if there is no name clash
                                  {
                                     xcon = new(BASE_SHMINFO) EVO_ExprContext ( string );
                                   }
                               }
                               if ( xcon ) sv->SetStopContext( xcon );
                            }
                        }
                        else if ( xvar->GetType() == EVO_Variance::EXPRESSION  )
                        {
                            ev = xvar->CastToExprVariance();
                        }
                        else if ( xvar->GetType() == EVO_Variance::RELATIVE  )
                        {
                            rv = xvar->CastToRelativeVariance();
                            if ( string == NULL ) // 10-11-95 VG
                            {
                                rv->DeleteFilter ( 0 );
                            }
                            else
                            {
                                const char *PGName = decompose_filter_right( string );
                                const char *WFTName = decompose_filter_left( string );
                                EVP_PatternGroup *PG = (EVP_PatternGroup *)TR_FindSymbol (PGName, EV_PATTERN_GROUP);
                                EV_Cpgid cpgid;
                                if (PG == NULL)
                                {
                                    cpgid.Allocate(PGName, BASE_SHMINFO);
                                }
                                else
                                    cpgid = EV_Cpgid::Find(*PG);
                                if  ( cpgid.Valid() )
				  {
				    EV_WFTNameId NId ( WFTName, cpgid );
				    rv->InsertFilter ( 0 ,
						       EV_WFTNameId(WFTName, cpgid));
				  }
                            }
                        }
                    }
                     break;
                  default:
                    break;
                }
            }
        }
    }
}

void row_list::setup_row_cell( int row, int col, int display_mode, int FOR_DEBUG( site ), MarginBgo *mbgo, int reason ) // 10-6-95 VG
{
    TR_DEBUG4( AXIS_TOOL,BIT_11,0,"*row_list::setup_row_cell (%d,%d,%d,%d)", row, col,display_mode, site );
    int header_type = NON_INDEX;
    BaseSymbol *symbol = NULL;
    EVO_Plot *xplot = NULL;
    EVO_Axis *xaxis = NULL;
    EVO_Variance *xvar = NULL;
    EVO_ParameterVariance *pv = NULL;
    EVO_SpecVariance *sv = NULL;
    EVO_ExprVariance *ev = NULL;
    Expr *xexpr = NULL;
    const Expr *cexpr = NULL;

    row_node *no1 = (row_node *)get_index (row);
    if ( no1 && mbgo )
    {
        header_type = no1->get_header_type();
        if ( header_type == NON_INDEX ) // what the hell is this ????
        {
        }
        else if ( header_type == NON_HEADER) // it's a data bearing row !!!!!
        {
            symbol = no1->get_object();
            if ( symbol ) // got one!
            {
                SharedMemory::lock shmLock;     // get semaphore
                switch ( symbol->GetType() )
                {
                  case EV_PLOT:
                    xplot = ( EVO_Plot*) symbol;
                    if ( col == COL_ENABLE )  // make the enable button.
                    {
                        if (loca_margin )
                        {
                            //                        fprintf ( stderr, "Row %d status = 0x%X\n", row,  loca_margin->GetStatus(row) );
                            if ( loca_margin->GetStatus(no1->get_object_index()) & EVm_Enabled )
                                mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_CHECK_SET );
                            else mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_CHECK_RESET );
                        }
                        else mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_CHECK_RESET );
                        mbgo->labelString (NULL);
                    }
                    else if ( col == PLOT_COL_NAME )
                    {
                        mbgo->setPixmap ( local_plot_pixmap, ICON_SIDE_SIZE, ICON_SIDE_SIZE );
                        mbgo->labelString ( xplot->GetName() );
                        if ( reason == EXAMINE_REASON )
                        {
                            if ( plot_comm->examine_object ( xplot ) )
                                set_watch_cursor();
                        }
                    }
                    else if ( col == PLOT_COL_A0_PARAM || col == PLOT_COL_A1_PARAM
                        || col == PLOT_COL_A2_PARAM || col == PLOT_COL_A3_PARAM )
                    {
                        if ( col == PLOT_COL_A1_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                switch ( xvar->GetType() )
                                {
                                   case EVO_Variance::PARAMETER:
                                   {
                                    pv = xvar->CastToParameterVariance();
                                    EVO_Parameter *pa = pv->GetParameter ( 0 );
                                    if ( pa )
                                        mbgo->labelString ( pa->GetName() );
                                    if ( xaxis->GetNumVariances() > 1 ) // tracking indicator 10-13-95 VG
                                        mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_TRACK );
                                     if ( reason == EXAMINE_REASON )
                                     {
                                        if ( pa )
                                           vary_expression((Expr*) pa->GetMaskedExpr()); // 10-9-95 VG
                                     }
                                   }
                                    break;
                                   case EVO_Variance::SPEC:
                                   {
                                    sv = xvar->CastToSpecVariance();
                                    const EVO_Parameter *xparam = sv->GetReferenceParameter ();
                                    if ( xparam )
                                        mbgo->labelString ( xparam->GetName() );
                                     if ( reason == EXAMINE_REASON )
                                     {
                                        if ( xparam )
                                            vary_expression((Expr*) xparam->GetMaskedExpr()); // 10-9-95 VG
                                     }
                                   }
                                     break;
                                   case EVO_Variance::EXPRESSION:
                                   {
                                    ev = xvar->CastToExprVariance();
                                    mbgo->labelString ( ev->GetSendTo( 0 ) );
                                   }
                                    break;
                                   case EVO_Variance::RELATIVE:
                                   {
                                    EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                                    EVO_Parameter *pr = rv->GetParameter ();
                                    if ( pr ) mbgo->labelString ( pr->GetName() );
                                    if ( reason == EXAMINE_REASON )
                                    {
                                       if ( pr )
                                           vary_expression((Expr*) pr->GetMaskedExpr()); // 10-9-95 VG
                                    }
                                   }
                                    break;
                                  case EVO_Variance::ABSOLUTE:
                                    break;
                                }
                            }
                        }
                    }
                    else if ( col == PLOT_COL_A0_PINS ||  col == PLOT_COL_A1_PINS
                              || col == PLOT_COL_A2_PINS ||  col == PLOT_COL_A3_PINS )
                    {
                        if ( col == PLOT_COL_A1_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                         if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                               mbgo->labelString ( xvar->GetPinFilter() );
                               cexpr = (Expr*)xvar->GetPinFilterExpr();
                               if ( cexpr) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                               if ( reason == EXAMINE_REASON ) vary_expression(cexpr); // 10-14-95 VG
                               if ( reason == EXPR_REASON ) expr_expression(cexpr); // 10-14-95 VG
                            }
                        }
                    }
                    else if ( col == PLOT_COL_A0_STEPS ||  col == PLOT_COL_A1_STEPS
                       || col == PLOT_COL_A2_STEPS || col == PLOT_COL_A3_STEPS )
                    {
                        if ( col == PLOT_COL_A1_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                mbgo->labelString ( xvar->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                                cexpr = xvar->GetNumberOfStepsExpr();
                                if ( cexpr) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                            }
                            if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                            if ( reason == EXPR_REASON ) expr_expression(cexpr);
                        }
                    }
                    else if ( col == PLOT_COL_A0_START || col == PLOT_COL_A1_START
                              ||col == PLOT_COL_A2_START || col == PLOT_COL_A3_START  )
                    {
                        if ( col == PLOT_COL_A1_START ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_START ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_START ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);

                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                mbgo->labelString ( xvar->GetStart((ev_ExprDisplayMode)display_mode) );
                                cexpr = xvar->GetStartExpr();
                                if ( cexpr) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                                if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                                if ( reason == EXPR_REASON ) expr_expression(cexpr);
                            }
                         }
                    }
                    else if ( col == PLOT_COL_A0_STOP ||  col == PLOT_COL_A1_STOP
                         || col == PLOT_COL_A2_STOP ||  col == PLOT_COL_A3_STOP )
                    {
                        if ( col ==  PLOT_COL_A1_STOP ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STOP  ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col ==  PLOT_COL_A3_STOP ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                mbgo->labelString ( xvar->GetStop((ev_ExprDisplayMode)display_mode) );
                                cexpr = xvar->GetStopExpr();
                                if ( cexpr) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                                if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                                if ( reason == EXPR_REASON ) expr_expression(cexpr);
                            }
                         }
                    }
                    else if ( col == PLOT_COL_A0_INC || col == PLOT_COL_A1_INC
                            || col == PLOT_COL_A2_INC || col == PLOT_COL_A3_INC )
                    {
                        if ( col == PLOT_COL_A1_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                mbgo->labelString ( xvar->GetIncrement((ev_ExprDisplayMode)display_mode) );
                                cexpr = xvar->GetIncrementExpr();
                                if ( cexpr) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                                if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                                if ( reason == EXPR_REASON ) expr_expression(cexpr);
                            }
                         }
                    }
                    break;
                  case EV_SHMOO:
                    xaxis = getAxis(symbol);
                    xvar  = getVariance(xaxis);
                    if ( col == AXIS_COL_NAME )
                    {
                        mbgo->labelString ( symbol->GetName() );
                        mbgo->setPixmap ( local_plot_pixmap, ICON_SIDE_SIZE, ICON_SIDE_SIZE ); // 155863 fix icon
                        if ( reason == EXAMINE_REASON )
                        {
                            if ( plot_comm->examine_object (symbol ) )
                                set_watch_cursor();
                        }
                    }
                    if (symbol && !stgcore::PrivacyWrappers::IsDisplayAccessAllowed(symbol))
                    {
                        if (col != AXIS_COL_NAME)
                        {
                            mbgo->labelString ("");
                            mbgo->setIdentity( BGO_SELECT_DISABLE, 1 );
                        }
                    }
                    else
                    {
                        if ( col == COL_ENABLE  )  // make the enable button.
                        {
                            if (loca_margin )
                            {
                                //  fprintf ( stderr, "Row %d status = 0x%X\n", row,  loca_margin->GetStatus(row) );
                                if ( loca_margin->GetStatus(no1->get_object_index()) & EVm_Enabled )
                                    mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_CHECK_SET );
                                else mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_CHECK_RESET );
                            }
                            else mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_CHECK_RESET );
                            mbgo->labelString (NULL);
                        }
                        // else if ( col == AXIS_COL_NAME )
                        // {
                        //     mbgo->labelString ( symbol->GetName() );
                        //     mbgo->setPixmap ( local_plot_pixmap, ICON_SIDE_SIZE, ICON_SIDE_SIZE ); // 155863 fix icon
                        //     if ( reason == EXAMINE_REASON )
                        //     {
                        //         if ( plot_comm->examine_object (symbol ) )
                        //             set_watch_cursor();
                        //     }
                        // }
                        else if ( col == AXIS_COL_TITLE && xaxis)  // 10-20-95 VG
                        {
                            mbgo->labelString ( xaxis->GetTitle() );
                            if ( reason == EXAMINE_REASON )
                            {
                                if ( axis_comm->examine_object (xaxis ) )
                                    set_watch_cursor();
                            }
                        }
                        else if ( col == AXIS_COL_POST && xvar )
                        {
                            mbgo->labelString ( xaxis->GetPostProcessExpr((ev_ExprDisplayMode)display_mode) );
                            cexpr = (Expr*)xaxis->GetPostProcessExpr();
                            if ( cexpr ) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                            if ( reason == EXPR_REASON ) expr_expression(cexpr);
                        }
                        else if ( col == AXIS_COL_PINS && xvar )
                        {
                            mbgo->labelString ( xvar->GetPinFilter() );
                            cexpr = (Expr*)xvar->GetPinFilterExpr();
                            if ( cexpr ) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                            if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                            if ( reason == EXPR_REASON ) expr_expression(cexpr);
                        }
                        else if ( col == AXIS_COL_STEPS && xvar )
                        {
                            mbgo->labelString( xvar->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                            cexpr = xvar->GetNumberOfStepsExpr();
                            if ( cexpr) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                            if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                            if ( reason == EXPR_REASON ) expr_expression(cexpr);
                        }
                        else if ( col == AXIS_COL_START && xvar )
                        {
                            mbgo->labelString ( xvar->GetStart((ev_ExprDisplayMode)display_mode) );
                            cexpr = xvar->GetStartExpr();
                            if ( cexpr ) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                            if ( reason == EXAMINE_REASON )
                            {
                                vary_expression((Expr*)xvar->GetStartExpr()); // 10-9-95 VG
                                if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                                if ( reason == EXPR_REASON ) expr_expression(cexpr);
                            }
                        }
                        else if ( col == AXIS_COL_STOP && xvar )
                        {
                            mbgo->labelString ( xvar->GetStop((ev_ExprDisplayMode)display_mode) );
                            cexpr = xvar->GetStopExpr();
                            if ( cexpr ) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                            if ( reason == EXAMINE_REASON ) vary_expression(cexpr);
                            if ( reason == EXPR_REASON ) expr_expression(cexpr);
                        }
                        else if ( col == AXIS_COL_OBJECT && xvar )
                        {
                            switch ( xvar->GetType() )
                            {
                            case EVO_Variance::PARAMETER:
                            {
                                pv = xvar->CastToParameterVariance();
                                EVO_Parameter *pa = pv->GetParameter ( 0 );
                                if ( pa ) mbgo->labelString ( pa->GetName() );
                                if ( reason == EXAMINE_REASON )
                                {
                                    if ( pa )
                                        vary_expression((Expr*) pa->GetMaskedExpr()); // 10-9-95 VG
                                }
                            }
                                break;
                            case EVO_Variance::SPEC:
                            {
                                sv = xvar->CastToSpecVariance();
                                const EVO_Parameter *xparam = sv->GetReferenceParameter ();
                                if ( xparam )
                                mbgo->labelString ( xparam->GetName() );
                                if ( reason == EXAMINE_REASON )
                                {
                                if ( xparam )
                                    vary_expression((Expr*) xparam->GetMaskedExpr()); // 10-9-95 VG
                                }
                            }
                                break;
                            case EVO_Variance::EXPRESSION:
                            {
                                ev = xvar->CastToExprVariance();
                                mbgo->labelString ( ev->GetSendTo( 0 ) );
                            }
                                break;
                            case EVO_Variance::RELATIVE:
                            {
                                EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                                EVO_Parameter *pr = rv->GetParameter ();
                                if ( pr ) mbgo->labelString ( pr->GetName() );
                                if ( reason == EXAMINE_REASON )
                                {
                                if ( pr )
                                    vary_expression((Expr*) pr->GetMaskedExpr()); // 10-9-95 VG
                                }
                            }
                                break;
                            case EVO_Variance::ABSOLUTE:
                                break;
                            }
                            if ( xaxis->GetNumVariances() > 1 ) // tracking indicator 10-13-95 VG
                                mbgo->setIdentity ( AXIS_BGO_MODE, BGO_DISPLAY_TRACK );
                        }
                        else if ( ( col == AXIS_COL_PARAM_INCR || col == AXIS_COL_EXPR_INCR
                                || col == AXIS_COL_SPEC_START_CONTEXT || col == AXIS_COL_RELATIVE_DIR ) && xvar )
                        {
                            switch ( xvar->GetType() )
                            {
                            case EVO_Variance::PARAMETER:
                                {
                                    mbgo->labelString ( xvar->GetIncrement((ev_ExprDisplayMode)display_mode) );
                                    cexpr = xvar->GetIncrementExpr();
                                    if ( cexpr ) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                                    if ( reason == EXAMINE_REASON ) vary_expression((Expr*)cexpr); // 10-14-95 VG
                                    if ( reason == EXPR_REASON ) expr_expression((Expr*)cexpr); // 10-14-95 VG
                                }
                                break;
                            case EVO_Variance::SPEC:
                            {
                                sv = xvar->CastToSpecVariance();
                                EVO_ExprContext *xscon = sv->GetStartContext();
                                if ( xscon )
                                {
                                    mbgo->setPixmap ( local_excontext_pixmap, ICON_SIDE_SIZE, ICON_SIDE_SIZE );
                                    mbgo->labelString ( xscon->GetName() );
                                    if ( reason == EXAMINE_REASON )
                                    {
                                    if ( econ_comm->examine_object ( xscon ) )
                                        set_watch_cursor();
                                    }
                                }
                            }
                                break;
                            case EVO_Variance::EXPRESSION:
                            {
                                mbgo->labelString ( xvar->GetIncrement((ev_ExprDisplayMode)display_mode) );
                                cexpr = xvar->GetIncrementExpr();
                                if ( cexpr ) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                                if ( reason == EXAMINE_REASON ) vary_expression((Expr*)cexpr); // 10-14-95 VG
                                if ( reason == EXPR_REASON ) expr_expression((Expr*)cexpr); // 10-14-95 VG
                            }
                                break;
                            case EVO_Variance::RELATIVE:
                            {
                                EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                                mbgo->labelString ( EnumToName ( rv->GetDirection() ) );
                            }
                                break;
                            case EVO_Variance::ABSOLUTE:
                                break;
                            }
                        }
                        else if ( col == AXIS_COL_SPEC_STOP_CONTEXT && xvar )
                        {
                            if ( xvar->GetType() == EVO_Variance::SPEC )
                            {
                                sv = xvar->CastToSpecVariance();
                                EVO_ExprContext *xecon = sv->GetStopContext();
                                if ( xecon )
                                {
                                    mbgo->setPixmap ( local_excontext_pixmap, ICON_SIDE_SIZE, ICON_SIDE_SIZE );
                                    mbgo->labelString ( xecon->GetName() );
                                    if ( reason == EXAMINE_REASON )
                                    {
                                    if ( econ_comm->examine_object ( xecon ) )
                                        set_watch_cursor();
                                    }
                                }
                            }
                            else if ( xvar->GetType() == EVO_Variance::RELATIVE )
                            {
                                EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                                const EV_WFTNameId phil = rv->GetFilter(0 );
                                if ( phil.GetData() != NULL ) // coded 10-11-95 VG, happy birthday Connie
                                {                             // with help from email from Gerald.
                                    char buffer[132];
                                    buffer[0] = '\0';
                                    const EV_Cpgid &cpgid = phil.GetData()->GetPatternId();
                                    sprintf ( buffer, "%s-%s",
                                            EV_NS(phil.GetData()->GetName()),
                                            EV_NS(( cpgid.Valid()) ? cpgid.GetName () : ""  ));
                                    mbgo->labelString ( buffer );
                                }
                            }
                            else if (  xvar->GetType() == EVO_Variance::EXPRESSION )
                            {
                                ev = xvar->CastToExprVariance();
                                // mbgo->labelString ( (char*)xvar->GetFunction() );
                                mbgo->labelString ( ev->GetAlgorithm((ev_ExprDisplayMode)display_mode) );
                                cexpr = ev->GetAlgorithmExpr();
                                if ( cexpr ) if ( cexpr->IsAttributeSet() ) mbgo->setIdentity (AXIS_BGO_SPECIAL, 1);
                                if ( reason == EXAMINE_REASON )vary_expression((Expr*)cexpr); // 10-14-95 VG
                                if ( reason == EXPR_REASON ) expr_expression((Expr*)cexpr); // 10-14-95 VG
                            }
                        }
                    }
                    break;
                  default:
                   // NULL object ?
                    break;
                }
            }
            else
            {
                if ( col == 0 ) mbgo->setPixmap ( local_null_pixmap, ICON_SIDE_SIZE, ICON_SIDE_SIZE );
            }
        }
        else if ( header_type == PLOT_HEADER)
        {
            if ( col == PLOT_COL_NAME ) mbgo->labelString ( "Plot Object" );
            else if ( col == PLOT_COL_A0_PARAM ) mbgo->labelString ( "D0 Variable" );
            else if ( col == PLOT_COL_A0_PINS ) mbgo->labelString ( "D0 Pins" );
            else if ( col == PLOT_COL_A0_STEPS ) mbgo->labelString ( "D0 Last Step" );
            else if ( col == PLOT_COL_A0_START ) mbgo->labelString ( "D0 Start" );
            else if ( col == PLOT_COL_A0_STOP ) mbgo->labelString ( "D0 Stop" );
            else if ( col == PLOT_COL_A0_INC ) mbgo->labelString ( "D0 Increment" );
            else if ( col == PLOT_COL_A1_PARAM ) mbgo->labelString ( "D1 Variable" );
            else if ( col == PLOT_COL_A1_PINS ) mbgo->labelString ( "D1 Pins" );
            else if ( col == PLOT_COL_A1_STEPS ) mbgo->labelString ( "D1 Last Step" );
            else if ( col == PLOT_COL_A1_START ) mbgo->labelString ( "D1 Start" );
            else if ( col == PLOT_COL_A1_STOP ) mbgo->labelString ( "D1 Stop" );
            else if ( col == PLOT_COL_A1_INC ) mbgo->labelString ( "D1 Increment" );
            else if ( col == PLOT_COL_A2_PARAM ) mbgo->labelString ( "D2 Variable" );
            else if ( col == PLOT_COL_A2_PINS ) mbgo->labelString ( "D2 Pins" );
            else if ( col == PLOT_COL_A2_STEPS ) mbgo->labelString ( "D2 Last Step" );
            else if ( col == PLOT_COL_A2_START ) mbgo->labelString ( "D2 Start" );
            else if ( col == PLOT_COL_A2_STOP ) mbgo->labelString ( "D2 Stop" );
            else if ( col == PLOT_COL_A2_INC ) mbgo->labelString ( "D2 Increment" );
            else if ( col == PLOT_COL_A3_PARAM ) mbgo->labelString ( "D3 Variable" );
            else if ( col == PLOT_COL_A3_PINS ) mbgo->labelString ( "D3 Pins" );
            else if ( col == PLOT_COL_A3_STEPS ) mbgo->labelString ( "D3 Last Step" );
            else if ( col == PLOT_COL_A3_START ) mbgo->labelString ( "D3 Start" );
            else if ( col == PLOT_COL_A3_STOP ) mbgo->labelString ( "D3 Stop" );
            else if ( col == PLOT_COL_A3_INC ) mbgo->labelString ( "D3 Increment" );
        }
        else if ( header_type == AXIS_HEADER )
        {
            if ( col == AXIS_COL_NAME  ) mbgo->labelString ( "Axis Object" );
        }
        else if ( header_type >= PARAM_HEADER && header_type <=  ABSOLUTE_HEADER )
        {
            if ( col == AXIS_COL_NAME && header_type == PARAM_HEADER  ) mbgo->labelString ( "Shmoo Parameter" );
            else if ( col == AXIS_COL_NAME && header_type == SPEC_HEADER ) mbgo->labelString ( "Axis Spec" );
            else if ( col == AXIS_COL_NAME && header_type == EXPR_HEADER ) mbgo->labelString ( "Shmoo Expression" );
            else if ( col == AXIS_COL_NAME && header_type == RELATIVE_HEADER ) mbgo->labelString ( "Axis Relative" );
            else if ( col == AXIS_COL_NAME && header_type ==  ABSOLUTE_HEADER ) mbgo->labelString ( "Axis Absolute" );
            else if ( col == AXIS_COL_NAME ) mbgo->labelString ( "Axis" );
            else if ( col == AXIS_COL_POST ) mbgo->labelString ( "Post Process" );
            else if ( col == AXIS_COL_TITLE ) mbgo->labelString ( "X Axis Title" );
            else if ( col == AXIS_COL_PINS ) mbgo->labelString ( "Pins" );
            else if ( col == AXIS_COL_OBJECT ) mbgo->labelString ( "Variable" );
            else if ( col == AXIS_COL_STEPS ) mbgo->labelString ( "Last Step" );
            else if ( col == AXIS_COL_START ) mbgo->labelString ( "Start" );
            else if ( col == AXIS_COL_STOP ) mbgo->labelString ( "Stop" );
            else if ( col == AXIS_COL_PARAM_INCR && header_type == PARAM_HEADER ) mbgo->labelString ( "Increment" );
            else if ( col == AXIS_COL_EXPR_INCR &&  header_type == EXPR_HEADER ) mbgo->labelString ( "Increment" );
            else if ( col == AXIS_COL_SPEC_START_CONTEXT && header_type == SPEC_HEADER ) mbgo->labelString ( "Start Context" );
            else if ( col == AXIS_COL_SPEC_STOP_CONTEXT && header_type == SPEC_HEADER ) mbgo->labelString ( "Stop Context " );
            else if ( col == AXIS_COL_RELATIVE_DIR && header_type == RELATIVE_HEADER  ) mbgo->labelString ( "Direction" );
            else if ( col == AXIS_COL_RELATIVE_WFTID && header_type == RELATIVE_HEADER  ) mbgo->labelString ( "Waveform Filter" );
            else if ( col == AXIS_COL_EXPR_ALGOR  && header_type == EXPR_HEADER   ) mbgo->labelString ( "Algorithm" );
        }
    }
}

const char *row_list::get_row_string( int row, int col, int display_mode, int FOR_DEBUG( site ) ) // return string for column
{
    TR_DEBUG4( AXIS_TOOL,BIT_11,0,"*row_list::get_row_string(%d,%d,%d,%d)", row, col,display_mode, site );
    SharedMemory::lock shmLock;     // get semaphore
    int header_type = NON_INDEX;
    BaseSymbol *symbol = NULL;
    EVO_Plot *xplot = NULL;
    EVO_Axis *xaxis = NULL;
    EVO_Variance *xvar = NULL;
    EVO_ParameterVariance *pv = NULL;
    EVO_SpecVariance *sv = NULL;
    EVO_ExprVariance *ev = NULL;

    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
    {
        header_type = no1->get_header_type();
        if ( header_type == NON_INDEX )
        {
        }
        else if ( header_type == NON_HEADER) // it's a data bearing row !!!!!
        {
            symbol = no1->get_object();
            if ( symbol ) // got one!
            {
                switch ( symbol->GetType() )
                {
                  case EV_PLOT:
                    xplot = ( EVO_Plot*) symbol;
                    if ( col == PLOT_COL_NAME ) return ( xplot->GetName() );
                    else if ( col == PLOT_COL_A0_PARAM || col == PLOT_COL_A1_PARAM
                        || col == PLOT_COL_A2_PARAM || col == PLOT_COL_A3_PARAM )
                    {
                        if ( col == PLOT_COL_A1_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_PARAM ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                switch ( xvar->GetType() )
                                {
                                   case EVO_Variance::PARAMETER:
                                   {
                                    pv = xvar->CastToParameterVariance();
                                    EVO_Parameter *pa = pv->GetParameter ( 0 );
                                    if ( pa ) return (pa->GetName() );
                                   }
                                    break;
                                   case EVO_Variance::SPEC:
                                   {
                                    sv = xvar->CastToSpecVariance();
                                    const EVO_Parameter *xparam = sv->GetReferenceParameter ();
                                    if ( xparam )
                                        return (xparam->GetName() );
                                   }
                                    break;
                                   case EVO_Variance::EXPRESSION:
                                   {
                                    ev = xvar->CastToExprVariance();
                                    return ( ev->GetSendTo( 0 ) );
                                   }
                                   case EVO_Variance::RELATIVE:
                                   {
                                    EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                                    EVO_Parameter *pr = rv->GetParameter ();
                                    if ( pr ) return (pr->GetName() );
                                   }
                                    break;
                                  case EVO_Variance::ABSOLUTE:
                                    break;
                                }
                            }
                        }
                    }
                    else if ( col == PLOT_COL_A0_PINS ||  col == PLOT_COL_A1_PINS
                              || col == PLOT_COL_A2_PINS ||  col == PLOT_COL_A3_PINS )
                    {
                        if ( col == PLOT_COL_A1_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                         if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                            {
                                return ( xvar->GetPinFilter() );
                            }
                        }
                    }
                    else if ( col == PLOT_COL_A0_STEPS ||  col == PLOT_COL_A1_STEPS
                       || col == PLOT_COL_A2_STEPS || col == PLOT_COL_A3_STEPS )
                    {
                        if ( col == PLOT_COL_A1_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_STEPS ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                                return ( xvar->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                        }
                    }
                    else if ( col == PLOT_COL_A0_START || col == PLOT_COL_A1_START
                              ||col == PLOT_COL_A2_START || col == PLOT_COL_A3_START  )
                    {
                        if ( col == PLOT_COL_A1_START ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_START ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_START ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);

                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                                return ( xvar->GetStart((ev_ExprDisplayMode)display_mode) );
                         }
                    }
                    else if ( col == PLOT_COL_A0_STOP ||  col == PLOT_COL_A1_STOP
                         || col == PLOT_COL_A2_STOP ||  col == PLOT_COL_A3_STOP )
                    {
                        if ( col ==  PLOT_COL_A1_STOP ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_STOP  ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col ==  PLOT_COL_A3_STOP ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                                return ( xvar->GetStop((ev_ExprDisplayMode)display_mode) );
                         }
                    }
                    else if ( col == PLOT_COL_A0_INC || col == PLOT_COL_A1_INC
                            || col == PLOT_COL_A2_INC || col == PLOT_COL_A3_INC )
                    {
                        if ( col == PLOT_COL_A1_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_1);
                        else if ( col == PLOT_COL_A2_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_2);
                        else if ( col == PLOT_COL_A3_INC ) xaxis = xplot->GetAxis(PLOT_AXIS_3);
                        else xaxis = xplot->GetAxis(PLOT_AXIS_0);
                        if ( xaxis )
                        {
                            xvar = xaxis->GetVariance(AXIS_VARIANCE_0);
                            if ( xvar )
                                return (xvar->GetIncrement((ev_ExprDisplayMode)display_mode) );
                         }
                    }
                    break;
                  case EV_SHMOO:
                    xaxis = getAxis(symbol);
                    xvar  = getVariance(xaxis);
                    if ( col == AXIS_COL_NAME ) return ( symbol->GetName() );
                    else if ( col == AXIS_COL_TITLE && xaxis) return ( xaxis->GetTitle() );
                    else if ( col == AXIS_COL_PINS && xvar ) return ( xvar->GetPinFilter() );
                    else if ( col == AXIS_COL_POST && xvar ) return ( xaxis->GetPostProcessExpr((ev_ExprDisplayMode)display_mode) );
                    else if ( col == AXIS_COL_STEPS && xvar ) return ( xvar->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                    else if ( col == AXIS_COL_START && xvar ) return ( xvar->GetStart((ev_ExprDisplayMode)display_mode) );
                    else if ( col == AXIS_COL_STOP && xvar ) return ( xvar->GetStop((ev_ExprDisplayMode)display_mode) );
                    else if ( col == AXIS_COL_OBJECT && xvar )
                    {
                        switch ( xvar->GetType() )
                        {
                           case EVO_Variance::PARAMETER:
                           {
                            pv = xvar->CastToParameterVariance();
                            EVO_Parameter *pa = pv->GetParameter ( 0 );
                            if ( pa ) return ( pa->GetName() );
                           }
                            break;
                           case EVO_Variance::SPEC:
                           {
                            sv = xvar->CastToSpecVariance();
                            const EVO_Parameter *xparam = sv->GetReferenceParameter ();
                            if ( xparam )
                               return ( xparam->GetName() );
                           }
                            break;
                           case EVO_Variance::EXPRESSION:
                           {
                            ev = xvar->CastToExprVariance();
                            return ( ev->GetSendTo( 0 ) );
                           }

                           case EVO_Variance::RELATIVE:
                           {
                            EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                            EVO_Parameter *pr = rv->GetParameter ();
                            if ( pr ) return (pr->GetName() );
                           }
                            break;
                          case EVO_Variance::ABSOLUTE:
                            break;
                        }
                    }
                    else if ( ( col == AXIS_COL_PARAM_INCR || col == AXIS_COL_EXPR_INCR
                              || col == AXIS_COL_SPEC_START_CONTEXT || col == AXIS_COL_RELATIVE_DIR ) && xvar )
                    {
                        switch ( xvar->GetType() )
                        {
                          case EVO_Variance::PARAMETER:
                             return ( xvar->GetIncrement((ev_ExprDisplayMode)display_mode) );
                           case EVO_Variance::SPEC:
                           {
                            sv = xvar->CastToSpecVariance();
                            EVO_ExprContext *xscon = sv->GetStartContext();
                            if ( xscon )
                               return ( xscon->GetName() );
                           }
                            break;
                          case EVO_Variance::EXPRESSION:
                             return ( xvar->GetIncrement((ev_ExprDisplayMode)display_mode) );
                           case EVO_Variance::RELATIVE:
                           {
                            EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                            return ( EnumToName ( rv->GetDirection() ) );
                           }
                          case EVO_Variance::ABSOLUTE:
                            break;
                        }
                    }
                    else if ( ( col == AXIS_COL_SPEC_STOP_CONTEXT ||
                              col == AXIS_COL_EXPR_ALGOR  ||
                              col == AXIS_COL_RELATIVE_WFTID  ) && xvar )
                    {
                        if ( xvar->GetType() == EVO_Variance::SPEC )
                        {
                            sv = xvar->CastToSpecVariance();
                            EVO_ExprContext *xecon = sv->GetStopContext();
                            if ( xecon )
                                return ( xecon->GetName() );
                        }
                        else if ( xvar->GetType() == EVO_Variance::RELATIVE )
                        {
                            EVO_RelativeVariance *rv = xvar->CastToRelativeVariance();
                            const EV_WFTNameId phil = rv->GetFilter(0 );
                            if ( phil.GetData() != NULL ) // coded 10-11-95 VG, happy birthday Connie
                            {                             // with help from email from Gerald.
                               static char buffer[132];
                               memset( buffer, 0, sizeof( buffer ));
                                const EV_Cpgid &cpgid = phil.GetData()->GetPatternId();
                                sprintf ( buffer, "%s-%s",
                                          EV_NS(phil.GetData()->GetName()),
                                          EV_NS(( cpgid.Valid()) ? cpgid.GetName () : ""  ));
                                return ( buffer );
                            }
                        }
                        else if ( xvar->GetType() == EVO_Variance::EXPRESSION )
                        {
                            ev = xvar->CastToExprVariance();
                            //return ( (char*)xvar->GetFunction() );
                            return ( ev->GetAlgorithm((ev_ExprDisplayMode)display_mode) );
                        }
                    }
                     break;
                  default:
                    break;
                }
            }
        }
        else if ( header_type == PLOT_HEADER)
        {
            if ( col == PLOT_COL_NAME ) return ( "Plot Object" );
            else if ( col == PLOT_COL_A0_PARAM ) return ( "D0 Variable" );
            else if ( col == PLOT_COL_A0_PINS ) return ( "D0 Pins" );
            else if ( col == PLOT_COL_A0_STEPS ) return ( "D0 Last Step" );
            else if ( col == PLOT_COL_A0_START ) return ( "D0 Start" );
            else if ( col == PLOT_COL_A0_STOP ) return ( "D0 Stop" );
            else if ( col == PLOT_COL_A0_INC ) return ( "D0 Increment" );
            else if ( col == PLOT_COL_A1_PARAM ) return ( "D1 Variable" );
            else if ( col == PLOT_COL_A1_PINS ) return ( "D1 Pins" );
            else if ( col == PLOT_COL_A1_STEPS ) return ( "D1 Last Step" );
            else if ( col == PLOT_COL_A1_START ) return ( "D1 Start" );
            else if ( col == PLOT_COL_A1_STOP ) return ( "D1 Stop" );
            else if ( col == PLOT_COL_A1_INC ) return ( "D1 Increment" );
            else if ( col == PLOT_COL_A2_PARAM ) return ( "D2 Variable" );
            else if ( col == PLOT_COL_A2_PINS ) return ( "D2 Pins" );
            else if ( col == PLOT_COL_A2_STEPS ) return ( "D2 Last Step" );
            else if ( col == PLOT_COL_A2_START ) return ( "D2 Start" );
            else if ( col == PLOT_COL_A2_STOP ) return ( "D2 Stop" );
            else if ( col == PLOT_COL_A2_INC ) return ( "D2 Increment" );
            else if ( col == PLOT_COL_A3_PARAM ) return ( "D3 Variable" );
            else if ( col == PLOT_COL_A3_PINS ) return ( "D3 Pins" );
            else if ( col == PLOT_COL_A3_STEPS ) return ( "D3 Last Step" );
            else if ( col == PLOT_COL_A3_START ) return ( "D3 Start" );
            else if ( col == PLOT_COL_A3_STOP ) return ( "D3 Stop" );
            else if ( col == PLOT_COL_A3_INC ) return ( "D3 Increment" );
        }
        else if ( header_type == AXIS_HEADER )
        {
            if ( col == AXIS_COL_NAME  ) return ( "Axis Object" );
        }
        else if ( header_type >= PARAM_HEADER && header_type <=  ABSOLUTE_HEADER )
        {
            if ( col == AXIS_COL_NAME && header_type == PARAM_HEADER  ) return ( "Shmoo Parameter" );
            else if ( col == AXIS_COL_NAME && header_type == SPEC_HEADER ) return ( "Axis Spec" );
            else if ( col == AXIS_COL_NAME && header_type == EXPR_HEADER ) return ( "Shmoo Expression" );
            else if ( col == AXIS_COL_NAME && header_type == RELATIVE_HEADER ) return ( "Axis Relative" );
            else if ( col == AXIS_COL_NAME && header_type ==  ABSOLUTE_HEADER ) return ( "Axis Absolute" );
            else if ( col == AXIS_COL_NAME ) return ( "Axis" );
            else if ( col == AXIS_COL_TITLE ) return ( "X Axis Title" );
            else if ( col == AXIS_COL_POST ) return ( "Post Process" );
            else if ( col == AXIS_COL_PINS ) return ( "Pins" );
            else if ( col == AXIS_COL_OBJECT ) return ( "Variable" );
            else if ( col == AXIS_COL_STEPS ) return ( "Last Step" );
            else if ( col == AXIS_COL_START ) return ( "Start" );
            else if ( col == AXIS_COL_STOP ) return ( "Stop" );
            else if ( col == AXIS_COL_PARAM_INCR && header_type == PARAM_HEADER ) return ( "Increment" );
            else if ( col == AXIS_COL_EXPR_INCR &&  header_type == EXPR_HEADER ) return ( "Increment" );
            else if ( col == AXIS_COL_SPEC_START_CONTEXT && header_type == SPEC_HEADER ) return ( "Start Context" );
            else if ( col == AXIS_COL_SPEC_STOP_CONTEXT && header_type == SPEC_HEADER ) return ( "Stop Context " );
            else if ( col == AXIS_COL_RELATIVE_DIR && header_type == RELATIVE_HEADER  ) return ( "Direction" );
            else if ( col == AXIS_COL_RELATIVE_WFTID && header_type == RELATIVE_HEADER  ) return ( "Waveform Filter" );
            else if ( col == AXIS_COL_EXPR_ALGOR  && header_type == EXPR_HEADER   ) return ( "Algorithm" );
        }
    }
    return NULL;
}


void row_list::DebugDump() const
{
    fprintf ( stderr, "row_list::DebugDump(), void_ptr = %p\n", void_ptr );
    fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n",
              void_ptr_length, get_last() );
    fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
              get_non_null(), grow_by );
    fprintf ( stderr, "list_len() = %d\n", list_len());
    fprintf ( stderr, "pointer array : \n" );
    for ( int i=0; i<void_ptr_length; i++ )
        fprintf ( stderr, "\tvoid_ptr[%3d] = %p\n",  i, void_ptr[i] );
    fprintf ( stderr, "\n" );
}

void row_list::set_icons ( Pixmap axis_pix, Pixmap plot_pix, Pixmap null_pix, Pixmap econ_pix ) // 10-6-95 VG
{
    local_axis_pixmap = axis_pix; // 10-6-95 VG
    local_plot_pixmap = plot_pix;
    local_null_pixmap = null_pix;
    local_excontext_pixmap = econ_pix;
}

void row_list::set_margin ( UNO_Margin *xmargin )
{
    loca_margin = xmargin;
}

Expr *row_list::get_expr ( int row, int col )
{
    SharedMemory::lock shmLock;     // get semaphore
    int header_type = NON_INDEX;
    BaseSymbol *symbol = NULL;
    EVO_Variance *xvar = NULL;
    const Expr *cexpr = NULL;

    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
        {
        header_type = no1->get_header_type();
        if ( header_type == NON_HEADER)
            {
            symbol = no1->get_object();
            if ( ( symbol ) && ( symbol->GetType() == EV_SHMOO ) )
                {
                xvar = getVariance(getAxis(symbol));
                if (xvar) {
                  if ( col == AXIS_COL_STEPS && xvar )
                    cexpr = xvar->GetNumberOfStepsExpr();
                  else if ( col == AXIS_COL_START && xvar )
                    cexpr = xvar->GetStartExpr();
                  else if ( col == AXIS_COL_STOP && xvar )
                    cexpr = xvar->GetStopExpr();
                  else if ( ( col == AXIS_COL_PARAM_INCR || col == AXIS_COL_EXPR_INCR
                            || col == AXIS_COL_SPEC_START_CONTEXT || col == AXIS_COL_RELATIVE_DIR ) && xvar )
                    cexpr = xvar->GetIncrementExpr();
                }
                }
            }
        }
    return (Expr *) cexpr;
}


////  ####### ######     #    #     # #######
////  #       #     #   # #   ##   ## #
////  #       #     #  #   #  # # # # #
////  #####   ######  #     # #  #  # #####
////  #       #   #   ####### #     # #
////  #       #    #  #     # #     # #
////  #       #     # #     # #     # #######


margin_frame::margin_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
   : matrix_frame(),
     transaction_count( 0 ),
     commandLine( cmd ),
     vScroll( vsb ),
     hScroll( hsb ),
     dArea( da ),
     menu_control( NULL ),
     local_margin( NULL ),
     rowlist( NULL ),
     local_site( 0 )
{
    TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::margin_frame()");
    default_width = 80;
    if( user_widths ) delete[] user_widths;
    user_widths = NULL;
    widths_length = 0;
    if ( da )
    {
        Dimension width = 0, height = 0;
        XtVaGetValues ( da, XmNwidth, &width, XmNheight, &height, NULL );
        local_coord = new iCOORD;
        local_coord->swid = XtWindow(da);
        local_coord->setScaling ( 1.0, 1.0 ); // scaling
        local_coord->setLimits ( 0, 0, width*3, height*3 );
        local_coord->setViewportOrigin ( 0, 0 );
        local_coord->setViewportExtents ( width, height );
    }
    setBgoPointers ( local_coord, lgcm, None );
    setWidth( -1, 30 );
    setHeight( -1, 1 );
    XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)margin_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc)margin_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)margin_frame::scroll_horiz,(XtPointer)this );
    XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc)margin_frame::scroll_horiz, (XtPointer)this);
    XtAddEventHandler ( da, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
                        | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
                        | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
                        (XtEventHandler)margin_frame::x_events, (XtPointer)this  );
    XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)margin_frame::command_exec, (XtPointer)this  );
    init_menus();
    local_cols = 40;
    app_cols   = 40;
    local_rows = 40;
    app_rows   = 40;
    rowlist = new row_list();
    setAppSelect( 0, -1 );
    paste_buffer[0] = '\0';
}

margin_frame::~margin_frame() // destructor, clean up everything
{
   TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::~margin_frame()");
   if( local_coord ) delete local_coord;
   local_coord = NULL;

   if( rowlist ) delete rowlist;
   rowlist = NULL;

   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;
   local_margin = NULL;

   if( menu_control ) delete menu_control;
   menu_control = NULL;
}

void margin_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( AXIS_TOOL, BIT_16, 0,"margin_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void margin_frame::clearWindow()
{
   TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::clearWindow()");
   XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void margin_frame::simpleConnect()
{
    TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::simpleConnect()");
    int arow = -1, acol = -1, count = 0;
    for ( count=0; count<cache_length; count++ )
    {
        if ( bgo_cache[count] != NULL )
            if ( bgo_cache[count]->getSafe() == True )
            {
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();
                if ( get_ui_rowtype ( arow ) > NON_HEADER )
                    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
                setup_bgo ( arow, acol, getExprDisplay(), get_site_number(), bgo_cache[count], NO_REASON );  // 10-6-95 VG
          //                bgo_cache[count]->labelString ( get_text ( arow, acol, getExprDisplay(), get_site_number() ) );
            }
    }
}

void margin_frame::setup_icons ( Pixmap axis_pix, Pixmap plot_pix, Pixmap null_pix, Pixmap ec_pix ) // 10-6-95 VG
{
    rowlist->set_icons ( axis_pix, plot_pix, null_pix, ec_pix  );
}

void margin_frame::setup_bgo ( int row, int column, int dmode, int site, bgo_frame *bgo, int reason )  // 10-6-95 VG
{  // does iconning, special expr display, mode changes, text ...everything!
    rowlist->setup_row_cell ( row, column, dmode, site, (MarginBgo *)bgo, reason ); // 10-6-95 VG
}

int margin_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
{

    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;

    setDropStatus( False );
    selectedBgo = findBgo ( xpos, ypos );
    if ( selectedBgo ) {
       int row = selectedBgo->getAppRow();
       int col = selectedBgo->getAppCol();
       if ( row >= -1 && col >= 0 )
         if ( selectedBgo->qualifyDragSelection( xpos, ypos ) == NO_RESIZE_ZONE ) {
            if ( modifier_key & ControlMask ) {
               local_gcm->change_window_cursor ( local_coord->swid, gcm_copy_cursor ); // 1-6-94 VG
            }
            else {
               local_gcm->change_window_cursor ( local_coord->swid, gcm_move_cursor ); // 1-6-94 VG
            }
            setDragSource ( selectedBgo->getAppRow(), selectedBgo->getAppCol() );  // for drag and drop 1-6-94 VG
            setDropStatus( True );
         }
   }
   return ( getDropStatus() );
}


void margin_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
   TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::DropSiteUpdate ()");
   bgo_frame *selectedBgo = NULL;
   const char *instr = NULL;

   if ( getDropStatus() == True )
   {
      XUndefineCursor( local_gcm->get_display(), local_coord->swid );
      XFlush( local_gcm->get_display() );
      selectedBgo = findBgo ( xpos, ypos );
      if ( selectedBgo ) {
         SharedMemory::lock shmLock;
         int row = selectedBgo->getAppRow();
         int col = selectedBgo->getAppCol();
         int udrag_row = getDragSource(EV_DRAG_ROW);
         int udrag_col = getDragSource(EV_DRAG_COL);
         if ( row == -1 ) {
            set_motif_text( getCmd(), NULL );
            AlertStatus( "Incorrect destination for drag and drop operation" );
            setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
            setDropStatus ( False );
            return;
         }
	 if ( (row == udrag_row) && (col == udrag_col) ) {
	    set_motif_text( getCmd(), NULL );
            set_message_text ("Mouse Button 2 = Move or Resize Cell, Mouse Button 2 + Control = Copy Operation" );
       //           set_motif_text( helpMessages, NULL );
	    setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
	    setDropStatus ( False );
	    return;
	 }
         if ( modifier_key & ControlMask )
         {  // copy
             TR_DEBUG4( AXIS_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate Copy from %d,%d to %d,%d", udrag_row,udrag_col,row,col);
             instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
             if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
                else paste_buffer[0] = '\0';
             set_text ( row, col, paste_buffer, 0, get_site_number() );
             set_message_text ( "Completed Copy drag and drop operation." );
	 }
	 else
         {  // move
             TR_DEBUG4( AXIS_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate Move from %d,%d to %d,%d ", udrag_row,udrag_col,row,col);
             instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
             if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
             else paste_buffer[0] = '\0';
             set_text ( row, col, paste_buffer, 0, get_site_number() );
             set_text ( udrag_row, udrag_col, NULL, 0, get_site_number() );
             set_message_text ( "Completed Move drag and drop operation." );
	 }
      }
      set_motif_text( getCmd(), NULL );
      setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      update();
      draw_list();
   }
}

evm_multimenu *margin_frame::get_menu()  { return (menu_control); }  // return menu object

void margin_frame::init_menus() // initialize the multimenu for the different columns
{
    TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::init_menus()");
    menu_control = new evm_multimenu ( dArea, LAST_MENU ); // the big one, 7-17-93 VG
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( PARAM_MENU,    "param",   (XtCallbackProc)margin_frame::menu_param );
    menu_control->add_menu( PINGROUP_MENU, "pin",     (XtCallbackProc)margin_frame::menu_pin );
    menu_control->add_menu( START_MENU,    "start",   (XtCallbackProc)margin_frame::menu_start );
    menu_control->add_menu( STOP_MENU,     "stop",    (XtCallbackProc)margin_frame::menu_stop );
    menu_control->add_menu( STEPS_MENU,    "step",    (XtCallbackProc)margin_frame::menu_step );
    menu_control->add_menu( INCR_MENU,     "incr",    (XtCallbackProc)margin_frame::menu_incr );
    menu_control->add_menu( ALGORITHM_MENU, "algorithm",(XtCallbackProc)margin_frame::menu_algo );  //134764
    menu_control->add_menu( CONTEXT_MENU,  "context", (XtCallbackProc)margin_frame::menu_context );
    menu_control->add_menu( CELL_MENU,     "cell",    (XtCallbackProc)margin_frame::menu_cell );
    menu_control->add_menu( AXIS_MENU,     "axis",    (XtCallbackProc)margin_frame::menu_axis );
    menu_control->add_menu( PLOT_MENU,     "plot",    (XtCallbackProc)margin_frame::menu_plot );
    menu_control->add_menu( FIND_MENU,     "find",    (XtCallbackProc)margin_frame::menu_find );
    menu_control->add_menu( INSERT_MENU,   "insert",  (XtCallbackProc)margin_frame::menu_insert );
    menu_control->add_menu( DIR_MENU,      "direction", (XtCallbackProc)margin_frame::menu_dir );
    menu_control->add_menu( WFTID_MENU,    "wfilter", (XtCallbackProc)margin_frame::menu_wftid );
    menu_control->add_menu( TITLE_MENU,    "title", (XtCallbackProc)margin_frame::menu_15 );
    menu_control->add_menu( POST_MENU,     "post", (XtCallbackProc)margin_frame::menu_post );

    menu_control->add_menu_entry( PARAM_MENU, XmTITLE  );      // parameter cell
    menu_control->add_menu_entry( PARAM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( PINGROUP_MENU, XmTITLE  );        // pin cell
    menu_control->add_menu_entry( PINGROUP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // find...
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // expr...
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry( STEPS_MENU, XmTITLE  );      // Last step
    menu_control->add_menu_entry( STEPS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // find... LTXtr11262 M3 popup menu on Last Step is wrong.
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( START_MENU, XmTITLE  );      // start cell
    menu_control->add_menu_entry( START_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( STOP_MENU, XmTITLE  );       // stop cell
    menu_control->add_menu_entry( STOP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // find...
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // expr...
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // spec...
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // cut

    menu_control->add_menu_entry( INCR_MENU, XmTITLE  );       // incr cell
    menu_control->add_menu_entry( INCR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // find...
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // expr...
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // cut


    menu_control->add_menu_entry( ALGORITHM_MENU, XmTITLE  );       // algorithm cell 134764
    menu_control->add_menu_entry( ALGORITHM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );   // expr...
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );   // paste

    menu_control->add_menu_entry( CELL_MENU, XmTITLE  );       // row actions
    menu_control->add_menu_entry( CELL_MENU, XmSEPARATOR );
#ifdef KLJHGHGKJHG
    menu_control->add_menu_entry( CELL_MENU, XmCASCADEBUTTON, True, False, menu_control->get_menu( FIND_MENU )); // find
    menu_control->add_menu_entry( CELL_MENU, XmCASCADEBUTTON, True, False, menu_control->get_menu( INSERT_MENU )); // insert
#else
    menu_control->add_menu_entry( CELL_MENU, XmCASCADEBUTTON, True, False, FIND_MENU ); // find
    menu_control->add_menu_entry( CELL_MENU, XmCASCADEBUTTON, True, False, INSERT_MENU ); // insert
#endif
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // examine...
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // cut
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // delete

    //    menu_control->add_menu_entry(  FIND_MENU, XmPUSHBUTTON ); // Plot...            Find menu
    //    menu_control->add_menu_entry(  FIND_MENU, XmPUSHBUTTON ); // &Clone Plot...
    menu_control->add_menu_entry(  FIND_MENU, XmPUSHBUTTON ); // Axis...
    menu_control->add_menu_entry(  FIND_MENU, XmPUSHBUTTON ); // &Clone Axis...
    menu_control->add_menu_entry(  FIND_MENU, XmPUSHBUTTON ); // Parameter...
    menu_control->add_menu_entry(  FIND_MENU, XmPUSHBUTTON ); // Space

    //    menu_control->add_menu_entry(  INSERT_MENU, XmPUSHBUTTON ); // Plot...            Insert menu
    //    menu_control->add_menu_entry(  INSERT_MENU, XmPUSHBUTTON ); // &Clone Plot...
    menu_control->add_menu_entry(  INSERT_MENU, XmPUSHBUTTON ); // Axis...
    menu_control->add_menu_entry(  INSERT_MENU, XmPUSHBUTTON ); // &Clone Axis...
    menu_control->add_menu_entry(  INSERT_MENU, XmPUSHBUTTON ); // Parameter...
    menu_control->add_menu_entry(  INSERT_MENU, XmPUSHBUTTON ); // Space

    menu_control->add_menu_entry( AXIS_MENU, XmTITLE  );      // context
    menu_control->add_menu_entry( AXIS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // examine...
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // clear
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // paste

    menu_control->add_menu_entry( PLOT_MENU, XmTITLE  );      // context
    menu_control->add_menu_entry( PLOT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PLOT_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( PLOT_MENU, XmPUSHBUTTON );  // examine...
    menu_control->add_menu_entry( PLOT_MENU, XmPUSHBUTTON );  // move
    menu_control->add_menu_entry( PLOT_MENU, XmPUSHBUTTON );  // insert
    menu_control->add_menu_entry( PLOT_MENU, XmPUSHBUTTON );  // delete

    menu_control->add_menu_entry( CONTEXT_MENU, XmTITLE  );      // context
    menu_control->add_menu_entry( CONTEXT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );  // find
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );  // examine
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( WFTID_MENU, XmTITLE  );      // filter
    menu_control->add_menu_entry( WFTID_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( WFTID_MENU, XmPUSHBUTTON );  // find
    menu_control->add_menu_entry( WFTID_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( WFTID_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( WFTID_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( DIR_MENU, XmTITLE  );      // dir
    menu_control->add_menu_entry( DIR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( DIR_MENU, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( DIR_MENU, XmPUSHBUTTON );  //
    menu_control->add_menu_entry( DIR_MENU, XmPUSHBUTTON );  //

    menu_control->add_menu_entry( TITLE_MENU, XmTITLE  );      // title  10-20-95 VG
    menu_control->add_menu_entry( TITLE_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( TITLE_MENU, XmPUSHBUTTON );  // examine...
    menu_control->add_menu_entry( TITLE_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( TITLE_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( TITLE_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( POST_MENU, XmTITLE  );       // stop cell
    menu_control->add_menu_entry( POST_MENU, XmSEPARATOR );    // -------------
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );   // expr...
    menu_control->add_menu_entry( POST_MENU, XmSEPARATOR );    // -------------
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );   // cut

    // hide obsolete menus
    menu_control->hide_menu_entry(FIND_MENU,   1); // Clone Axis
    menu_control->hide_menu_entry(FIND_MENU,   2); // Paramter
    menu_control->hide_menu_entry(INSERT_MENU, 1); // Clone Axis
    menu_control->hide_menu_entry(INSERT_MENU, 2); // Paramter
}

void margin_frame::set_margin_ptr ( UNO_Margin *margin_ptr )  // assign the local spec pointer
{
    local_margin = margin_ptr;
    if (local_margin )
    {
        SharedMemory::lock shmLock;  // get semaphore
        int xvars = 0, vars = local_margin->NumRows();
        if ( vars > 0 ) xvars = vars * 2; // at least double the number
        else xvars = 24;

        local_cols = 40;
        app_cols   = 40;
        local_rows = 7;
        app_rows = 7;
        if ( rowlist)
            rowlist->set_margin( local_margin );
    }
    else
    {
        local_cols = 40;
        app_cols   = 40;
        local_rows = 40;
        app_rows   = 40;
        if ( rowlist)
        {
            rowlist->clear_list();
            rowlist->set_margin( local_margin );
        }
    }
}

void margin_frame::configure_object_matrix()  // it is suspected the object has changed, re-layout the matrix composition, sbs
{
   SharedMemory::lock shmLock;
   BaseSymbol *row_object = NULL;
   EVO_Variance *xvar = NULL;
   int num = 0, row =0, ii = 0, index = 0, last_child = NON_INDEX, this_child = NON_INDEX;

   UNO_Margin *margin_ptr = get_margin_ptr();
   if ( margin_ptr )
   {
      num = margin_ptr->NumRows();
      rowlist->clear_list();
      if ( num > 0 )
      {
          for ( row=0; row<num; row++)
          {
              row_object = margin_ptr->GetShmoo( row );  // extract object ( or NULL ) from marks object.
              if ( row_object )
              {
                  // determine this rows "type"
                  if ( row_object->GetType() == EV_PLOT )
                  {
                      this_child = PLOT_HEADER;
                  }
                  else if ( row_object->GetType() == EV_SHMOO )
                  {
                      xvar = getVariance(getAxis(row_object));
                      if ( xvar )
                      {
                          switch ( xvar->GetType() )
                          {
                            case EVO_Variance::PARAMETER: this_child = PARAM_HEADER;
                               break;
                            case EVO_Variance::SPEC: this_child = SPEC_HEADER;
                               break;
                            case EVO_Variance::EXPRESSION: this_child = EXPR_HEADER;
                               break;
                            case EVO_Variance::RELATIVE: this_child = RELATIVE_HEADER;
                               break;
                            case EVO_Variance::ABSOLUTE: this_child = ABSOLUTE_HEADER;
                               break;
                          }
                      }
                      else
                      {
                          //  fprintf ( stderr," row %d = axis object 0x%X, NO VARIANCE \n", row,  row_object);
                          this_child = AXIS_HEADER;
                      }
                  }
                  else this_child = NON_INDEX;

                  if ( last_child != this_child ) // header change required
                  {
                      rowlist->set_row ( index++, NULL, this_child, NON_INDEX );
                      last_child = this_child;
                  }

                  rowlist->set_row ( index++, row_object, NON_HEADER, row ); // add in real row info
              }
              else
              {
                  rowlist->set_row ( index++, row_object, NON_HEADER, row ); // add NULL row in, its allowed!
                  last_child = NULL_OBJECT_HEADER;
              }
          }

          local_rows = app_rows = rowlist->get_array_length() + 10;
      }
      else
      {
          rowlist->set_row ( index++, NULL, NON_HEADER, NON_INDEX  ); // an empty row... ?
      }
   }
   EVM_configure_scrollbar ( getVsb(), getLocalRows(), getCreatedRows()-3, // slider size of the scrollbar
                             1,  getCreatedRows()-2 );  // page increment size of scrollbar
   EVM_configure_scrollbar ( getHsb(), getLocalCols(), getCreatedCols() -3, // slider size of the scrollbar
                             1,  getCreatedCols()-2 );  // page increment size of scrollbar
}

int margin_frame::get_object_row ( int ui_row )
{
    if ( rowlist )
        return ( rowlist->get_row_object_index ( ui_row ) );
    return ( NON_INDEX );
}

void margin_frame::set_text ( int row, int col, const char *string, int, int  )  // user entered text, or dnd-ed it
{
   TR_DEBUG3( AXIS_TOOL,BIT_17,0,"margin_frame::set_text (%d, %d, %s )", row, col, string );
   if ( rowlist )
   {
       rowlist->set_row_string( row, col, string );
   }
}

const char *margin_frame::get_text ( int row, int col, int dmode, int site )  // display, command line needs the current text
{
   SharedMemory::lock shmLock;

   TR_DEBUG2( AXIS_TOOL,BIT_17,0,"margin_frame::get_text (%d, %d )", row, col );
   if ( rowlist )
       return ( rowlist->get_row_string( row, col, dmode, site ) ); // return string for column
    return ( NULL );
}

int margin_frame::get_ui_rowtype ( int ui_row  )
{
    int ctype = NON_INDEX;
    if ( rowlist ) ctype = rowlist->get_row_status ( ui_row );
    TR_DEBUG2( AXIS_TOOL,BIT_17,0,"margin_frame::get_ui_rowtypr(%d) = %d", ui_row, ctype );
    return ( ctype );
}

int margin_frame::get_ui_celltype ( int ui_row, int ui_col )
{
    int ctype = NON_INDEX;
    if ( rowlist ) ctype = rowlist->get_cell_status ( ui_row, ui_col );
    TR_DEBUG3( AXIS_TOOL,BIT_17,0,"margin_frame::get_ui_celltype (%d, %d) = %d", ui_row, ui_col, ctype );
    return ( ctype );
}

void margin_frame::scroll_horiz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    margin_frame *frame = (margin_frame *)client;
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollCol( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

void margin_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    margin_frame *frame = (margin_frame *)client;
    switch ( call->reason )
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollRow( call->value );
        break;
      default :
        break;
    }
    frame->update();
    frame->draw_list();
}

void margin_frame::toggle_cell_enable ( int ui_row ) // 10-13-95 VG
{
    int orow = get_object_row( ui_row );
    if ( local_margin )
    {
        SharedMemory::lock shmLock;
        BaseSymbol *symbol = local_margin->GetShmoo( orow );
        if ( orow >= 0 && orow < local_margin->NumRows() )
        {
            if (symbol && stgcore::PrivacyWrappers::IsDisplayAccessAllowed(symbol))
            {
                if ( local_margin->GetStatus ( orow ) & EVm_Enabled )
                    local_margin->ResetStatus ( orow, EVm_Enabled );
                else
                    local_margin->SetStatus ( orow, EVm_Enabled );
            }
        }
    }
}

static int first_expose = False;

void margin_frame::x_events ( Widget, XtPointer client, XEvent *event )
{
    margin_frame *frame = (margin_frame *)client;
    bgo_frame *selectedBgo = NULL;
    bgo_frame *lastTh = NULL;
    int row = 0, col = 0;
    char string[1024];
    static Time oldtime;

    switch ( event->type )
    {
      case Expose :
        if ( first_expose == False )
        {
            TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0,"margin_frame::x_events(), first_expose == False" );
            frame->clearWindow();
            frame->update();
            frame->setWindowExtents ( event->xexpose.width, event->xexpose.height  );
            EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                      frame->getCreatedRows()-3, // slider size of the scrollbar
                                      1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
            EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                      frame->getCreatedCols() -3, // slider size of the scrollbar
                                      1,  frame->getCreatedCols()-2 );  // page increment size of scrollbar
            frame->draw_list();
            first_expose = True;
        }
        frame->draw_list();
        break;
      case ConfigureNotify :
        TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::x_events () ConfigureNotify event ");
        frame->clearWindow();
        frame->setWindowExtents ( event->xconfigure.width, event->xconfigure.height );
        frame->update();
        EVM_configure_scrollbar ( frame->getVsb(),  frame->getLocalRows(),
                                  frame->getCreatedRows()-3, // slider size of the scrollbar
                                  1,  frame->getCreatedRows()-2 );  // page increment size of scrollbar
        EVM_configure_scrollbar ( frame->getHsb(),  frame->getLocalCols(),
                                  frame->getCreatedCols()-3, // slider size of the scrollbar
                                  1, frame->getCreatedCols()-2 );  // page increment size of scrollbar
        break;
      case ButtonPress:
        if ( event->xbutton.button == 1 || event->xbutton.button == 3 )
        {
            selectedBgo = frame->findBgo ( event->xbutton.x, event->xbutton.y );
            if ( selectedBgo )
            {
                lastTh = frame->getSelectedBgo(); // get pointer to last selected BGO
                if ( lastTh )
                {
                    lastTh->setSelect(0);
                    lastTh->show();
                }
                if ( selectedBgo->getAppCol() == -1 )
                {
                    frame->toggle_cell_enable ( selectedBgo->getAppRow() ); // 10-13-95 VG
                    frame->setup_bgo ( selectedBgo->getAppRow(), selectedBgo->getAppCol(),
                                       frame->getExprDisplay(),
                                       frame->get_site_number(),
                                       selectedBgo );
                    selectedBgo->show();  // and process the real selected BGO
                }
                selectedBgo->setSelect(1); // try to set this BGO to selected
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                {
                    if ( DoubleClickAction(event->xbutton.time, oldtime, delta_click) )  // ** HANDLE DOUBLE CLICK ACTION **
                    {
                         frame->setup_bgo ( selectedBgo->getAppRow(), selectedBgo->getAppCol(),
                                                   frame->getExprDisplay(),
                                                   frame->get_site_number(), selectedBgo,
                                                   EXAMINE_REASON );
                    }
                    selectedBgo->show();  // and process the real selected BGO
                    frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
                    ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
		    row = selectedBgo->getAppRow();
		    col = selectedBgo->getAppCol();
		    if ( frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) != NULL  ) {
   		       // AlexK spr76445, 8/2003, it is possible for the expression and/or its value to
   		       // contain format specifiers, so added "%s" format to the sprintfs below.
		       sprintf( string, "%s", frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) );
		    }
		    else {
		       string[0] = '\0';
		    }
		    set_motif_text( frame->getCmd(), string );
                }
            }
        }
        if ( event->xbutton.button == 2 )
        {
            int is_wacked = frame->DragStart ( event->xbutton.x, event->xbutton.y, event->xbutton.state );
            if ( is_wacked == False )
                frame->startDragArea( event->xbutton.x, event->xbutton.y, event->xbutton.state );
        }
        if ( event->xbutton.button == 3 )
        {
            TR_DEBUG0( AXIS_TOOL,BIT_16,0,"margin_frame::x_events() ButtonPress 3  event ");
            evm_multimenu *menu = frame->get_menu();
            int column = -2, row_inner = -2, cell_type = LAST_MENU;
            if ( selectedBgo )
            {
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                {
                    column = selectedBgo->getAppCol();
                    row_inner = selectedBgo->getAppRow();
                }
		//      else return; // LTXtr09304, 1-27-94 VG
            }
            cell_type = frame->get_ui_celltype ( row_inner, column );

            if ( cell_type == AXIS_MENU ) menu->popup_menu ( AXIS_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == PINGROUP_MENU ) menu->popup_menu ( PINGROUP_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == STEPS_MENU ) menu->popup_menu ( STEPS_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == START_MENU ) menu->popup_menu ( START_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == STOP_MENU ) menu->popup_menu ( STOP_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == INCR_MENU ) menu->popup_menu ( INCR_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == ALGORITHM_MENU ) menu->popup_menu ( ALGORITHM_MENU, (XButtonPressedEvent*)event ); // 134764
            else if ( cell_type == CONTEXT_MENU ) menu->popup_menu ( CONTEXT_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == PARAM_MENU ) menu->popup_menu ( PARAM_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == CELL_MENU) menu->popup_menu ( CELL_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == PLOT_MENU ) menu->popup_menu ( PLOT_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == DIR_MENU ) menu->popup_menu ( DIR_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == WFTID_MENU ) menu->popup_menu ( WFTID_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == TITLE_MENU ) menu->popup_menu ( TITLE_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == POST_MENU ) menu->popup_menu ( POST_MENU, (XButtonPressedEvent*)event );
            else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );

        }
        oldtime = event->xbutton.time;
        break;
      case LeaveNotify :
      {
          frame->DragCancel();
          frame->stopDragArea( event->xcrossing.x, event->xcrossing.y, event->xcrossing.state );
      }
      break;
      case ButtonRelease:
        if ( event->xbutton.button == 2 )
        {
            frame->DropSiteUpdate ( event->xbutton.x, event->xbutton.y,event->xbutton.state );
            frame->stopDragArea( event->xbutton.x, event->xbutton.y );
        }
        break;
      case MotionNotify:
        if (  event->xmotion.state & Button2Mask )
        {
            frame->motionDragArea( event->xmotion.x, event->xmotion.y );
        }
        break;
      default :
        TR_DEBUG2 ( AXIS_TOOL, BIT_16, 0,
                    "margin_frame::x_events(), not handling event type %d ( 0x%X )", event->type, event->type );
        break;
    }
}

void margin_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * )
{
    char string[1024];

    margin_frame *frame = (margin_frame*)client;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_text ( row, col, str );
    TR_DEBUG3 ( AXIS_TOOL, BIT_16, 0,"margin_frame::command_exec ( %d, %d, %s )", row, col, str );
    if ( frame->selectNextCell() )
    {
        row = frame->getSelectRow();  // returns select obj row
        col = frame->getSelectCol();  // returns select obj col
	if ( frame->get_text( row, col, (int)ev_ShowExpr ) != NULL ) {
   	   // AlexK spr76445, 8/2003, it is possible for the expression and/or its value to
  	   // contain format specifiers, so added "%s" format to the sprintfs below.
	   sprintf( string, "%s", frame->get_text( row, col, (int)ev_ShowExpr ) );
	}
	else {
	   string[0] = '\0';
	}
        set_motif_text( frame->getCmd(), string );
    }
    frame->update();
    frame->draw_list();
    if ( str ) XtFree ( str );
}

void margin_frame::menu_param ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr_ptr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_param (%d) start cell", number );

    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr_ptr = margin_matrix->get_cell_expr( row, col );
    }


    switch ( number )
    {
      case 2 :  /* Find ... */
              manage_findparam(expr_ptr);  // in callbacks.cxx
        break;
      case 3 :  /* Expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
            spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
            set_watch_cursor();
        }
        break;
      case 5 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 6 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 7 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void margin_frame::menu_pin ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_pin (%d) ", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2: // find...
        if ( frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) != NULL  )
            manage_findpingroup( frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) );
        else
            manage_findpingroup( "" );
        break;
      case 3 :  /* expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
        break;
      case 4 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 5 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 6 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void margin_frame::menu_start ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_start  (%d) ", number );
    selectedBgo = frame->getSelectedBgo();

    Expr * expr_ptr = NULL;

    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr_ptr = margin_matrix->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2: // find...
              manage_findparam(expr_ptr);  // in callbacks.cxx
        break;
      case 3 :  /* Expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
            spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
        break;
      case 5 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 6 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 7 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void margin_frame::menu_stop ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row =0, col = 0;  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr_ptr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_stop  (%d) ", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr_ptr = margin_matrix->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2 : // find...
              manage_findparam(expr_ptr);  // in callbacks.cxx
        break;
      case 3 :  /* Expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
            spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
        break;
      case 5 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 6 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 7 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void margin_frame::menu_step ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr_ptr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_step  (%d) ", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr_ptr = margin_matrix->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2 :  /* find...  */
              manage_findparam(expr_ptr);  // in callbacks.cxx
        break;
      case 3 :  /* Expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
            spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
        break;
      case 5 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 6 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 7 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void margin_frame::menu_incr ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr_ptr = NULL;

   TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_incr (%d)", number );
   selectedBgo = frame->getSelectedBgo();
   if ( selectedBgo )
   {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
      expr_ptr = margin_matrix->get_cell_expr( row, col );
   }
   switch ( number )
   {
     case 2 :  /* find  */
              manage_findparam(expr_ptr);  // in callbacks.cxx
       break;
     case 3 :  /* Expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
       break;
     case 4 :  /* Spec... */
       instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
       if ( instr )
           spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
       break;
     case 5 :  /* copy */
       instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
       if ( instr )
           sprintf ( paste_buffer, "%s", EV_NS(instr ));
       break;
     case 6 :  /* paste */
       frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
       frame->update();
       frame->draw_list();
       break;
     case 7 :  /* cut  */
       instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
       if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
       frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
       frame->update();
       frame->draw_list();
       break;
     default:
       break;
   }
}

// 134764
void margin_frame::menu_algo ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr_ptr = NULL;

   TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_algo (%d)", number );
   selectedBgo = frame->getSelectedBgo();
   if ( selectedBgo )
   {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
      expr_ptr = margin_matrix->get_cell_expr( row, col );
   }
   switch ( number )
   {
     case 2 :  /* Expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
       break;
     case 3 :  /* copy */
       instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
       if ( instr )
           sprintf ( paste_buffer, "%s", EV_NS(instr ));
       break;
     case 4 :  /* paste */
       frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
       frame->update();
       frame->draw_list();
       break;
     default:
       break;
   }
}


void margin_frame::menu_context ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_context  (%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  /* find...  */
        spawn_econ_finder();  //  10-14-95 VG
        break;
      case 3 :  /* Examine */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXAMINE_REASON );
       break;
      case 4 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 5 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 6 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void margin_frame::menu_cell ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int obj_row =0, row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    char msg[132];
    SharedMemory::lock shmLock;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_cell  (%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        obj_row = frame->get_object_row ( row );
    }
    UNO_Margin *current_obj = frame->get_margin_ptr();
    switch ( number )
    {
      case 4 : // examine
      if ( current_obj && obj_row >= 0 )
      {
          BaseSymbol *symbol = current_obj->GetShmoo( obj_row );
          if ( symbol )
          {
              if ( symbol->GetType() == EV_SHMOO )
              {
                  if ( plot_comm->examine_object ( symbol ) )
                     set_watch_cursor();
              }
              else if ( symbol->GetType() == EV_AXIS )
              {
                  if ( axis_comm->examine_object ( symbol ) )
                     set_watch_cursor();
              }
          }
      }
      break;
      case 5 : // copy row ( object )
      if ( current_obj && obj_row >= 0 )
          paste_object = current_obj->GetShmoo( obj_row );
      break;
      case 6 : // Paste row ( object )
      {
         sprintf ( msg, "%d,%d = Paste %p in Object Row %d ",row, col, paste_object, obj_row );
         set_message_text ( msg );
         if ( current_obj && obj_row >= 0 )
           current_obj->SetShmoo( obj_row, static_cast<UNO_Shmoo *>(paste_object ));
         frame->configure_object_matrix ();
         frame->update ();
         frame->draw_list ();
      }
      break;
      case 7 : // cut row ( object )
      {
         if ( current_obj && obj_row >= 0 )
         {
             paste_object = current_obj->GetShmoo( obj_row );
             sprintf ( msg, "%d,%d = cut %p from Object Row  %d ", row, col, paste_object , obj_row );
             set_message_text ( msg );
             current_obj->SetShmoo( obj_row, NULL );
             frame->configure_object_matrix ();
             frame->update ();
             frame->draw_list ();
         }
      }
      break;
      case 8 : // delete row ( object )
      {
         if ( current_obj && obj_row >= 0 )
         {
             paste_object = current_obj->GetShmoo( obj_row );
             sprintf ( msg, "%d,%d = Delete Object Row %d ", row, col, obj_row );
             set_message_text ( msg );
             current_obj->DeleteRow( obj_row );
             frame->configure_object_matrix ();
             frame->update ();
             frame->draw_list ();
         }
      }
      break;
      default : break;
   }
}

void margin_frame::menu_axis ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_  (%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    SharedMemory::lock shmLock;
    switch ( number )
    {
      case 0 : // parameter variance
      default :
        break;
    }
}

void margin_frame::menu_plot ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_  (%d)", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    SharedMemory::lock shmLock;
    switch ( number )
    {
      case 0 : // parameter variance
      default :
        break;
    }
}

void margin_frame::menu_find ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_find (%d)", number );
    switch ( number )
    {
//       case 0 :  // find plot...
//         spawn_find_plot_finder ();
//         break;
//       case 1 :  // find &clone plot...
//         spawn_find_plot_clone_finder ();
//         break;
      case 0 :  // axis...
        spawn_find_axis_finder ();
        break;
      case 1 :  // find &clone axis
        spawn_find_axis_clone_finder ();
        break;
      case 2 :  // Parameter... ( axis-param variance )
        spawn_find_param_finder();
        break;
      case 3 : // space
      {
           int obj_row = -1, row = 0, col = 0;
           margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
           SharedMemory::lock shmLock;

           bgo_frame *selectedBgo = frame->getSelectedBgo();
           if ( selectedBgo )
           {
              row = frame->getSelectRow();
              col = frame->getSelectCol();
              obj_row = frame->get_object_row ( row );
           }
           UNO_Margin *current_obj = frame->get_margin_ptr();
           if ( current_obj && obj_row >= 0 )
           {
              current_obj->SetRow( obj_row, NULL );
              frame->configure_object_matrix ();
              frame->update ();
              frame->draw_list ();
           }
      }
      break;
      default :
        break;
    }
}

void margin_frame::menu_insert ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_insert (%d)", number );
    switch ( number )
    {
//       case 0 :  // find plot...
//         spawn_insert_plot_finder ();
//         break;
//       case 1 :  // find &clone plot...
//         spawn_insert_plot_clone_finder ();
//         break;
      case 0 :  // axis...
        spawn_insert_axis_finder ();
        break;
      case 1 :  // find &clone axis
        spawn_insert_axis_clone_finder ();
        break;
      case 2 :  // Parameter... ( axis-param variance )
        spawn_insert_param_finder();
        break;
      case 3 : // space
      {
           int obj_row = -1, row = 0, col = 0;
           margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
           SharedMemory::lock shmLock;

           bgo_frame *selectedBgo = frame->getSelectedBgo();
           if ( selectedBgo )
           {
              row = frame->getSelectRow();
              col = frame->getSelectCol();
              obj_row = frame->get_object_row ( row );
           }
           UNO_Margin *current_obj = frame->get_margin_ptr();
           if ( current_obj && obj_row >= 0 )
           {
              current_obj->InsertRow( obj_row, NULL );
              frame->configure_object_matrix ();
              frame->update ();
              frame->draw_list ();
           }
      }
      break;
      default :
        break;
    }
}

void margin_frame::menu_dir ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_dir(%d)", number );
    switch ( number )
    {
      case 0 :
      default :
        break;
    }
}

void margin_frame::menu_wftid ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_wftid ( %d)", number );
    switch ( number )
    {
      case 2 :  // find...
        manage_findfilter();  //from axisTool, 10-3-95 VG
        break;
      case 3 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 4 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 5 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
         break;
      default :
        break;
    }
}

void margin_frame::menu_15 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_15 - title( %d)", number );
    switch ( number )
    {
      case 2 :  // examine
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXAMINE_REASON );
         break;
      case 3 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 4 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 5 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
         break;
      default :
        break;
    }}


void margin_frame::menu_post ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row, col;  intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    margin_frame *frame = (margin_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"margin_frame::menu_post (%d) ", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  /* Expr... */
         frame->setup_bgo ( row, col, frame->getExprDisplay(),
                            frame->get_site_number(), selectedBgo, EXPR_REASON );
        break;
      case 4 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 5 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 6 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}



bgo_frame* margin_frame::userCreateBgo()
{
    MarginBgo* return_bgo = new MarginBgo ( local_coord, local_gcm );  // default bgo_frame
     // constructor, when a new type bgo_frame is used, put it's constructor here.
    return_bgo->setIdentity ( BGO_SAFE, False);       // make bgo undisplayable
    return_bgo->setIdentity ( BGO_SELECT_DISABLE, 0); // not disabled
    return_bgo->setIdentity ( BGO_SELECT, 0);  // unselected
    return_bgo->setIdentity ( AXIS_BGO_MODE , 0);
    return_bgo->setIdentity ( AXIS_BGO_SPECIAL,  0);
    return_bgo->setIdentity ( AXIS_BGO_TRIANGLE, 0);
    return_bgo->setColors ( 4, 0 );
    return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

void margin_frame::update() // 5-4-95 VG
{
   TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0, "ENTER margin_frame::update() " );
   layoutMatrix(); // layout bgos
   simpleConnect();
   TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0, "EXIT margin_frame::update()" );
}

void margin_frame::layoutMatrix()
{
   TR_DEBUG4 ( AXIS_TOOL, BIT_16, 0,"ENTER margin_frame::layoutMatrix() matrix is %d x %d window is %d,%d",
        local_rows, local_cols, window_width, window_height );
   int row = 0, column = 0, count = 0;
   int cumm_width = 0;
   int cumm_height = 0;
   bgo_frame *temp = NULL;

   int col_scan[GUESSED_MAX], row_scan[GUESSED_MAX];  // faster access !! 5-4-95 VG
   for ( count=0; count < GUESSED_MAX; count++ )
   {
       row_scan[count] = -8;
       col_scan[count] = -8;
   }

   created_rows = 0;  // init these 7-18-93 VG
   created_cols = 0;
   cumm_width = cumm_height = 0;
   for ( count=0; count < cache_length; count++ )  // safe the bgo_cache
      if ( bgo_cache[count] != NULL ) bgo_cache[count]->resetSafe();
   local_bgo_counter = 0; // reset bgo_counter
   TR_DEBUG1 ( AXIS_TOOL, BIT_16, 0,"margin_frame::layoutMatrix() cleared cache, length = %d",
      cache_length);

   col_scan[created_cols++] = -1;  // put in col -1 by hand
   cumm_width += getWidth ( -1 );

   if ( cumm_width < window_width )  // (well always do the 6 static cols) havent reached the window edge yet
   {
       for ( column = scroll_col; column < local_cols; column++ ) // scan across row -1, column titles
       {
           col_scan[created_cols] = column;
           cumm_width += getWidth ( column );
           created_cols++;
           TR_DEBUG5 ( AXIS_TOOL, BIT_16, 0,
                       "margin_frame::layoutMatrix() scrollable col = %d, w = %d, cummW = %d, created = %d, win w = %d",
              column, getWidth ( column ), cumm_width, created_cols, window_width );
           if ( cumm_width > window_width ) break;   //  reached the window edge, bail
       }
   }        ////   -----------------------------------------------------  now we know how many across
   TR_DEBUG1 ( AXIS_TOOL, BIT_16, 0,"margin_frame::layoutMatrix() will create %d columns", created_cols );


   count = 0;
   cumm_height += getHeight( -1 );
   row_scan[created_rows] = -1;
   created_rows++;
   if ( cumm_height < window_height ) //not at window bottom yet...
   {
       for ( row = scroll_row; row < local_rows; row++ ) // layout & connect up bgos.
       {
           row_scan[created_rows] = row;
           cumm_height += getHeight( row );
           created_rows++;
           if ( cumm_height > window_height ) break;   // bail when whe reach window bottom
       }
   }          ////   -----------------------------------------------------  now we know how many down
   TR_DEBUG1 ( AXIS_TOOL, BIT_16, 0,"margin_frame::layoutMatrix() will create %d rows", created_rows );

   cumm_width = 0;
   for ( column = 0; column < created_cols; column++ )  // ----------------------------------------layout the bgos
   {
       cumm_height = 0;
       for ( row = 0; row < created_rows; row++ )
       {
           temp = getBgo( local_bgo_counter );
           if ( temp )
           {
               TR_DEBUG7 ( AXIS_TOOL, BIT_16, 0,"margin_frame::layoutMatrix() setting up bgo 0x%X for %d,%d as %d,%d, %d,%d",
                           temp, row_scan[row], col_scan[column],
                           cumm_width, cumm_height,
                           getWidth( col_scan[column] ), getHeight( row_scan[row] )  );
               temp->configureBgo ( cumm_width, cumm_height, getWidth( col_scan[column] ), getHeight( row_scan[row] ) );
               temp->setAppCoord ( row_scan[row], col_scan[column] );
               temp->setSafe();
               if ( row_scan[row] == selected_row && col_scan[column] == selected_col )
                   temp->setSelect(1);
               local_bgo_counter++;
           }
           cumm_height += getHeight( row_scan[row] );
       }
       cumm_width += getWidth ( col_scan[column] );
   }
   TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0,"EXIT margin_frame ::layoutMatrix()");
}


Expr *margin_frame::get_cell_expr ( int row, int col)
{
    if ( rowlist )
        return ( rowlist->get_expr ( row, col ) );
    return ( NULL );
}
