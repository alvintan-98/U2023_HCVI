////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 2006 by LTX                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _TOOLBARS_HXX_
#include <toolbars.hxx>
#endif
#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#include <globalWid.hxx>

#ifndef TOOL_GLOBALS_HXX
#include <tool_globals.hxx>
#endif

//   #####   ####    ####   #       #####     ##    #####
//     #    #    #  #    #  #       #    #   #  #   #    #
//     #    #    #  #    #  #       #####   #    #  #    #
//     #    #    #  #    #  #       #    #  ######  #####
//     #    #    #  #    #  #       #    #  #    #  #   #
//     #     ####    ####   ######  #####   #    #  #    #

// variables for the tool bars
Widget ActiveObject = NULL;
Widget ActiveInstrument = NULL;

extern app_globals globals;

void SetSensitive(Widget w, int bSet);
void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer pEvent);
void gdt_pinfinder( Widget, XtPointer, XtPointer);
void HackUpdate(XtPointer, XtIntervalId *);
void view_callback( Widget, XtPointer, XtPointer );
void manage_findpingroup( char *pins );
void fast_help_callback ( Widget widget, XtPointer cdata, XtPointer );
void kickme ( Widget , XtPointer , XEvent *event);


// this is the data needed for the standard toolbar. we should be able to move
// the elements around and the program should be ok. Once we're cooking, we'll
// have to change this to pre-loaded images
// WARNING: Maximum number of items is 30! as defined by the evm_multi_menu
ToolBarConfig File_tb_config[] =
{
/*0 FILE_LOAD  */  {"Load:", NULL, "File Finder", XmPUSHBUTTON, -1, tb_load_cb },
/*1 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*2 FILE_NAME */ {"Diagram Name", NULL, "Diagram Filename", XmValTEXTFIELD, -1, tb_name_cb },
/*3 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*4 FILE_SAVE  */    {"Save", NULL, "Prev Instrument", XmPUSHBUTTON, -1, tb_save_cb },
/*5 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*6 FILE_SAVEAS */   {"Save As...", NULL, "Next Instrument", XmPUSHBUTTON, -1, tb_saveas_cb },
/*7 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
};

ToolBarConfig Grid_tb_config[] =
{
/*0 GRID_SHOW */  {"Show Grid", NULL, "Show visible grid", XmCHECKBUTTON, -1, tb_showgrid_cb },
/*1 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*2 GRID_SNAP */  {"Snap to Grid", NULL, "Snaps grid", XmCHECKBUTTON, -1, tb_gridsnap_cb },
/*3 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*4 GRID_VALUE */  {"Grid Size", NULL, "Visible grid setting", XmPUSHBUTTON, -1, tb_gridsize_cb },
/*5 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*6 GDID_SNAPV */  {"Snap Size", NULL, "Snap value setting", XmPUSHBUTTON, -1, tb_snapsize_cb },
};

