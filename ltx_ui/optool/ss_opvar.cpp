//
// Copyright (C) LTX 1998 ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: ss_opvar.cxx
// Created: Jul 20, 1998
// Description:
//   this contains the code for opvars spreadsheet
//   10-01-98   VG    final solution
//   08-10-99   yux   change "delete ol" to "delete [] ol" in function
//                    user_map() to prevent FMM error(and possibly MLK)
//   08-11-99   yux   change a lot of "delete" to "delete []", change all
//                    "new char[len+2]" to "new char[len+1]"


#include <tool_frames.hxx>
#include <Xm/PanedW.h>
#include <Xm/SeparatoG.h>
#include <Xm/Text.h>

#include "xclasslib/shell.hxx"
#include <program.hxx>

// #define DEBUGDUMP  
#define EMPTY_ROW "EMPTY_OPVAR_EXPR_ROW"

enum OpvarButton {
    OpvarOK,
    OpvarApply,
    OpvarDismiss
};

opvar_frame *opvarFrame = NULL;
static Widget opvar_box = NULL;
static ButtonBox* b_box = NULL;
//extern dlog_frame *dlogFrame;

int get_engr_mode(); // in engr_prod.cxx 

void load_spreadsheets() // for program load
{
  if ( opvarFrame ) 
    opvarFrame->program_loaded ( get_engr_mode() );
#if 0
  if ( dlogFrame  )
    dlogFrame->program_loaded ( get_engr_mode() );
#endif
} 

void unload_spreadsheets() // for  program unload
{
  if ( opvarFrame ) 
    opvarFrame->program_unloaded();
  if ( opvar_box )
    if ( XtIsManaged ( opvar_box ) )
      XtUnmanageChild(opvar_box );
#if 0
  if ( dlogFrame  )
    dlogFrame-> program_unloaded();
#endif
}

static void focusto(void *data, XtIntervalId *)
{
  XmProcessTraversal((Widget) data, XmTRAVERSE_CURRENT);
}

// for spreadsheet command line focus
void evm_ProcessTraversal( Widget widget, XmTraversalDirection )
{
  XtAppAddTimeOut(
         XtWidgetToApplicationContext( XtParent(widget)), 
	 0, focusto, widget);
}

void update_opvar_spreadsheet() // LTXun04535 Opvars not being evaluated or updated.
{                               // 10-20-1999 VG 
  if ( opvar_box )
    {
      if ( XtIsManaged ( opvar_box ) )
	{
	  if (opvarFrame )
	    opvarFrame->reget_opvar_data();
	}
    }
}

void change_spreadsheets ( int engr_prod ) // for changes in user mode
{
  if ( opvarFrame )
    {
      if ( engr_prod == True )
	opvarFrame-> program_loaded( OPVAR_ENG_MODE );  
      else opvarFrame-> program_loaded( OPVAR_PROD_MODE  ); 
      opvarFrame->update();
      opvarFrame->draw_list();
    }
}

static void close_box(Widget, XtPointer widget, XtPointer)
{
    XtUnmanageChild((Widget)widget);
}

void dup_opvar_error(const char* str, int existing_row, int attempted_row)
{
  errMgr->issue(ERR_ERROR, "Warning: Attempted to duplicate variable '%s' in row %i.\n\nParameter '%s' already exists in row %i!\n\nPlease choose a unique variable name and try again.\n", \
                str, attempted_row, str, existing_row);

  raise_if_managed(opvar_box);
}

void show_variables_box() // keys to the opvar city.
{
  if ( opvar_box == NULL )
    {
      Arg wargs[11];
      XmString xmstr[2];
      Widget fw = NULL, sw = NULL, omb = NULL, cl = NULL,
	da = NULL, vs = NULL, hs = NULL;
      
      opvar_box = CreateDialogShell(uic_widget, uic_callback_struct->event,
				    "Operator Variables");
      
      b_box = new ButtonBox( opvar_box );
      
      XtVaSetValues( b_box->wBox, XmNbottomAttachment,
		     XmATTACH_FORM, NULL );
      
      if ( XmIsForm ( opvar_box ))
	fw = 
	  XtVaCreateManagedWidget("opvarForm",
				  xmFormWidgetClass, opvar_box,
				  XmNtopAttachment, XmATTACH_FORM,
				  XmNleftAttachment, XmATTACH_FORM,
				  XmNrightAttachment, XmATTACH_FORM,
				  XmNwidth, 640, XmNheight, 400, NULL);
      else 
	fw = 
	  XtVaCreateManagedWidget("opvarForm",
				  xmFormWidgetClass, opvar_box,
				  XmNwidth, 640, XmNheight, 400, NULL);
      
      xmstr[0] = XmStringCreateLtoR(const_cast<char*>("Display"), XmSTRING_DEFAULT_CHARSET);
      Widget mpopup = XmCreatePulldownMenu ( fw, const_cast<char*>("exprPopup"), wargs, 0 );
      Widget buttonx1 = XtVaCreateManagedWidget ( "Expression",
						  xmPushButtonWidgetClass, mpopup, NULL );
      Widget buttonx2 = XtVaCreateManagedWidget ( "Value", 
						  xmPushButtonWidgetClass, mpopup, NULL );
      Widget buttonx3 = XtVaCreateManagedWidget ( "MultiValue",
						  xmPushButtonWidgetClass, mpopup, NULL );
      Widget buttonx4 = XtVaCreateManagedWidget ( "MultiRange",
						  xmPushButtonWidgetClass, mpopup, NULL );
      XtSetArg ( wargs[0], XmNsubMenuId,        mpopup );
      XtSetArg ( wargs[1], XmNtopAttachment,    XmATTACH_FORM );
      XtSetArg ( wargs[2], XmNbottomAttachment, XmATTACH_NONE );
      XtSetArg ( wargs[3], XmNrightAttachment,  XmATTACH_FORM );
      XtSetArg ( wargs[4], XmNleftAttachment,   XmATTACH_NONE );
      XtSetArg ( wargs[5], XmNadjustLast,       False );
      XtSetArg ( wargs[6], XmNlabelString,      xmstr[0] ); 
      omb = XmCreateOptionMenu ( fw, const_cast<char*>("exprOption"), wargs, 7 );
      XtManageChild ( omb );
      XmStringFree( xmstr[0] );
      xmstr[0] = NULL;
      
      cl = 
	XtVaCreateManagedWidget("commandLine", 
				xmTextFieldWidgetClass, fw,
				XmNtopAttachment, XmATTACH_FORM,
				XmNleftAttachment, XmATTACH_FORM,
				XmNrightAttachment, XmATTACH_WIDGET,
				XmNtopOffset, 5,
				XmNleftOffset, 5,
				XmNrightWidget, omb,
				NULL);
      
      sw =
	XtVaCreateManagedWidget("opvarWindow",
				xmScrolledWindowWidgetClass,
				fw,
				XmNscrollingPolicy, XmAPPLICATION_DEFINED,
				XmNscrollBarDisplayPolicy, XmSTATIC,
				XmNvisualPolicy,  XmVARIABLE,
				XmNtopWidget, omb,
				XmNtopAttachment, XmATTACH_WIDGET,
				XmNbottomAttachment, XmATTACH_FORM,
				XmNleftAttachment, XmATTACH_FORM,
				XmNrightAttachment, XmATTACH_FORM,
				XmNtopOffset, 5,
				XmNleftOffset, 5,
				XmNrightOffset, 5,
				XmNshadowThickness, 2,
				NULL);
      
      vs = 
	XtVaCreateManagedWidget("vScrollbar",
				xmScrollBarWidgetClass, sw,
				XmNorientation, XmVERTICAL,
				NULL);
      hs = 
	XtVaCreateManagedWidget("hScrollbar",
				xmScrollBarWidgetClass, sw,
				XmNorientation, XmHORIZONTAL,
				NULL);
      da = 
	XtVaCreateManagedWidget("sDrawingArea",
				xmDrawnButtonWidgetClass, sw,
				XmNmarginHeight, 0,
				XmNmarginWidth, 0,
				XmNshadowThickness, 0,
				XmNwidth, 840,
				XmNheight, 400,
				NULL);
      
      XtVaSetValues( fw,
		     XmNbottomAttachment, XmATTACH_WIDGET,
		     XmNbottomWidget, b_box->wBox, NULL );
      
      XtVaSetValues( opvar_box, XmNdefaultButton, cl, NULL);
      
      if ( gcm == NULL ) create_support_objects( opvar_box );

      opvarFrame = new opvar_frame ( gcm, da, vs, hs, cl, omb, sw, fw ); 
      
      XtAddCallback ( buttonx1, XmNactivateCallback, 
		      (XtCallbackProc)opvar_frame::change_display, (XtPointer)opvarFrame );    
      XtAddCallback ( buttonx2, XmNactivateCallback, 
		      (XtCallbackProc) opvar_frame::change_display, (XtPointer)opvarFrame );    
      XtAddCallback ( buttonx3, XmNactivateCallback, 
		      (XtCallbackProc) opvar_frame::change_display, (XtPointer)opvarFrame );    
      XtAddCallback ( buttonx4, XmNactivateCallback,
		      (XtCallbackProc) opvar_frame::change_display, (XtPointer)opvarFrame );    
      b_box->addButton("Ok", NULL,
		       (XtCallbackProc)opvar_frame::do_spreadsheet_ok,
		       (XtPointer)opvarFrame, true);
      b_box->addButton("Apply", NULL,
		       (XtCallbackProc)opvar_frame::do_spreadsheet_apply,
		       (XtPointer)opvarFrame);
      b_box->addButton("Dismiss", NULL,
		       (XtCallbackProc)close_box, (XtPointer)opvar_box);
      XtAddCallback( opvar_box, XmNmapCallback,
		     (XtCallbackProc)opvar_frame::do_spreadsheet_map,
		     (XtPointer)opvarFrame);
      
      XtManageChild(opvar_box);              // required to guarentee mapping !
      XSync( XtDisplay (opvar_box), False ); // required to guarentee mapping !!
    }
  else if (raise_if_managed(opvar_box))
    return;
  
  XtManageChild(opvar_box);
}

