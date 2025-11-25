///////////////////////////////////////////////////////////////////////////////////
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

#ifndef _tool_frames_hxx_
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#include <Xm/TextF.h>
#include <DoubleClick.hxx>
#include <tool_globals.hxx>
#include "include/EVO_ExprVariance.hxx"
#include "include/EVO_SpecVariance.hxx"
#include "include/EVO_ParameterVariance.hxx"
#include "include/EVO_RelativeVariance.hxx"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

Widget axis_finder=NULL;
Widget axis_finder2=NULL;
Widget tracking_finder=NULL;
EVO_Axis *paste_axis = NULL; // LTXtr09032 CopyRow and PasteRow operations does not work 2-12-97 VG

Time delta_click = 200;
static char paste_buffer[4096];


void manage_findparam(Expr*);  // in enVisionInit.cxx


void manage_findparam2(); // in enVisionInit.cxx
void manage_findtrack();  // in enVisionInit.cxx
void manage_findspec();  // in enVisionInit.cxx
void manage_findmask();  // in enVisionInit.cxx
void manage_findcategory();  // in enVisionInit.cxx
void manage_findpingroup( const char *pins );  // in enVisionInit.cxx
void autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
extern void find_search();
extern ev_ExprDisplayMode ExprMode;
extern void commandTextField_callback(Widget w, XtPointer client, XtPointer call);
extern EV_Comm *expr_comm;
extern EV_Comm *spec_comm;
extern EV_Comm *axis_comm;
extern EV_Comm *econ_comm;
extern EV_Comm *device_comm;
extern Gcm *gcm;
extern int show_tracking;
extern void set_watch_cursor();
extern void got_axis ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
extern void got_axis2 ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
extern void got_tracking ( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
extern plot_frame *plot_matrix;
extern void establish_context( const char * );
extern void manage_findparam1();
const char *EnumToName ( EVO_PatSetup::PinDirection wft_dir );
extern void manage_findfilter();
extern void manage_findcontext();
Widget find_n_close_axis_finder = NULL;
Widget close_axis_finder = NULL;
void got_cloned_axis( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
void got_cloned_axis2( Widget, XtPointer, XmSelectionBoxCallbackStruct * );
char *decompose_filter_left( const char* filter_string );
char *decompose_filter_right( const char* filter_string );
void vary_expression ( const Expr *expr_to_vary );
void expr_expression ( const Expr *expr_to_vary );
void AlertStatus ( const char* string ); //86643 5/12/2004 VG

////     #                            ######
////    # #    #    #     #     ####  #     #   ####    ####
////   #   #    #  #      #    #      #     #  #    #  #    #
////  #     #    ##       #     ####  ######   #       #    #
////  #######    ##       #         # #     #  #  ###  #    #
////  #     #   #  #      #    #    # #     #  #    #  #    #
////  #     #  #    #     #     ####  ######    ####    ####


void AxisBgo::resetSafe()
{
   identity[BGO_SAFE] = False;       // make bgo undisplayable
   identity[BGO_SELECT_DISABLE] = 0; // not disabled
   identity[BGO_SELECT] = 0;  // unselected
   identity[AXIS_BGO_MODE] = 0;  
   identity[AXIS_BGO_SPECIAL] = 0;  
   identity[AXIS_BGO_TRIANGLE] = 0;  
   identity[AXIS_BGO_OBJ_INDEX] = NON_INDEX;
   setColors ( 4, 0 );
   labelString ( NULL );
}

void AxisBgo::display ( int x_entry, int y_entry )
{
    if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]) + 1; 
    Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale

    XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted ); 

    if ( identity[BGO_SELECT_DISABLE] > 0 )   // Its a read only cell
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

    //if ( identity[BGO_SELECT] > 0 )   // its a selected cell
    //   XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG]) );  //invert fg/bg 
    // else 
    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG]) );  // normal text color

    Gcmo->change_font_in_gc ( identity[BGO_FONT], 4 );   // change font in GC3

    if ( buffer[0] != '\0' )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                      x_entry+4, y_entry + Rect[0].height-Gcmo->get_font_descent( identity[BGO_FONT] ) -3 , 
                      buffer, strlen(buffer) ); 
    }
    else if ( BGOName != NULL )
    {
        XDrawString ( Gcmo->get_display(), Cso->swid,  (GC)Gcmo->get_GC(4), // X params
                      x_entry + 6, y_entry + Rect[0].height - 6, 
                      BGOName, strlen(BGOName) );  // text
    }

    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(8) ); //special color
    if ( identity[AXIS_BGO_TRIANGLE] > 0  )  // corner triangle visual indcator...
    {
        XPoint arrow[4];
        arrow[0].x = Rect[0].x+1;   arrow[0].y = Rect[0].y+1; // the point
        arrow[1].x = Rect[0].x+11;  arrow[1].y = Rect[0].y+1;
        arrow[2].x = Rect[0].x+1;   arrow[2].y = Rect[0].y+10;
        arrow[3].x = arrow[0].x;    arrow[3].y = arrow[0].y;
        XFillPolygon ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), (XPoint*)arrow, 3, Convex, CoordModeOrigin ); 
    }

    if ( identity[AXIS_BGO_SPECIAL] > 0 )  // "special_display" from exprTool
    {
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
}


////  ######  ####### #     #         #         ###    #####  #######
////  #     # #     # #  #  #         #          #    #     #    #
////  #     # #     # #  #  #         #          #    #          #
////  ######  #     # #  #  #         #          #     #####     #
////  #   #   #     # #  #  #         #          #          #    #
////  #    #  #     # #  #  #         #          #    #     #    #
////  #     # #######  ## ##  ####### #######   ###    #####     #
// 5-30-95 VG

row_node *row_list::alloc_node ( int row, EVO_Axis *axe, EVO_Variance *evo_variance, int header, int obj_index )
{
    TR_DEBUG3( PLOT_DATA_TOOL,BIT_11,0,"row_list::alloc_node(0x%X, %d, %d)",evo_variance, header, obj_index  );
    row_node *temp = new row_node ( row, axe, evo_variance, header, obj_index );
    return ( temp );
}

void row_list::dealloc_node ( int at_index )
{
    TR_DEBUG1( PLOT_DATA_TOOL,BIT_11,0,"row_list::dealloc_node(%d)",at_index );
    if ( get_index ( at_index ) != NULL )
    {
        row_node* temp = (row_node*)get_index ( at_index );
        delete temp;
        clear_index ( at_index );
    }
}

row_list::row_list() : pointer_base ()
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_11,0,"row_list::row_list()");
    num_selected = 0;
}

row_list::~row_list()
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_11,0,"row_list::~row_list()");
    for ( int i=0; i<void_ptr_length; i++ )
        dealloc_node(i);
}

int row_list::list_len() const     // number of nodes in the list
{
   return ( get_last() + 1 );
}

void row_list::set_row ( int nrow, int row, EVO_Axis *axe, EVO_Variance *var, int header, int obj_index  ) // set row, replace current index contents 
{
    TR_DEBUG5( PLOT_DATA_TOOL,BIT_11,0," row_list::set_row (%d, %d, 0x%X, %d, %d)",nrow,row,var,header,obj_index );
    dealloc_node ( row );
    set_index ( row, (void*)alloc_node(nrow,axe,var,header,obj_index) );
}

void row_list::clear_list()       // removes contents ( row_nodes ) in the list
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_11,0,"row_list::clear_list()");
    for ( int i=0; i<void_ptr_length; i++ )
        dealloc_node(i);
    calculate_internals();
}


EVO_Variance *row_list::get_row_variance( int row )
{
    TR_DEBUG1( PLOT_DATA_TOOL,BIT_11,0,"row_list::get_row_variance( %d ) ", row);
    row_node *no1 = (row_node *)get_index (row); 
    if ( no1 )
        return ( no1->get_var() );
    return NULL;
}

EVO_Axis *row_list::get_row_axis( int row )
{
    TR_DEBUG1( PLOT_DATA_TOOL,BIT_11,0,"row_list::get_row_axis( %d ) ", row);
    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
        return ( no1->get_axis() );
    return NULL;
}

int row_list::get_row_axis_index( int row )
{
    TR_DEBUG1( PLOT_DATA_TOOL,BIT_11,0,"row_list::get_row_axis( %d ) ", row);
    row_node *no1 = (row_node *)get_index (row);
    if ( no1 ) {
	return ( no1->get_axis_index() );
    }
    else {
	return ( -1 );
    }
}


int row_list::get_row_object_index ( int row )
{
    TR_DEBUG1( PLOT_DATA_TOOL,BIT_11,0,"row_list::get_row_object_index(%d)", row);
    row_node *no1 = (row_node *)get_index (row); 
    if ( no1 )
        return ( no1->get_object_index() );
    return NON_INDEX;
}


int row_list::get_row_status ( int row  )
{
  TR_DEBUG1( PLOT_DATA_TOOL,BIT_11,0," row_list::get_row_status(%d )", row );
  row_node *no1 = (row_node *)get_index (row); 
  if ( no1 )
    return( no1->get_header_type() ); 
  else return NON_INDEX;
}

int row_list::get_cell_status ( int  row, int col )
{
    TR_DEBUG2( PLOT_DATA_TOOL,BIT_11,0," row_list::get_cell_status(%d,%d)", row, col);
    row_node *no1 = (row_node *)get_index (row); 
    if ( no1 )
    {
        if ( no1->get_header_type() > NON_HEADER ) return -2; // is a data row...
        else if ( no1->get_header_type() == NON_INDEX ) return CELL_MENU; // its a blank.
        else if ( no1->get_header_type() == NON_HEADER ) // is a data row...
        {
            EVO_Variance *local_var = no1->get_var();
            if ( local_var )
            {
                SharedMemory::lock shmLock;  // get semaphore
                if ( local_var->GetType() == EVO_Variance::PARAMETER ) // parameter variance mapping 
                {
                    if ( col == PARAM_AXIS_COL ) return (AXIS_MENU);
                    else if ( col == PARAM_PIN_COL ) return (PINGROUP_MENU);
                    else if ( col == PARAM_POST_COL ) return (POST_MENU);
                    else if ( col == PARAM_STEPS_COL ) return (STEPS_MENU);
                    else if ( col == PARAM_START_COL ) return (START_MENU);
                    else if ( col == PARAM_STOP_COL ) return (STOP_MENU);
                    else if ( col == PARAM_INCR_COL ) return (INCR_MENU);
                    else return ( PARAM_MENU );
                }
                if ( local_var->GetType() == EVO_Variance::SPEC )
                {
                    if ( col ==  SPEC_AXIS_COL ) return (AXIS_MENU);
                    else if ( col == SPEC_PIN_COL ) return (PINGROUP_MENU);
                    else if ( col == SPEC_POST_COL ) return (POST_MENU);
                    else if ( col == SPEC_START_CONTEXT_COL ) return ( CONTEXT_MENU );
                    else if ( col == SPEC_STOP_CONTEXT_COL ) return ( CONTEXT_MENU );
                    else if ( col == SPEC_REF_PARAM_COL ) return ( PARAM_MENU );
                    else if ( col == SPEC_REF_START_COL ) return ( START_MENU );
                    else if ( col == SPEC_REF_STOP_COL ) return ( STOP_MENU );
                    else if ( col == SPEC_STEPS_COL ) return (STEPS_MENU);
                    else return ( AXIS_MENU );
                }
                if ( local_var->GetType() == EVO_Variance::EXPRESSION )
                {
                    if ( col ==  EXPR_AXIS_COL ) return (AXIS_MENU);
                    else if ( col == EXPR_PIN_COL  ) return (PINGROUP_MENU);
                    else if ( col == EXPR_POST_COL  ) return (POST_MENU);
                    else if ( col == EXPR_START_COL  ) return (START_MENU);
                    else if ( col == EXPR_STOP_COL  ) return (STOP_MENU);
		    else if ( col == EXPR_STEPS_COL  ) return (STEPS_MENU);
                    else if ( col == EXPR_INCR_COL  ) return (INCR_MENU );
                    else if ( col == EXPR_ALGORITHM_COL ) return ( ALGORITHM_MENU );
                    else return ( SENDTO_MENU );
                }
                if ( local_var->GetType() == EVO_Variance::RELATIVE )
                {
                    if ( col == REL_AXIS_COL ) return ( AXIS_MENU );
                    else if ( col == REL_PIN_COL ) return ( PINGROUP_MENU );
                    else if ( col == REL_POST_COL ) return ( POST_MENU );
                    else if ( col == REL_START_COL ) return ( START_MENU );
                    else if ( col == REL_STOP_COL ) return ( STOP_MENU );
                    else if ( col == REL_STEPS_COL ) return ( STEPS_MENU );
                    else if ( col == REL_PARAM_COL ) return ( PARAM_MENU );
                    else if ( col == REL_DIR_COL ) return ( DIRECTION_MENU  );
                    else return ( FILTER_MENU );
                }
            }
	    return AXIS_MENU;
        }
        else return NON_INDEX;
    }
    if ( row >= 0 ) return ( AXIS_MENU );
    return -2;
    //   return AXIS_MENU;
}

