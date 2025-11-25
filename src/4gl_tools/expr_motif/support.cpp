////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#define GRAPH_LABEL_WIDTH 4
#define MAX_EXPRS 129
#define ARRAY0 0

#include <tool_globals.hxx>
#include <Xm/PanedW.h>
#include "PrivacyEnum.h"
#include "4gl/privacy_wrappers/IsDisplayAccessAllowed.h"

Dimension array_height = 400;
Dimension var_height = 118;
//ev_ArrayCoordinate coordx;

extern Widget AppShell; /* The Main Application Shell */
extern Widget Shell000;
extern double global_max, global_min;
extern double userMin, userMax;
extern char userUnits[20];
extern int keepUserValues;
extern int useUserAnnotation;
extern ev_ExprTransport_duh *expr_stack[MAX_EXPRS]; // used for expression "views" 5-15-97 VG
extern int userDataPoints; // LTXtr11724 add user selectable initial number of data points to display. 7-9-97 VG

void set_header ( char* string, char *result_title = NULL );
void set_footer ( char* string );
const char *get_expr_index_units();
const char *get_expr_value_units();
void get_expr_index_values( float *quanta, float *offset );
void set_message ( const char *string ); // 1-23-97 VG happy bday, Roger
void reprogram_y_axis (); // zoom on the height 2-9-98 VG
void make_uif_current( char *result_title = NULL );
void setup_ploty_axis ( char *units_name, double dmin, double dmax );
void insert_single_value_expression ( char* string ); // in callbacks.cxx 6-23-98 VG
void reset_elog(); // in callbacks.cxx 6-23-98 VG
void zero_dimensions();  // 12-16-98 VG
int get_scale_coord ( int coord_number ); // 12-16-98 VG
int get_ui_pin_list ( int pgid, char_list_xt *contents, int indent ); // 69022 09-14-2004 MEM
int add_an_expr_ptr ( Expr *expr_ptr );
double fix ( double value );

void zap_expr_stack() // 5-15-97 VG
{
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "zap_expr_stack" );
    SharedMemory::lock shmLock;
    for ( int ex = 0; ex < MAX_EXPRS; ex ++)
    {
        if ( ex > 0 && expr_stack[ex] != NULL )
            delete expr_stack[ex];
	expr_stack[ex] = NULL;
    }
    // cleanup the views dialog too ?
}

// 94605 11-03-2004 Atul
void unjam_expr()
{
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "unjam_expr (): ENTER" );
    SharedMemory::lock shmLock;
    //cleanup views
    for ( int ex = 0; ex < MAX_EXPRS; ex ++)
    {
        if ( ex > 0 && expr_stack[ex] != NULL )
	{
            delete expr_stack[ex];
	    expr_stack[ex] = NULL;
	}
    }
    // If Initial Expression exist, load that.
    Expr *old_holder = expr_holder;
    if ( expr_holder != NULL )  expr_holder = NULL;
    if( expr_stack[0] != NULL)
    {
	Expr *expr_ptr = expr_stack[0]->GetExpr ();
	expr_holder = expr_ptr;
        add_an_expr_ptr ( expr_ptr );
	if ( expr_holder != old_holder ) zero_dimensions();
        make_uif_current();
    }
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "unjam_expr (): EXIT");
}


ExprAttributeType radio_to_exprt ( int number )
{
    switch ( number )
    {
      case 0:  return (EXPR_TOOL_EXPR );
      case 1:  return (EXPR_ANCESTORS);
      case 2:  return (EXPR_DESCENDENTS);
      case 3:  return (EXPR_MULTI_VALUED);
      case 4:  return (EXPR_CONSTANT);
      case 5:  return (EXPR_ERROR);
      case 6:  return (EXPR_VOLATILE_EXPR);
      case 7:  return (EXPR_JAMMED);
      case 8:  return (EXPR_DEFINED_MULTI_VALUED);
      case 9:  return (EXPR_RUN_TIME_VARIANT);
      default : return (EXPR_TOOL_EXPR);
    }
}

int exprt_to_radio ( ExprAttributeType mode )
{
    switch ( mode )
    {
      case EXPR_TOOL_EXPR: return 0;
      case EXPR_ANCESTORS: return 1;
      case EXPR_DESCENDENTS: return 2;
      case EXPR_MULTI_VALUED: return 3;
      case EXPR_CONSTANT: return 4;
      case EXPR_ERROR: return 5;
      case EXPR_VOLATILE_EXPR: return 6;
      case EXPR_JAMMED: return 7;
      case EXPR_DEFINED_MULTI_VALUED: return 8;
      case EXPR_RUN_TIME_VARIANT: return 9;
      default : return 0;
    }
}

// 69022 09-14-2004 MEM
boolean GetToggle( Widget w)
{
    boolean bSet = FALSE;

    XtVaGetValues(w, XmNset, &bSet, NULL);
    return bSet;
}

// 69022 09-14-2004 MEM
void SetToggle( Widget w, boolean bSet)
{
    XtVaSetValues(w, XmNset, bSet, NULL);
}


