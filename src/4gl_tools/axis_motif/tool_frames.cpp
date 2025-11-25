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

#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#include "include/motif_common.hxx"
#include "include/ev_motif_common.hxx"
#include "include/EVO_ParameterVariance.hxx"
#include "include/EVO_ExprVariance.hxx"
#include "include/Axis.hxx"
#include "include/EVO_SpecVariance.hxx"
#endif
#ifndef _tool_globals_hxx_
#include <tool_globals.hxx>
#endif

#ifndef PATTERNGROUP_HXX
#endif

#include <DoubleClick.hxx>

// define ALLOW_RELATIVE_VAR if you want relative variances supported 4-25-96 VG
extern Gcm *gcm;
extern EV_Comm *xspec_comm, *xexpr_comm, *econ_comm, *device_comm, *vary_comm;
static char paste_buffer[4096];
static EVO_Variance *paste_variance = NULL; // LTXtr05865 Cut and Paste do not work in the Axis Tool.

void manage_findparam(Expr *);  // in enVisionInit.cxx


void manage_findpingroup( const char *pins );  // in enVisionInit.cxx
void autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
void manage_findcontext();  // in enVisionInit.cxx 9-18-95 VG
void set_watch_cursor();

void manage_findfilter();  // in enVisionInit.cxx 10-3-95 VG

Time delta_click = 200;

const char *EnumToName ( EVO_PatSetup::PinDirection wft_dir )  // utility stuff 10-3-95 VG
{
    switch (wft_dir)
    {
      case  EVO_PatSetup::Drive: return ( "Drive" );
      case  EVO_PatSetup::Compare: return ( "Compare" );
      case  EVO_PatSetup::BiDirect: return ( "BiDirect" );
    }
    return ("Unknown");
}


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
    return (left_term);
}

const char *decompose_filter_right(const char* filter_string ) // the right side is the cpgid name ???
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
    return (right_term);
}


void vary_expression ( const Expr *expr_to_vary )  // 10-14-95 VG
{
   if ( expr_to_vary != NULL )
   {
       SharedMemory::lock shmLock;  // get semaphore
       ExprFundementalType etype = expr_to_vary->GetFundementalType ();
	 if ( xexpr_comm == NULL ) return;
       if ( etype == EXPR_PIN ) //SPAWN THE DEVICE_TOOL TO LOOK AT PIN EXPRESSIONS
       {
	 if ( device_comm == NULL ) return;
           device_comm->set_custom_dtype (EV_PIN_GROUP_EXPR);
           device_comm->set_custom_data (expr_to_vary);
           device_comm->examine_object ();
	   set_watch_cursor();
       }
    }
// 	 if ( vary_comm == NULL ) return;
// 	 vary_comm->set_custom_data (expr_to_vary);
// 	 vary_comm->spawn_child_no_obj ();
// varytool is obselete ...
	 if ( xexpr_comm == NULL ) return;
           xexpr_comm->examine_object( expr_to_vary );
}

void expr_expression ( const Expr *expr_to_vary )  // 10-14-95 VG
{
   if ( expr_to_vary != NULL )
     {
       SharedMemory::lock shmLock;  // get semaphore
       if (xexpr_comm)
	 if ( xexpr_comm->examine_object( expr_to_vary ) )
	   set_watch_cursor();
     }
}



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
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(HEADING_COLOR ) );  // ro color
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

    //  if ( identity[BGO_SELECT] > 0 )   // its a selected cell
    //    XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_BG]) );  //invert fg/bg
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