void row_list::set_row_string( int row, int col, const char *string ) // set string for column
{
    TR_DEBUG3( PLOT_DATA_TOOL,BIT_11,0,"row_list::set_row_string(%d,%d, %s)", row,col, EV_NS(string));
    SharedMemory::lock shmLock;     // get semaphore
    EVO_Variance *local_var = NULL;
    row_node *no1 = (row_node *)get_index (row); 
    if ( no1 )
    {
        local_var = no1->get_var();
        if ( local_var != NULL ) // were looking at a live varaience
        {
            SharedMemory::lock shmLock;  // get semaphore
            if ( local_var->GetType() == EVO_Variance::PARAMETER ) // parameter variance mapping 
            {
                EVO_ParameterVariance *pv = local_var->CastToParameterVariance();
                if ( col == PARAM_PIN_COL ) local_var->SetPinFilter( string );
                else if ( col == PARAM_AXIS_COL ) {
		   EVO_Axis *tmp_axis = no1->get_axis();
		   if ( /*tmp_axis->GetName()*/ string != NULL) {
		      if (strcmp(EV_NS(tmp_axis->GetName()), string) != 0) {
		         tmp_axis->Rename( string );
		      }
		   }
		}
		else if ( col == PARAM_POST_COL )
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1 )
		      tmp_axis1->SetPostProcessExpr(string );
		  }
		else if ( col == PARAM_STEPS_COL ) local_var->GetParent()->ChangeNumberOfSteps(string );
                else if ( col == PARAM_START_COL ) local_var->ChangeStart( string );
                else if ( col == PARAM_STOP_COL ) local_var->ChangeStop(string);
                else if ( col == PARAM_INCR_COL ) local_var->ChangeIncrement(string);
                else if ( col >= PARAM_PARAM_COL ) // return param names... once mike lets us get them...
                {
//                    EVO_Parameter *pa = pv->GetParameter ( col - PARAM_PARAM_COL);
//                    if (( pa ) && ( string == NULL )) // perform delete operation
//                    {
//                        pv->DelParameter( pa );
//                    } 
//                    else
//                    { 
             // LTXtr07035 unable to change parameter... 8-16-96 VG
                          pv->AddVariableNamed(string, col - PARAM_PARAM_COL );
//                    
//                        pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM ); // find or create the param ...
//                        if ( pa )
//                        {
//                           if ( ! pv->AddParameter( pa ) )
//                           {
//                               set_message_text ( "Parameter insert failed." );
//                           }
//                        }
//                    }
                }
            }
            if ( local_var->GetType() == EVO_Variance::SPEC )
            {
                EVO_SpecVariance *sv = local_var->CastToSpecVariance();
                if ( col == SPEC_PIN_COL ) local_var->SetPinFilter( string );
                else if ( col == SPEC_AXIS_COL ) {
		   EVO_Axis *tmp_axis = no1->get_axis();
		   if (/*tmp_axis->GetName()*/string != NULL) {
		      if (strcmp(EV_NS(tmp_axis->GetName()), string) != 0) {
		         tmp_axis->Rename( string );
		      }
		   }
		}
		else if ( col == SPEC_POST_COL )
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1 )
		      tmp_axis1->SetPostProcessExpr(string );
		  }
		else if ( col == SPEC_STEPS_COL ) local_var->GetParent()->ChangeNumberOfSteps(string );
                else if ( col == SPEC_REF_START_COL )  local_var->ChangeStart( string );//sv->SetReferenceStart( string );
                    else if ( col == SPEC_REF_STOP_COL ) local_var->ChangeStop( string ); //sv->SetReferenceStop( string );
                else if ( col == SPEC_START_CONTEXT_COL )
                {
                   if ( string == NULL ) sv->SetStartContext( NULL );
                   else
                   {
                       EVO_ExprContext *xcon = ( EVO_ExprContext *)TR_FindSymbol ( string, EV_EXPR_CONTEXT );
                       if ( xcon == NULL ) // try to create it ...
                       {
                           if ( TR_FindSymbol ( string ) == NULL ) // if there is no name clash
                           xcon = new(BASE_SHMINFO) EVO_ExprContext ( string );
                       }
                       if ( xcon )
                          sv->SetStartContext( xcon );
                    }
                }
                else if ( col == SPEC_STOP_CONTEXT_COL )
                {
                   if ( string == NULL ) sv->SetStopContext( NULL );
                   else
                   {
                       EVO_ExprContext *ncon = ( EVO_ExprContext *)TR_FindSymbol ( string, EV_EXPR_CONTEXT );
                       if ( ncon == NULL ) // try to create it ...
                       {
                           if ( TR_FindSymbol ( string ) == NULL ) // if there is no name clash
                           ncon = new(BASE_SHMINFO) EVO_ExprContext ( string );
                       }
                       if ( ncon )
                         sv->SetStopContext( ncon );
                   }
                }
                else if ( col == SPEC_REF_PARAM_COL )
                {
		  if ( string )
		    {
		      EVO_Parameter *pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM );
		      if ( pa ) sv->SetReferenceParameter ( pa );
		    }
                }
            }
            if ( local_var->GetType() == EVO_Variance::EXPRESSION )
            {
                EVO_ExprVariance *ev = local_var->CastToExprVariance();
                if ( col == EXPR_PIN_COL ) local_var->SetPinFilter( string );
                else if ( col == EXPR_AXIS_COL ) {
		   EVO_Axis *tmp_axis = no1->get_axis();
		   if ( /*tmp_axis->GetName()*/ string != NULL) {
		     if (strcmp(EV_NS(tmp_axis->GetName()), string) != 0) {
		       tmp_axis->Rename( string );
		     }
		   }
		}
		else if ( col == EXPR_POST_COL )
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1 )
		      tmp_axis1->SetPostProcessExpr(string );
		  }
		else if ( col == EXPR_STEPS_COL ) local_var->GetParent()->ChangeNumberOfSteps(string );
                else if ( col == EXPR_START_COL ) local_var->ChangeStart( string );
                else if ( col == EXPR_STOP_COL ) local_var->ChangeStop(string);
                else if ( col == EXPR_INCR_COL )  local_var->ChangeIncrement(string);
                else if ( col == EXPR_ALGORITHM_COL ) ev->ChangeAlgorithm(string); // 10-11-95 VG local_var->ChangeAlgorithm(string);
                else if ( col >= EXPR_SENDTO_COL )
                {
                    if ( string == NULL ) // 10-9-95 VG
                    {
                       local_var->DelVariable ( col - EXPR_SENDTO_COL );
                    }
                    else
                        if ( !local_var->AddVariableNamed( string, col - EXPR_SENDTO_COL )  )
                        {
                            AlertStatus ( "SendTo insert failed." );
                        }
                    // ev->ChangeSendTo ( col - EXPR_SENDTO_COL, string );
                }
            }
            else if ( local_var->GetType() == EVO_Variance::RELATIVE )
            {
                EVO_RelativeVariance *rv = local_var->CastToRelativeVariance();
                if ( col == REL_PIN_COL ) local_var->SetPinFilter( string );
                else if ( col == REL_AXIS_COL ) {
		   EVO_Axis *tmp_axis = no1->get_axis();
		   if (/*tmp_axis->GetName()*/string != NULL) {
		      if (strcmp(EV_NS(tmp_axis->GetName()), string) != 0) {
		         tmp_axis->Rename( string );
		      }
		   }
		}
		else if ( col == REL_POST_COL )
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1 )
		      tmp_axis1->SetPostProcessExpr(string );
		  }
		else if ( col == REL_STEPS_COL ) local_var->GetParent()->ChangeNumberOfSteps(string );
                else if ( col == REL_START_COL ) local_var->ChangeStart( string );
                else if ( col == REL_STOP_COL ) local_var->ChangeStop( string );
                else if ( col == REL_PARAM_COL )
                {
		  if ( string )
		    {
		      EVO_Parameter *pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM );
		      if ( pa ) rv->SetParameter( pa );
		    }
                }
                else if ( col == REL_DIR_COL )
                {
                    if (string) // a hackin we will go, a hackin we will go...
                    {
                        if ( string[0] == 'D' ||  string[0] == 'd' ) rv->SetDirection ( EVO_PatSetup::Drive );
                        if ( string[0] == 'C' ||  string[0] == 'c' ) rv->SetDirection ( EVO_PatSetup::Compare );
                        if ( string[0] == 'B' ||  string[0] == 'B' ) rv->SetDirection ( EVO_PatSetup::BiDirect );
                    }
                }
                else if ( col >= REL_FILTER_COL ) // decompose the string and shove it in.
                {
                    if ( string == NULL ) // 10-11-95 VG
                    {
                       rv->DeleteFilter (  col - REL_FILTER_COL );
                    }
                    else
                    {
                        const char *PGName = decompose_filter_right( string );
                        const char *WFTName = decompose_filter_left( string );
                        EVP_PatternGroup *PG = (EVP_PatternGroup *)TR_FindSymbol(PGName, EV_PATTERN_GROUP);
                        EV_Cpgid cpgid;
                        if (PG == NULL)
                        {
                            cpgid.Allocate(PGName, BASE_SHMINFO);
                        }
                        else
                            cpgid = EV_Cpgid::Find(*PG);
                        if ( cpgid.Valid() )
			  {
			    EV_WFTNameId NId ( WFTName, cpgid );
			    rv->InsertFilter ( col - REL_FILTER_COL,
					       EV_WFTNameId(WFTName, cpgid));
			  }
                    }
                }
            }
        }
    }
}