ToolBarConfig Line_tb_config[] =
{
/*0 LINE_LABEL */  { "Color", NULL, "Select Instrument", XmTITLE, -1, NULL  },
/*1 LINE_COLOR */ {"Line Color", NULL, "Color of graphic objects", XmValCOMBOLIST, -1, NULL },
/*2 separator */  { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*3 LINE_WIDTH  */  { "Line Width...", NULL, "Width of graphic lines", XmPUSHBUTTON, -1, tb_linewidth_cb },
/*4 separator */  { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*5 LINE_STYLE */ {"Line Style", NULL, "Style of graphic lines", XmValCOMBOLIST, -1, NULL },
/*6 LINE_FILL */  {"Fill", NULL, "Fill circles and boxes", XmCHECKBUTTON, -1, tb_fill_cb },
/*7 separator */  { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
};

ToolBarConfig Font_tb_config[] =
{
/*0 FNT_LABEL */  { "Font Family", NULL, "FontFamily", XmTITLE, -1, NULL },
/*1 FONT_FAMILY */ {"Font Family", NULL, "Font family", XmValCOMBOLIST, -1, NULL },
/*2 separator */  { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*3 FONT_POINTS  */  { "Font Points...", NULL, "font point setting", XmPUSHBUTTON, -1, tb_fontpoints_cb },
/*4 separator */  { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
};

ToolBarConfig Edit_tb_config[] =
{
/*0 EDIT_MODE */  {"Edit Mode", NULL, "Create new objects", XmCHECKBUTTON, -1,tb_editmode_cb  },
/*1 EDIT_OBJECT */ {"Edit Object", NULL, "Select object type to create", XmValCOMBOLIST, -1, NULL },
};


void DestroyToolbars()
{
  if (globals.toolbarx)
    {
      delete globals.toolbarx;
      globals.toolbarx = NULL;
    }
}

void UpdateToolbars()
{
  evm_shadow_bar *currentTB = NULL;
  Widget widget = NULL;
  Widget focus = XmGetFocusWidget (mainWindow);

  if (ActiveObject==NULL) return;

  char *string = XmTextGetString( ActiveObject);

  int bSet = ((string != NULL) && (string[0]));

//   if (!bSet)
//     { // one more chance!
//       bSet = (object_holder != NULL && object_holder->get_object() != NULL);
//     }

  currentTB = globals.toolbarx->get_toolbar(TB_FILE);
  widget = currentTB->get_widget(FILE_SAVE);
  if(widget) SetSensitive(widget, bSet);
  widget = currentTB->get_widget(FILE_SAVEAS);
  if(widget) SetSensitive(widget, bSet);

  currentTB = globals.toolbarx->get_toolbar(TB_GRID);
  int nn = 0;
  for ( nn=0; nn<6; nn++ ) // dont let'm do what they aints pos to.
    {
      widget = currentTB->get_widget(nn);
      if(widget)
	SetSensitive(widget, bSet);
    }

  currentTB = globals.toolbarx->get_toolbar(TB_LINE);
  for ( nn=0; nn<6; nn++ ) // dont let'm do what they aints pos to.
    {
      widget = currentTB->get_widget(nn);
      if(widget)
	SetSensitive(widget, bSet);
    }
  currentTB = globals.toolbarx->get_toolbar(TB_FONT);
  for ( nn=0; nn<6; nn++ ) // dont let'm do what they aints pos to.
    {
      widget = currentTB->get_widget(nn);
      if(widget)
	SetSensitive(widget, bSet);
    }
  currentTB = globals.toolbarx->get_toolbar(TB_EDIT);
  for ( nn=0; nn<3; nn++ ) // dont let'm do what they aints pos to.
    {
      widget = currentTB->get_widget(nn);
      if(widget)
	SetSensitive(widget, bSet);
    }
}

void SetUpToolbars()
{
  evm_shadow_bar *currentTB = NULL;
  Widget widget = NULL;
  int max_file_toolbar_buttons  = 0;
  int max_grid_toolbar_buttons = 0;
  int max_line_toolbar_buttons = 0;
  int max_font_toolbar_buttons = 0;
  int max_edit_toolbar_buttons = 0;
  int current_cache_id = 0;
  int ii;

  // programatically determine the number of items in our array
  max_file_toolbar_buttons = sizeof(File_tb_config)/sizeof(ToolBarConfig);
  max_grid_toolbar_buttons = sizeof(Grid_tb_config)/sizeof(ToolBarConfig);
  max_line_toolbar_buttons = sizeof(Line_tb_config)/sizeof(ToolBarConfig);
  max_font_toolbar_buttons = sizeof(Font_tb_config)/sizeof(ToolBarConfig);
  max_edit_toolbar_buttons = sizeof(Edit_tb_config)/sizeof(ToolBarConfig);

  // create the toolbar construct
  globals.toolbarx = new evm_toolbar ( toolbar, MAX_TOOLBARS );

  // this points at the thing/object that gets passed as the client data
  // pointer in the callback.
  globals.toolbarx->set_info_pointer ( (XtPointer)NULL );
  globals.toolbarx->create_toolbar ( TB_FILE, "FileToolbar", (XtCallbackProc)kickme  );
  globals.toolbarx->create_toolbar ( TB_GRID, "GridToolbar", (XtCallbackProc)kickme );
  globals.toolbarx->create_toolbar ( TB_LINE, "LineToolbar", (XtCallbackProc)kickme );
  globals.toolbarx->create_toolbar ( TB_FONT, "FontToolbar", (XtCallbackProc)kickme );
  globals.toolbarx->create_toolbar ( TB_EDIT, "EditToolbar", (XtCallbackProc)kickme );

  // these are the pixmaps that get attached to toolbar widgets
  for(ii = 0; ii < max_file_toolbar_buttons; ii++)
    {
    // check what type of button we are
    switch(File_tb_config[ii].button_type)
      {
      case XmCHECKBUTTON:
      case XmPUSHBUTTON:
	globals.toolbarx->create_toolbar_entry( TB_FILE, File_tb_config[ii].button_type,
					True, False, -1, 0,
					(char*)File_tb_config[ii].name );
	break;
      case XmTITLE:
	globals.toolbarx->create_toolbar_entry( TB_FILE, File_tb_config[ii].button_type,
					True, True, -1, 0,
					(char*)File_tb_config[ii].name );
	break;
      case XmValTEXTFIELD:
	globals.toolbarx->create_toolbar_entry( TB_FILE, File_tb_config[ii].button_type,
					True, File_tb_config[ii].id, -1, 0,
					(char*)File_tb_config[ii].name );
	break;
      case XmValCOMBOLIST:
	globals.toolbarx->create_toolbar_entry( TB_FILE, File_tb_config[ii].button_type,
					True, True, -1, 0,
					(char*)File_tb_config[ii].name );
	break;
      case XmSEPARATOR:
	globals.toolbarx->create_toolbar_entry( TB_FILE, File_tb_config[ii].button_type );
	break;
      }
    }

  // these are the pixmaps that get attached to toolbar widgets
  for(ii = 0; ii < max_grid_toolbar_buttons; ii++)
    {
      // check what type of button we are
      switch(Grid_tb_config[ii].button_type)
	{
	case XmCHECKBUTTON:
	case XmPUSHBUTTON:
	  globals.toolbarx->create_toolbar_entry( TB_GRID, Grid_tb_config[ii].button_type,
					  True, False, -1, 0,
					  (char*)Grid_tb_config[ii].name );

	  break;
	case XmTITLE:
	  globals.toolbarx->create_toolbar_entry( TB_GRID, Grid_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Grid_tb_config[ii].name );
	  break;
	case XmSEPARATOR:
	  globals.toolbarx->create_toolbar_entry( TB_GRID, Grid_tb_config[ii].button_type );
	  break;
	case XmValTEXTFIELD:
	  globals.toolbarx->create_toolbar_entry( TB_GRID, Grid_tb_config[ii].button_type,
					  True, Grid_tb_config[ii].id, -1, 0,
					  (char*)Grid_tb_config[ii].name );
	  break;
	case XmValCOMBOLIST:
	  globals.toolbarx->create_toolbar_entry( TB_GRID,  Grid_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Grid_tb_config[ii].name );
	  break;
	}
    }


  // these are the pixmaps that get attached to toolbar widgets
  for(ii = 0; ii < max_line_toolbar_buttons; ii++)
    {
      // check what type of button we are
      switch(Line_tb_config[ii].button_type)
	{
	case XmCHECKBUTTON:
	case XmPUSHBUTTON:
	  globals.toolbarx->create_toolbar_entry( TB_LINE, Line_tb_config[ii].button_type,
					  True, False, -1, 0,
					  (char*)Line_tb_config[ii].name );
	  break;
	case XmTITLE:
	  globals.toolbarx->create_toolbar_entry( TB_LINE, Line_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Line_tb_config[ii].name );
	  break;
	case XmSEPARATOR:
	  globals.toolbarx->create_toolbar_entry( TB_LINE, Line_tb_config[ii].button_type );
	  break;
	case XmValTEXTFIELD:
	  globals.toolbarx->create_toolbar_entry( TB_LINE, Line_tb_config[ii].button_type,
					  True, Line_tb_config[ii].id, -1, 0,
					  (char*)Line_tb_config[ii].name );
	  break;
	case XmValCOMBOLIST:
	  globals.toolbarx->create_toolbar_entry( TB_LINE, Line_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Line_tb_config[ii].name );
	  break;
	}
    }

  // these are the pixmaps that get attached to toolbar widgets
  for(ii = 0; ii < max_font_toolbar_buttons; ii++)
    {
      // check what type of button we are
      switch(Font_tb_config[ii].button_type)
	{
	case XmCHECKBUTTON:
	case XmPUSHBUTTON:
	  globals.toolbarx->create_toolbar_entry( TB_FONT, Font_tb_config[ii].button_type,
					  True, False, -1, 0,
					  (char*)Font_tb_config[ii].name );
	  break;
	case XmTITLE:
	  globals.toolbarx->create_toolbar_entry( TB_FONT, Font_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Font_tb_config[ii].name );
	  break;
	case XmSEPARATOR:
	  globals.toolbarx->create_toolbar_entry( TB_FONT, Font_tb_config[ii].button_type );
	  break;
	case XmValTEXTFIELD:
	  globals.toolbarx->create_toolbar_entry( TB_FONT, Font_tb_config[ii].button_type,
					  True, Font_tb_config[ii].id, -1, 0,
					  (char*)Font_tb_config[ii].name );
	  break;
	case XmValCOMBOLIST:
	  globals.toolbarx->create_toolbar_entry( TB_FONT, Font_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Font_tb_config[ii].name );
	  break;
	}
    }

  // these are the pixmaps that get attached to toolbar widgets
  for(ii = 0; ii < max_edit_toolbar_buttons; ii++)
    {
      // check what type of button we are
      switch(Edit_tb_config[ii].button_type)
	{
	case XmCHECKBUTTON:
	case XmPUSHBUTTON:
	  globals.toolbarx->create_toolbar_entry( TB_EDIT, Edit_tb_config[ii].button_type,
					  True, False, -1, 0,
					  (char*)Edit_tb_config[ii].name );
	  break;
	case XmTITLE:
	  globals.toolbarx->create_toolbar_entry( TB_EDIT, Edit_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Edit_tb_config[ii].name );
	  break;
	case XmSEPARATOR:
	  globals.toolbarx->create_toolbar_entry( TB_EDIT, Edit_tb_config[ii].button_type );
	  break;
	case XmValTEXTFIELD:
	  globals.toolbarx->create_toolbar_entry( TB_EDIT, Edit_tb_config[ii].button_type,
					  True, Edit_tb_config[ii].id, -1, 0,
					  (char*)Edit_tb_config[ii].name );
	  break;
	case XmValCOMBOLIST:
	  globals.toolbarx->create_toolbar_entry( TB_EDIT, Edit_tb_config[ii].button_type,
					  True, True, -1, 0,
					  (char*)Edit_tb_config[ii].name );
	  break;
	}
    }

  // do necessary items for the correct operation of the toolbars
  // it creates widgets for the defined selections
  globals.toolbarx->finalize();

  if (globals.fasthelper == NULL )
    {
      globals.fasthelper = new fast_help(mainWindow);
      globals.fasthelper->set_output_callback(fast_help_callback);
    }
  globals.fasthelper->set_enabled(True);

  globals.fasthelper->add_help(globals.toolbarx->get_toolbar_proxy(TB_FILE),"File Toolbar",FH_POPUP|FH_STATUS);
  globals.fasthelper->add_help(globals.toolbarx->get_toolbar_proxy(TB_GRID),"Grid Toolbar",FH_POPUP|FH_STATUS);
  globals.fasthelper->add_help(globals.toolbarx->get_toolbar_proxy(TB_LINE),"Line Toolbar",FH_POPUP|FH_STATUS);
  globals.fasthelper->add_help(globals.toolbarx->get_toolbar_proxy(TB_FONT),"Font Toolbar",FH_POPUP|FH_STATUS);
  globals.fasthelper->add_help(globals.toolbarx->get_toolbar_proxy(TB_EDIT),"Edit Toolbar",FH_POPUP|FH_STATUS);

  currentTB = globals.toolbarx->get_toolbar(TB_FILE);
  for(ii = 0; ii < max_file_toolbar_buttons; ii++)
    {
      widget = currentTB->get_widget(ii);
      if(widget)
	{
	  if(File_tb_config[ii].tip !=  NULL)
	    AddToolTip ( widget, File_tb_config[ii].tip );

	  if(File_tb_config[ii].activateCallback != NULL
	     && File_tb_config[ii].button_type != XmCHECKBUTTON )
	    {
  	      XtAddCallback ( widget, XmNactivateCallback,
  			      File_tb_config[ii].activateCallback,
  			      (XtPointer)ii);
	    }
	  else if(File_tb_config[ii].activateCallback != NULL
	     && File_tb_config[ii].button_type == XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNvalueChangedCallback,
 			      File_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }

	  if(File_tb_config[ii].button_type == XmSEPARATOR)
	    {
	      XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL );
	    }

	  if(Grid_tb_config[ii].button_type == XmValTEXTFIELD)
	    {
	      if(strcmp(Grid_tb_config[ii].name, "Diagram Name") == 0)
		{
		  ActiveObject = widget;
		  XmProcessTraversal( ActiveObject, XmTRAVERSE_CURRENT);
		}
	    }
	}
    }

  // Now add the tool tips. cannot do this until after the finalize
  currentTB = globals.toolbarx->get_toolbar(TB_GRID);
  for(ii = 0; ii < max_grid_toolbar_buttons; ii++)
    {
      widget = currentTB->get_widget(ii);
      if(widget)
	{
	  if(Grid_tb_config[ii].tip !=  NULL)
	    AddToolTip ( widget, Grid_tb_config[ii].tip );

	  if( Grid_tb_config[ii].activateCallback != NULL
	      && Grid_tb_config[ii].button_type != XmCHECKBUTTON)
	    {
  	      XtAddCallback ( widget, XmNactivateCallback,
  			      Grid_tb_config[ii].activateCallback,
   			      (XtPointer)ii);
	    }
	  else if( Grid_tb_config[ii].activateCallback != NULL
		  && Grid_tb_config[ii].button_type == XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNvalueChangedCallback,
 			       Grid_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }
	  if(Grid_tb_config[ii].button_type == XmSEPARATOR)
	    {
	      XtVaSetValues ( widget, XmNwidth, 2, NULL );
	    }

	}
    }

  currentTB = globals.toolbarx->get_toolbar(TB_LINE);
  for(ii = 0; ii < max_line_toolbar_buttons; ii++)
    {
      widget = currentTB->get_widget(ii);
      if(widget)
	{
	  if(Line_tb_config[ii].tip !=  NULL)
	    AddToolTip ( widget, Line_tb_config[ii].tip );

	  if( Line_tb_config[ii].activateCallback != NULL
	     && Line_tb_config[ii].button_type != XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNactivateCallback,
 			      Line_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }
	  else if( Line_tb_config[ii].activateCallback != NULL
		  && Line_tb_config[ii].button_type == XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNvalueChangedCallback,
 			       Line_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }
	  if(Line_tb_config[ii].button_type == XmSEPARATOR)
	    {
	      XtVaSetValues ( widget, XmNwidth, 2, NULL );
	    }

	}
    }

  currentTB = globals.toolbarx->get_toolbar(TB_FONT);
  for(ii = 0; ii < max_font_toolbar_buttons; ii++)
    {
      widget = currentTB->get_widget(ii);
      if(widget)
	{
	  if(Font_tb_config[ii].tip !=  NULL)
	    AddToolTip ( widget, Font_tb_config[ii].tip );

	  if( Font_tb_config[ii].activateCallback != NULL
	     && Font_tb_config[ii].button_type != XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNactivateCallback,
 			      Font_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }
	  else if( Font_tb_config[ii].activateCallback != NULL
		  && Font_tb_config[ii].button_type == XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNvalueChangedCallback,
 			       Font_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }
	  if(Font_tb_config[ii].button_type == XmSEPARATOR)
	    {
	      XtVaSetValues ( widget, XmNwidth, 2, NULL );
	    }
	}
    }

  currentTB = globals.toolbarx->get_toolbar(TB_EDIT);
  for(ii = 0; ii < max_font_toolbar_buttons; ii++)
    {
      widget = currentTB->get_widget(ii);
      if(widget)
	{
	  if(Edit_tb_config[ii].tip !=  NULL)
	    AddToolTip ( widget, Edit_tb_config[ii].tip );

	  if( Edit_tb_config[ii].activateCallback != NULL
	     && Edit_tb_config[ii].button_type != XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNactivateCallback,
 			      Edit_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }
	  else if( Edit_tb_config[ii].activateCallback != NULL
		  && Edit_tb_config[ii].button_type == XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNvalueChangedCallback,
 			       Edit_tb_config[ii].activateCallback,
 			      (XtPointer)ii);
	    }
	  if(Edit_tb_config[ii].button_type == XmSEPARATOR)
	    {
	      XtVaSetValues ( widget, XmNwidth, 2, NULL );
	    }
	}
    }


  char_list_xt *comboitems = new char_list_xt ( 1, 64 ); // they expand when you put stuff in...
  comboitems->set_entry ( 0, "Default" );
  comboitems->set_entry ( 1, "Decorative" );
  comboitems->set_entry ( 2, "Roman" );
  comboitems->set_entry ( 3, "Script" );
  comboitems->set_entry ( 4, "Swiss" );
  comboitems->set_entry ( 5,  "Modern");
  comboitems->set_entry ( 6, "Teletype");
  globals.toolbarx->set_bar_combobox_list ( TB_FONT, FONT_FAMILY, comboitems ); // fill a combo box

  char_list_xt *domboitems = new char_list_xt ( 1, 64 ); // they expand when you put stuff in...
  domboitems->set_entry ( 0, "Foreground"  );
  domboitems->set_entry ( 1, "Tan"  );
  domboitems->set_entry ( 2, "Yellow"  );
  domboitems->set_entry ( 3, "Red"  );
  domboitems->set_entry ( 4, "Green"  );
  domboitems->set_entry ( 5, "Navy Blue"  );
  globals.toolbarx->set_bar_combobox_list ( TB_LINE, LINE_COLOR, domboitems ); // fill a combo box

  char_list_xt *eomboitems = new char_list_xt ( 1, 64 ); // they expand when you put stuff in...
  eomboitems->set_entry ( 0, "Solid"  );
  eomboitems->set_entry ( 1, "Dotted"  );
  eomboitems->set_entry ( 2, "???"  );
  globals.toolbarx->set_bar_combobox_list ( TB_LINE, LINE_STYLE, eomboitems ); // fill a combo box

  char_list_xt *fomboitems = new char_list_xt ( 1, 64 ); // they expand when you put stuff in...
  fomboitems->set_entry ( 0, "None"  );
  fomboitems->set_entry ( 1, "Pushbutton"  );
  globals.toolbarx->set_bar_combobox_list ( TB_EDIT, EDIT_OBJECT, fomboitems ); // fill a combo box

  globals.toolbarx->set_bar_combobox_callback ( TB_LINE, LINE_COLOR, tb_color_cb );
  globals.toolbarx->set_bar_combobox_callback ( TB_LINE, LINE_STYLE, tb_linestyle_cb );
  globals.toolbarx->set_bar_combobox_callback ( TB_FONT, FONT_FAMILY, tb_fontfamily_cb );
  globals.toolbarx->set_bar_combobox_callback ( TB_EDIT, EDIT_OBJECT, tb_editobject_cb );

  // FIX the freeking combobox size???? its too big.
  // lets try some s**t...
  currentTB = globals.toolbarx->get_toolbar(TB_LINE );
  if (currentTB )
    {
      Widget comboooo = currentTB ->get_widget(LINE_COLOR);
      if (comboooo)
	{  // ooo this works! wooohooo 7-7-06 VG
	  XtVaSetValues( comboooo, XmNcolumns, 10, NULL );
	}
      comboooo = currentTB ->get_widget( LINE_STYLE );
      if (comboooo)
	  XtVaSetValues( comboooo, XmNcolumns, 6, NULL );

      currentTB = globals.toolbarx->get_toolbar(TB_FONT );
      comboooo = currentTB ->get_widget( FONT_FAMILY  );
      if (comboooo)
	  XtVaSetValues( comboooo, XmNcolumns, 11, NULL );

    }


  delete comboitems;
  delete domboitems;
  delete eomboitems;
  delete fomboitems;
  comboitems = NULL;

  // these calls can be done at any time, but if they are done here,
  // the tool wont be a-flashin.

  globals.toolbarx->max_toolbar (TB_FILE);
  globals.toolbarx->max_toolbar (TB_GRID);
  globals.toolbarx->max_toolbar (TB_LINE );
  globals.toolbarx->max_toolbar (TB_FONT );
  globals.toolbarx->max_toolbar (TB_EDIT );
  UpdateToolbars();
  // globals.toolbarx->DebugDump();
}


void file_callback( Widget, XtPointer client_data, XtPointer);
void edit_callback( Widget, XtPointer , XtPointer );





void tb_load_cb ( Widget, XtPointer, XtPointer)
{
  file_callback( NULL, (XtPointer)1, NULL );
}

void tb_name_cb ( Widget, XtPointer, XtPointer)
{
}
void tb_save_cb ( Widget, XtPointer, XtPointer)
{
  file_callback( NULL, (XtPointer)2, NULL );
}
void tb_saveas_cb ( Widget, XtPointer, XtPointer)
{
  file_callback( NULL, (XtPointer)3, NULL );
}

void tb_showgrid_cb ( Widget, XtPointer, XtPointer call_data)
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call_data;
  globals.show_grid = acs->set;
  if ( globals.blocdoc )
    {
      picture_list *pxl = globals.blocdoc->get_pictures();
      if ( pxl )
	pxl->render ( globals.blocdoc->get_canvas() );
    }
}

void tb_gridsnap_cb ( Widget, XtPointer, XtPointer call_data)
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call_data;
  globals.snappy = acs->set;
  // XmToggleButtonSetState ( snapButton, acs->set, False);
}

void tb_gridsize_cb ( Widget, XtPointer, XtPointer)
{
  edit_callback(NULL, (XtPointer)4, NULL );
}

void tb_snapsize_cb ( Widget, XtPointer, XtPointer)
{
  edit_callback(NULL, (XtPointer)5, NULL );
}

void tb_color_cb ( Widget, XtPointer, XtPointer)
{
}

void tb_linewidth_cb ( Widget, XtPointer, XtPointer)
{
  edit_callback(NULL, (XtPointer)7, NULL );
}
void tb_linestyle_cb ( Widget, XtPointer, XtPointer)
{
}

void tb_fill_cb ( Widget, XtPointer, XtPointer call_data)
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call_data;
}

