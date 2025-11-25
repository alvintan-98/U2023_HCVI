////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1995 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) Trillium A Division of LTX 1995
// Author: Val Greene
// This module takes a generic 1d or 2d dataset from the enVision data translator,
//   and stuffs it into an text cache data structure.
//

#include <tool_globals.hxx>
#include <evm_menu.hxx>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <stdlib.h>
#include <Xm/CascadeB.h>
#include <stdio.h>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <X11/Xlib.h>
#ifndef _motif_common_hxx_
#endif

#define PASS_COLOR      6
#define X_AXIS_VALUES  -1
#define D1_SHMOO       -2
#define X_CURRENT      -3
#define MAX_ZONE 64

//                                  0000000000111111111122222222223333333333444444444455555555556666666666
//                                  0123456789012345678901234567890123456789012345678901234567890123456789
static char ZoneChar[MAX_ZONE+1] = "@0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ*";

static int output_to_stderr = False; // 2-15-94 VG
XmStringCharSet char_set = XmSTRING_DEFAULT_CHARSET;
evm_popup *text_popup = NULL; // for text mode M3 popup 2-13-94 VG
Widget save_text_box = NULL;
extern character_plot *text_viewer;

void save_text_in_file(Widget, XtPointer, XtPointer );
void save_file ( char * );
int is_plot_ready(); // 3-26-94 VG, for reading non-executed plots.
void set_message_text ( Widget, char* );

void UpdateStatus ( const char* string ); //86643 5/12/2004 VG

character_plot::character_plot() :
  model(NULL),
  text_widget(NULL),
  text_grid(True),
  virtual_pos(0)
{
}

character_plot::~character_plot()
{
  model=NULL;
  text_widget=NULL;
}

XmTextPosition character_plot::get_vpos()
{
  return virtual_pos;
}

void character_plot::clear_text()
{
  XmTextSetString( text_widget, (char *)"" );
  virtual_pos = 0;
}

void character_plot::set_model (plot_model *modx )
{
  model=modx;
}

void character_plot::set_widget( Widget wid )
{
  text_widget = wid;
}


void character_plot::set_line_display ( int lines ) // control display of lines
{
  text_grid = lines;
}

int character_plot::get_line_display ()  // get display of lines
{
  return text_grid;
}

void character_plot::updateView()   //redraw cached infromation
{
  // redraw with information from model....
  MakeTextPlot();
}

void character_plot::plot_string ( const char *string ) // 2-12-94 VG
{
  if ( string && text_widget )
    {
      XmTextInsert ( text_widget, virtual_pos, (char*)(string) );
      virtual_pos += strlen (string);
      XmTextShowPosition ( text_widget, virtual_pos );
      if ( output_to_stderr )
        {
	  tool_comm shelley_comm;
	  if ( shelley_comm.get_fp() )
	    fprintf ( shelley_comm.get_fp(), "%s", EV_NS(string) ); // 2-15-94 VG
        }
    }
}