const char *row_list::get_row_string( int row, int col, int display_mode, int FOR_DEBUG( site ) ) // return string for column
{
    TR_DEBUG4( PLOT_DATA_TOOL,BIT_11,0,"*row_list::get_row_string(%d,%d,%d,%d)", row, col,display_mode, site );
    static char tmp_string[2048];
    memset( tmp_string, 0, sizeof( tmp_string ));
    EVO_Variance *local_var = NULL;

    row_node *no1 = (row_node *)get_index (row); 
    if ( no1 )
    {
        local_var = no1->get_var();
        if ( local_var != NULL ) // were looking at a live varaience
        {
            SharedMemory::lock shmLock;  // get semaphore
            if ( local_var->GetType() == EVO_Variance::PARAMETER ) // parameter variance mapping 
            {
                EVO_ParameterVariance *pv = local_var->CastToParameterVariance();
                if ( col == AXIS_NUM_COL  ) {
		   sprintf( tmp_string, "%d", no1->get_axis_index() );
		   return ( tmp_string );
		}
                else if ( col == PARAM_AXIS_COL ) {
		   EVO_Axis *tmp_axis = no1->get_axis();
		   return ( tmp_axis->GetName() );
		}
                else if ( col == PARAM_STEPS_COL ) return ( local_var->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                else if ( col == PARAM_PIN_COL ) return ( local_var->GetPinFilter() );
                else if ( col == PARAM_START_COL ) return ( local_var->GetStart((ev_ExprDisplayMode)display_mode) );
                else if ( col == PARAM_STOP_COL ) return ( local_var->GetStop((ev_ExprDisplayMode)display_mode) );
                else if ( col == PARAM_INCR_COL ) return ( local_var->GetIncrement((ev_ExprDisplayMode)display_mode) );
                else if ( col == PARAM_POST_COL ) 
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1)
		      return (  tmp_axis1->GetPostProcessExpr((ev_ExprDisplayMode)display_mode) );
		    else return NULL;
		  }
                else if ( col >= PARAM_PARAM_COL ) // return param names... once mike lets us get them...
                {
                    EVO_Parameter *pa = pv->GetParameter ( col - PARAM_PARAM_COL );
                    if ( pa ) return ( pa->GetName() );
                }
            }
            if ( local_var->GetType() == EVO_Variance::SPEC )
            {
                EVO_SpecVariance *sv = local_var->CastToSpecVariance();
                if ( col == AXIS_NUM_COL  ) {
		   sprintf( tmp_string, "%d", no1->get_axis_index() );
		   return ( tmp_string );
		}
                else if ( col == SPEC_AXIS_COL ) {
		   EVO_Axis *tmp_axis = no1->get_axis();
		   return ( tmp_axis->GetName() );
		}
                else if ( col == SPEC_STEPS_COL ) return ( local_var->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                else if ( col == SPEC_PIN_COL ) return ( local_var->GetPinFilter() );
                else if ( col == SPEC_REF_START_COL ) return ( local_var->GetStart((ev_ExprDisplayMode)display_mode) );
                else if ( col == SPEC_REF_STOP_COL ) return ( local_var->GetStop((ev_ExprDisplayMode)display_mode) );
                else if ( col == SPEC_REF_PARAM_COL )
                {
                    const EVO_Parameter *xparam = sv->GetReferenceParameter ();
                    if ( xparam )
                        return ( xparam->GetName() );
                }
                else if ( col == SPEC_START_CONTEXT_COL  )
                {
                    EVO_ExprContext *xscon = sv->GetStartContext();
                    if ( xscon )
                        return ( xscon->GetName() );
                }
                else if ( col == SPEC_STOP_CONTEXT_COL )
                {
                    EVO_ExprContext *xecon = sv->GetStopContext();
                    if ( xecon )
                        return ( xecon->GetName() );
                }
                else if ( col == SPEC_POST_COL ) 
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1)
		      return (  tmp_axis1->GetPostProcessExpr((ev_ExprDisplayMode)display_mode) );
		    else return NULL;
		  }
            }
            if ( local_var->GetType() == EVO_Variance::EXPRESSION )
            {
                EVO_ExprVariance *ev = local_var->CastToExprVariance();
                if ( col == AXIS_NUM_COL  ) {
		   sprintf( tmp_string, "%d", no1->get_axis_index() );
		   return ( tmp_string );
		}
                else if ( col == EXPR_AXIS_COL ) {
		   EVO_Axis *tmp_axis = no1->get_axis();
		   return ( tmp_axis->GetName() );
		}
                else if ( col == EXPR_STEPS_COL ) return ( local_var->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_PIN_COL ) return ( local_var->GetPinFilter() );
                else if ( col == EXPR_START_COL ) return ( local_var->GetStart((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_STOP_COL ) return ( local_var->GetStop((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_INCR_COL ) return ( local_var->GetIncrement((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_ALGORITHM_COL ) return ( ev->GetAlgorithm((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_POST_COL ) 
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1)
		      return ( tmp_axis1->GetPostProcessExpr((ev_ExprDisplayMode)display_mode) );
		    else return NULL;
		  }
                else if ( col >= EXPR_SENDTO_COL )
                {
                    return ( local_var->GetVariableName( col - EXPR_SENDTO_COL ) );
                }
            }
            if ( local_var->GetType() == EVO_Variance::RELATIVE )
            {
                EVO_RelativeVariance *rv = local_var->CastToRelativeVariance();
                if ( col == AXIS_NUM_COL  ) {
                   sprintf( tmp_string, "%d", no1->get_axis_index() );
                   return ( tmp_string );
                }
                else if ( col == REL_AXIS_COL ) {
                   EVO_Axis *tmp_axis = no1->get_axis();
                   return ( tmp_axis->GetName() );
                }
                else if ( col == REL_STEPS_COL ) return ( local_var->GetNumberOfSteps((ev_ExprDisplayMode)display_mode) );
                else if ( col == REL_PIN_COL ) return ( local_var->GetPinFilter() );
                else if ( col == REL_START_COL ) return ( local_var->GetStart((ev_ExprDisplayMode)display_mode) );
                else if ( col == REL_STOP_COL ) return ( local_var->GetStop((ev_ExprDisplayMode)display_mode) );
                else if ( col == REL_POST_COL ) 
		  {
		    EVO_Axis *tmp_axis1 = no1->get_axis();
		    if ( tmp_axis1)
		      return (  tmp_axis1->GetPostProcessExpr((ev_ExprDisplayMode)display_mode) );
		    else return NULL;
		  }
                else if ( col == REL_PARAM_COL )
                {
                    EVO_Parameter *pa = rv->GetParameter ();
                    if ( pa ) return ( pa->GetName() );
                }
                else if ( col == REL_DIR_COL )
                {
                   return ( EnumToName ( rv->GetDirection() ) );
                }
                else if ( col >= REL_FILTER_COL )
                {
                    const EV_WFTNameId phil = rv-> GetFilter( col - REL_FILTER_COL );
		    if ( phil.GetCpgid().Valid() ) {
		       if (phil.GetName() != NULL) {
                          sprintf( tmp_string, "%s-%s", EV_NS(phil.GetName()), EV_NS(phil.GetCpgid().GetName() ));
                          return ( tmp_string );
		       }
		    }
		    else {
		       if (phil.GetName() != NULL) {
                          sprintf( tmp_string, "%s-", EV_NS(phil.GetName() ));
                          return ( tmp_string );
		       }
		    }
                }
            }
        }
	else if ( no1->get_header_type() == NON_HEADER ) {
           if ( col == AXIS_NUM_COL  ) {
              sprintf( tmp_string, "%d", no1->get_axis_index() );
              return ( tmp_string );
           }
	   else if ( col == ANON_AXIS_COL ) {
	      SharedMemory::lock shmLock;
	      EVO_Axis *tmp_axis = no1->get_axis();
	      return ( tmp_axis->GetName() );
	   }
	}
        else if ( no1->get_header_type() > NON_HEADER ) // its a header.
        {
            if ( no1->get_header_type() == PARAM_HEADER ) // param header
            {
                if ( col == AXIS_NUM_COL  ) return ( "#" );
                else if ( col == PARAM_AXIS_COL  ) return ( "Axis Parameter" );
                else if ( col == PARAM_POST_COL  ) return ( "Post Process" );
                else if ( col == PARAM_PIN_COL ) return ( "Pins" );
                else if ( col == PARAM_START_COL ) return ( "Start" );
                else if ( col == PARAM_STOP_COL ) return ( "Stop" );
                else if ( col == PARAM_STEPS_COL ) return ( "Steps" );
                else if ( col == PARAM_INCR_COL ) return ( "Incr" );
                else return ( "Parameter" );
            }
            else if ( no1->get_header_type () == SPEC_HEADER ) // spec header
            {
                if ( col == AXIS_NUM_COL  ) return ( "#" );
                else if ( col == SPEC_AXIS_COL  ) return ( "Axis Spec" );
                else if ( col == SPEC_POST_COL ) return ( "Post Process" );
                else if ( col == SPEC_PIN_COL ) return ( "Pins" );
                else if ( col == SPEC_REF_START_COL ) return ( "Start" );
                else if ( col == SPEC_REF_STOP_COL ) return ( "Stop" );
                else if ( col == SPEC_STEPS_COL ) return ( "Steps" );
                else if ( col == SPEC_REF_PARAM_COL ) return ( "Reference Parameter" );
                else if ( col == SPEC_START_CONTEXT_COL ) return ( "Start Context" );
                else if ( col == SPEC_STOP_CONTEXT_COL ) return ( "Stop Context" );
            }
            else if ( no1->get_header_type () == EXPR_HEADER ) // expr header
            {
                if ( col == AXIS_NUM_COL  ) return ( "#" );
                else if ( col == EXPR_AXIS_COL  ) return ( "Axis Expr" );
                else if ( col == EXPR_POST_COL  ) return ( "Post Process" );
                else if ( col == EXPR_PIN_COL  ) return ( "Pins" );
                else if ( col == EXPR_START_COL ) return ( "Start" );
                else if ( col == EXPR_STOP_COL ) return ( "Stop" );
                else if ( col == EXPR_STEPS_COL ) return ( "Steps" );
                else if ( col == EXPR_INCR_COL ) return ( "Increment" );
                else if ( col == EXPR_ALGORITHM_COL ) return ( "Algorithm" );
                else return ( "SendTo" );
            }
            else if ( no1->get_header_type() == RELATIVE_HEADER ) // rel header 10-2-95 VG
            {
                if ( col == AXIS_NUM_COL  ) return ( "#" );
                else if ( col == REL_AXIS_COL ) return ( "Axis Relative" );
                else if ( col == REL_POST_COL ) return ( "Post Process" );
                else if ( col == REL_PIN_COL ) return ( "Pins" );
                else if ( col == REL_START_COL ) return ( "Start" );
                else if ( col == REL_STOP_COL ) return ( "Stop" );
                else if ( col == REL_STEPS_COL ) return ( "Steps" );
                else if ( col == REL_PARAM_COL ) return ( "Parameter" );
                else if ( col == REL_DIR_COL ) return ( "Direction" );
                else return ( "Waveform Filter" );
            }
            else if ( no1->get_header_type () == ANON_HEADER ) // expr header
            {
                if ( col == AXIS_NUM_COL  ) return ( "#" );
                else if ( col == ANON_AXIS_COL ) return ( "Axis Anonymous" );
                else return ( "" );
            }
        }
    }
    return NULL;
}

Expr *row_list::get_expr ( int row, int col, int reason )
{
    EVO_Variance *local_var = NULL;
    row_node *no1 = (row_node *)get_index (row);
    EVO_Axis *axis_ptr = NULL;
    if ( no1 )
    {
        local_var = no1->get_var();
        if ( local_var != NULL ) // were looking at a live varaience
        {
            SharedMemory::lock shmLock;  // get semaphore
            if ( local_var->GetType() == EVO_Variance::PARAMETER ) // parameter variance mapping
            {
                EVO_ParameterVariance *pv = local_var->CastToParameterVariance() ;
                if ( col == PARAM_AXIS_COL  ) {
                   if (reason == EXAMINE_REASON )
                   {
                      axis_ptr = get_row_axis(row);
                      if ( axis_ptr != NULL ) {
                        if ( axis_comm->examine_object ( axis_ptr ) ) {
                            set_watch_cursor();
			}
		      }
                   }
                   return ( NULL );
		}
                else if ( col == PARAM_PIN_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
		   return ( (Expr*)local_var->GetPinFilterExpr());
		}
                else if ( col == PARAM_START_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStartExpr() );
		   return ( (Expr*)local_var->GetStartExpr() );
		}
                else if ( col == PARAM_STOP_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr() );
		   return ( (Expr*)local_var->GetStopExpr() );
		}
                else if ( col == PARAM_STEPS_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetNumberOfStepsExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetNumberOfStepsExpr() );
		   return ( (Expr*)local_var->GetNumberOfStepsExpr() );
		}
                else if ( col == PARAM_POST_COL )
		  {
		    axis_ptr = get_row_axis(row);
		    if ( axis_ptr != NULL ) 
		      {
			if (reason == EXPR_REASON ) expr_expression ( axis_ptr->GetPostProcessExpr() );
			return ( (Expr*)axis_ptr->GetPostProcessExpr()  );
		      }
		    else return NULL;
		  }
                else if ( col == PARAM_INCR_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetIncrementExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetIncrementExpr() );
		   return ( (Expr*)local_var->GetIncrementExpr() );
		}
                else if ( col >= PARAM_PARAM_COL )
                {
                    EVO_Parameter *pa = pv->GetParameter ( col - PARAM_PARAM_COL );
                    if ( pa )
                        return ( (Expr*) pa->GetMaskedExpr() ); // 10-9-95 VG
                }
            }
            if ( local_var->GetType() == EVO_Variance::SPEC )
            {
                EVO_SpecVariance *sv = local_var->CastToSpecVariance();
                if ( col == SPEC_AXIS_COL )
		{
                   if (reason == EXAMINE_REASON )
                   {
                      axis_ptr = get_row_axis(row);
                      if ( axis_ptr != NULL ) {
                        if ( axis_comm->examine_object ( axis_ptr ) ) {
                            set_watch_cursor();
			}
		      }
                   }
                   return ( NULL );
		}
                else if ( col == SPEC_PIN_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
		   return ( (Expr*)local_var->GetPinFilterExpr());
		}
                else if ( col == SPEC_REF_START_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStartExpr() );
		   return ( ( Expr*)local_var->GetStartExpr() );
		}
                else if ( col == SPEC_REF_STOP_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr() );
		   return ( ( Expr*)local_var->GetStopExpr() );
		}
                else if ( col == SPEC_STEPS_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetNumberOfStepsExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetNumberOfStepsExpr() );
		   return ( (Expr*)local_var->GetNumberOfStepsExpr() );
		}
                else if ( col == SPEC_REF_PARAM_COL )
                {
                    return ( NULL );
                }
                else if ( col == SPEC_POST_COL )
		  {
		    axis_ptr = get_row_axis(row);
		    if ( axis_ptr != NULL ) 
		      {
			if (reason == EXPR_REASON ) expr_expression ( axis_ptr->GetPostProcessExpr() );
			return ( (Expr*)axis_ptr->GetPostProcessExpr()  );
		      }
		    else return NULL;
		  }
                else if ( col == SPEC_START_CONTEXT_COL  )
                {
                   if (reason == EXAMINE_REASON )
                   {
                      EVO_ExprContext *xcon = sv->GetStartContext();
                      if ( xcon && econ_comm )
                        if ( econ_comm->examine_object ( xcon ) )
                            set_watch_cursor();
                   }
                   return ( NULL );
                }
                else if ( col == SPEC_STOP_CONTEXT_COL )
                {
                   if (reason == EXAMINE_REASON )
                   {
                      EVO_ExprContext *xcon = sv->GetStopContext();
                      if ( xcon && econ_comm )
                        if ( econ_comm->examine_object ( xcon ) )
                            set_watch_cursor();
                   }
                     return ( NULL );
                }
            }
            if ( local_var->GetType() == EVO_Variance::EXPRESSION )
            {
                EVO_ExprVariance *ev = local_var->CastToExprVariance();
                if ( col == EXPR_AXIS_COL )
		{
                   if (reason == EXAMINE_REASON )
                   {
                      axis_ptr = get_row_axis(row);
                      if ( axis_ptr != NULL ) {
                        if ( axis_comm->examine_object ( axis_ptr ) ) {
                            set_watch_cursor();
			}
		      }
                   }
                   return ( NULL );
		}
                else if ( col == EXPR_PIN_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
		   return ( (Expr*)local_var->GetPinFilterExpr());
		}
                else if ( col == EXPR_START_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStartExpr() );
		   return ( (Expr*)local_var->GetStartExpr() );
		}
                else if ( col == EXPR_STOP_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr() );
		   return ( (Expr*)local_var->GetStopExpr() );
		}
                else if ( col == EXPR_STEPS_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetNumberOfStepsExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetNumberOfStepsExpr() );
		   return ( (Expr*)local_var->GetNumberOfStepsExpr() );
		}
                else if ( col == EXPR_INCR_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetIncrementExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetIncrementExpr() );
		   return ( (Expr*)local_var->GetIncrementExpr() );
		}
                else if ( col == EXPR_ALGORITHM_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( ev->GetAlgorithmExpr()   );
                   if (reason == EXPR_REASON ) expr_expression (  ev->GetAlgorithmExpr()  );
                   return ( (Expr*)ev->GetAlgorithmExpr() ); // 10-11-95 VG
                }
                else if ( col == EXPR_POST_COL )
		  {
		    axis_ptr = get_row_axis(row);
		    if ( axis_ptr != NULL ) 
		      {
			if (reason == EXPR_REASON ) expr_expression ( axis_ptr->GetPostProcessExpr() );
			return ( (Expr*)axis_ptr->GetPostProcessExpr()  );
		      }
		    else return NULL;
		  }
                else if ( col >= EXPR_SENDTO_COL )
                {
                    return (NULL );
                }
            }
            if ( local_var->GetType() == EVO_Variance::RELATIVE )
            {
                EVO_RelativeVariance *rv = local_var->CastToRelativeVariance();
                if ( col == REL_AXIS_COL )
		{
                   if (reason == EXAMINE_REASON )
                   {
                      axis_ptr = get_row_axis(row);
                      if ( axis_ptr != NULL ) {
                        if ( axis_comm->examine_object ( axis_ptr ) ) {
                            set_watch_cursor();
			}
		      }
                   }
                   return ( NULL );
		}
                else if ( col == REL_PIN_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
		   return ( (Expr*)local_var->GetPinFilterExpr() );
		}
                else if ( col == REL_START_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStartExpr() );
		   return ( (Expr*)local_var->GetStartExpr() );
		}
                else if ( col == REL_STOP_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr() );
		   return ( (Expr*)local_var->GetStopExpr() );
		}
                else if ( col == REL_STEPS_COL )
		{
		   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetNumberOfStepsExpr() );
		   if (reason == EXPR_REASON ) expr_expression ( local_var->GetNumberOfStepsExpr() );
		   return ( (Expr*)local_var->GetNumberOfStepsExpr() );
		}
		else if ( col == REL_POST_COL )
		  {
		    axis_ptr = get_row_axis(row);
		    if ( axis_ptr != NULL ) 
		      {
			if (reason == EXPR_REASON ) expr_expression ( axis_ptr->GetPostProcessExpr() );
			return ( (Expr*)axis_ptr->GetPostProcessExpr()  );
		      }
		    else return NULL;
		  }
		else if ( col == REL_PARAM_COL )
                {
                    return (NULL );
                }
                else if ( col == REL_DIR_COL )
                {
                    return (NULL );
                }
                else if ( col >= REL_FILTER_COL )
                {
                    return (NULL );
                }
            }
        }
	else {
	  SharedMemory::lock shmLock;
	   if ( col == ANON_AXIS_COL  ) {
                   if (reason == EXAMINE_REASON )
                   {
                      axis_ptr = get_row_axis(row);
                      if ( axis_ptr != NULL ) {
                        if ( axis_comm->examine_object ( axis_ptr ) ) {
                            set_watch_cursor();
			}
		      }
                   }
                   return ( NULL );
	   }
	}
    }
    return ( NULL );
}