void tb_fontfamily_cb ( Widget, XtPointer, XtPointer)
{
}

void tb_fontpoints_cb(Widget, XtPointer, XtPointer)
{
  edit_callback(NULL, (XtPointer)6, NULL );
}

void tb_editmode_cb(Widget, XtPointer, XtPointer call_data)
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call_data;
  globals.editmode = acs->set;
  // XmToggleButtonSetState ( editModeButton, acs->set, False);
}

void tb_editobject_cb(Widget, XtPointer, XtPointer)
{
}





void findpingroup_callback(Widget, XtPointer, XtPointer call)
{
  char *pingroup = NULL;
  XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
  switch ( acs->reason )
    {
    case XmCR_OK:
    case XmCR_APPLY:
      if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
        {
// 	  if (gdt_instrument)
// 	    {
// 	      gdt_instrument->set_pingroup( pingroup);
// 	      evm_shadow_bar *currentTB = globals.toolbarx->get_toolbar(TB_INSTRUMENT);
// 	      if ( currentTB )
// 		{
// 		  Widget widget = currentTB->get_widget(INST_PTXT); // pin name widget
// 		  if(widget)
// 		    XmTextSetString ( widget, (char*) ( gdt_instrument->get_pingroup()? gdt_instrument->get_pingroup():"") );
// 		}
// 	    }
	  if( pingroup ) XtFree ( pingroup );
        }
      break;
    case XmCR_CANCEL:
    default :
      break;
    }
}