void character_plot::MakeTextPlot() // send the text plot out to the text widget
{
  UNO_Shmoo *plotx = NULL;
  EVO_Parameter *parm_ptr = NULL;
  int nn = 0, orig_x_index = 0, orig_y_index = 0, col = 0, ax = 0, len = 0;
  Expr *expr = NULL;
  double expr_value = 0.0;
  char fcm_string[40], big_buffer[16300], xy_report[20],  *pins = NULL;
  int ready = False;

  memset( fcm_string, 0, sizeof( fcm_string ));
  memset( big_buffer, 0, sizeof( big_buffer ));
  memset( xy_report,  0, sizeof( xy_report ));

  plotx = model->get_plot();

  if ( plotx == NULL )
    {
      plot_string ( "No Plot object loaded.\n" );
      UpdateStatus( "No Plot object loaded.");
      return;
    }

  SharedMemory::lock shmLock;
  WNQueue ralph;

  ax = model->num_labels ( AREA_TITLE );
  for ( nn=0; nn<ax; nn++ )
    {
      if ( nn == 2 ) ;
      else if ( nn == 3 ) ; // 2 is x axis title, 3 is y axis title
      else
	{
	  plot_string ( model->str_title (nn) );
	  plot_string ( "\n" );
	}
    }

  plot_string ( "\n" );
  UpdateStatus("Completed plot statistics, plotting data." );


  int lab_y_start = 0; // where the y labels starts
  int fcml_start = 0;  // if fcm mode, where the counts start
  int tic_y_start = 0; // where the grid tics and origselect marker starts
  int plot_start = 0;  // where the plot starts
  int fcmr_start = 0;  // where the right fcm labels start
  int fcmr_end = 0;  // where the right fcm labels start

  lab_y_start = 0;  // column the DIM1 value labels start

  fcml_start = model->strlen_label(AREA_DIM1) + 1;  // column the FCM left labels may start

  if ( model->plot_type() == TAG_LINE_FCM)  // Column the DIM1 sel value and tic marks start
    tic_y_start = fcml_start + model->strlen_label(AREA_FCF) + 1;
  else tic_y_start = fcml_start+1;

  plot_start = tic_y_start+1; // column the plot starts

  if ( model->plot_type() == TAG_LINE_FCM)   // column the FCM right labels may start.
    fcmr_start = plot_start + model->num_dim0() + 2;
  else fcmr_start = plot_start + model->num_dim0()+ 2;

  if ( model->plot_type() == TAG_LINE_FCM)   // column the FCM right labels may end.
    fcmr_end = fcmr_start + model->strlen_label(AREA_FCL)+1;
  else fcmr_end = fcmr_start;

  for ( nn=0; nn<fcmr_end+2; nn++) big_buffer[nn] = ' '; // clear string

  /////
  ///// do line with y title,
  ///// possibly Fail Count
  ///// the orig x sel value marker
  ///// and possibly fail count again
  /////
  len = strlen ( model->str_title(S_STRING_TITLEY));
  if ( len>fcml_start )
    len = fcml_start;

  for ( nn=lab_y_start; nn<len; nn++)
    big_buffer[nn] = model->str_title(S_STRING_TITLEY)[nn]; // put the DIM1 axis title in

  if ( model->plot_type() == TAG_LINE_FCM     // optionally the word 'Fail Count'
       && model->strlen_label(AREA_FCF) > 0 )
    {
      big_buffer[fcml_start+0] = 'F';
      big_buffer[fcml_start+1] = 'a';
      big_buffer[fcml_start+2] = 'i';
      big_buffer[fcml_start+3] = 'l';
      big_buffer[fcml_start+4] = ' ';
      big_buffer[fcml_start+5] = 'C';
      big_buffer[fcml_start+6] = 'o';
      big_buffer[fcml_start+7] = 'u';
      big_buffer[fcml_start+8] = 'n';
      big_buffer[fcml_start+9] = 't';
    }

  for ( nn=0; nn<model->num_dim1(); nn++)  // the original DIM0 select step
    if ( nn == model->dim0_orig() )
      big_buffer[nn+plot_start] = 'v';
    else  big_buffer[nn+plot_start] = ' ';

  if ( model->plot_type() == TAG_LINE_FCM   // optionally the word 'Fail Count' again
       && model->strlen_label(AREA_FCL) > 0 )
    {
      big_buffer[fcmr_start+0] = 'F';
      big_buffer[fcmr_start+1] = 'a';
      big_buffer[fcmr_start+2] = 'i';
      big_buffer[fcmr_start+3] = 'l';
      big_buffer[fcmr_start+4] = ' ';
      big_buffer[fcmr_start+5] = 'C';
      big_buffer[fcmr_start+6] = 'o';
      big_buffer[fcmr_start+7] = 'u';
      big_buffer[fcmr_start+8] = 'n';
      big_buffer[fcmr_start+9] = 't';
      big_buffer[fcmr_start+10] = '\n';
      big_buffer[fcmr_start+11] = '\0';
    }
  else
    {
      big_buffer[fcmr_start+1] = '\n';
      big_buffer[fcmr_start+2] = '\0';
    }

   plot_string ( big_buffer );

  ////
  //// output plot rows
  ////
  for ( col=0; col<model->num_dim1(); col++ )
    {
      for ( nn=0; nn<fcmr_end+2; nn++) big_buffer[nn] = ' '; // clear string

      // 	for ( nn= lab_y_start; nn<fcml_start; nn++)
      // 	  big_buffer[nn] = 'Y';

      len = strlen ( model->str_dim1(col) );  /////// fold in DIM1 Axis Labels
      if ( len>fcml_start-1 )
	len = fcml_start-1;

      for ( nn=0; nn<len; nn++)
	big_buffer[nn+lab_y_start] = model->str_dim1(col) [nn];

      if ( model->plot_type() == TAG_LINE_FCM)
	{
	  // 	for ( nn=fcml_start; nn<tic_y_start; nn++)
	  // 	  big_buffer[nn] = 'F';

	  len = strlen ( model->str_fcf(col) );  /////// fold in left fail count string
	  if ( len> (tic_y_start-fcml_start-1) ) /////// if in fcm mode...
	    len = tic_y_start-fcml_start-1;

	  for ( nn=0; nn<len; nn++) // overlay it in
	    big_buffer[nn+fcml_start] = model->str_fcf(col)[nn];
	}

      //	big_buffer[tic_y_start] = 'T';
      if (col == model->dim1_orig() )   ///////// do selected DIM1 value marker
	big_buffer[tic_y_start] = '>';
      // else if ( col % 9 == 0 )
      //   big_buffer[tic_y_start] = '-';  ///////// or do DIM1 tic marks


      //////
      ////// plot data translations
      ax=0;
      char c_got = 0;
      signed int fcm_got = 0;
      double v_got = TR_NO_FLOAT;
      for ( nn=0; nn<model->num_dim0(); nn++)  //////// do plot data for this DIM1
	{
	  if ( model->plot_type() == TAG_LINE_BOOL )
	    {
	      c_got = model->get_bool ( nn, col, 0 ); // get unhistogrammed data
	      if ( c_got == GCM_C_PASS )
		big_buffer[nn+plot_start] = '$';
	      else  if ( c_got == GCM_C_NOTEST  )
		big_buffer[nn+plot_start] = '^';
	      else  if ( c_got == GCM_C_PARAM    )
		big_buffer[nn+plot_start] = '+';
	      else if ( get_line_display() )
		{
		  if ( ax==0 ) big_buffer[nn+plot_start] = '|';
		  else big_buffer[nn+plot_start] = '.';
		  if (ax>9) ax = 0;
		}
	      else big_buffer[nn+plot_start] = '.';
	      ax++;
	    }
	  else if ( model->plot_type() == TAG_LINE_FCM )
	    {
	      fcm_got = model->get_fcm( nn, col, 1 ); // get histogrammed data
	      if ( fcm_got == GCM_C_PASS) // INT_MAX )
		big_buffer[nn+plot_start] = '$';
	      else if ( fcm_got == GCM_C_NOTEST) // TR_NO_INT )
		big_buffer[nn+plot_start] = '^';
	      else if ( fcm_got == GCM_C_PARAM ) // TR_NO_INT )
		big_buffer[nn+plot_start] = '+';
	      else if ( fcm_got == GCM_C_NORANGE ) // TR_NO_INT )
		big_buffer[nn+plot_start] = '-';
	      // + == not in range character...
	      else // convert color index to character, [0..hn] + GCM_C_RES01
		{
		  big_buffer[nn+plot_start] = ZoneChar[fcm_got-GCM_C_RES01];
		}
	    }
	  else if ( model->plot_type() == TAG_LINE_DOUBLE )
	    {
	      v_got = model->get_double( nn, col, 1 ); // get histogrammed data
	      if (v_got == TR_NO_FLOAT )
		big_buffer[nn+plot_start] = '^';
	      else if ( v_got == NO_PARAM_FLOAT )
		big_buffer[nn+plot_start] = '+';
	      else if ( v_got == NO_RANGE_FLOAT )
		big_buffer[nn+plot_start] = '-';
	      // + == not in range character...
	      else // convert color index to character
		{
		  big_buffer[nn+plot_start] = ZoneChar[((int)v_got)-GCM_C_RES01];
		}
	    }
	  else
	    {
	      if ( get_line_display() )
		{
		  if ( ax==0 ) big_buffer[nn+plot_start] = '|';
		  // else if ( ax == 5 ) big_buffer[nn] = ':';
		  else big_buffer[nn+plot_start] = '.';
		  ax++;
		  if (ax>9) ax = 0;
		}
	      else big_buffer[nn] = '.';
	    }
	}

      if ( model->plot_type() == TAG_LINE_FCM)
	{
	  // 	for ( nn= fcmr_start; nn< fcmr_end; nn++)
	  // 	  big_buffer[nn] = 'F';
	  len = strlen ( model->str_fcl(col) );  /////// fold in right fail count string
	  if ( len> (fcmr_end-fcmr_start-1) ) /////// if in fcm mode...
	    len = fcmr_end-fcmr_start-1;

	  for ( nn=0; nn<len; nn++) // overlay it in
	    big_buffer[nn+fcmr_start] = model->str_fcl(col)[nn];

 	}

      // normal end of line processing
      big_buffer[fcmr_end] = '\n';
      big_buffer[fcmr_end+1] = '\0';

      plot_string ( big_buffer );
    }

  for ( nn=0; nn<fcmr_end+200; nn++) big_buffer[nn] = ' '; // clear string

// this is where I'm changing from print first, maybe middle, and last
// to print more of the X labels. 110187 10-11-2006 MEM

// algo =
// - determine the max_string length + 5 for space (this is the spacing)
// - leave reserve space for last label
// - print the label every spacing
// - print last label

  int spacing = 0;

  int num_points = model->num_dim0();
  for (int ii = 0; ii < num_points; ii++)
  {
      const char * str = model->str_dim0(ii);
      if (str)
      {
          int ii_len = strlen(str);
          spacing = ii_len > spacing ? ii_len : spacing;
      }
  }

  spacing+=4; // add 4 for the space;

  // reserve enough space for the last string + the character in front of it
  int reserve = strlen ( model->str_dim0 ( model->num_dim0()-1 ) ) + 2;

  ax = 0; // this is where we're at in the line
  while ((ax < (model->num_dim0() - 1 - reserve)
          && ax < model->num_dim0() - 1))
  {
      len = strlen ( model->str_dim0 ( ax ) );
      if ( len < (model->num_dim0() - reserve )) // will it tromp on the end ?
      {
    	  for ( nn=0; nn<len; nn++)
    	    big_buffer[nn + plot_start + ax ]= model->str_dim0( ax )[nn];
          big_buffer[plot_start + ax + len] = ' ';
      }
      ax += spacing;
  }

  // ignores everything before it and sticks this in the last
  len = strlen ( model->str_dim0 ( model->num_dim0()-1 ) );
  for ( nn=0; nn<len; nn++)
    big_buffer[nn+plot_start+model->num_dim0()-1 ]= model->str_dim0( model->num_dim0()-1 )[nn]; // put the DIM1 axis title in

  //// finally, append the DIM0 axis title
  len = strlen ( model->str_title(S_STRING_TITLEX) );
  for ( nn=0; nn<len; nn++)
    big_buffer[nn+fcmr_end+2] = model->str_title(S_STRING_TITLEX)[nn]; // put the DIM1 axis title in
  big_buffer[nn+fcmr_end+2+1] = '\n';
  big_buffer[nn+fcmr_end+2+2] = '\0';

  plot_string ( big_buffer );

  //// Do legend too
   plot_string ( "\nLegend :\n" );

  if ( model->plot_type() == TAG_LINE_BOOL )
    {
      sprintf ( big_buffer, ". [%8d] %s\n", model->get_range_count(MAXHIST_FAIL), FAIL_STR );
      plot_string ( big_buffer );
      sprintf ( big_buffer, "$ [%8d] %s\n", model->get_range_count(MAXHIST_PASS), PASS_STR );
      plot_string ( big_buffer );
      sprintf ( big_buffer, "^ [%8d] %s\n", model->get_range_count(MAXHIST_NOTEST), NOTEST_STR );
      plot_string ( big_buffer );
      if ( model->get_pen() == False )
	{
	  sprintf ( big_buffer, "+ [%8d] %s\n", model->get_range_count(MAXHIST_PARAM), PARAM_STR );
	  plot_string ( big_buffer );
	}
    }

  if ( model->plot_type() == TAG_LINE_FCM )
    {
      for ( nn=0; nn<model->num_histogram(); nn++ )
	{
	  sprintf ( big_buffer, "%c [%8d] %d\n", ZoneChar[nn], model->get_range_count(nn), model->get_fcm_range(nn) );
	  plot_string ( big_buffer );
	}
      sprintf ( big_buffer, "$ [%8d] %s\n", model->get_range_count(model->num_histogram()+ MAXHIST_PASS), PASS_STR );
      plot_string ( big_buffer );
      sprintf ( big_buffer, "^ [%8d] %s\n", model->get_range_count(model->num_histogram()+MAXHIST_NOTEST), NOTEST_STR );
      plot_string ( big_buffer );
      if ( model->get_pen() == False )
	{
	  sprintf ( big_buffer, "+ [%8d] %s\n", model->get_range_count(model->num_histogram()+MAXHIST_PARAM), PARAM_STR );
	  plot_string ( big_buffer );
	}
      sprintf ( big_buffer, "- [%8d] %s\n", model->get_range_count(model->num_histogram()+MAXHIST_NA), NORANGE_STR );
      plot_string ( big_buffer );
    }
  if ( model->plot_type() == TAG_LINE_DOUBLE )
    {
      for ( nn=0; nn<model->num_histogram(); nn++ )
	{
	  sprintf ( big_buffer, "%c [%8d] %s%s\n", ZoneChar[nn],
		    model->get_range_count(nn), feng(model->get_value_range(nn)),
		    model->get_unit_string() );
	  plot_string ( big_buffer );
	}
      sprintf ( big_buffer, "^ [%8d] %s\n", model->get_range_count(model->num_histogram()+MAXHIST_NOTEST),NOTEST_STR );
      plot_string ( big_buffer );
      if ( model->get_pen() == False )
	{
	  sprintf ( big_buffer, "+ [%8d] %s\n", model->get_range_count(model->num_histogram()+MAXHIST_PARAM ),PARAM_STR );
	  plot_string ( big_buffer );
	}
      sprintf ( big_buffer, "- [%8d] %s\n", model->get_range_count(model->num_histogram()+MAXHIST_NA ),NORANGE_STR );
      plot_string ( big_buffer );
    }

  plot_string ( "\n\n" );

  UnisonRaiseTool ( XtDisplay(plotText), XtWindow(XtParent(plotText)) );//140398 replace XRaiseWindow
}