void row_list::DebugDump() const
{
    fprintf ( stderr, "row_list::DebugDump(), void_ptr = 0x%tX\n", reinterpret_cast<uintptr_t>(void_ptr) ); // 32_to_64_porting
    fprintf ( stderr, "void_ptr_length = %d, last_used = %d\n",
              void_ptr_length, get_last() );
    fprintf ( stderr, "number_valid = %d, grow_by = %d\n",
              get_non_null(), grow_by );
    fprintf ( stderr, "list_len() = %d\n", list_len());
    fprintf ( stderr, "pointer array : \n" );
    for ( int i=0; i<void_ptr_length; i++ )
        fprintf ( stderr, "\tvoid_ptr[%3d] = 0x%tX\n",  i, reinterpret_cast<uintptr_t>(void_ptr[i]) ); // 32_to_64_porting
    fprintf ( stderr, "\n" );
}


////     #    #     #   ###    #####          ####### ######     #    #     # #######
////    # #    #   #     #    #     #         #       #     #   # #   ##   ## #
////   #   #    # #      #    #               #       #     #  #   #  # # # # #
////  #     #    #       #     #####          #####   ######  #     # #  #  # #####
////  #######   # #      #          #         #       #   #   ####### #     # #
////  #     #  #   #     #    #     #         #       #    #  #     # #     # #
////  #     # #     #   ###    #####  ####### #       #     # #     # #     # #######


plot_frame::plot_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
   : matrix_frame(),
     transaction_count( 0 ),
     commandLine( cmd ),
     vScroll( vsb ),
     hScroll( hsb ),
     dArea( da ),
     menu_control( NULL ),
     local_axis( NULL ),
     local_plot( NULL ),
     rowlist( NULL ),
     local_site( 0 )
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::plot_frame()");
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
    XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)plot_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc)plot_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)plot_frame::scroll_horiz,(XtPointer)this );
    XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc)plot_frame::scroll_horiz, (XtPointer)this);
    XtAddEventHandler ( da, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
                        | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
                        | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
                        (XtEventHandler)plot_frame::x_events, (XtPointer)this  );
    XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)plot_frame::command_exec, (XtPointer)this  );
    init_menus();
    local_cols = 40;
    app_cols   = 40; 
    local_rows = 40;
    app_rows   = 40;
    rowlist = new row_list();
    setAppSelect( 0, -1 );
    paste_buffer[0] = '\0'; 
}
 
plot_frame::~plot_frame() // destructor, clean up everything
{
   TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::~plot_frame()");
   if( local_coord ) delete local_coord;
   local_coord = NULL;

   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;

   if( menu_control ) delete menu_control;
   menu_control = NULL;

   local_axis = NULL;
   local_plot = NULL;
   if( rowlist ) delete rowlist;
   rowlist = NULL;
}

void plot_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_16, 0,"plot_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void plot_frame::clearWindow()
{
   TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::clearWindow()");
   XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void plot_frame::simpleConnect()
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::simpleConnect()");
    int arow = -1 , acol = -1, count = 0;
    const Expr *cexpr = NULL;

    for ( count=0; count<cache_length; count++ )
    {
        if ( bgo_cache[count] != NULL )
            if ( bgo_cache[count]->getSafe() == True )
            {
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();
                if ( arow == -1 || acol == -1 )
                    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
                if ( get_ui_rowtype ( arow ) > NON_HEADER )
                    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
                auto axis = rowlist->get_row_axis(arow);
                if (axis && !stgcore::PrivacyWrappers::IsDisplayAccessAllowed(axis) && arow > 0 && acol > 0 && acol != EXPR_AXIS_COL)
                {
                    bgo_cache[count]->labelString ("");
                    bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
                }
                else
                {
                    bgo_cache[count]->labelString ( get_text ( arow, acol,getExprDisplay(), get_site_number() ) );
                    if (local_plot)
                    {
                        if ( cexpr = get_cell_expr( arow, acol ) )
                        {
                            SharedMemory::lock shmLock;
                            if ( cexpr->IsAttributeSet() )
                                bgo_cache[count]->setIdentity ( AXIS_BGO_SPECIAL, 1);
                        }
                    }
                }
            }
    }
}

int
plot_frame::DragStart ( int xpos, int ypos, int modifier_key )  // user drag and drop 1-6-94 VG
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


void plot_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
   TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::DropSiteUpdate ()");

//   SharedMemory::lock shmLock;
   const char *instr = NULL;
   bgo_frame *selectedBgo = NULL;

   if ( getDropStatus() == True ) {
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
            setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
            setDropStatus ( False );
            return;
         }
	 if ( (row == udrag_row) && (col == udrag_col) ) {
	    set_motif_text( getCmd(), NULL );
	    UpdateStatus( "Mouse Button 2 = Move or Resize Cell, Mouse Button 2 + Control = Copy Operation" );
	    setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
	    setDropStatus ( False );
	    return;
	 }
         if ( modifier_key & ControlMask ) {  // copy
             TR_DEBUG4( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::DropSiteUpdate Copy from %d,%d to %d,%d", udrag_row,udrag_col,row,col);
             instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
             if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
                else paste_buffer[0] = '\0';
             set_text ( row, col, paste_buffer, 0, get_site_number() );
             UpdateStatus( "Completed Copy drag and drop operation." );
	 }
	 else {  // move
             TR_DEBUG4( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::DropSiteUpdate Move from %d,%d to %d,%d ", udrag_row,udrag_col,row,col);
             instr = get_text( udrag_row, udrag_col, (int)ev_ShowExpr, get_site_number() );
             if ( instr ) sprintf ( paste_buffer, "%s", EV_NS(instr ));  // copy source into paste buffer
             else paste_buffer[0] = '\0';
             set_text ( row, col, paste_buffer, 0, get_site_number() );
             set_text ( udrag_row, udrag_col, NULL, 0, get_site_number() );
             UpdateStatus( "Completed Move drag and drop operation." );
	 }
      }
      set_motif_text( getCmd(), NULL );
      setDragSource ( -1, -1 );  // for drag and drop 1-6-94 VG
      setDropStatus ( False );
      update();
      draw_list();
   }
}

EVO_Axis *plot_frame::get_axis_ptr() { return (local_axis); }  // returns the local spec pointer

UNO_Shmoo *plot_frame::get_plot_ptr() { return (local_plot); }  // returns the local spec pointer