/// pseudo func to get around combo box limitations 7-22-02 VG
void iComboBoxSetString ( Widget combobox, const char *string )
{
  if ( combobox )
    {
      Widget text = XtNameToWidget(combobox, "Text");
      if ( text )
	{
	  XmTextFieldSetString ( text, (char*)(string ? string : "") );
	}
    }
}

void tb_dispsite_cb (Widget widget, XtPointer, XtPointer call )
{
//    char *txt = NULL;
//   int site_number = 0;
//   XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
//   if (XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &txt))
//     {
//       if (*txt)
// 	{
// 	  sscanf ( txt, "%d", &site_number );
// 	  SharedMemory::lock shmLock;
// 	  // check to see if the site is loaded if not it produces BAD errors
// 	  if ( EV_CURTP->GetLoadedSites().IsSiteSet(site_number) )
// 	    {
// 	      if (site_number != EV_CURTP->GetDisplayableSite() )
// 		{
// 		  EV_CURTP->SetDisplayableSite( site_number );
// 		  sites_callback( NULL, NULL, NULL );
// 		}
// 	    }
// 	  else // didnt work, put back displayable site
// 	    {
// 	      char junk[128];
// 	      site_number = EV_CURTP->GetDisplayableSite();
// 	      sprintf ( junk, "%d", site_number );
// 	      iComboBoxSetString ( widget, junk );
// 	    }
// 	}
//       XtFree(txt);
//     }
}
























//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: evm_tab_manager.cxx
// Created: Apr 24, 2006
// Description:
//

#include <X11/cursorfont.h>

#define THEIGHT 23  // height of the default tab drawn button
#define FUDGE 20    // fudge factor to add to the width of text
#define BOTTOMOFF 2 // bottom offset in bottom orientation
#define TOPOFF 1    // top offset in top orientation


evm_tab::evm_tab ( const char* istr, Widget iwid, int isize )
  : tabString(NULL),
    childWidget(iwid),
    width(isize),
    xpos(0),
    sensitive(True),
    toolTip(NULL)
{
  set_str (istr);
}