opvar_row::opvar_row() 
{
  display_mode = 0;
  internal_ov.name = NULL;               // name of ov
  internal_ov.value_expression = NULL;   // expression string
  internal_ov.value_value = NULL;        // resolved value
  internal_ov.value_multivalue = NULL;   // expression multivalue
  internal_ov.value_multirange = NULL;   // expression multirange
  internal_ov.comment = NULL;            // comment string
  internal_ov.direction = 0;            // input or output
  internal_ov.mode = 0;                 // eng or production
  internal_ov.internal = 0;             // for internal use only
}

opvar_row::~opvar_row()
{
  if (internal_ov.name ) delete [] internal_ov.name; 
  internal_ov.name= NULL;
  if (internal_ov.value_expression ) delete [] internal_ov.value_expression;
  internal_ov.value_expression = NULL;
  if (internal_ov.value_value ) delete [] internal_ov.value_value;
  internal_ov.value_value = NULL;
  if (internal_ov.value_multivalue ) delete [] internal_ov.value_multivalue;
  internal_ov.value_multivalue = NULL;
  if (internal_ov.value_multirange ) delete [] internal_ov.value_multirange;
  internal_ov.value_multirange = NULL;
  if (internal_ov.comment)  delete [] internal_ov.comment;
  internal_ov.comment = NULL;
  internal_ov.direction = 0;            // input or output
  internal_ov.mode = 0;                 // eng or production
  internal_ov.internal = 0;             // for internal use only 
}

void opvar_row::DebugDump()
{
  fprintf ( stderr, "opvar_row::DebugDump() this = 0x%tX\n", reinterpret_cast<intptr_t>(this) ); // 32_to_64_porting
  fprintf ( stderr, "display_mode = %d\n", display_mode );  
  fprintf ( stderr, "ov name = %s\n", internal_ov.name?internal_ov.name :"");  
  fprintf ( stderr, "ov direction = %d\n", internal_ov.direction );  
  fprintf ( stderr, "ov mode = %d\n", internal_ov.mode );  
  fprintf ( stderr, "ov comment = %s \n", internal_ov.comment?internal_ov.comment :"" );  
  fprintf ( stderr, "ov value_expression = %s \n", internal_ov.value_expression? internal_ov.value_expression :"" );  
  fprintf ( stderr, "ov value_value = %s \n", internal_ov.value_value?internal_ov.value_value :"" );  
  fprintf ( stderr, "ov value_multivalue = %s \n", internal_ov.value_multivalue?internal_ov.value_multivalue :"" );  
  fprintf ( stderr, "ov value_multirange = %s \n", internal_ov.value_multirange?internal_ov.value_multirange :"" );
} 

void opvar_row::reset_row()
{
  if (internal_ov.name ) delete [] internal_ov.name; 
  internal_ov.name= NULL;
  if (internal_ov.value_expression ) delete [] internal_ov.value_expression;
  internal_ov.value_expression = NULL;
  if (internal_ov.value_value ) delete [] internal_ov.value_value;
  internal_ov.value_value = NULL;
  if (internal_ov.value_multivalue ) delete [] internal_ov.value_multivalue;
  internal_ov.value_multivalue = NULL;
  if (internal_ov.value_multirange ) delete [] internal_ov.value_multirange;
  internal_ov.value_multirange = NULL;
  if (internal_ov.comment ) delete [] internal_ov.comment;
  internal_ov.comment = NULL;
  internal_ov.direction = 0;            // input or output
  internal_ov.mode = 0;                 // eng or production
  internal_ov.internal = 0;             // for internal use only 
}

void  opvar_row::set_opvar ( OpVarStruct *ext_ov )
{
  if ( ext_ov )
    {
      internal_ov.direction = ext_ov->direction == 0 ? 0 : 1;
      internal_ov.mode = ext_ov->mode == 0 ? 0 : 1;

      if ( ext_ov->name )
	{
	  if (internal_ov.name ) delete [] internal_ov.name;
	  internal_ov.name = NULL;
	  int len = strlen (ext_ov->name );
	  internal_ov.name = new char[len+1];
	  if ( strcmp (  EMPTY_ROW,ext_ov->name ) != 0 ) // dont copy empty row tag
	    strcpy( internal_ov.name, ext_ov->name );
	}
      if ( ext_ov->comment )
	{
	  if (internal_ov.comment ) delete [] internal_ov.comment;
	  internal_ov.comment = NULL;
	  int len = strlen (ext_ov->comment );
	  internal_ov.comment = new char[len+1];
	  strcpy( internal_ov.comment, ext_ov->comment );
	}
  
      if ( ext_ov->value_expression )
	{
	  if (internal_ov.value_expression) delete [] internal_ov.value_expression;
	  internal_ov.value_expression = NULL;
	  int len = strlen (ext_ov->value_expression);
	  internal_ov.value_expression = new char[len+1];
	  strcpy( internal_ov.value_expression, ext_ov->value_expression );
	}
      if ( ext_ov->value_value )
	{
	  if (internal_ov.value_value) delete [] internal_ov.value_value;
	  internal_ov.value_value = NULL;
	  int len = strlen (ext_ov->value_value );
	  internal_ov.value_value = new char[len+1];
	  strcpy( internal_ov.value_value, ext_ov->value_value );
	}
      if ( ext_ov->value_multivalue )
	{
	  if (internal_ov.value_multivalue) delete [] internal_ov.value_multivalue;
	  internal_ov.value_multivalue = NULL;
	  int len = strlen (ext_ov->value_multivalue );
	  internal_ov.value_multivalue = new char[len+1];
	  strcpy( internal_ov.value_multivalue, ext_ov->value_multivalue );
	}
      if ( ext_ov->value_multirange )
	{
	  if (internal_ov.value_multirange) delete [] internal_ov.value_multirange;
	  internal_ov.value_multirange = NULL;
	  int len = strlen (ext_ov->value_multirange );
	  internal_ov.value_multirange  = new char[len+1];
	  strcpy( internal_ov.value_multirange, ext_ov->value_multirange );
	}
    }
}

void opvar_row::set_parameter( const char *str )
{
  if ( internal_ov.name  )
    {
      delete [] internal_ov.name;
      internal_ov.name  = NULL;
    }
  if ( str )
    {
      int len = strlen (str);
      internal_ov.name = new char[len+1];
      strcpy( internal_ov.name, str );
    }
}

void opvar_row::set_comment( const char *str )
{
  if ( internal_ov.comment )
    {
      delete [] internal_ov.comment;
      internal_ov.comment = NULL;
    }
  if ( str )
    {
      int len = strlen (str);
      internal_ov.comment = new char[len+1];
      strcpy( internal_ov.comment, str );
    }
}