static void text_popup_action( Widget, int item_no, XmAnyCallbackStruct * )
{
  switch ( item_no )
      {
      case 0:
      case 1:  break;  // not used
      case 2 : // clear
        // XmTextSetString( plotText, "" );
        //virtual_pos = 0;
        if (text_viewer)
	  text_viewer->clear_text();
        break;
      case 3: // save
        if ( save_text_box == NULL)
	  {
	    if (plotText )
	      {
		save_text_box = enVision_FileSelectionDialog( plotText, "Save text plot");
		XtAddCallback(save_text_box, XmNokCallback, save_text_in_file, (XtPointer)0);
		XtAddCallback(save_text_box, XmNcancelCallback, save_text_in_file, (XtPointer)1);
	      }
	  }
	if(save_text_box)
	  {
	    XmFileSelectionDoSearch( save_text_box, NULL);       /* force a rescan of the directory */
	    XtManageChild( save_text_box );
	  }
        break;
      case 4 : // top
	if (plotText)
	  XmTextShowPosition ( plotText, 0 );
        break;
      case 5 : // bottom
	if (text_viewer && plotText )
	  XmTextShowPosition ( plotText, text_viewer->get_vpos() ); //virtual_pos );
        break;
      case 6: // to ev-exec ? 2-15-94 VG
        if ( output_to_stderr == False ) output_to_stderr = True;
        else output_to_stderr = False; // 2-15-94 VG
        break;
      case 7 : // re exec coord 2-16-94 VG
	if (dimensionBox)
	  XtManageChild (dimensionBox );
        break;
      }
}