evm_tab::~evm_tab()
{
  if (tabString)
    {
      delete [] tabString;
      tabString = NULL;
    }
  if (toolTip)
    {
      delete [] toolTip;
      toolTip = NULL;
    }
  if ( childWidget )
    childWidget = NULL;
}

void evm_tab::set_str ( const char* str )
{
  if (tabString)
    {
      delete [] tabString;
      tabString = NULL;
    }
  if ( str )
    {
      tabString = new char [ strlen(str) + 1 ];
      strcpy ( tabString, str );
    }
}

void evm_tab::set_tooltip ( const char* str )
{
  if (toolTip)
    {
      delete [] toolTip;
      toolTip = NULL;
    }
  if ( str )
    {
      toolTip = new char [ strlen(str) + 1 ];
      strcpy ( toolTip, str );
    }
}

evm_tab_manager::evm_tab_manager ( Widget parent, int orientation, int slope )
  :
  pointer_base (),
  parent_widget(parent),
  tab_orientation(orientation),
  edge_slope(slope),
  tabManager(NULL),
  leftForm(NULL),
  rightForm(NULL),
  tabArea(NULL),
  selected(0),
  move_service(0),
  copy_service(0),
  closer_service(0)
{
  page_notify_callback = NULL;
  doubleclick_callback = NULL;
  delete_notification_callback = NULL;
  tooltip_change_callback = NULL;

  // we had better be stuffing this into a form...
  tabManager = XtVaCreateManagedWidget("tabManager", xmFormWidgetClass, parent_widget,
				       XmNtopAttachment, XmATTACH_FORM,
				       XmNrightAttachment, XmATTACH_FORM,
				       XmNleftAttachment, XmATTACH_FORM,
				       XmNbottomAttachment, XmATTACH_FORM,
				       XmNborderWidth, 0,
				       NULL);
  // tab_orientation, true = bottom, false = top
  leftForm = XtVaCreateManagedWidget("leftForm", xmFormWidgetClass, tabManager,
				     XmNtopAttachment,
				     tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
				     XmNrightAttachment, XmATTACH_NONE,
				     XmNleftAttachment, XmATTACH_FORM,
				     XmNbottomAttachment,
				     tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_NONE,
				     NULL );
  rightForm = XtVaCreateManagedWidget("rightForm", xmFormWidgetClass, tabManager,
				      XmNtopAttachment,
				      tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
				      XmNrightAttachment, XmATTACH_FORM,
				      XmNleftAttachment, XmATTACH_NONE,
				      XmNbottomAttachment,
				      tab_orientation == EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_FORM,
				      NULL );
  // must be a drawnbutton instead of a drawing area, as to get access to the fonts in the widget
  tabArea = XtVaCreateManagedWidget("tabArea", xmDrawnButtonWidgetClass, tabManager,
				    XmNtopAttachment,
				    tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_WIDGET,
				    XmNrightWidget, rightForm,
				    XmNleftAttachment, XmATTACH_WIDGET,
				    XmNleftWidget, leftForm,
				    XmNbottomAttachment,
				    tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_NONE,
				    XmNheight, THEIGHT-1,
				    XmNborderWidth, 0, // drawn button only
				    XmNhighlightThickness, 0, // drawn button only
				    NULL );
  XtAddEventHandler ( tabArea, ButtonPressMask | PointerMotionMask | Button1MotionMask| Button2MotionMask
		      | ButtonReleaseMask| LeaveWindowMask
		      | KeyPressMask  | ExposureMask
		      | StructureNotifyMask | OwnerGrabButtonMask,
		      False, (XtEventHandler) evm_tab_manager_events, this );
}

evm_tab_manager::~evm_tab_manager()
{
  page_notify_callback = NULL;
  doubleclick_callback= NULL;
  delete_notification_callback= NULL;  // stop talking!
  tooltip_change_callback = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

evm_tab *evm_tab_manager::alloc_node (const char *iname, Widget ichild, int iwidth )
{
  return new evm_tab(iname, ichild, iwidth);
}

void evm_tab_manager::dealloc_node ( int at_index )
{
  if ( get_index ( at_index ) != NULL )
    {
      evm_tab* temp = ( evm_tab*)get_index ( at_index );
      delete temp;
      temp = NULL;
      clear_index ( at_index );
    }
}

Widget evm_tab_manager::get_manager() { return tabManager; }
Widget evm_tab_manager::get_embed_left() { return leftForm; }
Widget evm_tab_manager::get_embed_right() { return rightForm; }
Widget evm_tab_manager::get_tabs() { return tabArea; }
int evm_tab_manager::get_slope() { return edge_slope; }
int evm_tab_manager::get_orientation() { return tab_orientation; }

int evm_tab_manager::num_tabs() // returns the number of tabs
{
  return get_last()+1;
}

evm_tab* evm_tab_manager::get_tab(int num )
{
  return (evm_tab*)get_index ( num );
}

const char *evm_tab_manager::get_tab_name ( unsigned nn ) // returns string in the tab
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    return tabx->get_str();
  return NULL;
}

const char *evm_tab_manager::get_tab_tooltip ( unsigned nn ) // returns string in the tab
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    return tabx->get_tooltip();
  return NULL;
}

Widget evm_tab_manager::get_tab_widget ( unsigned nn ) // returns the controlled widget
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    return tabx->get_widget();
  return NULL;
}

int evm_tab_manager::get_tab_width ( unsigned nn ) // returns the tab width
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    return tabx->get_width();
  return 0;
}

int evm_tab_manager::get_tab_xpos ( unsigned nn ) // returns the tab xposition
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    return tabx->get_xpos();
  return 0;
}

int evm_tab_manager::get_tab_height() // returns the tab height
{
  return THEIGHT-2;  // all tabs are the same height
}

void evm_tab_manager::set_tab_width (unsigned nn, int value, int xpos )  // sets the pixel width of the tab
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    tabx->set_xw ( xpos, value );
}

void evm_tab_manager::set_tab_name ( unsigned nn, const char *str )
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    tabx->set_str(str);
}

void evm_tab_manager::set_tab_sensitive ( unsigned nn, int state )
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    tabx->set_sensitive(state);
}

int evm_tab_manager::get_tab_sensitive ( unsigned nn )
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    return tabx->get_sensitive();
  return False;
}

void evm_tab_manager::set_tab_tooltip ( unsigned nn, const char *str )
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    tabx->set_tooltip(str);
}

void evm_tab_manager::set_tab_widget ( unsigned nn, Widget child, int clear )
{
  evm_tab *tabx = get_tab(nn);
  if (tabx)
    {
      if ( clear )
	{
	  Widget goner = tabx->get_widget();
	  if ( goner )
	    {
	      tabx->set_widget(NULL);
	      XtUnmanageChild(goner);
	      XtDestroyWidget(goner);
	    }
	}
      tabx->set_widget(child ); // controlled widget
      if ( child )
	XtVaSetValues ( child,
			XmNtopAttachment, XmATTACH_FORM,
			XmNtopOffset, tab_orientation?0:THEIGHT,
			XmNrightAttachment, XmATTACH_FORM,
			XmNleftAttachment, XmATTACH_FORM,
			XmNbottomAttachment, XmATTACH_FORM,
			XmNbottomOffset, tab_orientation?THEIGHT:0,
			NULL );
    }
}

void evm_tab_manager::set_slope ( int value )
{
  edge_slope = value;
  render();
}