void opvar_row::set_user_mode ( const char *str )
{
  if ( str ) // we only really care what the 1st char is to make
    {        // our decision.
      if ( str[0] == 'p' ||  str[0] == 'P' ) internal_ov.mode = 0;
      else internal_ov.mode = 1;
    }
}


void opvar_row::set_direction  ( const char *str )
{
  if ( str ) // we only really care what the 1st char is to make
    {        // our decision.
      if ( str[0] == 'i' ||  str[0] == 'I' ) internal_ov.direction = 0;
      else internal_ov.direction = 1;
    }
}


void opvar_row::set_expr_expr( const char *str  )
{
  if ( internal_ov.value_expression )
    {
      delete [] internal_ov.value_expression;
      internal_ov.value_expression = NULL;
    }
  if ( str )
    {
      int len = strlen (str);
      internal_ov.value_expression = new char[len+1];
      strcpy( internal_ov.value_expression, str );
    }
}

void opvar_row::set_display_mode ( int value )
{
  display_mode = value;
}

char *opvar_row::get_content( int dmode )
{
  if ( dmode == 1) return internal_ov.value_value;
  else if ( dmode == 2) return internal_ov.value_multivalue;
  else if ( dmode == 3) return internal_ov.value_multirange;
  else if ( dmode == 0) return internal_ov.value_expression;
  else return NULL;
}

char *opvar_row::get_parameter()
{
  return internal_ov.name;
}

char *opvar_row::get_comment()
{
  return internal_ov.comment;
}

char *opvar_row::get_expr_expr()
{
  return internal_ov.value_expression;
}

const char *opvar_row::get_user_mode() 
{ 
  if ( internal_ov.mode == 0 ) return USER_STRING; 
  else return ENGR_STRING; 
}

const char *opvar_row::get_direction() 
{
  if ( internal_ov.direction == 0 ) return DIRECTION_IN; 
  else return DIRECTION_OUT; 
}

int opvar_row::iget_user_mode() { return internal_ov.mode; }

int opvar_row::iget_direction () { return internal_ov.direction; }

opvar_cache::opvar_cache() : pointer_base ()
{
  expr_display = 0;
  engr_mode = 0;
}

opvar_cache::~opvar_cache()
{
  for ( int i=0; i<void_ptr_length; i++ )
    dealloc_row(i);
  expr_display = 0;
  engr_mode = 0;
}

opvar_row *opvar_cache::alloc_row ()
{
  opvar_row *sam = new opvar_row;
  return sam;
}
  
void opvar_cache::dealloc_row ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      opvar_row * temp = (opvar_row *)get_index ( at_index );
      delete temp;
      clear_index ( at_index );
    }
}

void opvar_cache::remove_row ( int this_row )
{
  if ( this_row == -1 ) // remove all rows
    {
      for ( int row = 0; row<void_ptr_length; row++ ) 
	dealloc_row (row );  
    }
  
  if ( get_index ( this_row ) != NULL )
    {
      opvar_row * temp = (opvar_row *)get_index ( this_row );
      delete temp;
    }
  remove_index ( this_row );  // remove, even if its null/empty.
}

void opvar_cache::user_edit ( int row, int col, const char *str ) // user edits some cell.
{
  int current_row, all_rows;
  opvar_row * row_temp;
  char* loc_param = NULL;

  opvar_row *rown = (opvar_row *) get_index(row);
  if ( rown == NULL )
    { 
      set_index ( row, (void*)alloc_row() );
      rown = (opvar_row *) get_index(row);
      calculate_internals(); // update pointer_base stats
    }
  if ( rown )
    {
      if ( col == OPVAR_PARAM ) 
        {
          // Check for and warn on duplicate opvar name attempts
          all_rows = ROW_EXTRA + program->getNumOpVars();
          for(current_row = 0 ; current_row < all_rows ; current_row++)
            {
              row_temp = (opvar_row *)get_index ( current_row );
              if(row_temp)
                {
                  loc_param = row_temp->get_parameter();              
                  if(loc_param && str && (strcmp(loc_param, str)==0) && 
                     (strcmp(str, "")!=0))
                    {
                      dup_opvar_error(str, current_row+1, row+1); // add 1 since 0 is valid
                      return;
                    }            
                }  
            }
          rown->set_parameter( str );          
        }
      else if ( col == OPVAR_CONTENT ) rown->set_expr_expr( str ); 
      else if ( col == OPVAR_DIRECT ) rown->set_direction( str ); 
      else if ( col == OPVAR_UMODE ) rown->set_user_mode( str );  
      else if ( col == OPVAR_COMMENT ) rown->set_comment( str );
    }
}

void opvar_cache::user_apply_ok() // user wants to transfer to OS
{
  int row, num = 0;
  opvar_row *rown = NULL;
  OpVarStruct *row_ovs = NULL;

  contract_array(); // get rid of empties at the end

  for ( row = 0; row<void_ptr_length; row++ ) 
    if ( get_index(row) ) num = row +1; // find the last one valid  if ( num > 0 )  
 
   {       
      row_ovs = new OpVarStruct[num];
      for ( row = 0; row<num; row++ )
	{
	  rown = (opvar_row *)get_index(row);
	  if ( rown )
	    {
	      row_ovs[row].name = strdup(rown->get_parameter()?rown->get_parameter():"");
	      row_ovs[row].value_expression = strdup(rown->get_expr_expr()?rown->get_expr_expr ():"");
	      row_ovs[row].comment = strdup(rown->get_comment()?rown->get_comment():"");
	      row_ovs[row].direction = rown->iget_direction ();
	      row_ovs[row].mode = rown->iget_user_mode ();
	      row_ovs[row].value_value = const_cast<char*>("");
	      row_ovs[row].value_multivalue = const_cast<char*>("");
	      row_ovs[row].value_multirange = const_cast<char*>("");
	      row_ovs[row].internal = 0;
	      rown->reset_row(); // reset it, we wrote it out.
	    }
	  else
	    {
	      row_ovs[row].name = strdup( EMPTY_ROW );  /// make a "real"er empty row...
	      row_ovs[row].value_expression = strdup(" ");
	      row_ovs[row].comment = strdup( " " );
	      row_ovs[row].value_value = const_cast<char*>("");
	      row_ovs[row].value_multivalue = const_cast<char*>("");
	      row_ovs[row].value_multirange = const_cast<char*>("");
	      row_ovs[row].direction = 0;
	      row_ovs[row].mode = 0;
	      row_ovs[row].internal = 0;
	    }
	}
      
#ifdef DEBUGDUMP
      for ( row = 0; row<num; row++ )
	{
	  fprintf ( stderr, " pc [%d] name = %s \n",row, row_ovs[row].name );  
	  fprintf ( stderr, " pc [%d] direction = %d\n",row, row_ovs[row].direction );  
	  fprintf ( stderr, " pc [%d] dmode = %d\n",row,row_ovs[row].mode );  
	  fprintf ( stderr, " pc [%d] comment = %s \n",row,row_ovs[row].comment );  
	  fprintf ( stderr, " pc [%d] value_expression = %s \n",row,row_ovs[row].value_expression );  
	  fprintf ( stderr, " pc [%d] value_value = %s \n",row,row_ovs[row].value_value );  
	  fprintf ( stderr, " pc [%d] value_multivalue = %s \n",row,row_ovs[row].value_multivalue );  
	  fprintf ( stderr, " pc [%d] value_multirange = %s \n\n",row,row_ovs[row].value_multirange );
	}
#endif
      
      program-> setOpVarList( row_ovs, num ); // send it down the line...
      
      for ( row = 0; row<num; row++ ) // dumpit.
	{
	  if ( row_ovs[row].name ) free (row_ovs[row].name) ;  
	  if ( row_ovs[row].comment ) free (row_ovs[row].comment);  
	  if ( row_ovs[row].value_expression ) free (row_ovs[row].value_expression );  
	}
      delete [] row_ovs;
    }
}

void opvar_cache::init_row ( int row, OpVarStruct *row_ov )  // cached data
{
  opvar_row *rown = (opvar_row *) get_index(row);
  if ( rown ) rown->set_opvar ( row_ov );
}

void opvar_cache::user_map() // initialize cache with os data.
{
  int row;
  opvar_row *rown = NULL;
  int rows = program->getNumOpVars(); // get num of opvars thur hijacked api
  OpVarStruct *ol = program->getOpVarList();

  if ( ol )
    { 
      for ( row = 0; row<rows; row++ )
	{
	  if ( ol[row].name && strcmp ( ol[row].name, EMPTY_ROW ) == 0 )
	    set_index ( row, NULL );
	  else 
	    {
	      rown = alloc_row();
	      if ( rown )
		{
		  rown->reset_row(); 
                  rown->set_opvar ( &ol[row] );
		}
	      set_index ( row, (void*)rown ); 
	    }
          if (ol[row].name)                delete [] ol[row].name;
          if (ol[row].comment)             delete [] ol[row].comment;
          if (ol[row].value_expression)    delete [] ol[row].value_expression;
          if (ol[row].value_multirange)    delete [] ol[row].value_multirange;
          if (ol[row].value_multivalue)    delete [] ol[row].value_multivalue;
          if (ol[row].value_value)         delete [] ol[row].value_value;
	}
      //change "delete ol" to "delete [] ol" to prevent FMM error(and possibly MLK)
      delete [] ol;  
      calculate_internals(); // redo stats on pointer base
    }
}

const char *opvar_cache::get_string ( int row, int col, int display_mode ) // spreadsheet gets dataEAL_set_OpVar_list() ov[12] = 

{
  opvar_row *rown = (opvar_row *) get_index(row);
  if ( rown )
    {
      if ( col == OPVAR_PARAM ) return ( rown->get_parameter());
      else if ( col == OPVAR_CONTENT ) return ( rown->get_content (display_mode ));
      else if ( col == OPVAR_DIRECT ) return ( rown->get_direction ());
      else if ( col == OPVAR_UMODE ) return ( rown->get_user_mode ());
      else if ( col == OPVAR_COMMENT ) return ( rown->get_comment () );
    }
  return NULL;
}


int opvar_cache::get_row_umode( int row )
{
  opvar_row *rown = (opvar_row *) get_index(row);
  if ( rown ) return ( rown->iget_user_mode() );
  return ( -1 );
}
  
void opvar_cache::set_expr_display ( int value ) // filters down the current expr display mode
{
  opvar_row *rown = NULL;
  expr_display = value;
  for ( int row = 0; row<void_ptr_length; row++ )
    {
      rown = (opvar_row *) get_index(row);
      if ( rown)
 	rown->set_display_mode ( expr_display );
      // rown->set_content( rown->get_content( expr_display ));
      // rown->set_content( get_os_string(row, OPVAR_CONTENT, expr_display ));
    }
}

char *opvar_cache::get_expr_string ( int row ) // for command line usage, always shows expr string.
{
  opvar_row *rown = (opvar_row *) get_index(row);
  if ( rown )
    {
	return ( rown->get_expr_expr());
    }
  return NULL;
}

void opvar_cache::set_engr_mode ( int value ) // tell if we are in engr or prod mode
{
  engr_mode = value;
}


opvar_frame:: opvar_frame(Gcm *lgcm, Widget da, Widget vsb, Widget hsb, 
	      Widget cmd, Widget omb, Widget win, Widget frame )
{
  opvarWindow = win; // scrolled window
  vScroll = vsb;  // vertical scrollbar
  hScroll = hsb;  // horizontal scrollbar
  dArea = da;     // drawing area
  cmdline = cmd;  // command line text widget
  eDisplay = omb; // expression display mode option menu
  framework = frame; // form widget to contain them all
  paste_buff = NULL;
  program_state = OPVAR_ENG_MODE; //eng mode
  if ( dArea )
    {
      XtVaGetValues (da, XmNfontList, &wfontlist, NULL );

      Dimension width = 0, height = 0;   // window extents
      XtVaGetValues ( dArea, XmNheight, &height, XmNwidth, &width, NULL );
      local_coord = new iCOORD;
      local_coord->swid = XtWindow(dArea);
      local_coord->setScaling ( 1.0, 1.0 );     // scaling
      local_coord->setLimits ( 0, 0, width+200, height+200 );  // viewport origin
      local_coord->setViewportOrigin ( 0, 0 );  // viewport origin
      local_coord->setViewportExtents ( width, height );  // viewport origin
      setWindowExtents ( width, height, False );
    }
  setBgoPointers ( local_coord, lgcm, None );

  setAppRows( ROW_EXTRA + program->getNumOpVars() );
  setLocalRows( ROW_EXTRA + program-> getNumOpVars() );
  setLocalCols(  OPVAR_COLS );
  setWidth(OPVAR_PARAM, 228);
  //   setWidth(0,440);
  setHeight(-1,34);
  setWidth(0,140);
  setWidth(1,100);
  setWidth(2,100);
  setWidth(3,300);
  setWidth(4,300);
  XtAddCallback ( getVsb(), XmNvalueChangedCallback, 
		  (XtCallbackProc) scroll_vert, (XtPointer)this );
  XtAddCallback ( getVsb(), XmNdragCallback, 
		  (XtCallbackProc) scroll_vert, (XtPointer)this );
  XtAddCallback ( getHsb(), XmNvalueChangedCallback, 
		  (XtCallbackProc) scroll_horz, (XtPointer)this );
  XtAddCallback ( getHsb(), XmNdragCallback, 
		  (XtCallbackProc) scroll_horz, (XtPointer)this );
  XtAddCallback ( getCmd(), XmNactivateCallback, 
		  (XtCallbackProc)change_text,(XtPointer)this );
  XtAddEventHandler ( dArea, // catch events OD style
		      ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask| PointerMotionMask
		      | Button3MotionMask | ButtonReleaseMask | ExposureMask 
		      | StructureNotifyMask | EnterWindowMask | LeaveWindowMask | KeyPressMask,
		      False, // handle non-maskable events
		      (XtEventHandler) x_events, 
		      (XtPointer)this );

  menus = new evm_multimenu ( getDa(), 5 );
  menus->set_info_pointer ( (XtPointer)this );
  menus->add_menu ( 0, "parameter", (XtCallbackProc)do_param_menu );
  menus->add_menu_entry( 0, XmTITLE  );      // parameter
  menus->add_menu_entry( 0, XmSEPARATOR );
  menus->add_menu_entry( 0, XmPUSHBUTTON );  // clear
  menus->add_menu_entry( 0, XmPUSHBUTTON );  // cut
  menus->add_menu_entry( 0, XmPUSHBUTTON );  // copy
  menus->add_menu_entry( 0, XmPUSHBUTTON );  // paste
  menus->add_menu_entry( 0, XmPUSHBUTTON );  // insert row
  menus->add_menu_entry( 0, XmPUSHBUTTON );  // delete row
  
  menus->add_menu ( 1, "content" , (XtCallbackProc)do_content_menu );
  menus->add_menu_entry( 1, XmTITLE  );     // content
  menus->add_menu_entry( 1, XmSEPARATOR );
  menus->add_menu_entry( 1, XmPUSHBUTTON );  // clear
  menus->add_menu_entry( 1, XmPUSHBUTTON );  // cut
  menus->add_menu_entry( 1, XmPUSHBUTTON );  // copy
  menus->add_menu_entry( 1, XmPUSHBUTTON );  // paste
  menus->add_menu_entry( 1, XmPUSHBUTTON );  // insert row
  menus->add_menu_entry( 1, XmPUSHBUTTON );  // delete row

  menus->add_menu ( 2, "direction" , (XtCallbackProc)do_direction_menu );
  menus->add_menu_entry( 2, XmTITLE );       // direction
  menus->add_menu_entry( 2, XmSEPARATOR );
  menus->add_menu_entry( 2, XmPUSHBUTTON );  // INPUT
  menus->add_menu_entry( 2, XmPUSHBUTTON );  // OUTPUT

  menus->add_menu ( 3, "umode" , (XtCallbackProc)do_umode_menu );
  menus->add_menu_entry( 3, XmTITLE );       // direction
  menus->add_menu_entry( 3, XmSEPARATOR );
  menus->add_menu_entry( 3, XmPUSHBUTTON );  // PRODUCTION
  menus->add_menu_entry( 3, XmPUSHBUTTON );  // ENGINEERING

  menus->add_menu ( 4, "content" , (XtCallbackProc)do_comment_menu );
  menus->add_menu_entry( 4, XmTITLE  );      // comment
  menus->add_menu_entry( 4, XmSEPARATOR );
  menus->add_menu_entry( 4, XmPUSHBUTTON );  // clear
  menus->add_menu_entry( 4, XmPUSHBUTTON );  // cut
  menus->add_menu_entry( 4, XmPUSHBUTTON );  // copy
  menus->add_menu_entry( 4, XmPUSHBUTTON );  // paste
  menus->add_menu_entry( 4, XmPUSHBUTTON );  // insert row
  menus->add_menu_entry( 4, XmPUSHBUTTON );  // delete row

  update();  // Layout BGOS, see how many will be on screen,
  // then adjust the scroll bars too.
  int slider_size = getCreatedRows()-2;
  if (getCreatedRows() < 2)
    slider_size = 1;
  x_configure_scrollbar(getVsb(), getLocalRows(),
			slider_size, 1, slider_size);
  slider_size = getCreatedCols()-2;
  if (getCreatedCols() < 2)
    slider_size = 1;
  x_configure_scrollbar(getHsb(), getLocalCols(),
			slider_size, 1, slider_size);

  setMoveDirection ( MOVE_DIR_DOWN );
}

opvar_frame::~opvar_frame()
{
  if (paste_buff) delete paste_buff;
  if ( local_coord ) delete local_coord;
  if (menus ) delete menus;
}

void opvar_frame::program_loaded( int prog_mode ) // none, eng or prod...
{
  program_state = prog_mode;
  opvarcache.set_engr_mode ( prog_mode ); // tell opvarcache
  if ( prog_mode == OPVAR_ENG_MODE )// fix menus also
    {
      menus->enable_menu_entry ( 0, 6);  
      menus->enable_menu_entry ( 0, 7);  
      menus->enable_menu_entry ( 1, 6);  
      menus->enable_menu_entry ( 1, 7);  
      menus->enable_menu_entry ( 2, 2);  
      menus->enable_menu_entry ( 2, 3);  
      menus->enable_menu_entry ( 3, 2);  
      menus->enable_menu_entry ( 3, 3);  
      menus->enable_menu_entry ( 4, 6);  
      menus->enable_menu_entry ( 4, 7);  
    }
  else if ( prog_mode == OPVAR_PROD_MODE )
    {
      menus->disable_menu_entry ( 0, 6);  
      menus->disable_menu_entry ( 0, 7);   
      menus->disable_menu_entry ( 1, 6);  
      menus->disable_menu_entry ( 1, 7);   
      menus->disable_menu_entry ( 2, 2);  
      menus->disable_menu_entry ( 2, 3);  
      menus->disable_menu_entry ( 3, 2);  
      menus->disable_menu_entry ( 3, 3); 
      menus->disable_menu_entry ( 4, 6);  
      menus->disable_menu_entry ( 4, 7); 
    }
}

void opvar_frame::program_unloaded()
{
  opvarcache.remove_row (-1);// clear opvarcache
  program_state = OPVAR_NOPROG_MODE;
  update();
  if ( displayable() ) draw_list();
}
  
int opvar_frame::get_row_mode ( int this_row )  // is row tagged prod/eng
{
  return ( opvarcache.get_row_umode (this_row) );
}

bgo_frame* opvar_frame::userCreateBgo()
{
  opBgo *return_bgo = new opBgo ( local_coord, local_gcm, wfontlist );
  return ( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

bgo_frame* opvar_frame::get_frame_bgo(int row, int col)
{
  int arow = -1 , acol = -1, count = 0;
  
  // walk thru the cache of bgos that are created
  for (count=0; count<cache_length; count++)
    {
      if (bgo_cache[count] != NULL)
	if (bgo_cache[count]->getSafe() == True)
	  {
	    // actively using it, so
	    // retrieve the normalized cell location that has
	    // been encoded in it during update().
	    arow = bgo_cache[count]->getAppRow();
	    acol = bgo_cache[count]->getAppCol();
	    if (arow == row && acol == col)
	      return (bgo_cache[count]);
	  }
    }
  return (NULL);
}

void opvar_frame::scroll_vert(Widget, XtPointer client, XmScrollBarCallbackStruct*acs )
{
  opvar_frame *frame = (opvar_frame *)client; 
  switch ( acs->reason )
    {
    case XmCR_VALUE_CHANGED:  
    case XmCR_DRAG:
      frame->setScrollRow( acs->value );
      break;
    default :
      break;
    }
  frame->update();
  if ( frame->displayable() ) frame->draw_list();
}

void opvar_frame::scroll_horz(Widget, XtPointer client, XmScrollBarCallbackStruct *acs )
{
  opvar_frame *frame = (opvar_frame *)client; 
  switch ( acs->reason )
    {
    case XmCR_VALUE_CHANGED:  
    case XmCR_DRAG:
      frame->setScrollCol( acs->value );
      break;
    default :
      break;
    }
  frame->update();
  if ( frame->displayable() ) frame->draw_list();
}

void opvar_frame::change_display(Widget widget, XtPointer client, XtPointer) // expr display
{
  opvar_frame *frame = (opvar_frame *)client; 
  if ( frame )
    {
      int value_expr = 0;   
      if ( strcmp ( XtName (widget), "Value" ) == 0 ) 
	value_expr = 1; 
      else if ( strcmp ( XtName (widget), "MultiValue" ) == 0 ) 
	value_expr = 2; 
      else if ( strcmp ( XtName (widget), "MultiRange" ) == 0 ) 
	value_expr = 3; 
      frame->setExprDisplay ( value_expr );
      frame->update();
      if ( frame->displayable() ) frame->draw_list();
    }
}

void opvar_frame::change_text(Widget text_widget, XtPointer client, XtPointer) // command line
{
  char *new_data_copy = NULL;
  opvar_frame *frame = (opvar_frame *)client; 
  char *new_data = XmTextFieldGetString(text_widget);  // consider this const!
  new_data_copy = strdup(new_data); // make a copy we can change if necessary. 102204
  int row = frame->getSelectRow();
  int col = frame->getSelectCol();
  if ( col == OPVAR_CONTENT )
  {
    if ((strcmp(new_data, "T") == 0) || (strcmp(new_data, "t") == 0))
      {
    free ((char*)new_data_copy); // clear old str
    new_data_copy = strdup( "TRUE"); // do shorthand for true
      }
    else if ((strcmp(new_data, "F") == 0) || (strcmp(new_data, "f") == 0))
      {
	free ((char*)new_data_copy); // clear old str
	new_data_copy = strdup( "FALSE");
       }
  }

  XmTextFieldSetString( frame->getCmd(), new_data_copy );
  frame->set_string ( row, col, new_data_copy ); 
  
  if ( frame->selectNextCell() ) // turn on traverse to next cell down
    {
      if ( row != frame->getSelectRow() )
	row = frame->getSelectRow();
      if ( col != frame->getSelectCol() )
	col = frame->getSelectCol();
      XmTextFieldSetString( text_widget, const_cast<char*>(frame->get_string(row, col, frame->getExprDisplay() )) );
    }
  
  frame->update();
  frame->draw_list();
  if ( new_data ) XtFree (new_data);
  if (new_data_copy) free ((char*)new_data_copy);
}

int opvar_frame::displayable() // 8-10-98 VG
{
   if ( local_coord )
     if (local_coord->swid > 0 ) return True;
   return False;
}

void opvar_frame::x_events(Widget dav, XtPointer xframe, XEvent *event)
{
  opvar_frame* frame = (opvar_frame*)xframe;
  bgo_frame * foundBgo = NULL, *lastBgo = NULL;
  static int firstXpose = True;
  static int in_drag_area = False;
  static unsigned int last_serial = 0;
  static unsigned int last_btn = 0;
  static const char *val = NULL;

  switch (event->type)
    {
    case Expose:
      if (firstXpose)
        {
	  // build/fix the screen on the 1st expose event received.
	  frame-> program_loaded( get_engr_mode() ); // should also ask if in prod/eng mode.
	  iCOORD* xco = frame->get_coord();
	  xco->swid = XtWindow(dav);
	  frame->update();
	  if (frame->displayable() ) frame->draw_list();
	  firstXpose = False;
        }
      else
	{
 	  do { ; } // to compress the expose events in the queue
 	  while (XCheckWindowEvent( XtDisplay(dav),
				    XtWindow(dav), ExposureMask, event));
 	  frame->draw_list();
	}
      break;
      
    case ConfigureNotify: // happend when the window is resized
      {
	frame->setWindowExtents(event->xconfigure.width,
				event->xconfigure.height,
				frame->displayable() );
	frame->update();
	int slider_size = frame->getCreatedRows()-2;
	if (frame->getCreatedRows() < 2)
	  slider_size = 1;
	x_configure_scrollbar(frame->getVsb(), frame->getLocalRows(),
				 slider_size, 1, slider_size);
	slider_size = frame->getCreatedCols()-2;
	if (frame->getCreatedCols() < 2)
	  slider_size = 1;
	x_configure_scrollbar(frame->getHsb(), frame->getLocalCols(),
				 slider_size, 1, slider_size);
      }
    break;
    
    case ButtonPress:
      if (!in_drag_area &&
	  ((event->xbutton.button == 1) || (event->xbutton.button == 3)))
        {
	  int xrow = -2, xcol = -2;
	  //lookup the new cell
	  foundBgo = (bgo_frame*)frame->findBgo(event->xbutton.x,
						event->xbutton.y);
	  // we find the last selected cell (if any) and unselect it
	  xrow = frame->getSelectRow();
	  xcol = frame->getSelectCol();
	  lastBgo = frame->get_frame_bgo(xrow, xcol);
	  if (lastBgo) // clean it up, if necessary
            {
	      if (lastBgo->setSelect(BGO_QUERY) == 1)
                {
		  lastBgo->setSelect(0); // unselect it
		  lastBgo->show();
                }
            }
	  if (foundBgo)
            {
	      xrow = foundBgo->getAppRow();
	      xcol = foundBgo->getAppCol();
	      if ( xrow>=0) 
                {
		  foundBgo->setSelect(1);
		  foundBgo->show(); // sets selected row, col
		  XmTextFieldSetString( frame->getCmd(), const_cast<char*>(frame->get_command_line ( xrow, xcol )) ); 
		  frame->setAppSelect(xrow, xcol);
		  evm_ProcessTraversal ( frame->getCmd(), XmTRAVERSE_CURRENT );
		}
	    }
	  else
	    frame->setAppSelect(-2,-2);

	  if ( event->xany.serial != last_serial+1 ) // dont allow m3 double clicks.
	    if (event->xbutton.button == 3 )
	      {
		evm_multimenu *menu = frame->get_menu();
		if ( xrow < 0 ) menu->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event);  
		else menu->popup_menu(xcol+1, (XButtonPressedEvent*)event);
		last_serial = event->xany.serial; // dont allow M3 double clicks...
	      }

	  if ((event->xbutton.button == 1 ) && (event->xbutton.button == last_btn))
            {
              if ( xcol == OPVAR_CONTENT )
                 {
		   char *cmdlin = NULL; //127857
                   val = frame->get_command_line(xrow, xcol);
                   if (val)
                     {
		       int clen = strlen(val); //127857 copy the command line so it
		       cmdlin = new char[ clen+1 ]; // doesnt get corrupted.
		       strcpy (cmdlin, val);
		       
                       if ( frame->get_program_state() == OPVAR_PROD_MODE && 
                            frame->get_row_mode(xrow) == OPVAR_ENG_MODE ) 
                         { 
                           // Ignore Eng Mode toggles in Prod mode
                         }
                       else
                         {
			   if ( cmdlin ) // changed to not assign a new string to the
			     {        // val pointer 5/6/05 VG
			       if ( strcasecmp( cmdlin, "TRUE") == 0 ) //127857
				 {
				   frame->set_string( xrow, xcol, "FALSE" ); 
				   frame->update();
				   frame->draw_list();
				   XmTextFieldSetString( frame->getCmd(), const_cast<char*>("FALSE") );
				 }
			       else if  ( strcasecmp(cmdlin, "FALSE") == 0 )
 				 {
				   frame->set_string( xrow, xcol, "TRUE" ); 
				   frame->update();
				   frame->draw_list();
				   XmTextFieldSetString( frame->getCmd(), const_cast<char*>("TRUE") );
				 }
			     }
                         }
                    }
		   if (cmdlin) //127857
		     delete [] cmdlin;
		   cmdlin = NULL;
                 } // OPVAR_CONTENT

                last_btn =0;
              }
              else
                last_btn = event->xbutton.button;
            }
      
      if ((event->xbutton.button == 2) ||
	  (in_drag_area && event->xbutton.button == 1))
        {
	  // this is for cell resizing in the matrix
	  Gcm* xgcm = frame->get_gcm();
	  XRectangle Rc[1];
	  Rc[0].x = Rc[0].y = 0;
	  Rc[0].width = Rc[0].height = 32000;
	  if (xgcm)
	  XSetClipRectangles(xgcm->get_display(),
			     (GC)xgcm->get_GC(5), 0, 0, Rc, 1, Unsorted);
	  frame->startDragArea(event->xbutton.x, event->xbutton.y,
			       event->xbutton.state);
        }
      break;
      
    case LeaveNotify: // this is for cell resizing in the matrix
      frame->stopDragArea(event->xcrossing.x, event->xcrossing.y,
			  event->xcrossing.state);
      break;
      
    case ButtonRelease: // this is for cell resizing in the matrix
      if ((event->xbutton.button == 2) ||
	  (in_drag_area && event->xbutton.button == 1))
	frame->stopDragArea(event->xbutton.x, event->xbutton.y,
			    event->xbutton.state);
      break;
      
    case MotionNotify:  // this is for cell resizing in the matrix
      last_btn = 0;
      if (event->xmotion.state & (Button2Mask | Button1Mask))
	frame->motionDragArea(event->xmotion.x, event->xmotion.y);
//       else if (!(event->xmotion.state & (Button1Mask | Button3Mask)))
// 	in_drag_area = frame->setDragCursor(event->xmotion.x,
// 					    event->xmotion.y);
      break;
      
    default :
      last_btn = 0;
      break;
    }
}

void opvar_frame::do_spreadsheet_map(Widget, XtPointer pointer, XtPointer)
{
  opvar_frame *frame = (opvar_frame *)pointer;
  frame->map_opvar(); 
}

void opvar_frame::map_opvar()
{
  if ( get_program_state() !=  OPVAR_NOPROG_MODE )
    {
      setAppRows( ROW_EXTRA + program->getNumOpVars() );
      setLocalRows( ROW_EXTRA + program->getNumOpVars() );
    }
  else
    {
      setAppRows( ROW_EXTRA );
      setLocalRows( ROW_EXTRA );
    }
  int xrow = getSelectRow();
  int xcol = getSelectCol();
  bgo_frame *lastBgo = get_frame_bgo(xrow, xcol);
  if (lastBgo) // clean it up, if necessary
    {
      if (lastBgo->setSelect(BGO_QUERY) == 1)
	{
	  lastBgo->setSelect(0); // unselect it
	  lastBgo->show();
	}
    }
  setAppSelect(-2,-2);
  XmTextFieldSetString( getCmd(), const_cast<char*>("") ); 
  opvarcache.user_map();
  setScrollRow( 0 );
  setScrollCol( 0 );
  update(); // and scroll there, genius...
  XmTextFieldSetString( getCmd(), const_cast<char*>("") ); 
  x_position_scrollbar ( getVsb(), 0, False );
  x_position_scrollbar ( getHsb(), 0, False );
}

void opvar_frame::reget_opvar_data() //LTXun04535 
{
  opvarcache.user_map();
  update();
  draw_list();
}

void opvar_frame::apply_opvar()
{
  opvarcache.user_apply_ok();
  opvarcache.user_map();
  update();
  draw_list();
}
  
void opvar_frame::insert_row ( int this_row )  // 10-5-98 VG
{
  opvarcache.insert_index ( this_row, (void*)NULL ); // inserts 
  opvarcache.init_row ( this_row, NULL ); // fix internals
  
  setAppRows( getAppRows()+1 );  // fix the frame
  setLocalRows( getLocalRows() +1 );
  update();
  int slider_size =  getCreatedRows()-2;
  if ( getCreatedRows() < 2) slider_size = 1;
  x_configure_scrollbar( getVsb(), getLocalRows(), slider_size, 1, slider_size);
  slider_size = getCreatedCols()-2;
  if ( getCreatedCols() < 2) slider_size = 1;
  x_configure_scrollbar( getHsb(), getLocalCols(), slider_size, 1, slider_size);
  draw_list();
}

void opvar_frame::delete_row ( int this_row )  // 10-5-98 VG
{
  opvarcache.remove_row( this_row );  
  setAppRows( getAppRows()-1 );  // fix the frame
  setLocalRows( getLocalRows()-1 );
  update();
  int slider_size = getCreatedRows()-2;
  if ( getCreatedRows() < 2) slider_size = 1;
  x_configure_scrollbar( getVsb(), getLocalRows(), slider_size, 1, slider_size);
  slider_size = getCreatedCols()-2;
  if ( getCreatedCols() < 2) slider_size = 1;
  x_configure_scrollbar( getHsb(), getLocalCols(), slider_size, 1, slider_size);
  draw_list();
}

void opvar_frame::do_spreadsheet_apply(Widget, XtPointer pointer, XtPointer)
{
  opvar_frame *frame = (opvar_frame *)pointer; 
  XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") ); 
  frame->apply_opvar (); 
  modified_program = True;
}

void opvar_frame::do_spreadsheet_ok(Widget, XtPointer pointer, XtPointer)
{
  opvar_frame *frame = (opvar_frame *)pointer; 
  frame->apply_opvar();
  XtUnmanageChild ( XtParent(frame->getFrame()) ); // close dialog box
  modified_program = True;
}

void opvar_frame::setExprDisplay ( int display_mode )
{
  expr_display = display_mode;
  opvarcache.set_expr_display ( display_mode );
}

void opvar_frame::simpleConnect()
{
  int arow = -2, acol = -2, count = 0;
  
  // walk thru the cache of bgos that are created
  for (count=0; count<cache_length; count++)
    {
      if (bgo_cache[count] != NULL)
	if (bgo_cache[count]->getSafe() == True)
	  {
	    // actively using it, so
	    // retrieve the normalized cell location that has
	    // been encoded in it during update().
	    arow = bgo_cache[count]->getAppRow();
	    acol = bgo_cache[count]->getAppCol();
	    
	    if (getSelectRow() == arow && getSelectCol() == acol)
	      bgo_cache[count]->setSelect(1);
	    else bgo_cache[count]->setSelect(0);
	    
	    // make the cells contents right
	    configure_bgo(bgo_cache[count]);
	  }
    }
}
 
const char *opvar_frame::get_command_line(int row, int col )
{
  if ( row >= 0 )
  {
    if ( col == OPVAR_CONTENT ) return ( opvarcache.get_expr_string ( row ) );
    else return ( opvarcache.get_string ( row, col, getExprDisplay()) );
  }
  return "";
}

const char *opvar_frame::get_string(int row, int col, int display_mode )
{
  if (row == -1) // do column headers
    {
      if ( col == OPVAR_PARAM )  return("Parameter"); //static strings
      else if ( col == OPVAR_CONTENT ) return( "Content" );
      else if ( col == OPVAR_DIRECT ) return( "Direction" );
      else if ( col == OPVAR_UMODE ) return( "User Mode" );
      else if ( col == OPVAR_COMMENT ) return( "Comment" );
    }
    return ( opvarcache.get_string ( row, col, display_mode ) );
}

void opvar_frame::set_string(int row, int col, const char *string )
{
  if ( row >= 0 )
    {
      if ( get_program_state() == OPVAR_PROD_MODE && get_row_mode(row) == OPVAR_ENG_MODE ) 
	return; // reject edits to engineering row
      opvarcache.user_edit( row, col, string );
    }
}


int opvar_frame::selectNextCell( int do_update ) // performs function to move the selected cell 9-9-93 VG
{
  int move_return = False;
  if ( move_direction != MOVE_DIR_NONE ) // invoke cursor movement if its suppose to be moving
    {
      int new_row = -1;
      int new_col = -1;
      int row = getSelectRow();  // returns select obj row
      int col = getSelectCol();  // returns select obj col
      if ( move_direction == MOVE_DIR_DOWN  ) // move down
	{
	  if ( row+1 == getAppRows() )// if its at the end, wrap it to the 1st row
	    {
	      new_row = 0;
	      if ( get_editable (new_row, col) >  0 ) // read only
		{
		  while ( new_row != getAppRows() ) // scan to the end
		    {
		      if ( get_editable (new_row, col) == 0 ) break; // found editable
		      new_row ++; // inc rows 
		    }
		}
 	    }
	  else 
	    new_row = row+1;
	  
	  // if its read only, skip it too.
	  if ( get_editable (new_row, col) > 0 ) // read only
	    {
	      while ( new_row != getAppRows() ) // scan to the end
		{
		  if ( get_editable (new_row, col) == 0 ) break; // found editable
		  new_row ++; // inc rows 
		}
	    }
	  // else just increment it.
	  
	  new_col = col;
	}
      else if ( move_direction == MOVE_DIR_RIGHT ) // move right
	{  
	  new_row = row;
	  new_col = col+1; 
        }
      else if ( move_direction == MOVE_DIR_LEFT  ) // move left
        {
            new_row = row;
            new_col = col-1; 
        }
      else if ( move_direction == MOVE_DIR_UP ) // move up
        {
	  new_row = row-1;
	  new_col = col; 
        }
      setAppSelect( new_row, new_col );
      move_return = True;
    }

  if ( do_update == True )
    {
      update();
      iCOORD *cx = get_coord(); 
      if ( cx )
	if ( cx->swid > 0 )
	  draw_list();
    }

  return ( move_return ); 
}


int opvar_frame::get_editable ( int row, int col )
{
  if ( row < 0 ) return 8;
  if ( get_program_state() == OPVAR_PROD_MODE ) //prod mode grays eng rows.
    {
      if ( col == OPVAR_DIRECT || col == OPVAR_UMODE )  return RO_COLOR; 
      if ( get_row_mode(row) == OPVAR_ENG_MODE ) return RO_COLOR; 
    }
  return 0; // otherwise its editable
}


void  opvar_frame::configure_bgo(bgo_frame *bgox)
{
  if (bgox)
    {
      // retrieve the normalized cell location that has
      // been encoded in it during update().
      int arow = bgox->getAppRow();
      int acol = bgox->getAppCol();
      
//      if ( arow < 0 ) // row -1 as read only
// 	bgox->setIdentity(BGO_SELECT_DISABLE, 1);
      
//      if ( get_program_state() == OPVAR_PROD_MODE ) //prod mode grays eng rows.
//        {
// 	 if (get_row_mode(arow) == OPVAR_ENG_MODE )
//   	   bgox->setIdentity(BGO_SELECT_DISABLE, 1);
// 	 if ( acol == OPVAR_DIRECT || acol == OPVAR_UMODE ) // gray these too.  
// 	   bgox->setIdentity(BGO_SELECT_DISABLE, 1);
//        }
     bgox->setIdentity(BGO_SELECT_DISABLE, get_editable(arow,acol) );
      // get the string for the cell.
     bgox->labelString(get_string(arow, acol, getExprDisplay() ));
    }
}

void opvar_frame::do_direction_menu(Widget widget, XtPointer client, XtPointer)
{
  opvar_frame *frame = (opvar_frame *) evm_get_info_pointer ( widget ); 
  int row, col; intptr_t number = reinterpret_cast<intptr_t>(client) ; // 32_to_64_porting
  if ( frame )
    {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
      if ( number == 2 ) frame->set_string( row, col, DIRECTION_IN );
      else if ( number == 3 ) frame->set_string( row, col, DIRECTION_OUT );
      frame->update();
      if ( frame->displayable() ) frame->draw_list();
    }
}

void opvar_frame::do_umode_menu(Widget widget, XtPointer client, XtPointer)
{
  opvar_frame *frame = (opvar_frame *) evm_get_info_pointer ( widget ); 
  int row, col; intptr_t number = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  if ( frame )
    {
      row = frame->getSelectRow();
      col = frame->getSelectCol();
      if ( number == 2 ) frame->set_string( row, col, USER_STRING );
      else if ( number == 3 ) frame->set_string( row, col, ENGR_STRING );
      frame->update();
      if ( frame->displayable() )frame->draw_list();
    }
}

void opvar_frame::do_param_menu(Widget widget, XtPointer client, XtPointer) 
{
  opvar_frame *frame = (opvar_frame *) evm_get_info_pointer ( widget ); 
  int row, col; intptr_t number = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  row = frame->getSelectRow();
  col = frame->getSelectCol();
  switch ( number )
    {
    case 2:// clear
      frame->set_string( row, col, NULL ); 
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break; 
    case 3:// cut
      frame->set_paste (frame->get_string( row, col, 0 ) ) ;
      frame->set_string( row, col, NULL );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break; 
    case 4: // copy
      frame->set_paste (frame->get_string( row, col, 0 ) ) ;
      break;
    case 5: // paste
      frame->set_string( row, col, frame->get_paste() );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>(frame->get_paste()) );  // LTXun02392 Editing a cell in opvars problems 
      break;
    case 6: // insert row
      frame->insert_row( row );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break;
    case 7: // delete row
      frame->delete_row( row );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break;
    }
  frame->update();
  if ( frame->displayable() )frame->draw_list();
}

void opvar_frame::do_content_menu(Widget widget, XtPointer client, XtPointer)
{
  opvar_frame *frame = (opvar_frame *) evm_get_info_pointer ( widget ); 
  int row, col; intptr_t number = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  row = frame->getSelectRow();
  col = frame->getSelectCol();
  switch ( number )
    {
    case 2:// clear
      frame->set_string( row, col, NULL ); 
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break; 
    case 3:// cut
      frame->set_paste (frame->get_string( row, col, 0 ) ) ;
      frame->set_string( row, col, NULL );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break; 
    case 4: // copy
      frame->set_paste (frame->get_string( row, col, 0 ) ) ;
      break;
    case 5: // paste
      frame->set_string( row, col, frame->get_paste() );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>(frame->get_paste()) );  // LTXun02392 Editing a cell in opvars problems 
      break;
    case 6: // insert row
      frame->insert_row( row );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break;
    case 7: // delete row
      frame->delete_row( row );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break;
    }
  frame->update();
  if ( frame->displayable() )frame->draw_list();
}

void opvar_frame::do_comment_menu(Widget widget, XtPointer client, XtPointer)
{
  opvar_frame *frame = (opvar_frame *) evm_get_info_pointer ( widget ); 
  int row, col; intptr_t number = reinterpret_cast<intptr_t>(client); // 32_to_64_porting
  row = frame->getSelectRow();
  col = frame->getSelectCol();
  switch ( number )
    {
    case 2:// clear
      frame->set_string( row, col, NULL ); 
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break; 
    case 3:// cut
      frame->set_paste (frame->get_string( row, col, 0 ) ) ;
      frame->set_string( row, col, NULL );
      XmTextFieldSetString(frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break; 
    case 4: // copy
      frame->set_paste ( frame->get_string( row, col, 0 ) ) ;
      break;
    case 5: // paste
      frame->set_string( row, col, frame->get_paste() );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>(frame->get_paste()) );  // LTXun02392 Editing a cell in opvars problems 
      break;
    case 6: // insert row
      frame->insert_row( row );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break;
    case 7: // delete row
      frame->delete_row( row );
      XmTextFieldSetString( frame->getCmd(), const_cast<char*>("") );  // LTXun02392 Editing a cell in opvars problems 
      break;
    }
  frame->update();
  if ( frame->displayable() )frame->draw_list();
}

void opvar_frame::set_paste ( const char *value )
{
  if ( paste_buff )
    {
      delete paste_buff;
      paste_buff = NULL;
    }
  
  if ( value )
    {
      int nn = strlen ( value );
      paste_buff = new char [nn+2];
      strcpy ( paste_buff, value );
    }
}

const char *opvar_frame::get_paste() // 10-5-98 VG
{
  if ( paste_buff )
    return ( paste_buff );
  return ( "");
}


// reconditions bgos back to a default state for reuse
void ssBgo::resetSafe()
{
    identity[BGO_SAFE] = False;       // make bgo undisplayable
    identity[BGO_SELECT_DISABLE] = 0; // not disabled
    identity[BGO_SELECT] = 0;         // unselected
    labelString(NULL);                // fast dump of string
    setName(NULL);
}


void ssBgo::display(int x_entry, int y_entry)
{
    if (identity[BGO_SAFE] == False) return;  // turn off bgo
    if ( Cso->swid == 0 ) return; // no display area
    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
    Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;

    XSetClipRectangles(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4),
                       0, 0, Rect, 1, Unsorted);

    if (identity[BGO_SELECT_DISABLE] > 0)
    {
        // selection ability turned off
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_SELECT_DISABLE] ));
        XFillRectangles(Gcmo->get_display(),
                        Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1);
    }
    else if (identity[BGO_SELECT] > 0)
    {
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
        XFillRectangles(Gcmo->get_display(),
                        Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1);
    }
    else
        // just clear the cell to parent widget background color.
        XClearArea(Gcmo->get_display(), Cso->swid,
                   x_entry, y_entry, Rect[0].width, Rect[0].height, False);

    if ( identity[BGO_SELECT_DISABLE] > 0)
        // a toggle cell, ro cell text color
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
    else if (identity[BGO_SELECT] > 0)
        // selected or disabled
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]));
    else XSetForeground(Gcmo->get_display(),
                        (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));

    Gcmo->change_font_in_gc(identity[BGO_FONT], 4);   // change font in GC3

    if (buffer[0] != '\0')
      {
	XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
		    x_entry+4,
		    y_entry + Rect[0].height -
		    Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
		    buffer, strlen(buffer));
      }
    
    XSetForeground(Gcmo->get_display(),
                   (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_I13]));
    XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
              Rect[0].x,
              Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2,
              Rect[0].y+Rect[0].height-2);// bottom side
    XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
              Rect[0].x+Rect[0].width-2,
              Rect[0].y,
              Rect[0].x+Rect[0].width-2,
              Rect[0].y+Rect[0].height-2);// Right side
}

opBgo::opBgo( COORD *system, Gcm *GCm, XmFontList flx ) : bgo_frame ( system, GCm ) 
{
  setType ( 1211 ); 
  setFont ( 1 );
  setColors( 4, 6 );
  set_fontlist ( flx ); 
}

void opBgo::set_fontlist ( XmFontList fl) 
{
  ifontlist = fl;
}
 
void opBgo::resetSafe() 
{
  identity[BGO_FG] = 4;  
  identity[BGO_BG] = 6; 
  identity[BGO_SAFE] = False;       // make bgo undisplayable
  identity[BGO_SELECT_DISABLE] = 0; // not disabled
  identity[BGO_SELECT] = 0;  // unselected
  labelString ( NULL );
  setName( NULL);
}

void opBgo::display ( int x_entry, int y_entry )    // final displayer in chain
{  
  if ( identity[BGO_SAFE] == False ) return;  // turn off bgo
  if ( Gcmo->get_display() == NULL ) return;  // turn off bgo
  if ( Cso->swid == 0 ) return;  // turn off bgo
  
  Rect[0].x = x_entry;
  Rect[0].y = y_entry;
  Rect[0].width = Cso->sX(identity[BGO_EX]) + 1; 
  Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;         // calculate extents at this scale
  
  XSetClipRectangles( Gcmo->get_display(), (GC)Gcmo->get_GC(4), 0, 0, Rect, 1, Unsorted ); 
  
  if ( identity[BGO_SELECT_DISABLE] > 0 )  // 4-14-93
    {
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_SELECT_DISABLE] ) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
  else if ( identity[BGO_SELECT] > 0 )
    { 
      XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color(9) );
      XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
  else 
    XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );
  
//   if ( identity[BGO_SELECT_DISABLE] > 0)
//     // a toggle cell, ro cell text color
//     XSetForeground(Gcmo->get_display(),
// 		   (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
//   else if (identity[BGO_SELECT] > 0)
//     // selected or disabled
//     XSetForeground(Gcmo->get_display(),
// 		   (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]));
//   else 
XSetForeground(Gcmo->get_display(),
		      (GC)Gcmo->get_GC(4), Gcmo->get_color(4));
  
  if ( buffer[0] != '\0' )
    {
      XmString xstr = XmStringCreateSimple (buffer ); /* make xmstring */
      XmStringDraw ( Gcmo->get_display(), Cso->swid, 
		     ifontlist,
		     xstr,
		     (GC)Gcmo->get_GC(4),  /* draw xmstring */
		     x_entry+4, y_entry + 5,
		     Rect[0].width-2,
		     XmALIGNMENT_BEGINNING,
		     XmSTRING_DIRECTION_L_TO_R,
		     NULL );
      XmStringFree(xstr);        /* clean up */
      xstr = NULL;
    }
  
  if ( getName() != NULL )
    {
      XmString xstr = XmStringCreateSimple ( getName() ); /* make xmstring */
      XmStringDraw ( Gcmo->get_display(), Cso->swid, 
		     ifontlist,
		     xstr,
		     (GC)Gcmo->get_GC(4),  /* draw xmstring */
		     x_entry+4, y_entry + 5,
		     Rect[0].width -2,
		     XmALIGNMENT_BEGINNING,
		     XmSTRING_DIRECTION_L_TO_R,
		     NULL );
      XmStringFree(xstr);        /* clean up */
      xstr = NULL;
    }
  
  XSetForeground(Gcmo->get_display(),
		 (GC)Gcmo->get_GC(4), Gcmo->get_color( 4 ));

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


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