void fill_expr_values()
{
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "fill_expr_values()" );
    XmListDeleteAllItems ( valueList );
    XmListDeleteAllItems ( valList );
    if ( expr_holder != NULL )
    {
        char msite[80];
        int count =0, i = 0;
        char_list_xt *Items = NULL;
        SharedMemory::lock shmLock;
        Items = new char_list_xt ( 1, 80 );
        // 69022 09-14-2004 MEM -begin
        if ( expr_holder->GetFundementalType() != EXPR_PIN) {
            SetToggle(showPinsToggleButton,False);
            SetToggle(sortTogglePin,False);
            XtSetSensitive(showPinsToggleButton, False);
            XtSetSensitive(sortTogglePin, False);
        }
        else {
            XtSetSensitive(showPinsToggleButton, True);
            if (GetToggle(showPinsToggleButton)) {
                XtSetSensitive(sortTogglePin, True);
            }
            else {
                XtSetSensitive(sortTogglePin, False);
            }
        }// 69022 09-14-2004 MEM -end
        if ( expr_holder->IsStatusFlagSet(MULTI_VALUED) )
        {
            // 69022 09-14-2004 MEM
            if ( expr_holder->GetFundementalType() == EXPR_PIN && GetToggle(showPinsToggleButton)) {
                i = 0;
                Items->clear_list();
                for ( count = 1; count <= EV_CURTP->GetLoadedSites().GetMaxSite(); count++ )
                {
                    sprintf ( msite, "(Site%2d)", count);
                    i = Items->list_length()< 0? 0: Items->list_length();
                    Items->set_entry ( i, msite );

                    EV_Pgid pgid = expr_holder->GetPgid(count);
                    get_ui_pin_list ( int(pgid), Items, 1 );
                }
                i = Items->list_length ();
            }
            else {
                for ( count = 1; count <= EV_CURTP->GetLoadedSites().GetMaxSite(); count++ )
                {
                    sprintf ( msite, "(Site%2d) %s %s",
                              count,
                              EV_NS(expr_holder->GetValueConst(NATURAL_FORMAT, count)),
                              EV_NS(expr_holder->NeedsEval(count) ? "(NeedsEval)" : ""  ));
                    Items->set_entry ( i++, msite );
                }
            }
        }
        else // monolithic value
        {

            //EXPR_PIN 69022 09-14-2004 MEM
            if (expr_holder->GetFundementalType() == EXPR_PIN && GetToggle(showPinsToggleButton)) {
                EV_Pgid pgid = expr_holder->GetPgid();
                Items->clear_list();
                get_ui_pin_list ( int(pgid), Items, 0 );
                i = Items->list_length ();
            }

            else {
                const char *value_str = expr_holder->GetValueConst(NATURAL_FORMAT);
                if ( value_str )  Items->set_entry ( i++, value_str );
                else Items->set_entry ( i++, "<no value>" );
            }
        }
        XmListAddItems ( valueList, Items->create_string_table(), i, 0 );
        XmListAddItems ( valList, Items->create_string_table(), i, 0 );
        delete Items;
    }
}