void evm_tab_manager::set_orientation ( int value )
{
  tab_orientation = value;
  // move internal widgets around
  int nn =0, num = num_tabs();
  evm_tab *tabx = NULL;

  for ( nn =0; nn<num; nn++)
    {
      tabx = get_tab(nn);
      if (tabx && tabx->get_widget() )
	XtVaSetValues ( tabx->get_widget(),
			XmNtopAttachment, XmATTACH_FORM,
			XmNtopOffset, tab_orientation==EVM_TAB_BOTTOM?0:THEIGHT,
			XmNrightAttachment, XmATTACH_FORM,
			XmNleftAttachment, XmATTACH_FORM,
			XmNbottomAttachment, XmATTACH_FORM,
			XmNbottomOffset, tab_orientation==EVM_TAB_BOTTOM?THEIGHT:0,
			NULL );
    }
  if (leftForm)
    XtVaSetValues ( leftForm,
		    XmNtopAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_NONE,
		    XmNleftAttachment, XmATTACH_FORM,
		    XmNbottomAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_NONE,
		    NULL );
  if (rightForm )
    XtVaSetValues ( rightForm,
		    XmNtopAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_FORM,
		    XmNleftAttachment, XmATTACH_NONE,
		    XmNbottomAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_FORM,
		    NULL );

  if ( tabArea )
    XtVaSetValues ( tabArea,
		    XmNtopAttachment, tab_orientation==EVM_TAB_BOTTOM?XmATTACH_NONE:XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_WIDGET,
		    XmNrightWidget, rightForm,
		    XmNleftAttachment, XmATTACH_WIDGET,
		    XmNleftWidget, leftForm,
		    XmNbottomAttachment,tab_orientation==EVM_TAB_BOTTOM?XmATTACH_FORM:XmATTACH_FORM,
		    NULL );
}

// selected tab
int evm_tab_manager::select_tab (int pos, int and_render ) // select this tab, my incur some scroll changes
{
  if ( pos >= 0 && pos < num_tabs() && pos != selected )
    {
      evm_tab *tab1 = get_tab(selected);
      evm_tab *tab2 = get_tab(pos);
      if (tab1 && tab2)
	{
	  if ( tab1->get_widget() != tab2->get_widget() ) // copies will flash
	    if ( tab1->get_widget() )
	      XtUnmanageChild (tab1->get_widget() );

	  selected = pos;

	  tab2 = get_tab(selected);
	  if ( tab2 && tab2->get_widget() )
	    XtManageChild ( tab2->get_widget() );

	  if ( and_render == True )
	    render();

	  if ( page_notify_callback ) // report after we have completed the change
	    page_notify_callback( tab2->get_widget(), (XtPointer)selected, (XtPointer)NULL );
	}
    }
  return selected;
}

int evm_tab_manager::selected_tab() // returns the currently selected tab number
{
  return selected;
}

Widget evm_tab_manager::selected_child() // returns the currently selected tabs child widget
{
  evm_tab *tabx = get_tab(selected);
  if (tabx) return tabx->get_widget();
  return NULL;
}

void evm_tab_manager::set_move_service ( int value ) { move_service = value; }
int evm_tab_manager::get_move_service () { return move_service; }
void evm_tab_manager::set_copy_service ( int value ) { copy_service = value; }
int evm_tab_manager::get_copy_service () { return copy_service; }

// tab management
int evm_tab_manager::insert_tab( int atpos, const char *name, Widget child ) // insert a new tab name, child
{
  if ( name )
    {
      if ( child )
	{
	  if ( atpos != selected ) XtUnmanageChild (child);
	  else XtManageChild (child);
	}
      evm_tab *tabx = alloc_node (name,child,0);
      insert_index( atpos, (void*)tabx ); // tabs.insert_pointer_address (atpos, tabx);
      if ( child )
	XtVaSetValues ( child,
			XmNtopAttachment, XmATTACH_FORM,
			XmNtopOffset, tab_orientation==EVM_TAB_BOTTOM?0:THEIGHT,
			XmNrightAttachment, XmATTACH_FORM,
			XmNleftAttachment, XmATTACH_FORM,
			XmNbottomAttachment, XmATTACH_FORM,
			XmNbottomOffset, tab_orientation==EVM_TAB_BOTTOM?THEIGHT:0,
			NULL );
      if ( atpos == selected && child ) XtManageChild (child);
      render();
      return 0;
    }
  return 1;
}

int evm_tab_manager::delete_tab( int atpos ) // delete the tab, destroy the child?
{
  evm_tab *tabx = get_tab(atpos);
  if (tabx)
    {
      Widget goner = tabx->get_widget();
      if ( goner )
	{
	  if ( delete_notification_callback ) // report that this widget is history.
	    delete_notification_callback( goner, (XtPointer)atpos, (XtPointer)NULL );
	  tabx->set_widget(NULL);
	  XtUnmanageChild(goner);
	  XtDestroyWidget(goner);
	  goner = NULL;
	}
      remove_index (atpos);
      compress_array();
      calculate_internals();
      render();
      return 1;
    }
  return 0;
}

int evm_tab_manager::move_tab( int tab, int topos )  // simple swap
{
  if (get_move_service ())
    if ( tab >= 0 && topos >= 0 && tab != topos )
      {
	if ( tab < topos )
	  {
	    move_index ( tab, topos+1 );
	  }
	else
	  {
	    move_index ( tab, topos );
	  }
	return 0;
      }
  return 1;
}

int evm_tab_manager::copy_tab( int tab, int topos )  // simple clone
{
  if (get_copy_service())
    if ( tab >= 0 )
      {
	evm_tab *tabx = get_tab(tab);
	if (tabx)
	  {
	    if ( topos>= 0 )
	      {
		evm_tab *mytab = alloc_node ( tabx->get_str(), tabx->get_widget(), 0 );
		if (mytab)
		  {
		    insert_tab(topos, mytab->get_str(), mytab->get_widget() );
		    delete mytab;
		    mytab= NULL;
		    return 0;
		  }
	      }
	    else return append_tab ( tabx->get_str(), tabx->get_widget() );
	  }
      }
  return 1;
}

int evm_tab_manager::append_tab( const char *name, Widget child )  // simple clone
{
  return ( insert_tab( get_last()+1, name, child ));
}

void evm_tab_manager::set_close_service(int value) // tab closer service
{
  closer_service = value; // set the state
  render();  // and draw it...
}

int evm_tab_manager::get_close_service()
{
  return closer_service;
}