row_node *row_list::alloc_node ( EVO_Variance *evo_variance, int header, int obj_index )
{
    TR_DEBUG3( AXIS_TOOL,BIT_11,0,"row_list::alloc_node(0x%X, %d, %d)",evo_variance, header, obj_index  );
    row_node *temp = new row_node ( evo_variance, header, obj_index );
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

void row_list::set_row ( int row, EVO_Variance *var, int header, int obj_index  ) // set row, replace current index contents
{
    TR_DEBUG4( AXIS_TOOL,BIT_11,0," row_list::set_row (%d, 0x%X, %d, %d)",row,var,header,obj_index );
    dealloc_node ( row );
    set_index ( row, (void*)alloc_node(var,header,obj_index) );
}

void row_list::clear_list()       // removes contents ( row_nodes ) in the list
{
    TR_DEBUG0( AXIS_TOOL,BIT_11,0,"row_list::clear_list()");
    for ( int i=0; i<void_ptr_length; i++ )
        dealloc_node(i);
    calculate_internals();
}


EVO_Variance *row_list::get_row_variance( int row )
{
    TR_DEBUG1( AXIS_TOOL,BIT_11,0,"row_list::get_row_variance( %d ) ", row);
    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
        return ( no1->get_var() );
    return NULL;
}

int row_list::get_row_object_index ( int row )
{
    TR_DEBUG1( AXIS_TOOL,BIT_11,0,"row_list::get_row_object_index(%d)", row);
    row_node *no1 = (row_node *)get_index (row);
    if ( no1 )
        return ( no1->get_object_index() );
    return NON_INDEX;
}


int row_list::get_row_status ( int row ) // LTXun04867
{
  TR_DEBUG1( AXIS_TOOL,BIT_11,0," row_list::get_cell_status(%d )", row );
  row_node *no1 = (row_node *)get_index (row);
  if ( no1 )
    return ( no1->get_header_type() );
  return NON_INDEX;
}

int row_list::get_cell_status ( int row, int col )
{
  TR_DEBUG2( AXIS_TOOL,BIT_11,0," row_list::get_cell_status(%d,%d)", row, col);
  int ret = CELL_MENU;

  row_node *no1 = (row_node *)get_index (row);
  if ( no1 )
    {
      if ( no1->get_header_type() == NON_INDEX ) // its a blank row
	{
	  ret = CELL_MENU;
	}
      else if ( no1->get_header_type() >= NON_HEADER ) // is a data row...
	{
	  EVO_Variance *local_var = no1->get_var();
	  if ( local_var )
	    {
	      SharedMemory::lock shmLock; // get semaphore
	      if ( local_var->GetType() == EVO_Variance::PARAMETER ) // parameter variance mapping
		{
		  if ( col == PARAM_TYPE_COL ) ret = CELL_MENU;
		  else if ( col == PARAM_PIN_COL ) ret = PIN_MENU;
		  else if ( col == PARAM_START_COL ) ret = START_MENU;
		  else if ( col == PARAM_STOP_COL ) ret = STOP_MENU;
		  else if ( col == PARAM_INCR_COL ) ret = INCR_MENU;
		  else ret = PARAM_MENU;
		}
	      else if ( local_var->GetType() == EVO_Variance::SPEC )
		{
		  if ( col == SPEC_TYPE_COL ) ret = CELL_MENU;
		  else if ( col == SPEC_PIN_COL ) ret = PIN_MENU;
		  else if ( col == SPEC_START_CONTEXT_COL ) ret = CONTEXT_MENU;
		  else if ( col == SPEC_STOP_CONTEXT_COL ) ret = CONTEXT_MENU;
		  else if ( col == SPEC_REF_PARAM_COL ) ret = PARAM_MENU;
		  else if ( col == SPEC_REF_START_COL ) ret = START_MENU;
		  else if ( col == SPEC_REF_STOP_COL ) ret = STOP_MENU;
		  else ret = CELL_MENU;
		}
	      else if ( local_var->GetType() == EVO_Variance::EXPRESSION )
		{
		  if ( col ==  EXPR_TYPE_COL  ) ret = CELL_MENU;
		  else if ( col == EXPR_PIN_COL  ) ret = PIN_MENU;
		  else if ( col == EXPR_START_COL  ) ret = START_MENU;
		  else if ( col == EXPR_STOP_COL  ) ret = STOP_MENU;
		  else if ( col == EXPR_INCR_COL  ) ret = INCR_MENU;
		  else if ( col == EXPR_ALGORITHM_COL ) ret = ALGORITHM_MENU; // // 134764  06-11-2012
		  else ret = SENDTO_MENU;
		}
#ifdef ALLOW_RELATIVE_VAR
	      else if ( local_var->GetType() == EVO_Variance::RELATIVE )
		{
		  if ( col == REL_TYPE_COL ) ret = CELL_MENU;
		  else if ( col == REL_PIN_COL ) ret = PIN_MENU;
		  else if ( col == REL_START_COL ) ret = START_MENU;
		  else if ( col ==REL_STOP_COL ) ret = STOP_MENU;
		  else if ( col == REL_PARAM_COL ) ret = PARAM_MENU;
		  else if ( col == REL_DIR_COL ) ret = DIRECTION_MENU;
		  else ret = FILTER_MENU;
		}
#endif
	      else // this should be a header
		{
		  ret = -2;
		}
	    }
	  else // this too should be a header ?
	    {
	      ret = -3;
	    }
	}
      else
	{
	  ret = NON_INDEX; // a flake situation
	}
    }
  else
    {
      ret = CELL_MENU;  // return unprogrammed area of the spreadsheet
    }

  return ret;
}

void row_list::set_row_string( int row, int col, const char *string ) // set string for column
{
    TR_DEBUG3( AXIS_TOOL,BIT_11,0,"row_list::set_row_string(%d,%d,%s)", row,col, string);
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
                else if ( col == PARAM_START_COL ) local_var->ChangeStart( string );
                else if ( col == PARAM_STOP_COL ) local_var->ChangeStop(string);
                else if ( col == PARAM_INCR_COL ) local_var->ChangeIncrement(string);
                else if ( col >= PARAM_PARAM_COL ) // return param names... once mike lets us get them...
                {
		    if ( evm_is_spec_param(string) )
		    {
			pv->AddVariableNamed(string, col - PARAM_PARAM_COL);
		    }
		    else
		    {
			set_alert_text("Parameter entered is not valid");
		    }
                }
            }
            else if ( local_var->GetType() == EVO_Variance::SPEC )
            {
                EVO_SpecVariance *sv = local_var->CastToSpecVariance();
                if ( col == SPEC_PIN_COL ) local_var->SetPinFilter( string );
                else if ( col == SPEC_REF_START_COL )  local_var->ChangeStart( string );//sv->SetReferenceStart( string );
                    else if ( col == SPEC_REF_STOP_COL ) local_var->ChangeStop(string); //sv->SetReferenceStop( string );
                else if ( col == SPEC_START_CONTEXT_COL )
                {
                   if ( string == NULL ) sv->SetStartContext( NULL );
                   else
                   {
                       EVO_ExprContext *xcon = ( EVO_ExprContext *)TR_FindSymbol ( string, EV_EXPR_CONTEXT );
                       if ( xcon == NULL ) // try to create it ...
                       {
                           if ( TR_FindSymbol ( string ) == NULL )
                          {
                             EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
                             EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
                             XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

                             // SPR 145836 2013-07-23 MEM I am not wrapping the expression conetext creation of the expression as the
                             // object_new will be ignored by all of the tools and we don't show in this in the TestTool's browser.
                             // if there is no name clash
                             xcon = new(BASE_SHMINFO) EVO_ExprContext ( string );

                             EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
                             EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
                             XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly
                           }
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
                           if ( TR_FindSymbol ( string ) == NULL )
                          {
                             EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
                             EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
                             XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

                            // SPR 145836 2013-07-23 MEM I am not wrapping the pin finder creation of the expression as the
                            // object_new will be ignored by all of the tools and we don't show in this in the TestTool's browser.
                            // if there is no name clash

                             ncon = new(BASE_SHMINFO) EVO_ExprContext ( string );

                             EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
                             EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
                             XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

                           }
                       }
                       if ( ncon )
                         sv->SetStopContext( ncon );
                   }
                }
                else if ( col == SPEC_REF_PARAM_COL )
                {
                    EVO_Parameter *pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM );
                    if ( pa )
                         sv->SetReferenceParameter ( pa );
                }
            }
            else if ( local_var->GetType() == EVO_Variance::EXPRESSION )
            {
                EVO_ExprVariance *ev = local_var->CastToExprVariance();
                if ( col == EXPR_PIN_COL ) local_var->SetPinFilter( string );
                else if ( col == EXPR_START_COL ) local_var->ChangeStart( string );
                else if ( col == EXPR_STOP_COL ) local_var->ChangeStop(string);
                else if ( col == EXPR_INCR_COL )  local_var->ChangeIncrement(string);
                else if ( col == EXPR_ALGORITHM_COL ) ev->ChangeAlgorithm(string); // 10-11-95 VG local_var->ChangeAlgorithm(string);
                else if ( col == EXPR_ALGORITHM_COL ) ev->ChangeAlgorithm(string); // 10-11-95 VG
                else if ( col >= EXPR_SENDTO_COL )
                {
                    if ( string == NULL ) // 10-9-95 VG
                    {
                       local_var->DelVariable ( col - EXPR_SENDTO_COL );
                    }
                    else
                        if ( !local_var->AddVariableNamed( string, col - EXPR_SENDTO_COL )  )
                        {
                            set_alert_text ( "SendTo insert failed." );
                        }
                }
            }
#ifdef ALLOW_RELATIVE_VAR
            else if ( local_var->GetType() == EVO_Variance::RELATIVE )
            {
                EVO_RelativeVariance *rv = local_var->CastToRelativeVariance();
                if ( col == REL_PIN_COL ) local_var->SetPinFilter( string );
                else if ( col == REL_START_COL ) local_var->ChangeStart( string );
                else if ( col == REL_STOP_COL ) local_var->ChangeStop(string);
                else if ( col == REL_PARAM_COL )
                {
                    EVO_Parameter *pa = (EVO_Parameter *)TR_FindSymbol ( string, EV_PARAM );
                    rv->SetParameter( pa );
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
                        EVP_PatternGroup *PG = (EVP_PatternGroup *)TR_FindSymbol (PGName, EV_PATTERN_GROUP);
                        EV_Cpgid cpgid;
                        if (PG == NULL)
                        {
                            cpgid.Allocate(PGName);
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
#endif
        }
    }
}

const char *row_list::get_row_string( int row, int col, int display_mode, int FOR_DEBUG( site ) ) // return string for column
{
    TR_DEBUG4( AXIS_TOOL,BIT_11,0,"*row_list::get_row_string(%d,%d,%d,%d)", row, col,display_mode, site );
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
                if ( col == PARAM_TYPE_COL  ) return ( "Parameter" );  // print varaince "type"
                else if ( col == PARAM_PIN_COL ) return ( local_var->GetPinFilter() );
                else if ( col == PARAM_START_COL ) return (local_var->GetStart((ev_ExprDisplayMode)display_mode) );
                else if ( col == PARAM_STOP_COL ) return (local_var->GetStop((ev_ExprDisplayMode)display_mode) );
                else if ( col == PARAM_INCR_COL ) return (local_var->GetIncrement((ev_ExprDisplayMode)display_mode) );
                else if ( col >= PARAM_PARAM_COL ) // return param names... once mike lets us get them...
                {
                    //                  EVO_Parameter *pa = pv->GetParameter ( col - PARAM_PARAM_COL );
                    //                if ( pa ) return ( (char*)pa->GetName() );
                    return ( local_var->GetVariableName( col - PARAM_PARAM_COL ) );
                }
            }
            if ( local_var->GetType() == EVO_Variance::SPEC )
            {
                EVO_SpecVariance *sv = local_var->CastToSpecVariance();
                if ( col == SPEC_TYPE_COL ) return ( "Spec" );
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
                        return (xecon->GetName() );
                }
            }
            if ( local_var->GetType() == EVO_Variance::EXPRESSION )
            {
                EVO_ExprVariance *ev = local_var->CastToExprVariance();
                if ( col == EXPR_TYPE_COL ) return ( "Expression" );
                else if ( col == EXPR_PIN_COL ) return ( local_var->GetPinFilter() );
                else if ( col == EXPR_START_COL ) return (local_var->GetStart((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_STOP_COL ) return ( local_var->GetStop((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_INCR_COL ) return ( local_var->GetIncrement((ev_ExprDisplayMode)display_mode) );
                else if ( col == EXPR_ALGORITHM_COL ) return ( ev->GetAlgorithm((ev_ExprDisplayMode)display_mode) );
                else if ( col >= EXPR_SENDTO_COL )
                {
                    return ( local_var->GetVariableName( col - EXPR_SENDTO_COL ) );
                }
            }
#ifdef ALLOW_RELATIVE_VAR
            if ( local_var->GetType() == EVO_Variance::RELATIVE )
            {
                EVO_RelativeVariance *rv = local_var->CastToRelativeVariance();
                if ( col == REL_TYPE_COL ) return ( "Relative" );
                else if ( col == REL_PIN_COL ) return (local_var->GetPinFilter() );
                else if ( col == REL_START_COL ) return (local_var->GetStart((ev_ExprDisplayMode)display_mode) );
                else if ( col == REL_STOP_COL ) return ( local_var->GetStop((ev_ExprDisplayMode)display_mode) );
                else if ( col == REL_PARAM_COL )
                {
                    EVO_Parameter *pa = rv->GetParameter ();
                    if ( pa ) return (pa->GetName() );
                }
                else if ( col == REL_DIR_COL )
                {
                   return ( EnumToName ( rv->GetDirection() ) );
                }
                else if ( col >= REL_FILTER_COL )
                {
                    const EV_WFTNameId phil = rv->GetFilter( col - REL_FILTER_COL );
                    if ( phil.GetData() != NULL ) // coded 10-11-95 VG, happy birthday Connie
                    {                             // with help from email from Gerald.
                        char buffer[132];
                        buffer[0] = '\0';
                        const EV_Cpgid &cpgid = phil.GetData()->GetPatternId();
                        sprintf ( buffer, "%s-%s",
                                  EV_NS(phil.GetData()->GetName()),
                                  EV_NS(( cpgid.Valid()) ? cpgid.GetName () : ""  ));
                        return ( buffer );
                    }
                }
            }
#endif
        }
        else if ( no1->get_header_type() > NON_HEADER ) // its a header.
        {
            if ( no1->get_header_type() == PARAM_HEADER ) // param header
            {
                if ( col == PARAM_TYPE_COL  ) return ( "VarianceType" );
                else if ( col == PARAM_PIN_COL ) return ( "Pins" );
                else if ( col == PARAM_START_COL ) return ( "Start" );
                else if ( col == PARAM_STOP_COL ) return ( "Stop" );
                else if ( col == PARAM_INCR_COL ) return ( "Increment" );
                else return ( "Parameter" );
            }
            else if ( no1->get_header_type () == SPEC_HEADER ) // spec header
            {
                if ( col == SPEC_TYPE_COL  ) return ( "VarianceType" );
                else if ( col == SPEC_PIN_COL ) return ( "Pins" );
                else if ( col == SPEC_REF_START_COL ) return ( "Start" );
                else if ( col == SPEC_REF_STOP_COL ) return ( "Stop" );
                else if ( col == SPEC_REF_PARAM_COL ) return ( "Reference Parameter" );
                else if ( col == SPEC_START_CONTEXT_COL ) return ( "Start Context" );
                else if ( col == SPEC_STOP_CONTEXT_COL ) return ( "Stop Context" );
            }
            else if ( no1->get_header_type () == EXPR_HEADER ) // expr header
            {
                if ( col == EXPR_TYPE_COL ) return ( "VarianceType" );
                else if ( col == EXPR_PIN_COL ) return ( "Pins" );
                else if ( col == EXPR_START_COL ) return ( "Start" );
                else if ( col == EXPR_STOP_COL ) return ( "Stop" );
                else if ( col == EXPR_INCR_COL ) return ( "Increment" );
                else if ( col == EXPR_ALGORITHM_COL ) return ( "Algorithm" );
                else return ( "SendTo" );
            }
#ifdef ALLOW_RELATIVE_VAR
            else if ( no1->get_header_type() == RELATIVE_HEADER ) // rel header 10-2-95 VG
            {
                if ( col == REL_TYPE_COL ) return ( "VarianceType" );
                else if ( col == REL_PIN_COL ) return ( "Pins" );
                else if ( col == REL_START_COL ) return ( "Start" );
                else if ( col == REL_STOP_COL ) return ( "Stop" );
                else if ( col == REL_PARAM_COL ) return ( "Parameter" );
                else if ( col == REL_DIR_COL ) return ( "Direction" );
                else return ( "Waveform Filter" );
            }
#endif
        }
    }
    return NULL;
}

Expr *row_list::get_expr ( int row, int col, int reason )
{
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
                if ( col == PARAM_TYPE_COL  ) return ( NULL );  // print varaince "type"
                else if ( col == PARAM_PIN_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
                   return ( (Expr*)local_var->GetPinFilterExpr());
                }
                else if ( col == PARAM_START_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr());
                   if (reason == EXPR_REASON ) expr_expression (local_var->GetStartExpr()  );
                   return ( (Expr*)local_var->GetStartExpr() );
                }
                else if ( col == PARAM_STOP_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr()  );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr()  );
                   return ( (Expr*)local_var->GetStopExpr() );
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
                if ( col == SPEC_TYPE_COL ) return ( NULL );
                else if ( col == SPEC_PIN_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
                   return ( (Expr*)local_var->GetPinFilterExpr());
                }
                else if ( col == SPEC_REF_START_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr());
                   if (reason == EXPR_REASON ) expr_expression (local_var->GetStartExpr()  );
                   return ( (Expr*)local_var->GetStartExpr() );
                }
                else if ( col == SPEC_REF_STOP_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr()  );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr()  );
                   return ( (Expr*)local_var->GetStopExpr() );
                }
                else if ( col == SPEC_REF_PARAM_COL )
                {
                    return ( NULL );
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
                if ( col == EXPR_TYPE_COL ) return (NULL );
                else if ( col == EXPR_PIN_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
                   return ( (Expr*)local_var->GetPinFilterExpr());
                }
                else if ( col == EXPR_START_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr());
                   if (reason == EXPR_REASON ) expr_expression (local_var->GetStartExpr()  );
                   return ( (Expr*)local_var->GetStartExpr() );
                }
                else if ( col == EXPR_STOP_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr()  );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr()  );
                   return ( (Expr*)local_var->GetStopExpr() );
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
                else if ( col == EXPR_ALGORITHM_COL ) return ( (Expr*)ev->GetAlgorithmExpr() ); // 10-11-95 VG
                else if ( col >= EXPR_SENDTO_COL )
                {
                    return (NULL );
                }
            }
#ifdef ALLOW_RELATIVE_VAR
            if ( local_var->GetType() == EVO_Variance::RELATIVE )
            {
                EVO_RelativeVariance *rv = local_var->CastToRelativeVariance();
                if ( col == REL_TYPE_COL ) return (NULL );
                else if ( col == REL_PIN_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetPinFilterExpr() );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetPinFilterExpr() );
                   return ( (Expr*)local_var->GetPinFilterExpr());
                }
                else if ( col == REL_START_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStartExpr());
                   if (reason == EXPR_REASON ) expr_expression (local_var->GetStartExpr()  );
                   return ( (Expr*)local_var->GetStartExpr() );
                }
                else if ( col == REL_STOP_COL )
                {
                   if (reason == EXAMINE_REASON ) vary_expression ( local_var->GetStopExpr()  );
                   if (reason == EXPR_REASON ) expr_expression ( local_var->GetStopExpr()  );
                   return ( (Expr*)local_var->GetStopExpr() );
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
#endif
        }
    }
    return ( NULL );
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


////     #    #     #   ###    #####          ####### ######     #    #     # #######
////    # #    #   #     #    #     #         #       #     #   # #   ##   ## #
////   #   #    # #      #    #               #       #     #  #   #  # # # # #
////  #     #    #       #     #####          #####   ######  #     # #  #  # #####
////  #######   # #      #          #         #       #   #   ####### #     # #
////  #     #  #   #     #    #     #         #       #    #  #     # #     # #
////  #     # #     #   ###    #####  ####### #       #     # #     # #     # #######


axis_frame::axis_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ) // constructor
   : matrix_frame(),
     transaction_count( 0 ),
     commandLine( cmd ),
     vScroll( vsb ),
     hScroll( hsb ),
     dArea( da ),
     menu_control( NULL ),
     local_axis( NULL ),
     rowlist( NULL ),
     local_site( 0 )
{
    TR_DEBUG0( AXIS_TOOL,BIT_19,0,"axis_frame::axis_frame()");
    default_width = 80;
    if( user_widths ) delete [] user_widths; //104427 10-18-2005 MEM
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
    setWidth( -1, 100 );
    setHeight( -1, 1 );
    XtAddCallback ( vsb, XmNvalueChangedCallback, (XtCallbackProc)axis_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( vsb, XmNdragCallback,         (XtCallbackProc)axis_frame::scroll_vert, (XtPointer)this );
    XtAddCallback ( hsb, XmNvalueChangedCallback, (XtCallbackProc)axis_frame::scroll_horiz,(XtPointer)this );
    XtAddCallback ( hsb, XmNdragCallback,         (XtCallbackProc)axis_frame::scroll_horiz, (XtPointer)this);
    XtAddEventHandler ( da, ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
                        | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
                        | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask, False,
                        (XtEventHandler)axis_frame::x_events, (XtPointer)this  );
    XtAddCallback ( cmd, XmNactivateCallback, (XtCallbackProc)axis_frame::command_exec, (XtPointer)this  );
    init_menus();
    local_cols = 40;
    app_cols   = 40;
    local_rows = 40;
    app_rows   = 40;
    rowlist = new row_list();
    setAppSelect( -2, -2 );
    paste_buffer[0] = '\0';
}

axis_frame::~axis_frame() // destructor, clean up everything
{
   TR_DEBUG0( AXIS_TOOL,BIT_19,0,"axis_frame::~axis_frame()");
   if( local_coord ) delete local_coord;
   local_coord = NULL;

   commandLine = NULL;
   vScroll = NULL;
   hScroll = NULL;
   dArea = NULL;

   if( menu_control ) delete menu_control;
   menu_control = NULL;

   local_axis = NULL;

   if( rowlist ) delete rowlist;
   rowlist = NULL;
}

void axis_frame::setWindowExtents ( int width, int height, int update_on_shrink )
{
   TR_DEBUG2 ( AXIS_TOOL, BIT_16, 0,"axis_frame::setWindowExtents ( %d, %d)", width, height );
   if (  window_width > width || window_height > height )
     if ( update_on_shrink )
       draw_list(); // needed because DrawingAreas dont get expose events on shrink 4-15-93
   window_width = width;
   window_height = height;
   local_coord->setLimits ( 0, 0, width+200, height+200 );
   local_coord->setViewportExtents ( width, height );
}

void axis_frame::clearWindow()
{
   TR_DEBUG0( AXIS_TOOL,BIT_16,0,"axis_frame::clearWindow()");
   XClearWindow ( XtDisplay(dArea), XtWindow(dArea) );
}

void axis_frame::simpleConnect()
{
  TR_DEBUG0( AXIS_TOOL,BIT_19,0,"axis_frame::simpleConnect()");
  int arow = -1 , acol = -1, count = 0;
  const Expr *cexpr = NULL;
  for ( count=0; count<cache_length; count++ )
    {
      if ( bgo_cache[count] != NULL )
	if ( bgo_cache[count]->getSafe() == True )
	  {
	    arow = bgo_cache[count]->getAppRow();
	    acol = bgo_cache[count]->getAppCol();
	    //                 if ( arow == -1 )
	    //                     bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
	    if ( get_ui_rowtype ( arow ) > NON_HEADER )
	      bgo_cache[count]->setIdentity( BGO_SELECT_DISABLE, 1 );
	    bgo_cache[count]->labelString ( get_text ( arow, acol, getExprDisplay(), get_site_number() ) );
	    if ( cexpr = get_cell_expr( arow, acol ) )
	      {
		SharedMemory::lock shmLock;
		if ( cexpr->IsAttributeSet() )
		  bgo_cache[count]->setIdentity ( AXIS_BGO_SPECIAL, 1 );
	      }
	  }
    }
}


void axis_frame::DropSiteUpdate ( int xpos, int ypos, int modifier_key ) // user drag and drop 1-6-94 VG
{
   TR_DEBUG0( AXIS_TOOL,BIT_16,0,"axis_frame::DropSiteUpdate ()");
//   SharedMemory::lock shmLock;
   const char *instr = NULL;
   bgo_frame *selectedBgo = NULL;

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
	    set_alert_text ( "Incorrect destination for drag and drop operation" );
            setDragSource ( -2, -2 );  // for drag and drop 1-6-94 VG
            setDropStatus ( False );
            return;
         }
	 if ( (row == udrag_row) && (col == udrag_col) ) {
	    set_motif_text( getCmd(), NULL );
	    set_message_text ( "Mouse Button 2 = Move or Resize Cell, Mouse Button 2 + Control = Copy Operation" );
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

EVO_Axis *axis_frame::get_axis_ptr() { return (local_axis); }  // returns the local spec pointer

evm_multimenu *axis_frame::get_menu()  { return (menu_control); }  // return menu object

void axis_frame::init_menus() // initialize the multimenu for the different columns
{
    TR_DEBUG0( AXIS_TOOL,BIT_16,0,"axis_frame::init_menus()");
    menu_control = new evm_multimenu ( dArea, LAST_MENU ); // the big one, 7-17-93 VG
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( PARAM_MENU, "param", (XtCallbackProc)axis_frame::menu_1 );
    menu_control->add_menu( PIN_MENU, "pin", (XtCallbackProc)axis_frame::menu_2 );
    menu_control->add_menu( START_MENU, "start", (XtCallbackProc)axis_frame::menu_3 );
    menu_control->add_menu( STOP_MENU, "stop", (XtCallbackProc)axis_frame::menu_4 );
    menu_control->add_menu( INCR_MENU,  "incr", (XtCallbackProc)axis_frame::menu_7 );
    menu_control->add_menu( CELL_MENU, "cell", (XtCallbackProc)axis_frame::menu_5 );
    menu_control->add_menu( SENDTO_MENU, "sendto", (XtCallbackProc)axis_frame::menu_6 );
    menu_control->add_menu( CONTEXT_MENU, "context", (XtCallbackProc)axis_frame::menu_9 );
    menu_control->add_menu( DIRECTION_MENU, "direction", (XtCallbackProc)axis_frame::menu_10 );
    menu_control->add_menu( FILTER_MENU, "filter", (XtCallbackProc)axis_frame::menu_11 );
    menu_control->add_menu( ALGORITHM_MENU, "algorithm", (XtCallbackProc)axis_frame::menu_12 ); // 134764  06-11-2012

    menu_control->add_menu_entry( PARAM_MENU, XmTITLE  );      // parameter cell
    menu_control->add_menu_entry( PARAM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( PARAM_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( PIN_MENU, XmTITLE  );        // pin cell
    menu_control->add_menu_entry( PIN_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( PIN_MENU, XmPUSHBUTTON );    // find...
    menu_control->add_menu_entry( PIN_MENU, XmPUSHBUTTON );    // expr...  // 10-9-95 VG
    menu_control->add_menu_entry( PIN_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( PIN_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( PIN_MENU, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry( START_MENU, XmTITLE  );      // start cell
    menu_control->add_menu_entry( START_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // find...  // 10-9-95 VG
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( START_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( STOP_MENU, XmTITLE  );       // stop cell
    menu_control->add_menu_entry( STOP_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );  // find...  // 10-9-95 VG
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // copy
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // paste
    menu_control->add_menu_entry( STOP_MENU, XmPUSHBUTTON );   // cut

    menu_control->add_menu_entry( CELL_MENU, XmTITLE  );       // row actions
    menu_control->add_menu_entry( CELL_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // insert variance 03/18/2015 MEM 157517
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // copy row
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // paste row
    menu_control->add_menu_entry( CELL_MENU, XmPUSHBUTTON );   // cut row

    menu_control->add_menu_entry( SENDTO_MENU, XmTITLE  );     // sendto cell
    menu_control->add_menu_entry( SENDTO_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // find...
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // spec...
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // paste
    menu_control->add_menu_entry( SENDTO_MENU, XmPUSHBUTTON ); // cut


    menu_control->add_menu_entry( CONTEXT_MENU, XmTITLE  );        // spec menu 8-30-95
    menu_control->add_menu_entry( CONTEXT_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // find... // 9-27-95 VG
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // examine...
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // copy
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // paste
    menu_control->add_menu_entry( CONTEXT_MENU, XmPUSHBUTTON );    // cut

    menu_control->add_menu_entry( INCR_MENU, XmTITLE  );      // incr cell
    menu_control->add_menu_entry( INCR_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // find...  // 10-9-95 VG
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // expr...
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // spec...
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( INCR_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( FILTER_MENU, XmTITLE  );      // filter cell   10-3-95 VG
    menu_control->add_menu_entry( FILTER_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // find...
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( FILTER_MENU, XmPUSHBUTTON );  // cut

    menu_control->add_menu_entry( DIRECTION_MENU, XmTITLE  );      // direction  10-3-95 VG
    menu_control->add_menu_entry( DIRECTION_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( DIRECTION_MENU, XmPUSHBUTTON );  // drive
    menu_control->add_menu_entry( DIRECTION_MENU, XmPUSHBUTTON );  // compare
    menu_control->add_menu_entry( DIRECTION_MENU, XmPUSHBUTTON );  // bidir


    menu_control->add_menu_entry( ALGORITHM_MENU, XmTITLE  );      // algorithm cell
    menu_control->add_menu_entry( ALGORITHM_MENU, XmSEPARATOR );
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );  // expr... // 134764  06-11-2012
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );  // copy
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );  // paste
    menu_control->add_menu_entry( ALGORITHM_MENU, XmPUSHBUTTON );  // cut
}

void axis_frame::set_axis_ptr ( EVO_Axis *axis_ptr )  // assign the local spec pointer
{
    if ( local_axis != axis_ptr )
        paste_variance = NULL; // LTXtr05865 Cut and Paste do not work in the Axis Tool.
    local_axis = axis_ptr;
    if ( local_axis )
    {
        SharedMemory::lock shmLock;  // get semaphore
        int xvars = 0, vars = local_axis->GetNumVariances();
        if ( vars > 0 ) xvars = (vars *2) + 10; // at least double the number
            else xvars = 24;

        local_cols = 40;
        app_cols   = 40;
        local_rows = xvars;
        app_rows = xvars;
        TR_DEBUG4( AXIS_TOOL,BIT_19,0,"axis_frame:set_axis_ptr ( 0x%X, %d, %d / %d ) ",
                   axis_ptr, local_cols, local_rows, vars  );
    }
    else
    {
        rowlist->clear_list(); // help with LTXtr06710 Delete operation does not update display of Spread Sheet area.
        paste_variance = NULL; // LTXtr05865 Cut and Paste do not work in the Axis Tool.
        local_cols = 40;
        app_cols   = 40;
        local_rows = 40;
        app_rows   = 40;
        TR_DEBUG0( AXIS_TOOL,BIT_19,0,"axis_frame:set_axis_ptr ( NULL ) "  );
    }
}


void axis_frame::configure_object_matrix ()  // it is suspected the object has changed, re-layout the matrix composition, sbs
{
    if (local_axis)
    {
        TR_DEBUG1( AXIS_TOOL,BIT_19,0,"axis_frame:set_axis_ptr (0x%X ) ", local_axis  );
        int ii = 0;
        int row_counter = 0;
        EVO_Variance::VarianceType last_var = EVO_Variance::PARAMETER;
        EVO_Variance *varx = NULL;

        SharedMemory::lock shmLock;  // get semaphore
        rowlist->clear_list();

        varx = local_axis->GetVariance(0);
        if ( varx ) // install 1st header - if necessary
        {
            last_var = local_axis->GetVariance(0)->GetType();
            if ( last_var == EVO_Variance::PARAMETER )
                rowlist->set_row ( row_counter++, NULL, PARAM_HEADER, NON_INDEX );
            else if (last_var == EVO_Variance::SPEC )
                rowlist->set_row ( row_counter++, NULL, SPEC_HEADER, NON_INDEX );
            else if ( last_var == EVO_Variance::EXPRESSION )
                rowlist->set_row ( row_counter++, NULL, EXPR_HEADER, NON_INDEX );
#ifdef ALLOW_RELATIVE_VAR
            else if ( last_var == EVO_Variance::RELATIVE )
                rowlist->set_row ( row_counter++, NULL, RELATIVE_HEADER, NON_INDEX );
#endif
        }
        for( ii = 0; ii<local_axis->GetNumVariances(); ii++ ) // add in varainces...
        {
            varx = local_axis->GetVariance(ii);
            if ( varx )
            {
                if ( varx->GetType() != last_var ) // new variance type, add new header...
                {
                    last_var = varx->GetType();
                    if ( last_var == EVO_Variance::PARAMETER )
                        rowlist->set_row ( row_counter++, NULL, PARAM_HEADER, NON_INDEX );
                    else if (last_var == EVO_Variance::SPEC )
                        rowlist->set_row ( row_counter++, NULL, SPEC_HEADER, NON_INDEX );
                    else if ( last_var == EVO_Variance::EXPRESSION )
                        rowlist->set_row ( row_counter++, NULL, EXPR_HEADER, NON_INDEX );
#ifdef ALLOW_RELATIVE_VAR
                    else if ( last_var == EVO_Variance::RELATIVE )
                        rowlist->set_row ( row_counter++, NULL, RELATIVE_HEADER, NON_INDEX );
#endif
                }
                rowlist->set_row ( row_counter++, varx, NON_HEADER, ii ); // add in real row info
            }
        }
    }
    else
      rowlist->set_row ( 0, NULL, PARAM_HEADER );

    // install realistic row numbers based on stuff we JUST created 9-1-95 VG
    local_rows = app_rows = rowlist->get_array_length() + 10;

    // fix the scrollbars too.
    EVM_configure_scrollbar ( getVsb(), getLocalRows(), getCreatedRows()-3, // slider size of the scrollbar
                              1,  getCreatedRows()-2 );  // page increment size of scrollbar
    EVM_configure_scrollbar ( getHsb(), getLocalCols(), getCreatedCols() -3, // slider size of the scrollbar
                              1,  getCreatedCols()-2 );  // page increment size of scrollbar
}

int axis_frame::get_object_row ( int ui_row )
{
    if ( rowlist )
        return ( rowlist->get_row_object_index ( ui_row ) );
    return ( NON_INDEX );
}

void axis_frame::set_text ( int row, int col, const char *string, int, int )  // user entered text, or dnd-ed it
{
   TR_DEBUG3( AXIS_TOOL,BIT_17,0,"axis_frame::set_text (%d, %d, %s )", row, col, string );
   if ( rowlist )
   {
       rowlist->set_row_string( row, col, string );
   }
}

const char *axis_frame::get_text ( int row, int col, int dmode, int site )  // display, command line needs the current text
{
   TR_DEBUG2( AXIS_TOOL,BIT_17,0,"axis_frame::get_text (%d, %d )", row, col );
   if ( rowlist )
   {
       return ( rowlist->get_row_string( row, col, dmode, site ) ); // return string for column
   }
    return ( NULL );
}

int axis_frame::get_ui_celltype ( int ui_row, int ui_col ) // returns which menu to use
{
    int ctype = NON_HEADER; // default == its a (potential) data row.
    if ( rowlist ) ctype = rowlist->get_cell_status ( ui_row, ui_col );
    TR_DEBUG3( AXIS_TOOL,BIT_17,0,"axis_frame::get_ui_celltype (%d, %d) = %d", ui_row, ui_col, ctype );
    return ( ctype );
}

int axis_frame::get_ui_rowtype ( int ui_row ) // returns info for graying rows
{
  int ctype = NON_INDEX; // default == its a (potential) data row.
  if ( rowlist ) ctype = rowlist->get_row_status ( ui_row );
  TR_DEBUG2( AXIS_TOOL,BIT_17,0,"axis_frame::get_ui_rowtype (%d) = %d", ui_row, ctype );
  return ( ctype );
}

Expr *axis_frame::get_cell_expr ( int row, int col, int reason )
{
    if ( rowlist )
        return ( rowlist->get_expr ( row, col, reason ) );
    return ( NULL );
}

void axis_frame::scroll_horiz ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    axis_frame *frame = (axis_frame *)client;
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

void axis_frame::scroll_vert ( Widget, XtPointer client, XmScrollBarCallbackStruct *call )
{
    axis_frame *frame = (axis_frame *)client;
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

void axis_frame::x_events ( Widget , XtPointer client, XEvent *event )
{
    axis_frame *frame = (axis_frame *)client;
    bgo_frame *selectedBgo = NULL;
    bgo_frame *lastTh = NULL;
    char string[1024] = "";
    static Time oldtime;

    switch ( event->type )
    {
      case Expose :
        if ( first_expose == False )
        {
            TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0,"axis_frame::x_events(), first_expose == False" );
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
        TR_DEBUG0( AXIS_TOOL,BIT_16,0,"axis_frame::x_events () ConfigureNotify event ");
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
                    if ( DoubleClickAction(event->xbutton.time, oldtime,
		    delta_click) )  // ** HANDLE DOUBLE CLICK ACTION **
                    {
                        // now what, val...
                        selectedBgo->show();  // and process the real selected BGO
                        frame->setAppSelect( selectedBgo->getAppRow(), selectedBgo->getAppCol() );
                        frame->get_cell_expr( selectedBgo->getAppRow(), selectedBgo->getAppCol(), EXAMINE_REASON );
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
                        XmTextReplace( frame->getCmd(), (XmTextPosition)0, XmTextGetLastPosition( frame->getCmd()), string );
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
            TR_DEBUG0( AXIS_TOOL,BIT_16,0,"axis_frame::x_events() ButtonPress 3  event ");
            evm_multimenu *menu = frame->get_menu();
            int column = -1, row = -1, cell_type = LAST_MENU;
            if ( selectedBgo )
	      {
		//                 if ( selectedBgo->setSelect(BGO_QUERY) == 1 ) // was able to set it.
		//                 {
		column = selectedBgo->getAppCol();
		row = selectedBgo->getAppRow();
		//                 }

		cell_type = frame->get_ui_celltype ( row, column );

		if ( cell_type == PARAM_MENU ) menu->popup_menu ( PARAM_MENU, (XButtonPressedEvent*)event );
		else if ( cell_type == PIN_MENU ) menu->popup_menu ( PIN_MENU, (XButtonPressedEvent*)event );
		else if ( cell_type == START_MENU ) menu->popup_menu ( START_MENU, (XButtonPressedEvent*)event );
		else if ( cell_type == STOP_MENU ) menu->popup_menu ( STOP_MENU, (XButtonPressedEvent*)event );
		else if ( cell_type == INCR_MENU ) menu->popup_menu ( INCR_MENU, (XButtonPressedEvent*)event );
		else if ( cell_type == CELL_MENU) menu->popup_menu ( CELL_MENU, (XButtonPressedEvent*)event );
		else if ( cell_type == SENDTO_MENU ) menu->popup_menu ( SENDTO_MENU, (XButtonPressedEvent*)event );
    else if ( cell_type == ALGORITHM_MENU ) menu->popup_menu ( ALGORITHM_MENU, (XButtonPressedEvent*)event ); // 134764  06-11-2012
    else if ( cell_type == CONTEXT_MENU ) menu->popup_menu ( CONTEXT_MENU , (XButtonPressedEvent*)event );
		else if ( cell_type == DIRECTION_MENU) menu->popup_menu ( DIRECTION_MENU, (XButtonPressedEvent*)event );
		else if ( cell_type == FILTER_MENU) menu->popup_menu ( FILTER_MENU, (XButtonPressedEvent*)event );
		else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event ); // LTXun04867
	      }
            else menu->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event ); // LTXun04867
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
                    "axis_frame::x_events(), not handling event type %d ( 0x%X )", event->type, event->type );
        break;
    }
}

void axis_frame::command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * )
{
    axis_frame *frame = (axis_frame*)client;
    int row = frame->getSelectRow();  // returns select obj row
    int col = frame->getSelectCol();  // returns select obj col
    char *str = XmTextGetString(cmd_text);
    frame->set_text ( row, col, str );
    TR_DEBUG3 ( AXIS_TOOL, BIT_16, 0,"axis_frame::command_exec ( %d, %d, %s )", row, col, str );
    if ( frame->selectNextCell() )
    {
        row = frame->getSelectRow();  // returns select obj row
        col = frame->getSelectCol();  // returns select obj col
        XmTextReplace( frame->getCmd(), (XmTextPosition)0,
                       XmTextGetLastPosition( frame->getCmd() ), (char*)frame->get_text( row, col ) );
    }
    frame->update();
    frame->draw_list();
    if ( str ) XtFree ( str );
}


void axis_frame::menu_1 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int  row =0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_1(%d) parameter cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2 :  /* find...  */
        //if ( expr != NULL )
            manage_findparam(expr);
        break;
      case 3 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
	  {
	    if ( evm_is_spec_param(instr) ) // tool handles warning 86643
	      {
		set_watch_cursor();
		xspec_comm = spawn_spec_param ( xspec_comm, XtWindow(frame->getDa()), instr );
	      }
	    else
	      {
		char buffer [1024];
		sprintf ( buffer ,"%s was not found in any spec sheet, SpecTool will not be spawned.", instr );
		set_alert_text ( buffer );
	      }
	  }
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

void axis_frame::menu_2 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0," axis_frame::menu_2 (%d) pin cell", number );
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
      case 3 :  /* expr...  */
        frame->get_cell_expr( row, col, EXPR_REASON );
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

void axis_frame::menu_3 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_3(%d) start cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2: // find...
       // if ( expr != NULL )
            manage_findparam(expr);  // in callbacks.cxx
        break;
      case 3 :  /* Expr... */
        frame->get_cell_expr(row, col, EXPR_REASON );
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
	  if ( evm_is_spec_param(instr) ) // tool handles warning 86643
	    {
	      set_watch_cursor();
	      xspec_comm = spawn_spec_param ( xspec_comm, XtWindow(frame->getDa()), instr );
	    }
	  else
	    {
	      char buffer [1024];
	      sprintf ( buffer ,"%s was not found in any spec sheet, SpecTool will not be spawned.", instr );
	      set_alert_text ( buffer );
	    }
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

void axis_frame::menu_4 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_4 (%d) stop cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2: // find...
        //if ( expr != NULL )
            manage_findparam(expr);  // in callbacks.cxx
        break;
      case 3 :  /* Expr... */
        frame->get_cell_expr(row, col, EXPR_REASON );
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
	  if ( evm_is_spec_param(instr) ) // tool handles warning 86643
	    {
	      set_watch_cursor();
	      xspec_comm = spawn_spec_param ( xspec_comm, XtWindow(frame->getDa()), instr );
	    }
	  else
	    {
	      char buffer [1024];
	      sprintf ( buffer ,"%s was not found in any spec sheet, SpecTool will not be spawned.", instr );
	      set_alert_text ( buffer );
	    }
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

void axis_frame::menu_5 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_5 (%d) row actions", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
    int where_am_i_now = frame->get_object_row ( row ); // get object relative row number

    EVO_Axis *temp_axis = frame->get_axis_ptr();   // get our fave axis object, if present

    TR_DEBUG3( AXIS_TOOL,BIT_2,0,"axis_frame::menu_5 (%d) row actions %d, 0x%X",
               number, where_am_i_now, temp_axis );



    switch ( number )
    {
    case 2 :  /* insert variance */
      {
          if ( temp_axis == NULL )
               autogen_axis(); // when you dont have one and you need one... 5-25-95 VG
          temp_axis = frame->get_axis_ptr();
          if ( temp_axis == NULL ) return; // we'll ignore the world if there is no axis object.

          if ( where_am_i_now == NON_INDEX )
          {
              where_am_i_now = temp_axis->GetNumVariances();
          }
          TR_DEBUG2( AXIS_TOOL,BIT_2,0,"axis_frame::menu_5 (%d) insert row %d", number, where_am_i_now );
          temp_axis ->InsertVariance( where_am_i_now );  // hard code for now...
          temp_axis->AllocVariance ( EVO_Variance::EXPRESSION, where_am_i_now );
          frame->set_axis_ptr ( temp_axis );
          frame->configure_object_matrix();
          frame->update();
          frame->draw_list();
      }
        break;
      case 3 :  /* copy row  */
        {
            if ( temp_axis == NULL ) return; // we'll ignore the world if there is no axis object.

            TR_DEBUG2( AXIS_TOOL,BIT_2,0,"axis_frame::menu_5 (%d) copy row %d", number, where_am_i_now );
            if ( where_am_i_now != NON_INDEX ) // make sure were in an object row, else ignore it.
            {
                if ( where_am_i_now >= 0 ) // LTXtr05865 Cut and Paste do not work in the Axis Tool.
                {
                    EVO_Variance* copier = temp_axis->GetVariance( where_am_i_now );  // get the variance at the row.
                    if ( copier )
                    {
                      EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
                      EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
                      XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

                        // and clone it, make it the paste buffer object
                        EVO_Variance* copyee = EVO_Variance::NewVariance( copier,
									  temp_axis,
									  BASE_SHMINFO );

                        EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
                        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
                        XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

                        if ( copyee )
                        {
                            paste_variance = (EVO_Variance*)copyee; // LTXtr05865 Cut and Paste do not work in the Axis Tool.
                        }
                    }
                }
            }
        }
        break;
      case 4 :  /* paste row   */
        {
            if ( temp_axis == NULL ) return; // we'll ignore the world if there is no axis object.

            TR_DEBUG2( AXIS_TOOL,BIT_2,0,"axis_frame::menu_5 (%d) paste row %d", number, where_am_i_now );
            if ( where_am_i_now < 0 ) // paste in space!
                where_am_i_now = temp_axis->GetNumVariances(); // go to the greatest row # + 1
            if ( paste_variance ) // LTXtr05865 Cut and Paste do not work 6-21-96 VG
            {
                temp_axis->InsertVariance( where_am_i_now, paste_variance );  // and pass it in.

                EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
                EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
                XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

                // we have to create a NEW paste variance, because the Axis object
                // FREAKS OUT if it has the same object in 2 places!!! 6-21-96 VG
                EVO_Variance* newpaster = EVO_Variance::NewVariance( paste_variance,
								     temp_axis,
								     BASE_SHMINFO );

                EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
                EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
                XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

                if ( newpaster )
                {
                    paste_variance = (EVO_Variance*)newpaster; // LTXtr05865 Cut and Paste do not work in the Axis Tool.
                }
                frame->set_axis_ptr ( temp_axis );  // and tell the tool the good news.
                frame->configure_object_matrix();
                frame->update();
                frame->draw_list();
            } // else there is nothing selected to paste
        }
        break;
      case 5 :  /* cut row (delete&squish) */
        {
            if ( temp_axis == NULL ) return; // we'll ignore the world if there is no axis object.

            TR_DEBUG2( AXIS_TOOL,BIT_2,0,"axis_frame::menu_5 (%d) cut row %d", number, where_am_i_now );
            if ( where_am_i_now != NON_INDEX ) // were at a valid object row, were gonna assume its >= 0
            {
                EVO_Variance* copyx = temp_axis->GetVariance( where_am_i_now );
                if ( copyx )  // were only going to stuff the paste buffer with real variances.
                {
                  EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // SPR 145836 2013-07-23 MEM Tell who ever is listening to stop listening
                  EV_CURTP->SetDoNotify(FALSE);          // SPR 145836 2013-07-23 MEM So no other messages are sent
                  XFlush(gcm->get_display());            // SPR 145836 2013-07-23 MEM now flush that message out quickly

                    EVO_Variance* copyeieio = EVO_Variance::NewVariance( copyx,
									 temp_axis,
									 BASE_SHMINFO );

                    EV_CURTP->SetDoNotify(TRUE);          //  SPR 145836 2013-07-23 MEM So no other messages are sent
                    EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);//  SPR 145836 2013-07-23 MEM Tell who ever is listening to START listening
                    XFlush(gcm->get_display());            //  SPR 145836 2013-07-23 MEMnow flush that message out quickly

                    if ( copyeieio )
                    {
                         paste_variance = (EVO_Variance*)copyeieio; // LTXtr05865 Cut and Paste do not work in the Axis Tool.
                    }
                }
                temp_axis->DeleteVariance(where_am_i_now); // dump it, as requested.
                frame->set_axis_ptr ( temp_axis );   // inform the greiving widow.
                frame->configure_object_matrix();
                frame->update();
                frame->draw_list();
            }
        }
        break;
      default:
        break;
    }
}

void axis_frame::menu_6 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_6 (%d) sendto cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2 :  /* find  */
        //if ( expr != NULL )
            manage_findparam(expr);
        break;
      case 3 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
	  if ( evm_is_spec_param(instr) ) // tool handles warning 86643
	    {
	      set_watch_cursor();
	      xspec_comm = spawn_spec_param ( xspec_comm, XtWindow(frame->getDa()), instr );
	    }
	  else
	    {
	      char buffer [1024];
	      sprintf ( buffer ,"%s was not found in any spec sheet, SpecTool will not be spawned.", instr );
	      set_alert_text ( buffer );
	    }
        }
        break;
      case 4 :  /* Copy */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
            sprintf ( paste_buffer, "%s", EV_NS(instr ));
        break;
      case 5 :  /* Paste */
        frame->set_text ( row, col, paste_buffer, 0, frame->get_site_number() );
        frame->update();
        frame->draw_list();
        break;
      case 6 :  /* Cut */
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

void axis_frame::menu_7 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_7 (%d) INCREMENT ", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2: // find...
        //if ( expr != NULL )
            manage_findparam(expr);  // in callbacks.cxx
        break;
      case 3 :  /* Expr... */
        frame->get_cell_expr(row, col, EXPR_REASON);
        break;
      case 4 :  /* Spec... */
        instr = frame->get_text( row, col, (int)ev_ShowExpr, frame->get_site_number() );
        if ( instr )
        {
	  if ( evm_is_spec_param(instr) ) // tool handles warning 86643
	    {
	      set_watch_cursor();
	      xspec_comm = spawn_spec_param ( xspec_comm, XtWindow(frame->getDa()), instr );
	    }
	  else
	    {
	      char buffer [1024];
	      sprintf ( buffer ,"%s was not found in any spec sheet, SpecTool will not be spawned.", instr );
	      set_alert_text ( buffer );
	    }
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

// menu_8 was removed.

void axis_frame::menu_9 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_9(%d) context cell", number );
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
void axis_frame::menu_10 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_10(%d) direction cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
    }
#ifdef ALLOW_RELATIVE_VAR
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
#endif
}
void axis_frame::menu_11 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_11(%d) filter cell", number );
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

// 134764  06-11-2012
void axis_frame::menu_12 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    int row = 0, col = 0;
    std::intptr_t number = reinterpret_cast<std::intptr_t>(client_data);
    SharedMemory::lock shmLock;
    bgo_frame *selectedBgo = NULL;
    axis_frame *frame = (axis_frame*)evm_get_info_pointer ( widget );
    const char *instr = NULL;
    Expr * expr = NULL;

    TR_DEBUG1( AXIS_TOOL,BIT_2,0,"axis_frame::menu_12(%d) start cell", number );
    selectedBgo = frame->getSelectedBgo();
    if ( selectedBgo )
    {
        row = frame->getSelectRow();
        col = frame->getSelectCol();
        expr = frame->get_cell_expr( row, col );
    }
    switch ( number )
    {
      case 2 :  /* Expr... */
        frame->get_cell_expr(row, col, EXPR_REASON );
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

bgo_frame* axis_frame::userCreateBgo()
{
    AxisBgo* return_bgo = new AxisBgo ( local_coord, local_gcm );  // default bgo_frame
     // constructor, when a new type bgo_frame is used, put it's constructor here.
    return_bgo->setIdentity ( BGO_SAFE, False);       // make bgo undisplayable
    return_bgo->setIdentity ( BGO_SELECT_DISABLE, 0); // not disabled
    return_bgo->setIdentity ( BGO_SELECT, 0 );  // unselected
    return_bgo->setIdentity ( AXIS_BGO_MODE , 0);
    return_bgo->setIdentity ( AXIS_BGO_SPECIAL,  0);
    return_bgo->setIdentity ( AXIS_BGO_TRIANGLE, 0);
    return_bgo->setColors ( 4, 0 );
    return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

void axis_frame::update() // 5-4-95 VG
{
   TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0, "ENTER axis_frame::update() " );
   layoutMatrix(); // layout bgos
   simpleConnect();
   TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0, "EXIT axis_frame::update()" );
}

#define GUESSED_MAX 80
void axis_frame::layoutMatrix()
{
   TR_DEBUG4 ( AXIS_TOOL, BIT_16, 0,"ENTER axis_frame::layoutMatrix() matrix is %d x %d window is %d,%d",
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
   TR_DEBUG1 ( AXIS_TOOL, BIT_16, 0,"axis_frame::layoutMatrix() cleared cache, length = %d",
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
                       "axis_frame::layoutMatrix() scrollable col = %d, w = %d, cummW = %d, created = %d, win w = %d",
              column, getWidth ( column ), cumm_width, created_cols, window_width );
           if ( cumm_width > window_width ) break;   //  reached the window edge, bail
       }
   }        ////   -----------------------------------------------------  now we know how many across
   TR_DEBUG1 ( AXIS_TOOL, BIT_16, 0,"axis_frame::layoutMatrix() will create %d columns", created_cols );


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
   TR_DEBUG1 ( AXIS_TOOL, BIT_16, 0,"axis_frame::layoutMatrix() will create %d rows", created_rows );

   cumm_width = 0;
   for ( column = 0; column < created_cols; column++ )  // ----------------------------------------layout the bgos
   {
       cumm_height = 0;
       for ( row = 0; row < created_rows; row++ )
       {
           temp = getBgo( local_bgo_counter );
           if ( temp )
           {
               TR_DEBUG7 ( AXIS_TOOL, BIT_16, 0,"axis_frame::layoutMatrix() setting up bgo 0x%X for %d,%d as %d,%d, %d,%d",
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
   TR_DEBUG0 ( AXIS_TOOL, BIT_16, 0,"EXIT axis_frame ::layoutMatrix()");
}