void fill_local_attributes()
{
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "fill_local_arttibutes()" );
    XmListDeleteAllItems ( attributeList );
    XmListDeleteAllItems ( attrList );
    if ( expr_holder != NULL )
    {
        int i = 0;
        char_list_xt *Items = NULL;
        SharedMemory::lock shmLock;
        Items = new char_list_xt ( 1, 80 );
        if ( expr_holder->IsStatusFlagSet (JAMMED) ) Items->set_entry ( i++, "Jammed");
        if ( expr_holder->IsStatusFlagSet (JAM_ONLY) ) Items->set_entry ( i++, "JamOnly");
        if ( expr_holder->IsStatusFlagSet (NEEDS_EVAL) ) Items->set_entry ( i++, "NeedsEval");
        if ( expr_holder->IsStatusFlagSet (VOLATILE_EXPR) ) Items->set_entry ( i++, "Volatile");
        if ( expr_holder->IsStatusFlagSet (NEEDS_PARSE) ) Items->set_entry ( i++, "NeedsParse");
        if ( expr_holder->IsStatusFlagSet (BAD_STRING) ) Items->set_entry ( i++, "BadString");
        if ( expr_holder->IsStatusFlagSet (UNRESOLVED) ) Items->set_entry ( i++, "Unresolved");
        if ( expr_holder->IsStatusFlagSet (RUN_TIME_VARIANT) ) Items->set_entry ( i++, "RunTimeVariant");
        if ( expr_holder->IsStatusFlagSet (CYCLE_MARK) ) Items->set_entry ( i++, "CycleMark");
        if ( expr_holder->IsStatusFlagSet (ATTRIBUTE_MARK) ) Items->set_entry ( i++, "AttributeMark");
        if ( expr_holder->IsStatusFlagSet (EXPR_STATUS_SPARE1) ) Items->set_entry ( i++, "Spare1");
        if ( expr_holder->IsStatusFlagSet (FIXED_TYPE) ) Items->set_entry ( i++, "FixedType");
        if ( expr_holder->IsStatusFlagSet (OUTPUT_EXPR) ) Items->set_entry ( i++, "Output");
        if ( expr_holder->IsStatusFlagSet (FORCE_PUBLIC_DISPLAY) ) Items->set_entry ( i++, "ForcePublic");
        if ( expr_holder->IsStatusFlagSet (REDUCIBLE) ) Items->set_entry ( i++, "Reducible");
        if ( expr_holder->IsStatusFlagSet (SYSTEM_DEFINED_TYPE) ) Items->set_entry ( i++, "SysDefinedType");
        if ( expr_holder->IsStatusFlagSet (SYSTEM_DEFAULTED_VALUE) ) Items->set_entry ( i++, "SysDefaultValue");
        if ( expr_holder->IsStatusFlagSet (FIXED_VALUE) ) Items->set_entry ( i++, "FixedValue");
        if ( expr_holder->IsStatusFlagSet (HAS_POUND) ) Items->set_entry ( i++, "HasPound");
        if ( expr_holder->IsStatusFlagSet (LIMITED_PERSISTANCE) ) Items->set_entry ( i++, "Ltd Persistance");
        if ( expr_holder->IsStatusFlagSet (JAMMED_TYPE) ) Items->set_entry ( i++, "JammedType");
        if ( expr_holder->IsStatusFlagSet (REDUCE_MARK) ) Items->set_entry ( i++, "ReduceMark");
        if ( expr_holder->IsStatusFlagSet (HAS_ASSIGN_TO) ) Items->set_entry ( i++, "HasAssignTo");
        if ( expr_holder->IsStatusFlagSet (HAS_VALUE_REF) ) Items->set_entry ( i++, "HasValueRef");
        if ( expr_holder->IsStatusFlagSet (EVAL_CYCLE_MARK) ) Items->set_entry ( i++, "EvalCycleMark");
        if ( expr_holder->IsStatusFlagSet (DEFINED_MULTI_VALUED) ) Items->set_entry ( i++, "DefinedMultiValued");
        if ( expr_holder->IsStatusFlagSet (MULTI_VALUED) ) Items->set_entry ( i++, "MultiValued");
        if ( expr_holder->IsStatusFlagSet (INHERITED) ) Items->set_entry ( i++, "Inherited ");
        XmListAddItems ( attributeList, Items->create_string_table(), i, 0 );
        XmListAddItems ( attrList, Items->create_string_table(), i, 0 );
        delete Items;
    }
}

void fill_the_box_feel_the_joy ( Widget dialog, int tofill )
{
    TR_DEBUG2 ( EXPR_TOOL, BIT_9, 0, "fill_the_box_feel_the_joy ( 0X%X, %d)", dialog, tofill );
    Widget list = XmSelectionBoxGetChild ( dialog, XmDIALOG_LIST );
    XmListDeleteAllItems ( list );
    if ( expr_holder != NULL )
    {
        int num = 0;
        Expr *ee = NULL;
        char_list_xt *Items = NULL;
        SharedMemory::lock shmLock;
        switch ( tofill )
        {
          case 0: num = expr_holder->NumberDirectAncestors(); break; // ancestors
          case 1: num = expr_holder->NumberDirectDescendents(); break; // decendents
            // case 2:  break; // backlinks are obsolete !
          case 3: num = expr_holder->NumNames(); break; // names
          default : num = 0;
        }
        if ( num > 0 )
        {
            Items = new char_list_xt ( 2, 80 );
            for ( int i = 0; i <num; i++ )
            {
                if ( tofill == 3 )
                {
                    Items->set_entry ( i, expr_holder->GetName( i, ev_True ) );
                }
                else
                {
                    switch ( tofill )
                    {
                      case 0:  ee = expr_holder->GetDirectAncestor (i); break;// ancestors
                      case 1:  ee = expr_holder->GetDirectDescendent (i); break; // decendents
                        //       case 2:  ee = expr_holder->GetBackLink (i); break; // backlinks
                      default : ee = NULL;
                    }
                    if ( ee ) Items->set_entry ( i, ee->GetName () );
                    else Items->set_entry ( i, "<no object present>" );
                }
            }
            XmListAddItems ( list, Items->create_string_table(), num, 0 );
            delete Items;
        }
    }
}

////////////////////////////////////////////////////////////////////////////
//
//   Expr Array Stuff
//
////////////////////////////////////////////////////////////////////////////
void dump_datasets()
{
  int nn=0;
  for ( nn=0; nn<256; nn++ )
    {
      sci_list_ref[nn].x_array = NULL;
      sci_list_ref[nn].y_array = NULL;

      if ( sci_list_ref[nn].name)
	free ((char*) sci_list_ref[nn].name);
      sci_list_ref[nn].name = NULL;

      if ( sci_list_ref[nn].num >= 0 )
	{
	  SciPlotListDelete( graph, sci_list_ref[nn].num );
	  sci_list_ref[nn].num = -1;
	}
    }
}