// drawing
void evm_tab_manager::render ()
{
  if ( tabManager == (Widget)NULL ) return;

  if ( !XtIsRealized(tabManager)) return;

  Display *dpy = XtDisplay(tabArea);
  if ( dpy == ( Display*)NULL ) return;

  Window wid = XtWindow(tabArea);
  if ( wid == 0 ) return;

  GC gcnorm = 0;
  XGCValues gcv;
  int nn = 0;
  XmString xstr = NULL;
  XmFontList fontlist = NULL; /* do not free */
  Dimension width=0, height=0;
  Pixel fg = 0, bg = 0, ts =0, bs = 0;

  gcv.function = GXcopy;
  gcnorm = XCreateGC(dpy, wid, GCFunction, &gcv );

  XtVaGetValues ( tabArea,  /* collect widget values to use */
		  XmNwidth, &width,
		  XmNheight, &height,
		  XmNtopShadowColor, &ts,
		  XmNbottomShadowColor, &bs,
		  XmNforeground, &fg,
		  XmNbackground, &bg,
		  XmNfontList, &fontlist,
		  NULL );

  XSetForeground (dpy, gcnorm, bg );  // clear area
  XFillRectangle( dpy, wid, gcnorm, 0, 0,  width, height );

  int num = num_tabs();
  int cwidth = 0;
  int twidth = 0;
  XPoint poly[5];
  evm_tab* tabx = NULL;
  // draw unselected tabs foward
  for ( nn=0; nn<num; nn++ )
    {
      xstr = XmStringCreateSimple ((char*)get_tab_name(nn) ); /* make xmstring */
      twidth = XmStringWidth ( fontlist, xstr )+FUDGE;
      if ( nn != selected )
	{
	  if ( tab_orientation==EVM_TAB_BOTTOM )
	    {
	      poly[0].x = poly[4].x = cwidth;
	      poly[0].y = poly[4].y = 0;
	      poly[1].x = cwidth+edge_slope;
	      poly[1].y = height-BOTTOMOFF;
	      poly[2].x = cwidth+twidth+edge_slope;
	      poly[2].y = height-BOTTOMOFF;
	      poly[3].x = cwidth+twidth+edge_slope+edge_slope;
	      poly[3].y = 0;
	      XSetForeground (dpy, gcnorm, bg );
	      XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
	      XSetForeground (dpy, gcnorm, bs );
	      XDrawLines (dpy, wid, gcnorm, poly, 5, CoordModeOrigin );
	      if ( get_tab_sensitive(nn) )
		XSetForeground (dpy, gcnorm, fg );
	      else
		XSetForeground (dpy, gcnorm, bs );
	      XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
			     cwidth,
			     ((height - 21)/2) + 4 - BOTTOMOFF, /* assumes normal geometry fonts */
			     twidth+edge_slope+edge_slope,
			     XmALIGNMENT_CENTER,
			     XmSTRING_DIRECTION_L_TO_R,
			     NULL );
	    }
	  else // tabs on top
	    {
	      poly[0].x = poly[4].x = cwidth;
	      poly[0].y = poly[4].y = height-TOPOFF;
	      poly[1].x = cwidth+edge_slope;
	      poly[1].y = TOPOFF;
	      poly[2].x = cwidth+twidth+edge_slope;
	      poly[2].y = TOPOFF;
	      poly[3].x = cwidth+twidth+edge_slope+edge_slope;
	      poly[3].y = height-TOPOFF;
	      XSetForeground (dpy, gcnorm, bg );
	      XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
	      XSetForeground (dpy, gcnorm, bs );
	      XDrawLines (dpy, wid, gcnorm, poly, 5, CoordModeOrigin );
	      if ( get_tab_sensitive(nn) )
		XSetForeground (dpy, gcnorm, fg );
	      else
		XSetForeground (dpy, gcnorm, bs );
	      XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
			     cwidth,
			     ((height - 21)/2) + 4, /* assumes normal geometry fonts */
			     twidth+edge_slope+edge_slope,
			     XmALIGNMENT_CENTER,
			     XmSTRING_DIRECTION_L_TO_R,
			     NULL );
	    }
	}
      XmStringFree(xstr); /* clean up */
      cwidth += (twidth+edge_slope);
    }

  // draw selected tab
  cwidth = 0;
  for ( nn=0; nn<num; nn++ )
    {
      xstr = XmStringCreateSimple ((char*) get_tab_name(nn) ); /* make xmstring */
      twidth = XmStringWidth ( fontlist, xstr )+FUDGE;
      set_tab_width(nn, twidth, cwidth );
      if ( nn == selected )
	{
	  if ( tab_orientation==EVM_TAB_BOTTOM )
	    {
	      poly[0].x = poly[4].x = cwidth;
	      poly[0].y = poly[4].y = 0;
	      poly[1].x = cwidth+edge_slope;
	      poly[1].y = height-BOTTOMOFF;
	      poly[2].x = cwidth+twidth+edge_slope;
	      poly[2].y = height-BOTTOMOFF;
	      poly[3].x = cwidth+twidth+edge_slope+edge_slope;
	      poly[3].y = 0;
	      XSetForeground (dpy, gcnorm, ts );
	      XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
	      XSetForeground (dpy, gcnorm, fg );
 	      XDrawLines (dpy, wid, gcnorm, poly, 4, CoordModeOrigin );
	      XSetForeground (dpy, gcnorm, fg );
	      XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
			     cwidth,
			     ((height - 21)/2) + 4 - BOTTOMOFF, /* assumes normal geometry fonts */
			     twidth+edge_slope+edge_slope,
			     XmALIGNMENT_CENTER,
			     XmSTRING_DIRECTION_L_TO_R,
			     NULL );
	    }
	  else
	    {
	      poly[0].x = poly[4].x = cwidth;
	      poly[0].y = poly[4].y = height;
	      poly[1].x = cwidth+edge_slope;
	      poly[1].y = TOPOFF;
	      poly[2].x = cwidth+twidth+edge_slope;
	      poly[2].y = TOPOFF;
	      poly[3].x = cwidth+twidth+edge_slope+edge_slope;
	      poly[3].y = height;
	      XSetForeground (dpy, gcnorm, ts );
	      XFillPolygon(dpy, wid, gcnorm, poly, 4, Convex, CoordModeOrigin );
	      XSetForeground (dpy, gcnorm, fg );
 	      XDrawLines (dpy, wid, gcnorm, poly, 4, CoordModeOrigin );
	      if ( get_tab_sensitive(nn) )
		XSetForeground (dpy, gcnorm, fg );
	      else
		XSetForeground (dpy, gcnorm, bs );
	      XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
			     cwidth,
			     ((height - 21)/2) + 4, /* assumes normal geometry fonts */
			     twidth+edge_slope+edge_slope,
			     XmALIGNMENT_CENTER,
			     XmSTRING_DIRECTION_L_TO_R,
			     NULL );
	    }
	}
      XmStringFree(xstr); /* clean up */
      cwidth += (twidth+edge_slope);
    }
  // draw last line
  XSetForeground (dpy, gcnorm, bs ); /* draw fg bar */
  if ( tab_orientation==EVM_TAB_BOTTOM )
    XDrawLine (dpy, wid, gcnorm, cwidth+edge_slope, 0, width, 0 );
  else
    XDrawLine (dpy, wid, gcnorm, cwidth+edge_slope, height-TOPOFF, width, height-TOPOFF );

  if (get_close_service() ) //  closer area width-16
    {
      XSetForeground (dpy, gcnorm, bg );// clear the rightmost region
      XFillRectangle( dpy, wid, gcnorm, width-18, 0, 18, height );
      XSetForeground (dpy, gcnorm, ts );  // draw ts
      XFillRectangle( dpy, wid, gcnorm, width-16, 3, 15, 15 );
      XSetForeground (dpy, gcnorm, bs );  // draw bs lines
      XDrawLine (dpy, wid, gcnorm, width-15, height-3, width-1, height-3 );
      XDrawLine (dpy, wid, gcnorm, width-1, height-3, width-1, 4 );
      XSetForeground (dpy, gcnorm, fg );  // draw 'X'
      XDrawString(dpy,wid,gcnorm, width-10, height-6, "X", strlen("X") );
      XDrawString(dpy,wid,gcnorm, width-11, height-6, "X", strlen("X") );
    }
  XFreeGC( dpy, gcnorm);
  XmUpdateDisplay( tabArea );
}

// widget embedding
void evm_tab_manager::add_form_left ( Widget incoming )
{
  if ( incoming && XtParent(incoming) == leftForm )
    XtVaSetValues ( incoming,
		    XmNtopAttachment, XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_FORM,
		    XmNleftAttachment, XmATTACH_FORM,
		    XmNbottomAttachment, XmATTACH_FORM,
		    NULL );
}
void evm_tab_manager::add_form_right ( Widget incoming )
{
  if ( incoming && XtParent(incoming) == rightForm )
    XtVaSetValues ( incoming,
		    XmNtopAttachment, XmATTACH_FORM,
		    XmNrightAttachment, XmATTACH_FORM,
		    XmNleftAttachment, XmATTACH_FORM,
		    XmNbottomAttachment, XmATTACH_FORM,
		    NULL );
}