static void popup_m3_menu( XEvent *event ) // 1/13/93 VG
{
  if ( text_popup == NULL ) // create it 1st invovation
    {
      text_popup = new evm_popup ( plotText, "textMenu", (XtCallbackProc)text_popup_action );
      text_popup->menu_entry ( XmTITLE );
      text_popup->menu_entry ( XmSEPARATOR );
      text_popup->menu_entry ( XmPUSHBUTTON ); // Clear
      text_popup->menu_entry ( XmPUSHBUTTON ); // Save
      text_popup->menu_entry ( XmPUSHBUTTON ); // top
      text_popup->menu_entry ( XmPUSHBUTTON ); // bottom
      text_popup->menu_entry ( XmPUSHBUTTON ); // to EV_Exec
      text_popup->menu_entry ( XmPUSHBUTTON ); // Re-exec coord
    }
  if ( text_popup ) text_popup->popup_menu ( (XButtonPressedEvent *)event);
}

void text_event_handler ( Widget, XtPointer, XEvent *event )  // bgo-like event handler
{
  if ( event->type == ButtonPress )
    if (event->xbutton.button == 3 )
      popup_m3_menu( event );
}

void save_text_in_file(Widget, XtPointer client, XtPointer call) // from error_motif
{
    char *filename = NULL;
    char *new_filename = NULL;

    if ( intptr_t(client) == 1 ) // 32_to_64_porting
    {
        XtUnmanageChild ( save_text_box );
        return;
    }

    XmFileSelectionBoxCallbackStruct *acs=(XmFileSelectionBoxCallbackStruct*)call;
    if (XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &filename))
    {
        if (*filename)
        {
            if (evm_need_to_evaluate(filename))
            {
                new_filename = evm_evaluate(filename);
                save_file(new_filename);
            }
            else save_file(filename);
        }
    }
    if ( filename ) XtFree(filename);
    XtUnmanageChild ( save_text_box );
}


void save_file ( char *filename )  // from Rapper
{
    FILE *fp = NULL;
    char *str = NULL;
    if ( (fp=fopen(filename,"w")) != NULL )
    {
        str = (char *)XmTextGetString(plotText);
        if ( str != NULL )
        {
            /* write the file. */
            fwrite( str, sizeof(char), strlen(str ), fp );
            /* make sure the last line is terminated by '\\n'
            so that vi, compilers, etc. like it. */
            if ( str[ strlen(str)-1 ] != '\n')
                fprintf( fp,"\n" );
            XtFree( str );
        }
        fflush(fp);
        fclose(fp);
    }
}