void visualize_array()
{
  if ( array_view_mode == MODE_VIEW_GRAPH ||  array_view_mode == MODE_VIEW_BARS )
    {
      XtUnmanageChild ( spreadsheetTop );
      XtSetSensitive( plotScrollBar, True );
      XtSetSensitive( allButton, True );
      XtSetSensitive( zoomOutButton, True );
      XtSetSensitive( zoomInButton, True );
      XtManageChild ( graph );
      SciPlotUpdate( graph ); // flush every thing ?
    }
  else if ( array_view_mode == MODE_VIEW_SHEET )
    {
      XtUnmanageChild ( graph );
      XtSetSensitive( plotScrollBar, False );
      XtSetSensitive( allButton, False );
      XtSetSensitive( zoomOutButton, False );
      XtSetSensitive( zoomInButton, False );
      XtManageChild ( spreadsheetTop );
      text_array->update();
      text_array->draw_list();
    }
}

void fix_main_uif () // look at what is managed or not, and resize if necessary.. 2-10-98 VG
{
  Dimension xheight = 140; //  base size...

  if ( XtIsManaged (valueAttributeForm) ) // this is kickin, initially 118
      xheight += var_height;

  if ( XtIsManaged ( arrayForm ) ) // this is kickin, initially 400
      xheight += array_height;

  XtVaSetValues ( XtParent(mainWindow), XmNheight, xheight, NULL );
  XtManageChild(XtParent( mainWindow) );
}

void expand_main_uif()
{
  if ( XtIsManaged(valueAttributeForm) )
    XtVaGetValues ( valueAttributeForm, XmNheight, &var_height, NULL ); // get size...
  XtManageChild ( arrayForm );
  fix_main_uif ();
}

void contract_main_uif ()
{
  if ( XtIsManaged(valueAttributeForm) )
    XtVaGetValues ( valueAttributeForm, XmNheight, &var_height, NULL ); // get size...
  XtVaGetValues ( arrayForm, XmNheight, &array_height, NULL ); //get size...
  XtUnmanageChild ( arrayForm );
  fix_main_uif ();
}

void size_data_container ( int num )
{
  int nn=0;
  dump_datasets(); // remove old crap

  sci_list_ref[ARRAY0].x_array = new double [ num ];
  sci_list_ref[ARRAY0].y_array = new double [ num ];  //SCIPLOT data collection
  for ( nn=0; nn<num; nn++ )
    {
      sci_list_ref[ARRAY0].x_array[nn] = (double)nn;
      sci_list_ref[ARRAY0].y_array[nn] = TR_NO_FLOAT;
    }
  global_min = TR_NO_FLOAT;
  global_max = TR_NO_FLOAT;

  text_array->set_dataset ( NULL );

  num_steps = num;
  xlowlimit = 0;
  xhighlimit = num-1;

  range_to = xhighlimit - xlowlimit; // what is the initial range?
  scroll_to = xlowlimit;  // our initial value
  step_value = range_to / (double)num_steps; // our step size

  EVM_position_scrollbar ( plotScrollBar, 0, False );
  EVM_configure_scrollbar ( plotScrollBar, num_steps, (int)range_to/2, 1, (int)range_to/2 );

  SciPlotSetXAutoScale(graph);
  SciPlotSetYAutoScale(graph);
}

void set_data_container ( int nn, double value )
{
  if ( nn == 0 )
    {
      global_min = value;
      global_max = value;
    }
  else
    {
      if ( value > global_max ) global_max = value;
      if ( value < global_min ) global_min = value;
    }
  if ( sci_list_ref[ARRAY0].y_array )
    sci_list_ref[ARRAY0].y_array[nn] = value;
}


////////////////////////////////////////////////////////////////////////////
//
//   Axis scrolling
//
////////////////////////////////////////////////////////////////////////////


void reprogram_x_axis ()
{

}


void zoom_data_in()
{
  range_to *= 0.8;

  // void EVM_configure_scrollbar ( scrollbar, int maximum, int slider_size, int step_size, int page_size );
  if ( num_steps < 1 ) num_steps = 1;

  EVM_configure_scrollbar ( plotScrollBar, num_steps, (int)range_to/2, 1, (int)range_to/2);
  SciPlotSetXUserScale(graph, scroll_to, scroll_to+range_to );
  SciPlotUpdate( graph );
}

void zoom_data_out()
{
  range_to *= 1.2;
  if ( num_steps < 1 ) num_steps = 1;

   // void EVM_configure_scrollbar ( scrollbar, int maximum, int slider_size, int step_size, int page_size );
  EVM_configure_scrollbar ( plotScrollBar, num_steps, (int)range_to/2, 1, (int)range_to/2);

  SciPlotSetXUserScale(graph, scroll_to, scroll_to+range_to );
  SciPlotUpdate( graph );
}

void zoom_data_original()
{
  range_to = num_steps;
  scroll_to = 0;

  if ( num_steps < 1 ) num_steps = 1;
  if ( range_to < num_steps ) range_to = num_steps;
   // void EVM_position_scrollbar ( Widget scrollbar, int position, int fire_callback );
  EVM_configure_scrollbar ( plotScrollBar, num_steps, (int)range_to/2, 1, (int)range_to/2);
  EVM_position_scrollbar ( plotScrollBar, 0, False );
   //  SciPlotSetXUserScale( graph, xlowlimit, xhighlimit );
  SciPlotSetXAutoScale(graph);
  SciPlotUpdate( graph );
}


////////////////////////////////////////////////////////////////////////////
//
//   X Axis programming ( Indexes )
//
////////////////////////////////////////////////////////////////////////////

void setup_plotx_axis ( int npoints, char *, float , float  )
{
  TR_DEBUG0( EXPR_TOOL, BIT_11, 0, "setup_plotx_axis()" );
  SharedMemory::lock shmLock;
  int nn=0, i = 0;
  int steps = 0;
  int initial_step = 0;
  double valuef = 0.0;
  double valuel = 0.0;
  char tmp[2048];
  char tmpstep[2048];
  char local_units[250];
  char *label_name = NULL;
  //  Xrt3dValueLabel xlabel = Xrt3dValueLabel();

  TR_DEBUG0( EXPR_TOOL, BIT_11, 0, "setup_plotx_axis()" );
  if ( expr_holder )
    if ( expr_holder->GetFundementalType() == EXPR_ARRAY )
      {
	ev_ArrayId eArray = expr_holder->GetArrayId( EV_CURTP -> GetDisplayableSite () );
	if ( eArray.IsValid() )
	  {
	    int target_dimension = eArray.GetNumDimensions()-1; // how many weve got...
            // D. Snitily, 8/98 - updated this to get units printed for the new types.
            // Note that PrintUnit returns "" when there are no units.
            sprintf (local_units, "%s", EV_NS(eArray.GetIndexType(target_dimension).PrintUnit()));

	    valuef = eArray.GetIndexDisplayValue( 0, target_dimension);
	    valuel = eArray.GetIndexDisplayValue( npoints, target_dimension);

	    sprintf ( tmpstep, "%s%s", feng ( ( valuel - valuef)/ (double)npoints, 4 ), local_units );

	    if ( local_units[0] != '\0' )
		snprintf ( tmp, sizeof(tmp), "Indexes in %s, %s per step", local_units, tmpstep );
	    else
		snprintf ( tmp, sizeof(tmp), "Index" );

	    XtVaSetValues( graph, XtNxLabel, tmp, NULL);  // transfer to sciplot widget


	    // NOTE : Putting the real values on the x axis has a problem,
	    // if the values get too small, e-13, the widget will draw them
	    // as 0, same effect as the XRT widget, different cause. grrrrr



// 	    // copy the real values into the X index values
// 	    for ( i=0; i<npoints; i++) //label every step
// 	      {
//  		value = eArray.GetIndexDisplayValue(i,target_dimension);
// 		if ( i==0 ) xlowlimit = value; // capture low limit
// 		if ( i==npoints-1 ) xhighlimit = value; // capture low limit
// 		sci_list_ref[ARRAY0].x_array[nn] = value;
// 		//	fprintf ( stderr, "step[%d] = %g\n", i, value );
// 	      }
// 	    range_to = xhighlimit-xlowlimit;
// 	    scroll_to = xlowlimit;
// 	    //  num_steps = num;
// 	    step_value = range_to / (double)num_steps; // our step size

	  }
      }
}

////////////////////////////////////////////////////////////////////////////
//
//   Y Axis programming  ( Values )  ( really the Z axis... )
//
////////////////////////////////////////////////////////////////////////////

void setup_ploty_axis ( char *units_name, double  , double   )
{
  char tmp[2048];

  if ( units_name[0] == '\0' ) sprintf ( tmp, "Values" );
  else sprintf ( tmp, "Values in %s", EV_NS(units_name ));

  XtVaSetValues( graph, XtNyLabel, tmp, NULL);
}

////////////////////////////////////////////////////////////////////////////
//
//   Title, header, footer
//
////////////////////////////////////////////////////////////////////////////

void setup_plot_labeling ( char *title , char *  )
{
  if ( title != NULL )
    XtVaSetValues( graph,
		   XtNplotTitle, title,
		   XtNshowLegend, False,
		   XtNdrawMinor, False,
		   NULL );

  // whack the point markers if the number of indexes > 50
  SciPlotListSetStyle( graph, sci_list_ref[ARRAY0].num,
		       1,
		       xhighlimit > 50 ? XtMARKER_NONE : XtMARKER_CIRCLE,
		       1,
		       XtLINE_SOLID );

}

////////////////////////////////////////////////////////////////////////////
//
//   Update the whole tool, a cinderella story...
//
////////////////////////////////////////////////////////////////////////////

void update_uif_fast()   // in response to EV_GLOBAL_REFRESH 12-2-96 VG
{
  // 129091 executing the program causes expressionTool to hang,
  //move from quick update to actual update...
  make_uif_current();
}