// changed page callback
void evm_tab_manager::add_page_change ( XtCallbackProc callback )
{
  page_notify_callback = callback;
}

void evm_tab_manager::add_doubleclick ( XtCallbackProc callback )
{
  doubleclick_callback = callback;
}

void evm_tab_manager::delete_page ( XtCallbackProc callback )
{
   delete_notification_callback = callback;
}

XtCallbackProc evm_tab_manager::get_tooltip_callback()
{
  return tooltip_change_callback;
}

XtCallbackProc evm_tab_manager::get_doubleclick_callback()
{
  return doubleclick_callback;
}

void evm_tab_manager::evm_tab_manager_events ( Widget widget, XtPointer client, XtPointer data )
{
  evm_tab_manager *etm = (evm_tab_manager*)client;
  XEvent *event = (XEvent *) data;
  static int cache_start_select = -1;
  static Cursor x_cursor = None;
  Dimension width = 0;
  static int was_tab = -1;
  static Time oldtime;

  if (etm == NULL || event == NULL || widget == NULL ) return; // not in context

  if ( etm->get_close_service() )
    XtVaGetValues(widget, XmNwidth, &width, NULL );

  switch ( event->type )
    {
    case Expose :
      do
	{
	  if ( etm )
	    {
	      etm->render();
	    }
	}
      while ( XCheckWindowEvent( XtDisplay(widget), XtWindow(widget), ExposureMask, event) );
      break;

    case ConfigureNotify:
      break;

    case ButtonPress:
      if ( event->xbutton.button == 1 )
	{
	  int iselect = -1; // decode position to tab number or tab scrollers
	  int sub1 = event->xbutton.x; // normalized click value
	  int nn = 0, div1 = 0;
	  for ( nn=0; nn<etm->num_tabs(); nn++)
	    {
	      if ( sub1 >= div1 && sub1 < div1+etm->get_tab_width(nn)+etm->get_slope() )
		{
		  if ( etm->get_tab_sensitive(nn) ) // dont select greyed tab
		    iselect = nn;
		}
	      div1 = div1 + etm->get_tab_width(nn) + etm->get_slope();
	    }

	  if ( (event->xbutton.state & ShiftMask) && etm->get_move_service() ) //  shift == move
	    {
	      cache_start_select = iselect;
	      if (x_cursor != None)
		{
		  XUndefineCursor( XtDisplay(widget), XtWindow(widget) );
		  XFreeCursor ( XtDisplay(widget), x_cursor );
		}
	      x_cursor = XCreateFontCursor( XtDisplay(widget), XC_dotbox );
	      XDefineCursor( XtDisplay(widget),XtWindow(widget), x_cursor );
	    }
	  else if ( (event->xbutton.state & ControlMask) && etm->get_copy_service() ) //  ctrl == copy
	    {
	      cache_start_select = iselect;
	      if (x_cursor != None)
		{
		  XUndefineCursor( XtDisplay(widget), XtWindow(widget) );
		  XFreeCursor ( XtDisplay(widget), x_cursor );
		}
	      x_cursor = XCreateFontCursor( XtDisplay(widget), XC_icon );
	      XDefineCursor( XtDisplay(widget),XtWindow(widget), x_cursor );
	    }
	  else // normal select action
	    {
	      etm->select_tab ( iselect );
	      etm->render();
	      //double click?
	      if ( etm->get_doubleclick_callback() )
		if ( event->xbutton.time-oldtime < 210 )
		  {
		    ( etm->get_doubleclick_callback())( widget, (XtPointer)iselect, NULL);
		  }
	    }
	}
      oldtime = event->xbutton.time;  // collect double click info.
      break;

    case LeaveNotify: // handle leaving the window gracefully
      {
	// if we are in the middle of a move, copy, cancel the
	// operation and remove the special cursor
	cache_start_select = -1;
 	if (x_cursor != None)
	  {
	    XUndefineCursor( XtDisplay(widget), XtWindow(widget) );
	    XFreeCursor ( XtDisplay(widget), x_cursor );
	    x_cursor = None;
	  }
      }
      break;

    case ButtonRelease: // complete click
      if ( event->xbutton.button == 1)
	{
	  int irelease = -1; // decode position to tab number or tab scrollers
	  if ( etm->get_close_service() && event->xbutton.x > width-18 ) //  in closer area
	    {
	      int tabx = etm->selected_tab(); // find the current tab.
	      if (etm->num_tabs() > 0 ) // find new tab to select
		{
		  if ( tabx-1 >= 0 ) etm->select_tab ( tabx-1, False );
		  else etm->select_tab ( tabx+1, False );
		}
	      etm->delete_tab( tabx ); // and delete it.
	      etm->render(); // and redraw
	    }
	  else // convert to tab number
	    {
	      int sub1 = event->xbutton.x; // normalized click value
	      int nn = 0, div1 = 0;
	      for ( nn=0; nn<etm->num_tabs(); nn++)
		{
		  if ( sub1 >= div1 && sub1 < div1+etm->get_tab_width(nn)+etm->get_slope() )
		    {
		      if ( etm->get_tab_sensitive(nn) ) // dont select greyed tab
			irelease = nn;
		    }
		  div1 = div1 + etm->get_tab_width(nn) + etm->get_slope();
		}
	    }
 	  if ( event->xbutton.state & ShiftMask && etm->get_move_service() ) // holding down shift == move?
	    {
	      etm->move_tab ( cache_start_select, irelease );
	      etm->select_tab ( irelease == -1 ? cache_start_select: irelease );
	      etm->render();
	    }
	  else if ( event->xbutton.state & ControlMask && etm->get_copy_service() ) // holding down ctrl == copy
	    {
	      etm->copy_tab ( cache_start_select, irelease );
	      etm->select_tab ( irelease == -1 ? cache_start_select: irelease );
	      etm->render();
	    }
	  if ( was_tab != irelease &&  etm->get_tooltip_callback() ) // if we changed tabs, update the tooltip
	    {
	      was_tab = irelease;
	      if ( etm->get_tooltip_callback() ) // report that this widget is history.
		(etm->get_tooltip_callback()) ( widget, (XtPointer) was_tab, (XtPointer)NULL );
	    }
	  cache_start_select = -1;
	  if (x_cursor != None)
	    {
	      XUndefineCursor( XtDisplay(widget), XtWindow(widget) );
	      XFreeCursor ( XtDisplay(widget), x_cursor );
	      x_cursor = None;
	    }
	}
      break;

    case MotionNotify: // move stuff
      {
 	if ( ( event->xmotion.state & Button1Mask ) > 0 )
	  {
	  }
 	if ( etm->get_tooltip_callback() ) // change tooltip if callback is defined
	  {
	    int inow = -1; // decode current position to tab number
	    int sub1 = event->xmotion.x;
	    int nn = 0, div1 = 0;
	    for ( nn=0; nn<etm->num_tabs(); nn++)
	      {
		if ( sub1 >= div1 && sub1 < div1+etm->get_tab_width(nn)+etm->get_slope() )
		  {
		    inow = nn;
		  }
		div1 = div1 + etm->get_tab_width(nn) + etm->get_slope();
	      }

	    if ( was_tab != inow ) // if we changed tabs, update the tooltip
	      {
		was_tab = inow;
		if ( etm->get_tooltip_callback() ) // report that this widget is history.
		  (etm->get_tooltip_callback()) ( widget, (XtPointer) was_tab, (XtPointer)NULL );
 	      }
	  }
      }
      break;

    default :
      break;
    }
}



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:














