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
//   and stuffs it into an XRT/3d data structure.
//
#include <Xm/DialogS.h>

#include <tool_globals.hxx>
extern Gcm *gcm;
extern EV_Comm *parent_comm;
extern plot_model *modelx;
extern int ui_mode;
extern legend_sheet *legend_viewer;
extern sheet_plot *sheet_viewer;
extern character_plot *text_viewer;
extern shmooze *graphics_viewer;



double just_get_the_point_value ();   // in enVisionInit.cxx  10-7-95 VG
boolean just_get_param_check();
Widget paramMessageBox = NULL;
void UpdateStatus ( char* string ); //86643 5/12/2004 VG

void do_param_check_warning( char * message )
{
    Cardinal ac = 0;
    Arg args[256];

	if (!paramMessageBox || !XtIsRealized(paramMessageBox)) {

		ac = 0;
		XtSetArg(args[ac], XmNwidth, 426); ac++;
		XtSetArg(args[ac], XmNtitle, "Error"); ac++;
		XtSetArg(args[ac], XmNheight, 114); ac++;
		Widget paramDialog = XtCreatePopupShell("paramDialog",
			xmDialogShellWidgetClass,
			mainWindow,
			args,
			ac);

		ac = 0;
		XtSetArg(args[ac], XmNdialogType, XmDIALOG_WARNING); ac++;
		XtSetArg(args[ac], XmNx, 0); ac++;
		XtSetArg(args[ac], XmNy, 0); ac++;
		XtSetArg(args[ac], XmNwidth, 426); ac++;
		XtSetArg(args[ac], XmNheight, 114); ac++;
		paramMessageBox = XmCreateMessageBox(paramDialog,
			(String)"paramMessageBox",
			args,
			ac);

        XtUnmanageChild(XmMessageBoxGetChild(paramMessageBox, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild(XmMessageBoxGetChild(paramMessageBox, XmDIALOG_CANCEL_BUTTON));

    }

	XmString mess = XmStringCreateLtoR ( message, XmSTRING_DEFAULT_CHARSET );
	XtSetArg ( args[0], XmNmessageString, mess );
	XtSetValues ( paramMessageBox, args, 1 );
	XmStringFree ( mess );
	XtManageChild(paramMessageBox);
}


sheet_plot::sheet_plot()
  :  SpreadsheetInterface(),
     model(NULL)
{
  SetDimensions ( 1, 1 );
}

sheet_plot::~sheet_plot()
{
  model = NULL;
}

//char *sheet_plot::FetchCellText(int row, int col, Boolean, Boolean )
char *sheet_plot::FetchCellText(int col, int row, Boolean, Boolean )
{
  char buff[8196];

  if ( model->plot_type() == TAG_LINE_BOOL )
    {
      char what = model->get_bool ( row, col, 0 );  // returns a single value from a row cache
      if ( what == GCM_C_NOTEST ) return SHStrDup( NOTEST_STR );
      else if ( what ==  GCM_C_PARAM ) return ( model->get_pen() ? SHStrDup("") : SHStrDup(PARAM_STR) );
      else if ( what == GCM_C_FAIL ) return SHStrDup( FAIL_STR );
      else if ( what == GCM_C_PASS ) return SHStrDup( PASS_STR );
      else
	{
	  sprintf ( buff, "0x%X", what );
	  return SHStrDup( buff );
	}
    }
  else if ( model->plot_type() == TAG_LINE_FCM)
    {
      signed int whatl = model->get_fcm ( row, col, 0 );
      if ( whatl == TR_NO_INT ) return SHStrDup( NOTEST_STR );
      else if ( whatl == NO_PARAM_INT ) return ( model->get_pen() ? SHStrDup("") : SHStrDup(PARAM_STR) );
      else if ( whatl == INT_MAX ) return SHStrDup( PASS_STR );
      else
	{
	  sprintf ( buff, "%d", whatl );
	  return SHStrDup( buff );
	}
    }
  else if ( model->plot_type() == TAG_LINE_DOUBLE )
    {
      double whatd = model->get_double ( row, col, 0 );
      if ( whatd == TR_NO_FLOAT ) return SHStrDup( NOTEST_STR );
      else if ( whatd == NO_PARAM_FLOAT ) return ( model->get_pen() ? SHStrDup("") : SHStrDup(PARAM_STR) );
      else
	{
	  sprintf ( buff, "%s%s", feng(whatd), model->get_unit_string() );
	  return SHStrDup( buff );
	}
    }
  return  SHStrDup(NULL );
}

Boolean sheet_plot::StoreCellText(int, int, const char *, Boolean, SHUndoEvent* )
{
  return True;
}

void sheet_plot::FetchCellStyle(int col, int row, SHStyleData *style)
{
  style->baseStyle = SH_STY_PLAIN;

  if ( row == model->dim0_orig() || col == model->dim1_orig() )
    style->setFlags ( SH_BORDER_MARK );
  // {
  //    style->setFlags ( SH_MARKER_2 );
  //    style->changeMarker2Display (SH_MK2_VBRACE );
  // }
}

void sheet_plot::set_model (plot_model *modn)
{
  model = modn;
  resync_size();
}

void sheet_plot::updateView()   //redraw cached infromation
{
  // redraw with information from model....
  resync_size();
  RedrawAll();
}

void sheet_plot::resync_size()
{
  if ( model )
    {
      int ss_rows = NRows();
      int ss_cols = NCols();
      int total_rows = model->num_dim1();  // reverse the dim0,dim1 orientation
      int total_cols = model->num_dim0();

// fprintf ( stderr, "sheet_plot::resync_size() ss=%d,%d, total = %d,%d\n",
// 	  ss_rows, ss_cols, total_rows, total_cols );

      if (total_rows > ss_rows)
	{
	  InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
	}
      else if (ss_rows > total_rows)
	{
	  DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
	}
      if (total_cols > ss_cols)
	{
	  InsertCols(total_cols - ss_cols, 0, False); // ad them at row 0.
	}
      else if (ss_cols > total_cols)
	{
	  DeleteRows(ss_cols - total_cols, 0, False); // remove them from the beginning
	}

      // do the row, col heading texts
      int nn =0;
      char **m_Headings = new char*[ total_cols + 1];
      for (nn = 0; nn < total_cols; nn++)
	{
	  m_Headings[nn] = SHStrDup( model->str_dim0(nn) );
	}
      m_Headings[nn] = NULL; // null terimated array of strings
      SetColHeadings((const char **)m_Headings);

      delete [] m_Headings;

      m_Headings = new char*[ total_rows + 1];
      for (nn = 0; nn < total_rows; nn++)
	{
	  m_Headings[nn] = SHStrDup( model->str_dim1(nn) );
	}
      m_Headings[nn] = NULL; // null terimated array of strings
      SetRowHeadings((const char **)m_Headings);

      delete [] m_Headings;
    }
}





// col headings == counts, > range
const char *m_legend_headings[] = {
    "Count",
    "Range"
};

legend_sheet::legend_sheet()
  :
  SpreadsheetInterface(),
  model(NULL),
  revert_data(NULL)
{
  SetDimensions ( 1, 2 );
  SetColHeadings((const char **)m_legend_headings);
  revert_data = new char_list ( 1, 80 );
}

legend_sheet::~legend_sheet ()
{
  model = NULL;
  if (revert_data)
    delete revert_data;
}

char *legend_sheet::FetchCellText(int row, int col, Boolean, Boolean )
{
  char buff[8196];

  if (model)
    {
      if ( col == 0 ) // histogram counts
	{
	  if ( row >=0 && row<model->num_histogram()+MAXHIST_END )
	    {
	      sprintf ( buff, "%d", model->get_range_count (row) );
	      return SHStrDup( buff );
 	    }
	}
      if ( col == 1 ) // histogram counts
	{
	  if ( row >=0 && row<model->num_histogram()+MAXHIST_END )
	    {
	      if ( model->plot_type() == TAG_LINE_BOOL)
		{
		  if ( row == 0 ) return SHStrDup( FAIL_STR );
		  else if ( row == MAXHIST_PASS ) return SHStrDup( PASS_STR );
		  else if ( row == MAXHIST_NOTEST ) return SHStrDup( NOTEST_STR );
		  else if ( row == MAXHIST_PARAM ) return ( model->get_pen() ? SHStrDup("") : SHStrDup(PARAM_STR) );
 		}
	      else if ( model->plot_type() == TAG_LINE_FCM )
		{
		  if ( row == model->num_histogram()+MAXHIST_PASS ) return SHStrDup( PASS_STR );
		  else if ( row == model->num_histogram()+MAXHIST_NOTEST ) return SHStrDup( NOTEST_STR );
		  else if ( row == model->num_histogram()+MAXHIST_PARAM ) return ( model->get_pen() ? SHStrDup("") : SHStrDup(PARAM_STR) );
		  else if ( row == model->num_histogram()+MAXHIST_NA ) return SHStrDup( NORANGE_STR );


		  sprintf ( buff, "%d", model->get_fcm_range(row) );
		  return SHStrDup( buff );
		}
	      else if ( model->plot_type() == TAG_LINE_DOUBLE)
		{
		  if ( row == model->num_histogram()+MAXHIST_NOTEST ) return SHStrDup( NOTEST_STR );
		  else if ( row == model->num_histogram()+MAXHIST_PARAM )  return ( model->get_pen() ? SHStrDup("") : SHStrDup("PARAM") );
		  else if ( row == model->num_histogram()+MAXHIST_NA ) return SHStrDup( NORANGE_STR );
		  sprintf ( buff, "%s%s", feng ( model->get_value_range(row)), model->get_unit_string() );
		  return SHStrDup( buff );
		}
 	    }
	}
    }

  return SHStrDup(NULL );
}

Boolean legend_sheet::StoreCellText(int row, int col, const char *str, Boolean, SHUndoEvent* )
{
  if (model)
    {
      if ( col == 1 ) // histogram counts
	{
	  if ( row >=0 && row<model->num_histogram() )
	    {
	      if ( model->plot_type() == TAG_LINE_FCM )
		{
		  signed int aval = atol ( str );

		  // should check to make sure it "fits" in between the upper
		  // and lower values

		  model->set_fcm_range ( row, aval );
		  model->obtain_status_data();
		  if ( ui_mode == MODE_TEXT )
		    text_viewer->updateView();
		  else if ( ui_mode == MODE_PLOT_2D )
		    graphics_viewer->updateView();
		  else if ( ui_mode == MODE_SPREADSHEET )
		    sheet_viewer->updateView();
		  RedrawAll();
		}
	      else if ( model->plot_type() == TAG_LINE_DOUBLE)
		{
		  double dval = 0.0;
		  sscanf ( str, "%lg", &dval ); // 32_to_64_porting

		  // should check to make sure it "fits" in between the upper
		  // and lower values.. yada yada yada

		  model->set_value_range ( row, dval ); // manually adjust double ranges
		  model->obtain_status_data();
		  if ( ui_mode == MODE_TEXT )
		    text_viewer->updateView();
		  else if ( ui_mode == MODE_PLOT_2D )
		    graphics_viewer->updateView();
		  else if ( ui_mode == MODE_SPREADSHEET )
		    sheet_viewer->updateView();
		  RedrawAll();
 		}
 	    }
	}
    }
  return True;
}

void legend_sheet::FetchCellStyle(int , int , SHStyleData *)
{
}

void legend_sheet::resync_size()
{
   int obj_rows = 1;

   if ( model )
     {
       if ( model->plot_type() == TAG_LINE_BOOL)
	 {
	   obj_rows = model->num_histogram() + MAXHIST_NA;
	 }
       else if ( model->plot_type() == TAG_LINE_FCM )
	 {
	   obj_rows = model->num_histogram() + MAXHIST_END;
	 }
       else if ( model->plot_type() == TAG_LINE_DOUBLE)
	 {
	   obj_rows = model->num_histogram() + MAXHIST_END;
	 }
     }

  int ss_rows = NRows(); // get the number of rows in the spreadsheet

  int total_rows = obj_rows;

  if (total_rows > ss_rows)
    {
      InsertRows(total_rows - ss_rows, 0, False); // ad them at row 0.
    }
  else if (ss_rows > total_rows)
    {
      DeleteRows(ss_rows - total_rows, 0, False); // remove them from the beginning
    }
}

void legend_sheet::set_model (plot_model *modn)
{
  model = modn;
  resync_size();
  // capture revert data in fcm,value modes
}

void legend_sheet::updateView()
{
  RedrawAll();
}