void make_uif_current( char *result_title )
{
  TR_DEBUG2 ( EXPR_TOOL, BIT_9, 0, "make_uif_current(%s) expr_holder = 0x%X", EV_NS(result_title), expr_holder );
  Expr *old_ptr = nullptr;
  SharedMemory::lock shmLock;
  if ( expr_holder == NULL )  // reset screen, clear expr-specific dialogs
    {
      set_motif_text ( objNameText, NULL );
      set_motif_text ( stringText, NULL );
      set_motif_text ( typeText, NULL );
      MotifCommon::SetPrivacyLabel(privacyLabel, false);
    }
  else  // make uif match expr_holder
    {
      old_ptr = expr_holder;
      expr_holder = (stgcore::PrivacyWrappers::IsDisplayAccessAllowed(expr_holder) ? expr_holder : nullptr);
      set_motif_text ( objNameText, old_ptr->GetName () );
      set_motif_text ( stringText, expr_holder ? expr_holder->GetString () : "" );
      set_motif_text ( typeText, expr_holder ? expr_holder->GetString () : "" );
      MotifCommon::SetPrivacyLabel(privacyLabel, old_ptr->GetDerivedPrivacy() == stgcore::Privacy::Private);
    }
  fill_the_box_feel_the_joy ( ancestorBox, 0 );
  fill_the_box_feel_the_joy ( decendentBox, 1 );
  fill_the_box_feel_the_joy ( nameBox, 3 );
  fill_local_attributes();
  fill_expr_values();
  Expr::IsEager() ? EVM_set_radio( lazyBox, 0) : EVM_set_radio( lazyBox, 1);
  EVM_set_radio ( globalAttributesBox, exprt_to_radio ( Expr::GetAttribute() ) );

  ///////////// start of new(er) expr array stuff

  if ( expr_holder && expr_holder->GetFundementalType() == EXPR_ARRAY )
    {
      int extract = 0, points = 0;
      float index_quanta = 1.0, index_offset = 0.0;
      char unit_string[20], title[132];
      int target_dimension = 0;

      ev_ArrayId eArray = expr_holder->GetArrayId( EV_CURTP -> GetDisplayableSite () );
      if ( eArray.IsValid() )
        {
	  expand_main_uif();

	  if ( eArray.GetNumDimensions() >= 2 )
	    {
	      if ( XtIsManaged(dimensionBox ) ) XtCallCallbacks(dimensionBox, XmNmapCallback, NULL);
	      else XtManageChild (dimensionBox);
	    }
	  else if ( XtIsManaged(dimensionBox) )
	    XtUnmanageChild (dimensionBox);

	  ev_ArrayCoordinate citer_run = eArray.GetMaxCoord(); // get max coord
	  target_dimension = eArray.GetNumDimensions(); // how many weve got...
	  //126800 points = eArray.GetNumPoints(target_dimension-1); --HELP
	  points = eArray.GetNumPointsInSite( EV_CURTP->GetDisplayableSite());

	  //129091 ExpressionTool does not display FloatM2D's date per dimension properly
          // points are the problem - it is returning the sum of the number of points
	  // for multiple dimensions.
	  // the HELP above is correct...
	  points = eArray.GetNumPoints(target_dimension-1); //--HELP

	  TR_DEBUG3 ( EXPR_TOOL, BIT_9, 0, "make_uif_current() target_dimension=%d,points=%d,site=%d",
		      target_dimension,points, (int) EV_CURTP->GetDisplayableSite() );

 	  TR_DEBUG5 ( EXPR_TOOL, BIT_9, 0, "make_uif_current() pt1=%d, pt2=%d, pt[0]=%d,pt[1]=%d,pt[2]=%d ",
  		      eArray.GetNumPoints(),eArray.GetTotalNumPoints (),
		      eArray.GetNumPoints(0),  eArray.GetNumPoints(1),  eArray.GetNumPoints(2)  );

	  const ExprType &arrayType = eArray.GetDataType();    // collect local expr array stats
	  const ExprType &indexType = eArray.GetIndexType(target_dimension-1);
	  index_quanta = (float)eArray.GetIndexStep (target_dimension-1).GetValue();
	  index_offset = (float)eArray.GetIndexOffset(target_dimension-1).GetValue();

	  TR_DEBUG2 ( EXPR_TOOL, BIT_9, 0, "make_uif_current() index_quanta=%g, index_offset=%g",
		      index_quanta,index_offset  );

	  size_data_container ( points );   // dispatch, size new data holder

	  // D. Snitily, 8/98 - updated this to get units printed for the new
	  // types. Note that PrintUnit returns "" when there are no units.
	  sprintf ( unit_string, "%s", EV_NS(indexType.PrintUnit() ));

	  setup_plotx_axis ( points, unit_string, index_quanta, index_offset );

	  for ( extract = 0; extract< target_dimension; extract++ ) // retrieve slider values
	    {
	      citer_run.SetCoord( extract, get_scale_coord ( extract ) );
	    }

	  double gotd = 0.0;
	  for ( extract = 0; extract< points; extract++ )
	    {
	      citer_run.SetCoord( target_dimension-1, extract );
	      gotd = eArray.GetDisplayValue( citer_run, EV_CURTP->GetDisplayableSite() );
	      set_data_container ( extract, gotd );
	      TR_DEBUG2 ( EXPR_TOOL, BIT_10, 0, "make_uif_current() sdc( %d,%g )",
			  extract, gotd );
	    }

	  sprintf ( unit_string, "%s", EV_NS( arrayType.PrintUnit() ));
	  sprintf ( userUnits, "%s", unit_string ); // cache user units for re-limiting

	  /// RE LIMIT y axis, with limitations... 2-12-98 VG
	  if ( userMin != TR_NO_FLOAT  ) // check to see if it is higher than lowest min data point
	    {
	      if ( userMin > global_min ) userMin = TR_NO_FLOAT;
	    }
	  if ( userMax != TR_NO_FLOAT  ) // check to see if it is higher than lowest min data point
	    {
	      if ( userMax < global_max) userMax = TR_NO_FLOAT;
	    }

	  setup_ploty_axis ( unit_string,
			     ( userMin != TR_NO_FLOAT  ) ? userMin : global_min,
			     ( userMax != TR_NO_FLOAT  ) ? userMax : global_max );

	  sci_list_ref[ARRAY0].name = strdup ("Array Plot");
	  sci_list_ref[ARRAY0].num = SciPlotListCreateDouble( graph, points,
							      sci_list_ref[ARRAY0].x_array,
							      sci_list_ref[ARRAY0].y_array,
							      sci_list_ref[ARRAY0].name );
	  //get rid of our temp data containers
	  if (sci_list_ref[ARRAY0].x_array ) delete [] sci_list_ref[ARRAY0].x_array;
	  sci_list_ref[ARRAY0].x_array = NULL;

	  if (sci_list_ref[ARRAY0].y_array) delete [] sci_list_ref[ARRAY0].y_array;
	  sci_list_ref[ARRAY0].y_array = NULL;

	  SciPlotUpdate( graph ); // flush every thing ?
	  XtManageChild( graph ); // flush every thing ?

	  text_array->set_expr ( expr_holder );  // let the view objects see the data

	  // sprintf ( title, "Data Array %d Contents", expr_holder->GetIntValue( EV_CURTP -> GetDisplayableSite () ) );
	  if ( expr_holder->GetName () )  sprintf ( title, "%s", EV_NS(expr_holder->GetName () ));
	  else sprintf ( title, "%s", EV_NS(expr_holder->GetString () ));
	  setup_plot_labeling ( title, result_title );

	  if ( userDataPoints != -1 ) // LTXtr11724 add user selectable initial number of data points to display. 7-9-97 VG
	    {
	      int max_points = points;
	      if ( userDataPoints < max_points ) // we will display a subset of the data initially
		{
		  max_points = userDataPoints;
		  // XtVaSetValues(graph, XtNxrt3dXMin, Xrt3dDoubleToArgVal(0),
		  //      XtNxrt3dXMax, Xrt3dDoubleToArgVal( max_points ), NULL );
		  reprogram_x_axis();
		  // add labeling indicating that we are not looking at the whole data set 7-11-97 VG
		  sprintf ( title, "Viewing %d of %d starting at 0", userDataPoints, points  );
		  set_message ( title );
		}
	    }
	  visualize_array(); //enable the current viewing mode display
        }
      else // dont display the graph/spreadsheet combo
	contract_main_uif();
    }
    if (old_ptr != nullptr)
        expr_holder = old_ptr;
}

// 90645 08-10-2004 MEM
void  update_expression_view()
{
    if (XtIsRealized(exprViewsBox))
    {
        Widget list = XmSelectionBoxGetChild ( exprViewsBox, XmDIALOG_LIST );
        XmListDeleteAllItems ( list );
        XmString mess = NULL;
        int doit = 0;
        char buffer[128];
        for ( doit = 0; doit < MAX_EXPRS; doit++ )
        {
            if ( expr_stack[doit] == NULL ) break;
            else
            {
                if ( doit == 0 )
                {
		  mess = XmStringCreateSimple ( (char*)"InitialExpression" );
                }
                //if (expr_stack[ex]->GetName() ) mess = XmStringCreateSimple ((char*)expr_stack[ex]->GetName() );
                else
                {
		  sprintf ( buffer, "Expr%03d %s", doit,  expr_stack[doit]->get_button() ); // 6-24-98 VG
                    mess = XmStringCreateSimple ( buffer );
                }
                XmListAddItem( list, mess, doit+1 );
                XmStringFree ( mess );
            }
        }
    }
}

int add_an_expr_ptr ( Expr *expr_ptr ) // 5-15-97 VG
{
    TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, "add_an_expr_ptr ( expr_ptr = 0x%X ): ENTER", expr_ptr );
    SharedMemory::lock shmLock;
    int ex = 0; // 90645 08-10-2004 MEM
    while ( expr_stack[ex] != NULL && ex < MAX_EXPRS )
    {
        if ( expr_ptr == expr_stack[ex]->GetExpr() ) return ( ex ); // its already in there, we dont need to change the list.
        ex++;
    }
    TR_DEBUG2 ( EXPR_TOOL, BIT_9, 0, "add_an_expr_ptr (expr_ptr = %x ): bounce out at %d", expr_ptr, ex );
    expr_stack[ex] = new(BASE_SHMINFO) ev_ExprTransport_duh();
    expr_stack[ex]->SetExpr( expr_ptr );

    // update views dialog box // 90645 08-10-2004 MEM
    // moved the code that was here to a separate function so that we can update it
    // before it is displayed.... otherwise, there was spotty behavior.
    update_expression_view();

    TR_DEBUG2 ( EXPR_TOOL, BIT_9, 0, "add_an_expr_ptr (expr_ptr = %x ): return %d", expr_ptr, ex);
    return ( ex );
}

extern Widget showNameButton;
void reload_transport ( ev_ExprTransport_duh *transport ) // for use in expr views dialog box.
{
  static char result_string[1024];

  TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, " reload_transport ( ev_ExprTransport = 0x%X )", transport );
  SharedMemory::lock shmLock;
  Expr *old_holder = expr_holder;
  if ( expr_holder != NULL ) expr_holder = NULL;
  if (  transport != NULL )
    if ( transport->GetResult() != NULL )
      {
	expr_holder = transport->GetResult(); // get the result expression
        if ( expr_holder )
	  {
	    if ( expr_holder->GetFundementalType() != EXPR_ARRAY ) // the result is a single value.
	      {
		for ( int i=0; i<1024; i++ ) result_string[i] = '\0';
		if ( XmToggleButtonGetState ( showNameButton ) ) // do button name - expr string thing
		  sprintf ( result_string, "%s = %s",            // 6-23-98 VG ( semicon work )
			    EV_NS( transport->get_button() ),
			    EV_NS ( expr_holder->DisplayCell(ev_ShowValue) ) );
		else
		  sprintf ( result_string, "%s = %s",
			    EV_NS( transport->GetExpr()->GetString() ),
			    EV_NS ( expr_holder->DisplayCell(ev_ShowValue) ) );
		expr_holder = expr_stack[0]->GetExpr();      // show the initial expr
	      	make_uif_current( result_string );           // and give the results in the title.
	      }
	    else
	      {
		if ( expr_holder != old_holder ) zero_dimensions(); // 12-16-98 VG
		make_uif_current();
	      }
	  }
      }
    else if ( transport == expr_stack[0] ) // its the initial transport, display the original expr
      {
	expr_holder = transport->GetExpr();
	if ( expr_holder != old_holder ) zero_dimensions(); // 12-16-98 VG
	make_uif_current();
      }
}

void load_current_expr_ptr (Expr *expr_ptr)
{
    TR_DEBUG1 ( EXPR_TOOL, BIT_9, 0, "load_current_expr_ptr (expr_ptr = 0x%X): ENTER", expr_ptr);
    SharedMemory::lock shmLock;
    Expr *old_holder = expr_holder;
    if ( expr_holder != NULL )  expr_holder = NULL;
    if ( expr_ptr != NULL )
    {
        reset_elog(); // in callbacks.cxx 6-23-98 VG
        zap_expr_stack();
	expr_holder = expr_ptr;
        add_an_expr_ptr ( expr_ptr ); // 5-15-97 VG
	if ( expr_holder != old_holder ) zero_dimensions(); // 12-16-98 VG
        make_uif_current();
    }
    TR_DEBUG0 ( EXPR_TOOL, BIT_9, 0, "load_current_expr_ptr (): EXIT");
}

// 69022 09-14-2004 MEM
// fill in the given contents char_list.
// caller is responsible for creating/destroying the char_list
int get_ui_pin_list ( int pgid, char_list_xt *contents, int indent )
{
    if ( contents == NULL ) return FALSE;

    SharedMemory::lock shmLock;
    int nn = 0, num_pins = ev_PG_Number_Of_Pins(pgid);
    int xpin = 0;
    int starting = contents->list_length()< 0? 0: contents->list_length();

    // temporary sorting list in case we are grouped by site.
    char_list_xt *sortable = new char_list_xt(1, 80 );
    sortable->clear_list();

    // take the contents of the pin group and put it into the sortable
    // charlist.
    for ( nn=0; nn<num_pins; nn++ )
    {
        xpin = ev_PG_Get_Pin ( pgid, nn ); // get a pin
        const char * pin_string = ev_PG_GetPinName(xpin);
        if (pin_string) {
            char * item_string = new char[strlen(pin_string)+(5*indent) + 1];
            sprintf(item_string,"%s%s", indent?"    ":"", pin_string);
            sortable->set_entry (nn, item_string); // stuff our data structure
            delete [] item_string;
        }
    }

    // sort the list of pin groups
    if (GetToggle(sortTogglePin)) sortable->sort_list();

    // copy the sorted pins into the contents list so that the
    // results can be viewable
    for ( nn=0; nn<num_pins; nn++ )
    {
        contents->set_entry (nn+starting, sortable->get_entry(nn));
    }

    delete sortable;
    return TRUE;
}