evm_multimenu *plot_frame::get_menu()  { return (menu_control); }  // return menu object
void plot_frame::init_menus() // initialize the multimenu for the different columns
{
    TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::init_menus()");
    menu_control = new evm_multimenu ( dArea, LAST_MENU ); // the big one, 7-17-93 VG
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( AXIS_MENU,  "axisparam", (XtCallbackProc)plot_frame::do_axisparam_menu );
    menu_control->add_menu( PINGROUP_MENU,    "pingroup", (XtCallbackProc)plot_frame::do_pingroup_menu );
    menu_control->add_menu( START_MENU,  "start", (XtCallbackProc)plot_frame::do_start_menu );
    menu_control->add_menu( STOP_MENU,   "stop", (XtCallbackProc)plot_frame::do_stop_menu );
    menu_control->add_menu( INCR_MENU,   "incr", (XtCallbackProc)plot_frame::do_incr_menu );
    menu_control->add_menu( ALGORITHM_MENU,"algorithm", (XtCallbackProc)plot_frame::do_algo_menu ); // 134764  06-11-2012
    menu_control->add_menu( SEARCH_MENU, "search", (XtCallbackProc)plot_frame::do_search_menu );
    menu_control->add_menu( STEPS_MENU,  "steps", (XtCallbackProc)plot_frame::do_steps_menu );
    menu_control->add_menu( CELL_MENU,   "cell", (XtCallbackProc)plot_frame::do_cell_menu );
    menu_control->add_menu( SENDTO_MENU, "sendto", (XtCallbackProc)plot_frame::do_sendto_menu );
    menu_control->add_menu( VARIANCE_MENU , "variation", (XtCallbackProc)plot_frame::do_variance_menu );
    menu_control->add_menu( PARAM_MENU,  "param", (XtCallbackProc)plot_frame::do_param_menu );
    menu_control->add_menu( AXIS2_MENU,  "axis", (XtCallbackProc)plot_frame::do_axis_menu );
    menu_control->add_menu( TRACK_MENU,  "track", (XtCallbackProc)plot_frame::do_track_menu );
    menu_control->add_menu(  SPEC_MENU, "spec", (XtCallbackProc)plot_frame::do_spec_menu );
    menu_control->add_menu(  MASK_MENU, "mask", (XtCallbackProc)plot_frame::do_mask_menu );
    menu_control->add_menu(  CAT_MENU, "cat", (XtCallbackProc)plot_frame::do_cat_menu );
    menu_control->add_menu( DIRECTION_MENU, "direction", (XtCallbackProc)plot_frame::do_direction_menu );
    menu_control->add_menu( FILTER_MENU, "filter", (XtCallbackProc)plot_frame::do_filter_menu );
    menu_control->add_menu( CONTEXT_MENU, "context", (XtCallbackProc)plot_frame::do_context_menu );
    menu_control->add_menu( FIND_MENU, "find", (XtCallbackProc)plot_frame::do_find_menu );
    menu_control->add_menu( INSERT_MENU, "insert", (XtCallbackProc)plot_frame::do_insert_menu );
    menu_control->add_menu( POST_MENU, "post", (XtCallbackProc)plot_frame::do_post_menu );

    menu_control->add_menu_entry( PARAM_MENU, XmTITLE  );      // parameter cell
    menu_control->add_menu_entry( PARAM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( PARAM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( AXIS_MENU, XmTITLE  );      // parameter cell
    menu_control->add_menu_entry( AXIS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AXIS_MENU, XmCASCADEBUTTON, True, False, FIND_MENU);
    menu_control->add_menu_entry( AXIS_MENU, XmCASCADEBUTTON, True, False, INSERT_MENU);
    menu_control->add_menu_entry( AXIS_MENU, XmCASCADEBUTTON, True, False, TRACK_MENU);
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // examine...
    menu_control->add_menu_entry( AXIS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // copy row
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // paste row
    menu_control->add_menu_entry( AXIS_MENU, XmPUSHBUTTON );  // cut row

    menu_control->add_menu_entry( PINGROUP_MENU, XmTITLE  );        // pin cell
    menu_control->add_menu_entry( PINGROUP_MENU, XmSEPARATOR ); 
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // find...
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // expr...
    menu_control->add_menu_entry( PINGROUP_MENU, XmSEPARATOR ); 
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( PINGROUP_MENU, XmPUSHBUTTON );    // cut
    
    menu_control->add_menu_entry( STEPS_MENU, XmTITLE  );      // steps
    menu_control->add_menu_entry( STEPS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( STEPS_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( STEPS_MENU, XmPUSHBUTTON );  // cut
    
    menu_control->add_menu_entry( START_MENU, XmTITLE  );      // start cell
    menu_control->add_menu_entry( START_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( START_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // cut
    
    menu_control->add_menu_entry( STOP_MENU, XmTITLE  );       // stop cell
    menu_control->add_menu_entry( STOP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( STOP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // cut
    
    menu_control->add_menu_entry( INCR_MENU, XmTITLE  );       // incr cell
    menu_control->add_menu_entry( INCR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( INCR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );   // cut

    menu_control->add_menu_entry( ALGORITHM_MENU, XmTITLE  );       // algorithm cell 134764
    menu_control->add_menu_entry( ALGORITHM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );   // expr...
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );   // cut

    menu_control->add_menu_entry( SEARCH_MENU, XmTITLE  );       // stop cell
    menu_control->add_menu_entry( SEARCH_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SEARCH_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( SEARCH_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( SEARCH_MENU, XmPUSHBUTTON );   // cut
    
    menu_control->add_menu_entry( CELL_MENU, XmTITLE  );       // row actions
    menu_control->add_menu_entry( CELL_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CELL_MENU, XmCASCADEBUTTON, True, False, VARIANCE_MENU); // insert row
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // copy row
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // paste row
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // cut row
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // clear row
    
    menu_control->add_menu_entry( SENDTO_MENU, XmTITLE  );     // sendto cell 
    menu_control->add_menu_entry( SENDTO_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // find...
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // spec...
    menu_control->add_menu_entry( SENDTO_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // paste
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // cut

    menu_control->add_menu_entry( VARIANCE_MENU, XmPUSHBUTTON ); // Param
    //----------------------------------------------------------------------
	// Removing this as part of SPR 129444 However, since there is no
	// way of creating a node  with the NON_INDEX header type, 
	// this code is not tested.
   // menu_control->add_menu_entry( VARIANCE_MENU, XmPUSHBUTTON ); // Spec
    //----------------------------------------------------------------------
    menu_control->add_menu_entry( VARIANCE_MENU, XmPUSHBUTTON ); // Expr

    menu_control->add_menu_entry( AXIS2_MENU, XmTITLE  );     // Axis
    menu_control->add_menu_entry( AXIS2_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( AXIS2_MENU, XmPUSHBUTTON ); // find...
    menu_control->add_menu_entry( AXIS2_MENU, XmPUSHBUTTON ); // find and clone...
    menu_control->add_menu_entry( AXIS2_MENU, XmPUSHBUTTON ); // examine...

    menu_control->add_menu_entry( TRACK_MENU, XmTITLE  );     // track
    menu_control->add_menu_entry( TRACK_MENU, XmSEPARATOR ); 
    menu_control->add_menu_entry( TRACK_MENU, XmPUSHBUTTON ); // add tracking parameter variance
    menu_control->add_menu_entry( TRACK_MENU, XmPUSHBUTTON ); // add tracking expr variance
															  // 
    //   menu_control->add_menu_entry( TRACK_MENU, XmPUSHBUTTON ); // add tracking relative variance
    //  LTXtr10007 Relative variance ia an option in this tool.  This needs to be eliminated

    menu_control->add_menu_entry( CAT_MENU, XmTITLE  );        // cat menu 8-30-95 VG
    menu_control->add_menu_entry( CAT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );    // find...
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( CAT_MENU, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry( SPEC_MENU, XmTITLE  );        // spec menu 8-30-95
    menu_control->add_menu_entry( SPEC_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SPEC_MENU, XmPUSHBUTTON );    // find...
    menu_control->add_menu_entry( SPEC_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( SPEC_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( SPEC_MENU, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry( MASK_MENU, XmTITLE  );        // mask menu
    menu_control->add_menu_entry( MASK_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( MASK_MENU, XmPUSHBUTTON );    // find...
    menu_control->add_menu_entry( MASK_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( MASK_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( MASK_MENU, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry( FILTER_MENU, XmTITLE  );      // filter cell 10-3-95 VG
    menu_control->add_menu_entry( FILTER_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( DIRECTION_MENU, XmTITLE  );      // direction 10-3-95 VG
    menu_control->add_menu_entry( DIRECTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( DIRECTION_MENU, XmPUSHBUTTON );  // drive
    menu_control->add_menu_entry( DIRECTION_MENU, XmPUSHBUTTON );  // compare
    menu_control->add_menu_entry( DIRECTION_MENU, XmPUSHBUTTON );  // bidir

    menu_control->add_menu_entry( CONTEXT_MENU, XmTITLE  );        // spec menu 8-30-95
    menu_control->add_menu_entry( CONTEXT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // find... // 9-27-95 VG
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // examine...
    menu_control->add_menu_entry( CONTEXT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry( FIND_MENU, XmTITLE  );        // find menu 8-30-95
    menu_control->add_menu_entry( FIND_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FIND_MENU, XmPUSHBUTTON );    // Parameter
    menu_control->add_menu_entry( FIND_MENU, XmPUSHBUTTON );    // Axis
    menu_control->add_menu_entry( FIND_MENU, XmPUSHBUTTON );    // Clone Axis

    menu_control->add_menu_entry( INSERT_MENU, XmTITLE  );        // insert menu 8-30-95
    menu_control->add_menu_entry( INSERT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( INSERT_MENU, XmPUSHBUTTON );    // Parameter
    menu_control->add_menu_entry( INSERT_MENU, XmPUSHBUTTON );    // Axis
    menu_control->add_menu_entry( INSERT_MENU, XmPUSHBUTTON );    // Clone Axis

    menu_control->add_menu_entry( POST_MENU, XmTITLE  );        // post menu 3-15-02 VG
    menu_control->add_menu_entry( POST_MENU, XmSEPARATOR );     // -----------------
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );    // expr
    menu_control->add_menu_entry( POST_MENU, XmSEPARATOR );     // -----------------
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( POST_MENU, XmPUSHBUTTON );    // cut
    
    // hide obsolete menus
    menu_control->hide_menu_entry(FIND_MENU,   2); // Parameter
    menu_control->hide_menu_entry(FIND_MENU,   4); // Clone Axis
    menu_control->hide_menu_entry(INSERT_MENU, 2); // Parameter
    menu_control->hide_menu_entry(INSERT_MENU, 4); // Clone Axis
    menu_control->hide_menu_entry(AXIS_MENU,   4); // Add Tracking

}

void plot_frame::set_axis_ptr ( EVO_Axis *axis_ptr )  // assign the local spec pointer
{
    local_axis = axis_ptr;
    if (local_axis)
    {
        SharedMemory::lock shmLock;  // get semaphore
        int xvars = 0, vars = local_axis->GetNumVariances();
        if ( vars > 0 ) xvars = vars * 2; // at least double the number
        else xvars = 24;

        local_cols = 40;
        app_cols   = 40; 
        local_rows = 7;
        app_rows = 7; 
    }
    else
    {
        local_cols = 40;
        app_cols   = 40; 
        local_rows = 40;
        app_rows   = 40; 
    }
}

void plot_frame::set_plot_ptr ( UNO_Shmoo *plot_ptr )  // assign the local spec pointer
{
    local_plot = plot_ptr;
}



void plot_frame::configure_object_matrix()  // it is suspected the object has changed, re-layout the matrix composition, sbs
{
   int ii = 0;
   int row_counter = 0; 
   EVO_Variance::VarianceType last_var = (EVO_Variance::VarianceType) 0; 
   EVO_Variance *varx = NULL;

   int row = 0;
   EVO_Axis *axis_ptr = NULL;
   UNO_Shmoo *plot_ptr = NULL;
   int num_axis =0;
   EVO_Axis *tmp_axis = NULL;
   int anon_axis = False;
  
   rowlist->clear_list();
   plot_ptr = get_plot_ptr();
   if (plot_ptr == NULL) {
      // rowlist->set_row ( -1, 0, NULL, NULL, PARAM_HEADER, NON_INDEX );
      return;
   }
  
   SharedMemory::lock shmLock;  // get semaphore

   num_axis = plot_ptr->GetNumAxes();
   for (row=0; row<num_axis; row++)
   {
      axis_ptr = plot_ptr->GetAxis(row);
      if (axis_ptr != NULL) // check to see if its an EV_NullObject 2-12-97 VG
          if ( axis_ptr->GetType() != EV_AXIS )
              axis_ptr = NULL;
      
      if (axis_ptr != NULL)
      {
          set_axis_ptr(axis_ptr);
         if (local_axis) {
	    if (row == 0) {
               varx = local_axis->GetVariance(0);
               if ( varx ) // install 1st header - if necessary
               {
                   last_var = local_axis->GetVariance(0)->GetType(); 
                   if ( last_var == EVO_Variance::PARAMETER )
                       rowlist->set_row ( row, row_counter++, axis_ptr, NULL, PARAM_HEADER, NON_INDEX );  
                   else if (last_var == EVO_Variance::SPEC )
                       rowlist->set_row ( row, row_counter++, axis_ptr, NULL, SPEC_HEADER, NON_INDEX );
                   else if ( last_var == EVO_Variance::EXPRESSION )
                       rowlist->set_row ( row, row_counter++, axis_ptr, NULL, EXPR_HEADER, NON_INDEX );
                   else if ( last_var == EVO_Variance::RELATIVE )
                       rowlist->set_row ( row, row_counter++, axis_ptr, NULL, RELATIVE_HEADER, NON_INDEX );
               }
	       else {
                   anon_axis = True;
                   rowlist->set_row ( row, row_counter++, axis_ptr, NULL, ANON_HEADER, NON_INDEX );
                   rowlist->set_row ( row, row_counter++, axis_ptr, NULL, NON_HEADER, 0 );
	       }
            }
	    if (local_axis->GetNumVariances() == 0) {
	       if (row > 0) {
		  tmp_axis = plot_ptr->GetAxis(row-1);
		  if (tmp_axis != NULL) {
		     if (tmp_axis->GetNumVariances() != 0) {
		        rowlist->set_row ( row, row_counter++, axis_ptr, NULL, ANON_HEADER, NON_INDEX );
			anon_axis = True;
		     }
		  }
                  rowlist->set_row ( row, row_counter++, axis_ptr, NULL, NON_HEADER, 0 );
	       }
	    }
            for( ii = 0; ii<local_axis->GetNumVariances(); ii++ ) // add in varainces...
            {
                varx = local_axis->GetVariance(ii);
                if ( varx )
                {
                    if ( anon_axis == True || varx->GetType() != last_var ) // new variance type, add new header...
                    {
			anon_axis = False;
	                if ( (show_tracking == SHOW_TRACKING) || (ii == 0) ) {
                           last_var = varx->GetType();
                           if ( last_var == EVO_Variance::PARAMETER )
                               rowlist->set_row ( row, row_counter++, axis_ptr, NULL, PARAM_HEADER, NON_INDEX );
                           else if (last_var == EVO_Variance::SPEC )
                               rowlist->set_row ( row, row_counter++, axis_ptr, NULL, SPEC_HEADER, NON_INDEX );
                           else if ( last_var == EVO_Variance::EXPRESSION )
                               rowlist->set_row ( row, row_counter++, axis_ptr, NULL, EXPR_HEADER, NON_INDEX );
                           else if ( last_var == EVO_Variance::RELATIVE )
			       rowlist->set_row ( row, row_counter++, axis_ptr, NULL, RELATIVE_HEADER, NON_INDEX );
                        }
                    }
	            if ( (show_tracking == SHOW_TRACKING) || (ii == 0) ) {
                       rowlist->set_row ( row, row_counter++, axis_ptr, varx, NON_HEADER, ii ); // add in real row info
		    }
                }
            }
	 }
      }
   }
   local_rows = app_rows = row_counter+10;

   EVM_configure_scrollbar ( getVsb(), getLocalRows(), getCreatedRows()-3, // slider size of the scrollbar
                              1,  getCreatedRows()-2 );  // page increment size of scrollbar
   EVM_configure_scrollbar ( getHsb(), getLocalCols(), getCreatedCols() -3, // slider size of the scrollbar
                              1,  getCreatedCols()-2 );  // page increment size of scrollbar

}

int plot_frame::get_object_row ( int ui_row )
{
    if ( local_plot && rowlist )
        return ( rowlist->get_row_object_index ( ui_row ) );
    return ( NON_INDEX );
}

void plot_frame::set_text ( int row, int col, const char *string, int, int )  // user entered text, or dnd-ed it
{
   TR_DEBUG3( PLOT_DATA_TOOL,BIT_17,0,"plot_frame::set_text (%d, %d, %s )", row, col, EV_NS(string) );
   if (local_plot && rowlist )
   {
       rowlist->set_row_string( row, col, string ); 
   }
}

const char *plot_frame::get_text ( int row, int col, int dmode, int site )  // display, command line needs the current text
{

  // SharedMemory::lock shmLock;

   TR_DEBUG2( PLOT_DATA_TOOL,BIT_17,0,"plot_frame::get_text (%d, %d )", row, col );
   if ( local_plot && rowlist )
   {
       return ( rowlist->get_row_string( row, col, dmode, site ) ); // return string for column
   }
    return ( NULL );
}

EVO_Axis *plot_frame::get_axis ( int row )
{
  TR_DEBUG1( PLOT_DATA_TOOL,BIT_17,0,"plot_frame::get_axis (%d,)", row );
  if (local_plot && rowlist )
    {
      SharedMemory::lock shmLock;
      return ( rowlist->get_row_axis( row ) );
    }
  return ( NULL );
}

int plot_frame::get_axis_index ( int row )
{

  TR_DEBUG1( PLOT_DATA_TOOL,BIT_17,0,"plot_frame::get_axis (%d)", row );
  if (local_plot && rowlist )
    {
      SharedMemory::lock shmLock;
      
      return (rowlist->get_row_axis_index( row ) );
    }
  else {
    return ( -1 );
  }
  
}

int plot_frame::get_ui_celltype ( int ui_row, int ui_col )
{
    int ctype = NON_HEADER;
    if (rowlist ) ctype = rowlist->get_cell_status ( ui_row, ui_col );
    TR_DEBUG3( PLOT_DATA_TOOL,BIT_17,0,"plot_frame::get_ui_celltype (%d, %d) = %d", ui_row, ui_col, ctype );
    return ( ctype );
}

int plot_frame::get_ui_rowtype ( int ui_row )
{
    int ctype = NON_HEADER;
    if ( local_plot && rowlist ) ctype = rowlist->get_row_status ( ui_row  );
    TR_DEBUG2( PLOT_DATA_TOOL,BIT_17,0,"plot_frame::get_ui_rowtype (%d, %d) = %d", ui_row, ctype );
    return ( ctype );
}

Expr *plot_frame::get_cell_expr ( int row, int col, int reason )
{
    if ( local_plot && rowlist )
        return ( rowlist->get_expr ( row, col, reason ) );
    return ( NULL );
}

void plot_frame::scroll_horiz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    plot_frame *frame = (plot_frame *)client; 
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

void plot_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    plot_frame *frame = (plot_frame *)client; 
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

static int first_expose = False;

void plot_frame::x_events ( Widget, XtPointer client, XEvent *event )
{
    plot_frame *frame = (plot_frame *)client; 
    bgo_frame *selectedBgo = NULL;
    bgo_frame *lastTh = NULL;
    char string[1024];
    static Time oldtime;

    switch ( event->type )
    {
      case Expose :
        if ( first_expose == False )
        {
            TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_16, 0,"plot_frame::x_events(), first_expose == False" );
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
        TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::x_events () ConfigureNotify event ");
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
                selectedBgo->setSelect(1); // try to set this BGO to selected
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                { 
                    if ( DoubleClickAction(event->xbutton.time, oldtime, delta_click ) )  // ** HANDLE DOUBLE CLICK ACTION **
		    {
                        // now what, val...
                        selectedBgo->show();  // and process the real selected BGO
                        frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
                        frame->get_cell_expr(selectedBgo->getAppRow(), selectedBgo->getAppCol(), EXAMINE_REASON );
		    }
		    else
		    {
                       selectedBgo->show();  // and process the real selected BGO
                       frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
                       ev_ProcessTraversal( frame->getCmd(), XmTRAVERSE_CURRENT );
                       if ( frame->get_text( selectedBgo->getAppRow(), selectedBgo->getAppCol(), (int)ev_ShowExpr, frame->get_site_number() ) != NULL  )
   			  // AlexK spr76445, 8/2003, it is possible for the expression and/or its value to
   			  // contain format specifiers, so added "%s" format to the sprintfs below.
                          sprintf( string, "%s", frame->get_text( selectedBgo->getAppRow(), selectedBgo->getAppCol(), (int)ev_ShowExpr, frame->get_site_number() ) );
                       else *string = '\0'; 
                       set_motif_text( frame->getCmd(), string );
		    }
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
            TR_DEBUG0( PLOT_DATA_TOOL,BIT_16,0,"plot_frame::x_events() ButtonPress 3  event ");
            evm_multimenu *menu = frame->get_menu();
            int column = -2, row = -2, cell_type = LAST_MENU;
            if ( selectedBgo )
                if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
                {
                    column = selectedBgo->getAppCol();
                    row = selectedBgo->getAppRow();
                }

            cell_type = frame->get_ui_celltype ( row, column );
            
            if ( cell_type == AXIS_MENU ) menu->popup_menu ( AXIS_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == PINGROUP_MENU ) menu->popup_menu ( PINGROUP_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == STEPS_MENU ) menu->popup_menu ( STEPS_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == START_MENU ) menu->popup_menu ( START_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == STOP_MENU ) menu->popup_menu ( STOP_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == INCR_MENU ) menu->popup_menu ( INCR_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == ALGORITHM_MENU ) menu->popup_menu ( ALGORITHM_MENU, (XButtonPressedEvent*)event ); // 134764  06-11-2012
            else if ( cell_type == SEARCH_MENU ) menu->popup_menu ( SEARCH_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == PARAM_MENU ) menu->popup_menu ( PARAM_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == CELL_MENU) menu->popup_menu ( CELL_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == SENDTO_MENU ) menu->popup_menu ( SENDTO_MENU, (XButtonPressedEvent*)event );
	    else if ( cell_type == SPEC_MENU ) menu->popup_menu ( SPEC_MENU , (XButtonPressedEvent*)event );
	    else if ( cell_type == MASK_MENU ) menu->popup_menu (  MASK_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == CAT_MENU ) menu->popup_menu ( CAT_MENU , (XButtonPressedEvent*)event );
            else if ( cell_type == DIRECTION_MENU) menu->popup_menu ( DIRECTION_MENU, (XButtonPressedEvent*)event );
            else if ( cell_type == FILTER_MENU) menu->popup_menu ( FILTER_MENU,(XButtonPressedEvent*)event );
	    else if ( cell_type == CONTEXT_MENU ) menu->popup_menu ( CONTEXT_MENU, (XButtonPressedEvent*)event );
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
        TR_DEBUG2 ( PLOT_DATA_TOOL, BIT_16, 0,
                    "plot_frame::x_events(), not handling event type %d ( 0x%X )", event->type, event->type );
        break;
    }
}

void plot_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * )
{


    plot_frame *frame = (plot_frame*)client;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_text ( row, col, str );
    TR_DEBUG3 ( PLOT_DATA_TOOL, BIT_16, 0,"plot_frame::command_exec ( %d, %d, %s )", row, col, EV_NS(str) );
    if ( frame->selectNextCell() )
    {
        row = frame->getSelectRow();  // returns select obj row
        col = frame->getSelectCol();  // returns select obj col
        set_motif_text( frame->getCmd(), frame->get_text( row, col ) );
    }
    frame->update();
    frame->draw_list();
    if ( str ) XtFree ( str );
}

void plot_frame::do_param_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int  row = 0, col = 0; intptr_t number = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_1(%d) parameter cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr ( row, col );
    }
    switch ( number )
    {
      case 2 :  /* find...  */
        manage_findparam( expr );
        break;
      case 3 :  /* spec...  */
        spec_comm = spawn_spec_param(spec_comm, WindowID, frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) );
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
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
        set_motif_text( frame->getCmd(), NULL );
        frame->update();
        frame->draw_list();
        break;
      default:
        break;
    }
}

void plot_frame::do_axisparam_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int  row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;
    UNO_Shmoo *plot_ptr = frame->get_plot_ptr();
    EVO_Axis *axis_ptr = frame->get_axis_ptr();

    if (plot_ptr == NULL) {
       establish_context("");
       plot_ptr = frame->get_plot_ptr();
    }

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_axisparam_menu(%d) parameter cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    switch ( number )
    {
      case 2 :  /* find */
         break;
      case 3 :  /* insert */
         break;
      case 4 :  /* add tracking row */
         break;
      case 5 :  /* examine... */
	 frame->get_cell_expr(row, col, EXAMINE_REASON);
         break;
      case 7 :  /* copy row */
        paste_axis = frame->get_axis( row ) ; // LTXtr09032  2-12-97 VG
         break;
      case 8 :  /* paste row */
        if ( paste_axis != NULL ) // LTXtr09032  2-12-97 VG
        {
            int axis_index = plot_matrix->get_axis_index(row);
            if (axis_index == -1) plot_ptr->SetAxis( plot_ptr->GetNumAxes(), paste_axis );
            else plot_ptr->SetAxis(axis_index, paste_axis );
            frame->configure_object_matrix();
            frame->update();
            frame->draw_list();
         }
         break;
      case 9 :  /* cut row */
        if ( frame->get_axis_index(row) != -1 )
        {
            paste_axis = frame->get_axis( row ) ; // LTXtr09032  2-12-97 VG
            plot_ptr->DeleteAxis( frame->get_axis_index(row) );
            frame->configure_object_matrix();
            frame->update();
            frame->draw_list();
	 }
         break;
      default:
         break;
    }

}

void plot_frame::do_find_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int  row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;
    UNO_Shmoo *plot_ptr = frame->get_plot_ptr();
    EVO_Axis *axis_ptr = frame->get_axis_ptr();

    if (plot_ptr == NULL) {
       establish_context("");
       plot_ptr = frame->get_plot_ptr();
    }

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_axisparam_menu(%d) parameter cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    switch ( number )
    {
      case 2 :  /* parameter...  */
         manage_findparam1();
         break;
      case 3 :  /* axis... */
         axis_finder = enVision_object_list ( axis_finder, main_window, 
                                              EV_AXIS, (XtCallbackProc)got_axis,
                                              "Axis",
                                              "Axis_enVisionObjectDialog" ); //88916
         break;
      case 4 :  /* clone axis... */
         find_n_close_axis_finder = enVision_object_list ( find_n_close_axis_finder, 
                                                           main_window, EV_AXIS, 
                                                           (XtCallbackProc)got_cloned_axis,
                                                           "Axis",
                                                           "CloseAxis_enVisionObjectDialog" );//88916
         break;
      default:
         break;
    }
}

void plot_frame::do_insert_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int  row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;
    UNO_Shmoo *plot_ptr = frame->get_plot_ptr();
    EVO_Axis *axis_ptr = frame->get_axis_ptr();

    if (plot_ptr == NULL) {
       establish_context("");
       plot_ptr = frame->get_plot_ptr();
    }

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_axisparam_menu(%d) parameter cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    switch ( number )
    {
      case 2 :  /* parameter...  */
         manage_findparam2();
         break;
      case 3 :  /* axis... */
         axis_finder2 = enVision_object_list ( axis_finder2, main_window, EV_AXIS, 
                                               (XtCallbackProc)got_axis2,
                                               NULL, "Axis2_enVisionObjectDialog" ); //88916
         break;
      case 4 :  /* clone axis... */
         close_axis_finder = enVision_object_list ( close_axis_finder, main_window, 
                                                    EV_AXIS, 
                                                    (XtCallbackProc)got_cloned_axis2,
                                                    "Axis",
                                                    "CloneAxis_enVisionObjectDialog" ); //88916
         break;
      default:
         break;
    }
}

void plot_frame::do_pingroup_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0," plot_frame::do_pingroup_menu (%d) pin cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  /* find...  */
         manage_findpingroup( frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() ) );
         break;
      case 3 :  /* expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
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
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
	 set_motif_text( frame->getCmd(), NULL );
         frame->update();
         frame->draw_list();
         break;
      default:
        break;
   }
}

void plot_frame::do_start_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_start_menu(%d) start cell", number );

    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr ( row, col );
   }
    switch ( number )
    {
      case 2: // find...
        manage_findparam( expr );  // in callbacks.cxx
        break;
      case 3 :  /* expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
           set_watch_cursor();
           spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
        }
        break;
      case 6 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 7 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 8 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
	 set_motif_text( frame->getCmd(), NULL );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void plot_frame::do_steps_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_steps_menu(%d) start cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  /* expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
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
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
	 set_motif_text( frame->getCmd(), NULL );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void plot_frame::do_stop_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_stop_menu (%d) stop cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr ( row, col );
    }
    switch ( number )
    {
      case 2: // find...
        manage_findparam( expr );  // in callbacks.cxx
        break;
      case 3 :  /* expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
           set_watch_cursor();
           spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
        }
        break;
      case 6 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 7 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 8 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
	 set_motif_text( frame->getCmd(), NULL );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void plot_frame::do_incr_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_incr_menu (%d) stop cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr ( row, col );
    }
    switch ( number )
    {
      case 2: // find...
        manage_findparam( expr );  // in callbacks.cxx
        break;
      case 3 :  /* expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
           set_watch_cursor();
           spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
        }
        break;
      case 6 :  /* copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 7 :  /* paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 8 :  /* cut  */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
	 set_motif_text( frame->getCmd(), NULL );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void plot_frame::do_algo_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_algo_menu (%d) stop cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr ( row, col );
    }
    switch ( number )
    {
      case 2 :  /* expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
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
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
         set_motif_text( frame->getCmd(), NULL );
         frame->update();
         frame->draw_list();
        break;
      default:
        break;
    }
}

void plot_frame::do_search_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::do_search_menu (%d) stop cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    switch ( number )
    {
      case 2 :  /* find...  */
	find_search();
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

void plot_frame::do_sendto_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

   TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_6 (%d) sendto cell", number );
   selectedBgo = frame->getSelectedBgo();
   if ( selectedBgo )
   {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
      expr = frame->get_cell_expr ( row, col );
   }
   switch ( number )
   {
   case 2 :  /* find  */
     manage_findparam( expr ); 
     break;
   case 3 :  /* Spec... */
     instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
     if ( instr )
     {
        set_watch_cursor();
        spec_comm = spawn_spec_param ( spec_comm, XtWindow(frame->getDa()), instr );
     }
     break;
   case 5 :  /* Copy */
          instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
      break;
   case 6 :  /* Paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
       break;
   case 7 :  /* Cut */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
        set_motif_text( frame->getCmd(), NULL );
        frame->update();
        frame->draw_list();
        break;
   default:
      break;
   }
}

void plot_frame::do_variance_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    SharedMemory::lock shmLock;
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    UNO_Shmoo *plot_ptr = frame->get_plot_ptr();
    if (plot_ptr == NULL) {
       establish_context("");
       plot_ptr = frame->get_plot_ptr();
    }

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_8 (%d) insert variations", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }

    fprintf(stderr, "do_variance_menu EV_TP_NT_STARTBATCH\n");
    EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
    EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
    XFlush(gcm->get_display());            // now flush that message out quickly

    EVO_Axis *temp_axis = new(BASE_SHMINFO) EVO_Axis();

    EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                    // Note that we're sort of hacking this but, we want the flow tool
                                                    // to reread the subflow when this message is recieved
    XFlush(gcm->get_display());            // now flush that message out quickly

    switch ( number ) {
      case 0 : // parameter variance
          temp_axis->InsertVariance( 0 );  // hard code for now...
          temp_axis->AllocVariance ( EVO_Variance::PARAMETER, 0 );
          frame->set_axis_ptr ( temp_axis );
          break;
      case 1 : // expr variance
          temp_axis ->InsertVariance( 0 );  // hard code for now...
          temp_axis->AllocVariance ( EVO_Variance::EXPRESSION, 0 );
          frame->set_axis_ptr ( temp_axis );
          break;
    }
    if ( frame->get_axis_index(row) == -1 ) {
        plot_ptr->InsertAxis(plot_ptr->GetNumAxes(), temp_axis);
    }
    else {
        plot_ptr->InsertAxis(frame->get_axis_index(row), temp_axis);
    }
    frame->configure_object_matrix();
    frame->update();
    frame->draw_list();
}

void plot_frame::do_axis_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    EVO_Axis *axis_ptr = NULL;
    UNO_Shmoo *plot_ptr = NULL;


   TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_6 (%d) sendto cell", number );
   selectedBgo = frame->getSelectedBgo();
   if ( selectedBgo )
   {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
   }
   switch ( number ) {
   case 2 :  /* find...  */
      axis_finder = enVision_object_list ( axis_finder, main_window, 
                                           EV_AXIS, (XtCallbackProc)got_axis,
                                           NULL, "Axis_enVisionObjectDialog" ); // 88916
      break;
   case 3 :  /* find and clone... */
      printf("Call axis find and clone...\n");
      break;
   case 4 :  /* examine... */
      plot_ptr = frame->get_plot_ptr();
      if (plot_ptr != NULL) {
         axis_ptr = frame->get_axis(row);
         if (axis_ptr != NULL) {
            set_watch_cursor();
	    axis_comm->examine_object (axis_ptr);
         }
      }
      break;
   default:
      break;
   }
}

void plot_frame::do_track_menu ( Widget widget, XtPointer client_data,  XtPointer )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    int var_index = 0;
    EVO_Axis *axis_ptr = NULL;

   selectedBgo = frame->getSelectedBgo();
   if ( selectedBgo )
   {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
   }

   axis_ptr = frame->get_axis(row);
   if (axis_ptr == NULL) {
      return;
   }
   var_index = axis_ptr->GetNumVariances();

   switch ( number )
   {
   case 2 :  /* parameter variance  */
      axis_ptr->InsertVariance( var_index );  // hard code for now...
      axis_ptr->AllocVariance ( EVO_Variance::PARAMETER, var_index );
      break;
   case 3 :  /* expr variance  */
      axis_ptr->InsertVariance( var_index );  // hard code for now...
      axis_ptr->AllocVariance ( EVO_Variance::EXPRESSION, var_index );
      break;
   case 5 :  /* relative variance  */
      axis_ptr->InsertVariance( var_index );  // hard code for now...
      axis_ptr->AllocVariance ( EVO_Variance::RELATIVE, var_index );
      break;
   default:
      break;
   }
   frame->configure_object_matrix();
   frame->update();
   frame->draw_list();

}

void plot_frame::do_cell_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    static int copy_row_number = -1;
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_5 (%d) row actions", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    int where_am_i_now = frame->get_object_row ( row );
    EVO_Axis *temp_axis = frame->get_axis_ptr();
    TR_DEBUG3( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_5 (%d) row actions %d, 0x%X", number, where_am_i_now, temp_axis );
    if ( temp_axis == NULL ) return;
    switch ( number )
    {
      case 2 :  /* insert row its a cascade... noop it. */
        break;
      case 3 :  /* copy row ,    */
              if (where_am_i_now == NON_INDEX )
                  copy_row_number = where_am_i_now;
              break;
      case 4 :  /* paste row   */
      {
          if ( copy_row_number > -1 )
          {
              copy_row_number = -1; // un ref it
          }
      }
      break;
      case 5 :  /* cut row (delete&squish) */
      {
          if ( temp_axis )
          {
              if ( where_am_i_now != NON_INDEX )
              {
                  temp_axis->DeleteVariance(where_am_i_now);
                  frame->set_axis_ptr ( temp_axis );
                  frame->configure_object_matrix();
                  frame->update();
                  frame->draw_list();
              }
          }
      }
      break;
      case 6 :  /* clear row   */
      {
          if ( temp_axis )
          {
              if ( where_am_i_now != NON_INDEX )
              {
                  temp_axis->DeleteVariance(where_am_i_now);
                  frame->set_axis_ptr ( temp_axis );
                  frame->configure_object_matrix();
                  frame->update();
                  frame->draw_list();
              }
          }
      }
      break;
      default:
        break;
    }
}

void plot_frame::do_spec_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_9(%d) spec cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    EVO_Axis *temp_axis = frame->get_axis_ptr();

    if ( temp_axis == NULL ) {
         autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
         UNO_Shmoo *plot_ptr = frame->get_plot_ptr();
         if (plot_ptr != NULL) {

            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly

            EVO_Axis *axis = new(BASE_SHMINFO) EVO_Axis();

            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                            // Note that we're sort of hacking this but, we want the flow tool
                                                            // to reread the subflow when this message is recieved
            XFlush(gcm->get_display());            // now flush that message out quickly

            plot_ptr->InsertAxis(0, axis);
            frame->set_axis_ptr ( axis );
         }
    }

    SharedMemory::lock shmLock;
    temp_axis = frame->get_axis_ptr();

    switch ( number )
    {
      case 2 :  /* find...  */
        manage_findspec();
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
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
        set_motif_text( frame->getCmd(), NULL );
        frame->update();
        frame->draw_list();
         break;
      default:
        break;
    }
}

void plot_frame::do_mask_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_10(%d) mask cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    EVO_Axis *temp_axis = frame->get_axis_ptr();

    if ( temp_axis == NULL ) {
         autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
         UNO_Shmoo *plot_ptr = frame->get_plot_ptr();
         if (plot_ptr != NULL) {

            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly

            EVO_Axis *axis = new(BASE_SHMINFO) EVO_Axis();
            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                            // Note that we're sort of hacking this but, we want the flow tool
                                                            // to reread the subflow when this message is recieved
            XFlush(gcm->get_display());            // now flush that message out quickly

            plot_ptr->InsertAxis(0, axis);
            frame->set_axis_ptr ( axis );
         }
    }

    SharedMemory::lock shmLock;
    temp_axis = frame->get_axis_ptr();

    switch ( number )
    {
      case 2 :  /* find...  */
        manage_findmask();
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
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
        set_motif_text( frame->getCmd(), NULL );
        frame->update();
        frame->draw_list();
         break;
      default:
        break;
    }
}

void plot_frame::do_cat_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_11(%d) cat cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    EVO_Axis *temp_axis = frame->get_axis_ptr();

    if ( temp_axis == NULL ) {
         autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
         UNO_Shmoo *plot_ptr = frame->get_plot_ptr();
         if (plot_ptr != NULL) {

            EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
            EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
            XFlush(gcm->get_display());            // now flush that message out quickly

            EVO_Axis *axis = new(BASE_SHMINFO) EVO_Axis();
            EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
            EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                            // Note that we're sort of hacking this but, we want the flow tool
                                                            // to reread the subflow when this message is recieved
            XFlush(gcm->get_display());            // now flush that message out quickly

            plot_ptr->InsertAxis(0, axis);
            frame->set_axis_ptr ( axis );
         }
    }

    SharedMemory::lock shmLock;
    temp_axis = frame->get_axis_ptr();

    switch ( number )
    {
      case 2 :  /* find...  */
        manage_findcategory();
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
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
        set_motif_text( frame->getCmd(), NULL );
        frame->update();
        frame->draw_list();
         break;
      default:
        break;
    }
}

void plot_frame::do_direction_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_10(%d) direction cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    EVO_Axis *temp_axis = frame->get_axis_ptr();

    if ( temp_axis == NULL )
         autogen_axis(); // when you dont have one and you need one... 5-25-95 VG

    SharedMemory::lock shmLock;
    temp_axis = frame->get_axis_ptr();
    EVO_RelativeVariance *rv = NULL; // find out where we are and examine it! 9-27-95 VG
    EVO_Variance *varx = frame->get_variance( row );   // 8-30-95 VG
    if ( varx )
    {
        rv = varx->CastToRelativeVariance();
    }

    switch ( number )
    {
    case 2 :  /* drive  */
      if ( rv ) rv->SetDirection ( EVO_PatSetup::Drive );
      break;
    case 3 :  /* compare */
      if ( rv ) rv->SetDirection ( EVO_PatSetup::Compare );
      break;
    case 4 :  /* bidir */
      if ( rv ) rv->SetDirection ( EVO_PatSetup::BiDirect );
       break;
      default:
        break;
    }
    frame->update();
    frame->draw_list();
}

void plot_frame::do_filter_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_11(%d) filter cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    EVO_Axis *temp_axis = frame->get_axis_ptr();

    if ( temp_axis == NULL )
         autogen_axis(); // when you dont have one and you need one... 5-25-95 VG

    SharedMemory::lock shmLock;
    temp_axis = frame->get_axis_ptr();

    switch ( number )
    {
      case 2:  /* find...  */
        manage_findfilter();  // in enVisionInit.cxx 10-3-95 VG
        break;
      case 3:  /* Copy */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 4:  /* Paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 5:  /* Cut */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
        set_motif_text( frame->getCmd(), NULL );
        frame->update();
        frame->draw_list();
       break;
      default:
        break;
    }
}

void plot_frame::do_context_menu ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row=0, col=0; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
    bgo_frame *selectedBgo = NULL;
    plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_9(%d) context cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    EVO_Axis *temp_axis = frame->get_axis_ptr();

    if ( temp_axis == NULL )
         autogen_axis(); // when you dont have one and you need one... 5-25-95 VG

    SharedMemory::lock shmLock;
    temp_axis = frame->get_axis_ptr();

    switch ( number )
    {
      case 2 :  /* find...  */
        manage_findcontext();
        break;
      case 3 :  /* examine */
	frame->get_cell_expr(row, col, EXAMINE_REASON);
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
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
        set_motif_text( frame->getCmd(), NULL );
        frame->update();
        frame->draw_list();
         break;
      default:
        break;
    }
}

void plot_frame::do_post_menu ( Widget widget, XtPointer client_data,  XmAnyCallbackStruct *  ) 
{
  int row, col; intptr_t number = reinterpret_cast<intptr_t>(client_data);  // 32_to_64_porting
  bgo_frame *selectedBgo = NULL;
  plot_frame *frame = (plot_frame*)evm_get_info_pointer ( widget );
  const char *instr = NULL;
  
  TR_DEBUG1( PLOT_DATA_TOOL,BIT_2,0,"plot_frame::menu_9(%d) context cell", number );
  selectedBgo = frame->getSelectedBgo();
  if ( selectedBgo )
    {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
    }
  EVO_Axis *temp_axis = frame->get_axis_ptr();
  
  if ( temp_axis == NULL )
    autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
  
  SharedMemory::lock shmLock;
  temp_axis = frame->get_axis_ptr();
  
  switch ( number )
    {
      case 2 :  /* expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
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
          if ( instr )
              sprintf ( paste_buffer, "%s", EV_NS(instr ));
         frame->set_text ( row, col, NULL, 0, frame->get_site_number() );
	 set_motif_text( frame->getCmd(), NULL );
         frame->update();
         frame->draw_list();
        break;

    }
}



bgo_frame* plot_frame::userCreateBgo()  
{
    AxisBgo* return_bgo = new AxisBgo ( local_coord, local_gcm );  // default bgo_frame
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

void plot_frame::update() // 5-4-95 VG
{
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_16, 0, "ENTER plot_frame::update() " );
   layoutMatrix(); // layout bgos
   simpleConnect();
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_16, 0, "EXIT plot_frame::update()" );
}



#define GUESSED_MAX 80
void plot_frame::layoutMatrix()
{
   TR_DEBUG4 ( PLOT_DATA_TOOL, BIT_16, 0,"ENTER plot_frame::layoutMatrix() matrix is %d x %d window is %d,%d",
        local_rows, local_cols, window_width, window_height );
   int row=0, column = 0, count = 0;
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
   TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_16, 0,"plot_frame::layoutMatrix() cleared cache, length = %d",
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
           TR_DEBUG5 ( PLOT_DATA_TOOL, BIT_16, 0,
                       "plot_frame::layoutMatrix() scrollable col = %d, w = %d, cummW = %d, created = %d, win w = %d",
              column, getWidth ( column ), cumm_width, created_cols, window_width );
           if ( cumm_width > window_width ) break;   //  reached the window edge, bail
       }
   }        ////   -----------------------------------------------------  now we know how many across
   TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_16, 0,"plot_frame::layoutMatrix() will create %d columns", created_cols );

   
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
   TR_DEBUG1 ( PLOT_DATA_TOOL, BIT_16, 0,"plot_frame::layoutMatrix() will create %d rows", created_rows );
       
   cumm_width = 0; 
   for ( column = 0; column < created_cols; column++ )  // ----------------------------------------layout the bgos
   {
       cumm_height = 0;
       for ( row = 0; row < created_rows; row++ )
       {
           temp = getBgo( local_bgo_counter );
           if ( temp )
           {
               TR_DEBUG7 ( PLOT_DATA_TOOL, BIT_16, 0,"plot_frame::layoutMatrix() setting up bgo 0x%X for %d,%d as %d,%d, %d,%d",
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
   TR_DEBUG0 ( PLOT_DATA_TOOL, BIT_16, 0,"EXIT plot_frame ::layoutMatrix()");
}

EVO_Variance * plot_frame::get_variance( int row )   // 8-30-95 VG
{
    if ( rowlist )
    {
        return( rowlist->get_row_variance( row ) );
    }
    return ( NULL );
}

void
got_axis ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{

    SharedMemory::lock shmLock;
    char *string=NULL;
    int row=0, col=0;
    bgo_frame *selectedBgo = NULL;
    EVO_Axis *axis_ptr = NULL;
    UNO_Shmoo *plot_ptr = NULL;

   selectedBgo = plot_matrix->getSelectedBgo();
   if ( selectedBgo )
   {
      row = plot_matrix->getSelectRow();
      col = plot_matrix->getSelectCol();
   }

   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );

   plot_ptr = plot_matrix->get_plot_ptr();
   if (plot_ptr == NULL) {
      establish_context("");
      plot_ptr = plot_matrix->get_plot_ptr();
   }

   axis_ptr = (EVO_Axis *)TR_FindSymbol ( string, EV_AXIS );
   if ( axis_ptr == NULL ) 
   {
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly

        axis_ptr = new(BASE_SHMINFO) EVO_Axis ( string );
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                        // Note that we're sort of hacking this but, we want the flow tool
                                                        // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly

   }
   
   if ( axis_ptr ) {
      int axis_index = plot_matrix->get_axis_index(row);
      if (axis_index == -1) {
// SPR LTXun16501 [dls] Cryptic error message generated by plotDataTool
//         plot_ptr->SetAxis(axis_index, axis_ptr);
	 plot_ptr->InsertAxis(plot_ptr->GetNumAxes(), axis_ptr);
// end SPR LTXun16501 [dls]
      }
      else {
         plot_ptr->SetAxis(axis_index, axis_ptr);
      }
   }
   XtFree ( string );
   plot_matrix->configure_object_matrix();
   plot_matrix->update();
   plot_matrix->draw_list();

}

void
got_axis2 ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{

    SharedMemory::lock shmLock;
    char *string=NULL;
    int row=0, col=0;
    bgo_frame *selectedBgo = NULL;
    EVO_Axis *axis_ptr = NULL;
    UNO_Shmoo *plot_ptr = NULL;

   selectedBgo = plot_matrix->getSelectedBgo();
   if ( selectedBgo )
   {
      row = plot_matrix->getSelectRow();
      col = plot_matrix->getSelectCol();
   }

   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );

   plot_ptr = plot_matrix->get_plot_ptr();
   if (plot_ptr == NULL) {
      establish_context("");
      plot_ptr = plot_matrix->get_plot_ptr();
   }

   axis_ptr = (EVO_Axis *)TR_FindSymbol ( string, EV_AXIS );
    if ( axis_ptr == NULL ) 
     {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly
      axis_ptr = new(BASE_SHMINFO) EVO_Axis ( string );

      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                      // Note that we're sort of hacking this but, we want the flow tool
                                                      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

    }
   if ( axis_ptr ) {
      int axis_index = plot_matrix->get_axis_index(row);
      if (axis_index == -1) {
         plot_ptr->InsertAxis(plot_ptr->GetNumAxes(), axis_ptr);
      }
      else {
         plot_ptr->InsertAxis(axis_index, axis_ptr);
      }
   }
   XtFree ( string );
   plot_matrix->configure_object_matrix();
   plot_matrix->update();
   plot_matrix->draw_list();

}


void
got_cloned_axis ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{

    SharedMemory::lock shmLock;
    char *string=NULL;
    int row=0, col=0;
    bgo_frame *selectedBgo = NULL;
    EVO_Axis *axis_ptr = NULL;
    EVO_Axis *new_axis_ptr = NULL;
    UNO_Shmoo *plot_ptr = NULL;

   selectedBgo = plot_matrix->getSelectedBgo();
   if ( selectedBgo )
   {
      row = plot_matrix->getSelectRow();
      col = plot_matrix->getSelectCol();
   }

   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );

   plot_ptr = plot_matrix->get_plot_ptr();
   if (plot_ptr == NULL) {
      establish_context("");
      plot_ptr = plot_matrix->get_plot_ptr();
   }

   axis_ptr = (EVO_Axis *)TR_FindSymbol ( string, EV_AXIS );
   if ( axis_ptr ) {
      fprintf(stderr, "got_cloned_axis EV_TP_NT_STARTBATCH\n");
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      new_axis_ptr = new(BASE_SHMINFO) EVO_Axis( *axis_ptr );
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                      // Note that we're sort of hacking this but, we want the flow tool
                                                      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

      int axis_index = plot_matrix->get_axis_index(row);
      if (axis_index == -1) {
// SPR LTXun16501 [dls] Cryptic error message generated by plotDataTool
//         plot_ptr->SetAxis(plot_ptr->GetNumAxes(), new_axis_ptr);
         plot_ptr->InsertAxis(plot_ptr->GetNumAxes(), new_axis_ptr);
// end SPR LTXun16501 [dls]
      }
      else {
         plot_ptr->SetAxis(axis_index, new_axis_ptr);
      }
   }
   XtFree ( string );
   plot_matrix->configure_object_matrix();
   plot_matrix->update();
   plot_matrix->draw_list();

}

void
got_cloned_axis2 ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{

    SharedMemory::lock shmLock;
    char *string=NULL;
    int row=0, col=0;
    bgo_frame *selectedBgo = NULL;
    EVO_Axis *axis_ptr = NULL;
    EVO_Axis *new_axis_ptr = NULL;
    UNO_Shmoo *plot_ptr = NULL;

   selectedBgo = plot_matrix->getSelectedBgo();
   if ( selectedBgo )
   {
      row = plot_matrix->getSelectRow();
      col = plot_matrix->getSelectCol();
   }

   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );

   plot_ptr = plot_matrix->get_plot_ptr();
   if (plot_ptr == NULL) {
      establish_context("");
      plot_ptr = plot_matrix->get_plot_ptr();
   }

   axis_ptr = (EVO_Axis *)TR_FindSymbol ( string, EV_AXIS );
   if ( axis_ptr ) {

      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
      XFlush(gcm->get_display());            // now flush that message out quickly

      new_axis_ptr = new(BASE_SHMINFO) EVO_Axis( *axis_ptr );
      EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
      EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                      // Note that we're sort of hacking this but, we want the flow tool
                                                      // to reread the subflow when this message is recieved
      XFlush(gcm->get_display());            // now flush that message out quickly

      int axis_index = plot_matrix->get_axis_index(row);
      if (axis_index == -1) {
         plot_ptr->InsertAxis(plot_ptr->GetNumAxes(), new_axis_ptr);
      }
      else {
         plot_ptr->InsertAxis(axis_index, new_axis_ptr);
      }
   }
   XtFree ( string );
   plot_matrix->configure_object_matrix();
   plot_matrix->update();
   plot_matrix->draw_list();

}

const char *EnumToName ( EVO_PatSetup::PinDirection wft_dir )  // utility stuff 10-3-95 VG
{
    switch (wft_dir)
    {
    case  EVO_PatSetup::Drive: return ( (const char*)"Drive" );
      case  EVO_PatSetup::Compare: return ( (const char*)"Compare" );
      case  EVO_PatSetup::BiDirect: return ( (const char*)"BiDirect" );
    }
    return((const char*) "Unknown");
}


char *decompose_filter_left( const char* filter_string ) // returns the stuff before the '-'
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

char *decompose_filter_right( const char* filter_string ) // the right side is the cpgid name ???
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
//            EV_Comm *new_comm = new(BASE_SHMINFO) EV_Comm (WindowID); //create a new EV_Comm object
//            new_comm->set_tool_name (EVC_vary); // changed to enum instead of name, 10-19-94 VG
//            new_comm->set_custom_dtype (EV_EXPR);
//            new_comm->set_custom_data (expr_to_vary);
//            new_comm->spawn_child_no_obj ();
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
        if (  expr_comm->examine_object( expr_to_vary ) )
            set_watch_cursor();
   }
}

