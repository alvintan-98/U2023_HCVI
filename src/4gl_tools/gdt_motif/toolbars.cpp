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
#endif
#ifndef _tool_frames_hxx_
#include <tool_frames.hxx>
#endif
#ifndef DEVICE_HXX
#include <Device.hxx>
#endif
//   #####   ####    ####   #       #####     ##    #####
//     #    #    #  #    #  #       #    #   #  #   #    #
//     #    #    #  #    #  #       #####   #    #  #    #
//     #    #    #  #    #  #       #    #  ######  #####
//     #    #    #  #    #  #       #    #  #    #  #   #
//     #     ####    ####   ######  #####   #    #  #    #

// variables for the tool bars
evm_toolbar *Toolbarx = NULL;               // digital tool's toolbar
SiteBarMotif * SiteBarx = NULL;
extern int_resource * Num_Visible;
extern Gcm *gcm;
Widget ActiveObject = NULL;
Widget ActiveInstrument = NULL;
Widget ApplyButton = NULL; // 129380 2010-06-21 MEM

Widget pin_finder = NULL;
int     pin_finder_context = PIN_FINDER_APPEND; // PIN_FINDER_APPEND == clear & add (from non-editable cells and toolbar),
                                // PIN_FINDER_REPLACE == seed & modify (from editable cells)

// 116394 2007-09-26 MEM
XFontStruct * toggleFont = NULL;
//siteToggle ** site_toggle_array = NULL;
int max_sites_toolbar_buttons  = ev_MaxSite;  // 0 indexed vs 1 indexed
int max_inst_toolbar_buttons = 0;

extern generic_instrument *gdt_instrument;
extern Pixel evm_color_active, evm_color_ro, evm_color_dsel;

void SetSensitive(Widget w, int bSet);
void fast_help_cb ( Widget widget, XtPointer cdata, XtPointer pEvent);
void gdt_pinfinder( Widget, XtPointer, XtPointer);
void HackUpdate(XtPointer, XtIntervalId *);
void view_callback( Widget, XtPointer, XtPointer );
void manage_findpingroup( const char *pins, int context );
void establish_context ( char *new_name );
void AlertStatus (const char* string ); //86643 5/12/2004 VG
void UpdateStatus (const char* string );  //86643 5/12/2004 VG
void do_decoupled_load_instrument(); // 8-30-06 VG
void ChangeSiteID( ev_SiteNumber ); // 112728 2007-08-22 MEM
void Precision_cb( Widget, XtPointer, XtPointer ); // 127039


// this is the data needed for the standard toolbar. we should be able to move
// the elements around and the program should be ok. Once we're cooking, we'll
// have to change this to pre-loaded images
// WARNING: Maximum number of items is 30! as defined by the evm_multi_menu
ToolBarConfig Tool_tb_config[] =
{
/*0 TOOL_ACTPB */  {"Active Object:", NULL, "GDT Finder", XmPUSHBUTTON, -1, tb_open_cb},
/*1 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*2 TOOL_ACTTXT */ {"Active Object Name", NULL, "GDT Name", XmValTEXTFIELD, -1, tb_name_cb},
/*3 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
// /*4 TOOL_DEBUG */  {"Debug EVTC", NULL, "Brings up EVTC in a debugger", XmPUSHBUTTON, -1, tb_debug_cb},
// display combo?
/*4 TOOL_DISPLAY */ {"Display Precision", NULL, "Number of signifigant digits", XmValOPTIONMENU, 0, NULL},

};
ToolBarConfig Standard_tb_config[] =
{
/*0 */  {"Apply Changes", NULL, "Apply Changes to Hardware", XmPUSHBUTTON, -1, tb_apply_cb },
/*1 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*2 */  {"Immediate", NULL, "Applies Changes Immediately", XmCHECKBUTTON, -1, tb_imm_cb},
     // /*3 */  {"All Pins", NULL, "Change All Pins", XmCHECKBUTTON, -1, tb_allpinwr_cb},
/*3 separator */ { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*4 */  {"Update Active Sites", NULL, "Writes changes to Active Sites", XmCHECKBUTTON, -1, tb_allsitewr_cb},
/*5 separator */ { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
    // /*6 */  {"Store", NULL, "Store Instrument Settings", XmPUSHBUTTON, -1, tb_reference_cb },
/*6 */  {"", NULL, "",  XmTITLE, -1, NULL },
    // /*7 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*7 */  {"", NULL, "",  XmTITLE, -1, NULL},
   // /*8 */  {"Recall", NULL, "Recall Instrument Settings", XmPUSHBUTTON, -1, tb_recall_cb },
/*8 */  {"", NULL, "",  XmTITLE, -1,NULL },
   // /*9 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*9 */  {"", NULL, "",  XmSEPARATOR, -1, NULL},
/*10 */ {"Refresh", NULL, "Refreshes Instrument Display", XmPUSHBUTTON, -1, tb_refresh_cb },
/*11 separator */   { NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
};


void DestroyToolbars()
{
  if (Toolbarx)
    {
      delete Toolbarx;
      Toolbarx = NULL;
    }
}

void update_site_toolbar()
{
  if(gdt_instrument == NULL) { return; }

  gdt_instrument->sync_active_sites(false); //  site_toggle_array[nn];

}

void UpdateToolbars()
{
  evm_shadow_bar *currentTB = NULL;
  Widget widget = NULL;
  Widget focus = XmGetFocusWidget (main_window);
  char *string = XmTextGetString(ActiveObject);

  int bSet = ((string != NULL) && (string[0]));

  TR_DEBUG1(LAM_TOOL,BIT_21,0,"UpdateToolbars(), bset = %s",
	    bSet?"true":"false" );

  if ( string ) XtFree(string);
//   if (!bSet)
//     { // one more chance!
//       bSet = (object_holder != NULL && object_holder->get_object() != NULL);
//     }

  currentTB = Toolbarx->get_toolbar(TB_STANDARD);

  int nn = 0;
  for ( nn=0; nn<11; nn++ ) // dont let'm do what they aints pos to.
    {
      widget = currentTB->get_widget(nn);
      if(widget)
	SetSensitive(widget, bSet);
    }

   currentTB = Toolbarx->get_toolbar( TB_SETUP );
   for ( nn=0; nn < max_inst_toolbar_buttons; nn++ )
     {
       widget = currentTB->get_widget(nn);
       if(widget)
       {
           SetSensitive(widget, bSet);
       }
     }

 //  update_site_toolbar();

   // turn off what isnt implemented yet
   currentTB = Toolbarx->get_toolbar(TB_STANDARD);
   if (currentTB)
     {
       widget = currentTB->get_widget( STD_APIN );
       SetSensitive(widget, False);
       widget = currentTB->get_widget( STD_ASITE);
       SetSensitive(widget, bSet);
       widget = currentTB->get_widget(STD_STORE);
       SetSensitive(widget, False);
       widget = currentTB->get_widget( STD_RECALL);
       SetSensitive(widget, False);
     }
}


void SetUpToolbars()
{
  evm_shadow_bar *currentTB = NULL;
  Widget widget = NULL;
  int max_std_toolbar_buttons  = 0;
  int max_tool_toolbar_buttons = 0;
  int current_cache_id = 0;
  int ii;

  // programatically determine the number of items in our array
  max_std_toolbar_buttons = sizeof(Standard_tb_config)/sizeof(ToolBarConfig);
  max_tool_toolbar_buttons = sizeof(Tool_tb_config)/sizeof(ToolBarConfig);
  max_sites_toolbar_buttons = ev_MaxSite; // allow for holes in our array 116394 2007-09-26 MEM

  // create the toolbar construct
  Toolbarx = new evm_toolbar ( toolbar, MAX_TOOLBARS );

  // this points at the thing/object that gets passed as the client data
  // pointer in the callback.
  Toolbarx->set_info_pointer ( (XtPointer)NULL );

  // create our standard toolbar.
  Toolbarx->create_toolbar ( TB_STANDARD, "StandardToolbar", (XtCallbackProc)NULL );

  // create our control tool toolbar.
  Toolbarx->create_toolbar ( TB_GDT_TOOL, "ToolToolbar", (XtCallbackProc)NULL );

  // create our instrument tool toolbar.
  Toolbarx->create_toolbar ( TB_SETUP, "SetupToolbar", (XtCallbackProc)NULL );

  Toolbarx->add_menu ( 0, "Precision", (XtCallbackProc) Precision_cb );

  Toolbarx->create_toolbar ( TB_SITEBAR, "SiteToolbar", (XtCallbackProc)NULL, EvmFORMMODE );


  // these are the pixmaps that get attached to toolbar widgets
  for(ii = 0; ii < max_std_toolbar_buttons; ii++)
    {
    // check what type of button we are
    switch(Standard_tb_config[ii].button_type)
      {
      case XmCHECKBUTTON:
      case XmPUSHBUTTON:
	Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type,
					True, False, -1, 0,
					Standard_tb_config[ii].name );
	break;
      case XmTITLE:
	Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type,
					True, True, -1, 0,
					Standard_tb_config[ii].name );
	break;
      case XmValTEXTFIELD:
	Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type,
					True, Standard_tb_config[ii].id, -1, 0,
					Standard_tb_config[ii].name );
	break;
      case XmValCOMBOLIST:
	Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type,
					True, True, -1, 0,
					Standard_tb_config[ii].name );
	break;
      case XmSEPARATOR:
	Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type );
	break;
      }
    }

  // these are the pixmaps that get attached to toolbar widgets
  for(ii = 0; ii < max_tool_toolbar_buttons; ii++)
    {
      // check what type of button we are
      switch(Tool_tb_config[ii].button_type)
	{
	case XmCHECKBUTTON:
	case XmPUSHBUTTON:
	  Toolbarx->create_toolbar_entry( TB_GDT_TOOL, Tool_tb_config[ii].button_type,
					  True, False, -1, 0,
					  Tool_tb_config[ii].name );

	  break;
	case XmTITLE:
	  Toolbarx->create_toolbar_entry( TB_GDT_TOOL, Tool_tb_config[ii].button_type,
					  True, True, -1, 0,
					  Tool_tb_config[ii].name );
	  break;
	case XmSEPARATOR:
	  Toolbarx->create_toolbar_entry( TB_GDT_TOOL, Tool_tb_config[ii].button_type );
	  break;
	case XmValTEXTFIELD:
	  Toolbarx->create_toolbar_entry( TB_GDT_TOOL, Tool_tb_config[ii].button_type,
					  True, Tool_tb_config[ii].id, -1, 0,
					  Tool_tb_config[ii].name );
	  break;
	case XmValCOMBOLIST:
	  Toolbarx->create_toolbar_entry( TB_GDT_TOOL,  Tool_tb_config[ii].button_type,
					  True, True, -1, 0,
					  Tool_tb_config[ii].name );
	  break;
	case XmValOPTIONMENU:
	  //   fprintf(stderr, "creating option menu %s at location %d.\n", Tool_tb_config[ii].name, ii);
	  Toolbarx->create_toolbar_entry( TB_GDT_TOOL, Tool_tb_config[ii].button_type,
					  True, True, 0, 0,
					  Tool_tb_config[ii].name );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "Auto" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "1" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "2" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "3" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "4" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "5" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "6" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "7" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "8" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "9" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "10" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "11" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "12" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "13" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "14" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "15" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "16" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "17" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "18" );
	  Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "19" );
	  break;
	}
    }

  Toolbarx->create_toolbar_entry( TB_SETUP, XmPUSHBUTTON, True, False, -1, 0, "New Pins..." ); max_inst_toolbar_buttons++;  //0
  Toolbarx->create_toolbar_entry( TB_SETUP, XmSEPARATOR );  max_inst_toolbar_buttons++;                                      //1
  Toolbarx->create_toolbar_entry( TB_SETUP, XmPUSHBUTTON, True, False, -1, 0, "Instruments:" );  max_inst_toolbar_buttons++;
  Toolbarx->create_toolbar_entry( TB_SETUP, XmSEPARATOR );  max_inst_toolbar_buttons++;                                      //3

  // removed old site button stuff

  Toolbarx->create_toolbar_entry( TB_SETUP, XmPUSHBUTTON, True, False, -1, 0, " < " );  max_inst_toolbar_buttons++;
  Toolbarx->create_toolbar_entry( TB_SETUP, XmPUSHBUTTON, True, False, -1, 0, " > " );  max_inst_toolbar_buttons++;
  Toolbarx->create_toolbar_entry( TB_SETUP, XmPUSHBUTTON, True, False, -1, 0, " << " );  max_inst_toolbar_buttons++;
  Toolbarx->create_toolbar_entry( TB_SETUP, XmPUSHBUTTON, True, False, -1, 0, " >> " );  max_inst_toolbar_buttons++;

  // do necessary items for the correct operation of the toolbars
  // it creates widgets for the defined selections
  Toolbarx->finalize();

  fhelp = new gdt_help(main_window);
  fhelp->set_output_callback(fast_help_cb);

  fhelp->set_enabled( XmToggleButtonGetState (tooltipButton) ); // 112616 (done in 112919)

  fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_STANDARD),"Standard Toolbar",FH_POPUP|FH_STATUS);
  fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_GDT_TOOL),"Control Toolbar",FH_POPUP|FH_STATUS);
  fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_SETUP),"Setup Toolbar",FH_POPUP|FH_STATUS);
  fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_SITEBAR),"Site Toolbar",FH_POPUP|FH_STATUS);

  currentTB = Toolbarx->get_toolbar(TB_STANDARD);
  for(ii = 0; ii < max_std_toolbar_buttons; ii++)
    {
      widget = currentTB->get_widget(ii);
      if(widget)
	{
	  if(Standard_tb_config[ii].tip !=  NULL)
	    AddToolTip ( widget, Standard_tb_config[ii].tip );

	  if(Standard_tb_config[ii].activateCallback != NULL
	     && Standard_tb_config[ii].button_type != XmCHECKBUTTON )
	    {
  	      XtAddCallback ( widget, XmNactivateCallback,
  			      Standard_tb_config[ii].activateCallback,
  			      reinterpret_cast<XtPointer>(ii));
	    }
	  else if(Standard_tb_config[ii].activateCallback != NULL
	     && Standard_tb_config[ii].button_type == XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNvalueChangedCallback,
 			      Standard_tb_config[ii].activateCallback,
 			      reinterpret_cast<XtPointer>(ii));
	    }
      if(Standard_tb_config[ii].button_type == XmPUSHBUTTON)
      {
        if(strcmp(Standard_tb_config[ii].name, "Apply Changes") == 0)
        {
          ApplyButton = widget;
        }
      }

	  if(Standard_tb_config[ii].button_type == XmSEPARATOR)
	    {
	      XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL );
	    }
	}
    }

  // Now add the tool tips. cannot do this until after the finalize
  currentTB = Toolbarx->get_toolbar(TB_GDT_TOOL);
  for(ii = 0; ii < max_std_toolbar_buttons; ii++)
    {
      widget = currentTB->get_widget(ii);
      if(widget)
	{
	  if(Tool_tb_config[ii].tip !=  NULL)
	    AddToolTip ( widget, Tool_tb_config[ii].tip );

	  if( Tool_tb_config[ii].activateCallback != NULL
	      && Tool_tb_config[ii].button_type != XmCHECKBUTTON)
	    {
  	      XtAddCallback ( widget, XmNactivateCallback,
  			      Tool_tb_config[ii].activateCallback,
   			      reinterpret_cast<XtPointer>(ii));
	    }
	  else if( Tool_tb_config[ii].activateCallback != NULL
		  && Tool_tb_config[ii].button_type == XmCHECKBUTTON )
	    {
 	      XtAddCallback ( widget, XmNvalueChangedCallback,
 			       Tool_tb_config[ii].activateCallback,
 			      reinterpret_cast<XtPointer>(ii));
	    }
	  if(Tool_tb_config[ii].button_type == XmSEPARATOR)
	    {
	      XtVaSetValues ( widget, XmNwidth, 2, NULL );
	    }

	  if(Tool_tb_config[ii].button_type == XmValTEXTFIELD) {
	    if(strcmp(Tool_tb_config[ii].name, "Active Object Name") == 0)
	      {
		ActiveObject = widget;
		XmProcessTraversal( ActiveObject, XmTRAVERSE_CURRENT);
	      }
	  }
	}
    }

  SharedMemory::lock shmLock;
  char sitetip[20];

  // prepare the site bar
  currentTB = Toolbarx->get_toolbar(TB_SITEBAR);
  if(currentTB)
      {
    Widget menu_widget = currentTB->get_menu_widget();
    if(menu_widget != NULL)
    {

      Pixel hcolor;

      // hack to get the standard list selection color
      if(exportBox)
      {
        Widget alist =  XmFileSelectionBoxGetChild(exportBox,XmDIALOG_DIR_LIST);
        if(alist)
        {
          XtVaGetValues(alist, XmNselectColor, &hcolor, NULL);
        }
      }
	  // 148063 2014-01-29 MEM Added the following support for the Site Control

	  // seed the datasource with active sites as per spr?
	  int nums = EV_CURTP->GetActiveSites().GetMaxSite();

	  // get the larger of the test active sites or the active sites on the adapterboard.
	  Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
	  if (lb && lb->GetMaxSite() > nums )
		nums = lb->GetMaxSite();

	  // save the indices of each of the site control numbers as they can be found in the attached gcm.
	  SitesGcmColorDatabase * color_database = new SitesGcmColorDatabase(gcm, 14, 13, 15, 17, 15, 13, 18,16);
	  GDTSitesDataSource* dataSource = new GDTSitesDataSource(nums, EV_CURTP->GetActiveSites(),
															  EV_CURTP->GetViewableSites());

      SiteBarx = new SiteBarMotif(menu_widget, main_window, color_database, dataSource);
      if(SiteBarx)
      {
	      if ( gdt_instrument)
            gdt_instrument->init_site_toggle (SiteBarx );
      }
    }
  }

  // the setup toolbar is different from the other toolbars in that it is dependant upon
  // runtime values as to what is actually create. Once created, it is active the life of
  // the tool. 116394 2007-09-26 MEM
  currentTB = Toolbarx->get_toolbar(TB_SETUP);

    // 116394 20097-09-26 MEM Setup tool bar changed dramatically. very.
    int widId = 0;
    widget = currentTB->get_widget(widId);
    AddToolTip ( widget, "Add new pins to view" );
    XtAddCallback ( widget, XmNactivateCallback, tb_pingroup_cb, reinterpret_cast<XtPointer>(widId));
    widId++;

    widget = currentTB->get_widget(widId);
    XtVaSetValues ( widget, XmNwidth, 2, NULL );
    widId++; //separator

    widget = currentTB->get_widget(widId);
    AddToolTip ( widget, "Instruments to view" );
    XtAddCallback ( widget, XmNactivateCallback, tb_showinstr, reinterpret_cast<XtPointer>(widId));
    widId++;

    widget = currentTB->get_widget(widId);
    XtVaSetValues ( widget, XmNwidth, 2, NULL );
    widId++; //separator

    widget = currentTB->get_widget(widId);
    if (widget)
      {
    AddToolTip ( widget, "Previous Diagram" );
    XtAddCallback ( widget, XmNactivateCallback, tb_prevd_cb, reinterpret_cast<XtPointer>(widId));
    widId++;
      }
    widget = currentTB->get_widget(widId);
    if (widget)
      {
    AddToolTip ( widget, "Next Diagram" );
    XtAddCallback ( widget, XmNactivateCallback, tb_nextd_cb, reinterpret_cast<XtPointer>(widId));
    widId++;
      }

    widget = currentTB->get_widget(widId);
    if (widget)
      {
    AddToolTip ( widget, "Previous Block" );
    XtAddCallback ( widget, XmNactivateCallback, tb_prevb_cb, reinterpret_cast<XtPointer>(widId));
    widId++;
      }

    widget = currentTB->get_widget(widId);
    if (widget)
      {
    AddToolTip ( widget, "Next Block" );
    XtAddCallback ( widget, XmNactivateCallback, tb_nextb_cb, reinterpret_cast<XtPointer>(widId));
    widId++;
      }

    // these calls can be done at any time, but if they are done here,
    // the tool wont be a-flashin.

    Toolbarx->max_toolbar (TB_STANDARD);
    Toolbarx->max_toolbar (TB_GDT_TOOL);
    Toolbarx->max_toolbar (TB_SETUP);
    Toolbarx->max_toolbar (TB_SITEBAR);

	SiteBarx->Finalize(); // needs to be done AFTER the sitebar is maximized


   UpdateToolbars();
  // Toolbarx->DebugDump();
}


/// uses cached spawn context to know where it was last called from
void findpingroup_callback(Widget, XtPointer, XtPointer call)
{
  char *pingroup = NULL;
  char *mypg = NULL;
  XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
  switch ( acs->reason )
    {
    case XmCR_OK:
    case XmCR_APPLY:
      if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup))
        {
	  if (gdt_instrument)
	    {
          // 115015 2007-08-31 MEM if we're replacing a pin, then
          EVO_GDT * gdt = gdt_instrument->get_gdt();
          gdt_tree_house * gdt_house = gdt_instrument->get_gdtobject();
          cSheet * sheet = gdt_instrument->get_sheet_view();

	      if ( gdt && gdt_house && sheet && pingroup && strlen (pingroup) > 0 )
		{
		  mypg = strdup ( pingroup ); // copy it, cause we may spindle it.

		  // swat leading -,+ on pingroup expression 112607
		  if ( mypg[0] == '+' ) mypg[0] = ' '; // just swat the plus
		  /* 127530 Let show error*/ // if ( mypg[0] == '-' ) mypg[0] = ' '; // just swat the minus

          EV_GDTCore * coreObj = NULL;
          int core_ref = GDT_ANY_CORE;
          int row = GDT_ANY_ROW;


          int current_core = gdt->get_diagram_core();
          guid current_guid = gdt->get_diagram_pin();

          if(pin_finder_context == PIN_FINDER_REPLACE)
          {
              // find the core and row associated w/ the selected cell.
             int ss_row = 0, ss_col = 0;
             if(sheet->EntryCell(ss_row, ss_col))
             {
                  gdt_instrument->get_position(ss_row, core_ref, row);
                  coreObj = gdt->GetGDT(core_ref);
             }
          }

		  gdt_instrument->set_pingroup( mypg, core_ref, row);

          // recache gdt
          gdt_instrument->update_gdt_display();

          // if we are on the same core and we can no longer find our pin, then go to the next
          if (coreObj && current_core == core_ref
                    && gdt_house->find_indexed( coreObj, (int)current_guid ) < 0)
          {
              sheet->next_diagram();
          }

// 		  evm_shadow_bar *currentTB = Toolbarx->get_toolbar(TB_SETUP);
// 		  if ( currentTB )
// 		    {
// // 		      Widget widget = currentTB->get_widget(SETUP_PINTXT); // pin name widget
// // 		      if(widget)
// // 			XmTextSetString ( widget, (char*)
// // 		       	  ( gdt_instrument->get_pingroup()? gdt_instrument->get_pingroup():"") );
// 		    }
		}

	    }

	  if( pingroup ) XtFree ( pingroup );
	  if( mypg ) free ( mypg );

      // mmirzoya - SPR 144834 commented unnecessary loading.
	  //do_decoupled_load_instrument(); // 8-30-06 VG

        }
      break;
    case XmCR_CANCEL:
    default :
      break;
    }
}


void manage_findpingroup( const char *seed, int context )
{
  if (gdt_instrument)
    {
      SharedMemory::lock shmLock;

      // 115015 2007-08-31 MEM cache how we're spawned and reseed the pin finders
      pin_finder_context = context;

      // may need to use different expressions depending upon where we're coming form... make parameter?
      Expr * ee = gdt_instrument->get_pingroupexpr();
      if(ee)
      {
          ee->Change(seed ? seed : "");
      }
      pin_finder = enVision_pin_finder( main_window,
					pin_finder,
					gdt_instrument->get_pingroupexpr(),
					(XtCallbackProc) findpingroup_callback );
    }
}

void Precision_cb( Widget, XtPointer client_data, XtPointer call_data)
{
  XmAnyCallbackStruct *acs = (XmAnyCallbackStruct*)call_data;
  std::intptr_t entry_value = reinterpret_cast<std::intptr_t>(client_data);
  int value = entry_value;

  char fmt[1024];
  memset ( fmt, 0, 1024 );

  if ( entry_value == 0 ) // auto
    entry_value = 3;

  if ( gdt_instrument )
    {
       gdt_instrument->set_fmtnum( entry_value );
      EVO_GDT *mygdy = gdt_instrument->get_gdt(); // returns the currently loaded EVO_GDT
      if (mygdy)
	{
	  SharedMemory::lock shmLock;
	  mygdy->SetControlNumber( entry_value );
	}
      gdt_instrument->update_gdt_display(false);  // update spreadsheet
      gdt_instrument-> refresh_diagrams(); // and diagrams
#if 0
      char buffx[1024];
      memset ( buffx, 0, 1024 );
      sprintf ( buffx, "Precision_cb selected item %d to create `%s`", entry_value, gdt_instrument->get_fmtstr() );
      UpdateStatus ( buffx );
#endif
    }
}


void tb_open_cb ( Widget, XtPointer, XtPointer)
{
  gdt_pinfinder ( NULL,NULL,NULL );
}

void tb_pingroup_cb( Widget, XtPointer, XtPointer)
{
  if (gdt_instrument)
    {
      manage_findpingroup("", PIN_FINDER_APPEND) ;
    }
}


// type in a name, if no name attempt to create one
// if it has a name, attempt to rename it
void tb_name_cb ( Widget widget, XtPointer, XtPointer)
{
  char *name = XmTextGetString(widget);
  if (gdt_instrument) // already have some context...
    {
      SharedMemory::lock shmLock;
      EVO_GDT *mygdy = gdt_instrument->get_gdt(); // returns the currently loaded EVO_GDT
      if ( mygdy == NULL ) // no object yet, just do it
	establish_context ( name );
      else
	{
	  if (! mygdy->Rename(name) ) // should really make sure the name took...
	    {
	      XmTextSetString ( widget, (char *)( mygdy->GetName()?mygdy->GetName():"") );
	    }
	}
    }
  else
    establish_context ( name );

  if ( name ) XtFree(name);
}



void tb_apply_cb ( Widget, XtPointer, XtPointer)
{
  if (gdt_instrument)
    {
      int ilck = gdt_instrument->get_apply_interlock();
      TR_DEBUG2(LAM_TOOL,BIT_7,0,"tb_apply_cb() ins=0x%X, ilck=%d",
		gdt_instrument, ilck);
      if (ilck == 0)
	gdt_instrument->do_apply();
      else
	UpdateStatus ( "Busy communicating with gdt, please wait..." );
    }
}

void tb_imm_cb( Widget, XtPointer, XtPointer call_data)
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call_data;
  if (gdt_instrument)
    gdt_instrument->set_apply_immediate  (acs->set);
}


void tb_allsitewr_cb( Widget, XtPointer, XtPointer call_data)
{
  XmToggleButtonCallbackStruct *acs=(XmToggleButtonCallbackStruct*)call_data;
  if (gdt_instrument)
    gdt_instrument->set_all_sites ( acs->set);
}


void tb_refresh_cb ( Widget, XtPointer, XtPointer)
{
      if (gdt_instrument)
	{
	  int ilck = gdt_instrument->get_apply_interlock();
	  TR_DEBUG2(LAM_TOOL,BIT_7,0,"tb_refresh_cb() ins=0x%X, ilck=%d",
		    gdt_instrument, ilck);
	  if (ilck == 0)
	    gdt_instrument->do_refresh();
	  else
	    UpdateStatus ( "Busy communicating with gdt, please wait..." );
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


#include "strBase.hxx"

strBase user_wd;
extern strBase* cusDir;

/* ******************************************************************** */
/*                         get_path                                     */
/*  Purpose: returns the fullpath to the the directory where the       */
/*           the specified file is found (use PATH).                   */
/* ******************************************************************** */
char *get_path (const char* name, const char* path_dir, int without_filename )
{
  char *rt_fullpath = NULL;
  const char *fullpath = NULL;
  static char search_path [PATH_MAX]; // search path for finding files.

  char *mpath = getenv (path_dir);
  if (mpath == NULL)
    sprintf( search_path, "." ); // VAL this wont get too far ...
  else
    snprintf (search_path, sizeof(search_path), "%s", mpath);

  fullpath = tr_find_file (search_path, name);  // look for the source file TM_PATH
  if (fullpath)
    {
      rt_fullpath = SHStrDup(fullpath);

      if (without_filename)
	{
	  for (int i=strlen(rt_fullpath); i>0; i--) {
	    if ( rt_fullpath[i] == '/' ) {
	      rt_fullpath[i] = '\0';
	      break;
	    }
	  }
        }
    }
  return (rt_fullpath);
}


/* ******************************************************************** */
/*                         gen_ws_project_file               		*/
/*  Purpose: creates file to initialize workshop 6.2.                       */
/* ******************************************************************** */
int gen_ws_project_file(const char * program)
{
    FILE *wst_id = NULL;
    const char *fullpath = NULL;
    SharedMemory::lock shmLock;

    if (program == NULL || *program == '\0')
    {
        return (FALSE);
    }
    fullpath = get_path(program, "PATH", TRUE); //make sure the program exists
    TR_DEBUG2(LAM_TOOL,BIT_8,0,"gen_ws_project_file() %s fullpath = %s",
              EV_NS(program), EV_NS(fullpath));

    if (fullpath)
      {
      delete [] fullpath;
      fullpath = NULL;

    	char wstPath[512];
    	sprintf(wstPath,"%s/%s.prd",EV_NS("/tmp" ), EV_NS(program)); //VAL fixed
    	wst_id = fopen(wstPath, "w");
    	if (wst_id == NULL)
    	{
    	    AlertStatus ( "Unable to create startup file for workshop" );
    	    return(FALSE);
    	}

    	if (wst_id)
    	  {
    	    fprintf ( wst_id,"#\n# Workshop WorkSet File\n" );
    	    fprintf ( wst_id,"# Generated by enVision(tm).\n#\n\n" );

    	    fprintf ( wst_id,"projectid \"%s\";\n" , EV_NS(user_wd.value()) );
    	    fprintf ( wst_id,"projectver 6.0;\n" );

    	    fprintf ( wst_id,"project_t cset_4NM6Pu-JZLWc4BZBLsGx = {\n" );

            fprintf ( wst_id, "\tgendata = {\n\t{\n");
            fprintf ( wst_id, "\t\ttag = projectdir;\n");
            fprintf ( wst_id, "\t\ttype = string_t\n");
            fprintf ( wst_id, "\t\tvalue =\".\"\n");
            fprintf ( wst_id, "\t\t};\n\t};\n");

    	    fprintf ( wst_id,"\n};\n" );
    	    fclose (wst_id );
    	  }
      }
    return ( TRUE );
}


/* ******************************************************************** */
/*                         must_add_prd                                 */
/*  Purpose: helper function that determines if the given debugger      */
/*           needs the prd file applied                                 */
/*  109567  -  2006-08-22 MEM                                           */
/* ******************************************************************** */
Boolean must_add_prd(const char * tool, const char * program)
{
    Boolean addIt = False;
    if (tool)
    {
        const char * tool_string = strstr(tool, "workshop");
        if (tool_string && strcmp(tool_string, "workshop") == 0)
        {
            addIt = True;
            gen_ws_project_file(program);
        }
    }
    return addIt;
}

/* ******************************************************************** */
/*                         must_add_xterm                               */
/*  Purpose: helper function that determines if the given debugger      */
/*           needs the xterm -e prefix so it is spawned in an xterm     */
/*  109567  -  2006-08-22 MEM                                           */
/* ******************************************************************** */
Boolean must_add_xterm(const char * tool)
{
    Boolean addIt = False;
    if (tool)
    {
        const char * tool_string = strstr(tool, "gdb");
        if (tool_string && strcmp(tool_string, "gdb") == 0)
        {
            addIt = True;
        }
        else
        {
            tool_string = strstr(tool, "dbx");
            if (tool_string && strcmp(tool_string, "dbx") == 0)
            {
                addIt = True;
            }
        }
    }
    return addIt;
}

/* ******************************************************************** */
/*                         add_program_string                           */
/*  Purpose: helper function that determines which debugger we are      */
/*            using and returns the appropriate argument for the        */
/*           program's pid. Some tools use - some nothing and some -pid */
/*           otherwise, returns NULL.                                   */
/*  109567  -  2006-08-22 MEM                                           */
/* ******************************************************************** */
const char * add_program_string( const char * tool )
{
    static const char * dash    = "-";
    static const char * pid     = "-pid ";
    const char * string = NULL;

    if (tool)
    {
        // gdb, ddd,
        const char * tool_string = strstr(tool, "ddd");
        if (tool_string && strcmp(tool_string, "ddd") == 0)
        {
            return "";
        }
        tool_string = strstr(tool, "gdb");
        if (tool_string && strcmp(tool_string, "gdb") == 0)
        {
            return "";
        }
        tool_string = strstr(tool, "dbx");
        if (tool_string && strcmp(tool_string, "dbx") == 0)
        {
            return "";
        }
        tool_string = strstr(tool, "totalview");
        if (tool_string && strcmp(tool_string, "totalview") == 0)
        {
            return pid;
        }

        // workshop requires nothing
        tool_string = strstr(tool, "workshop");
        if (tool_string && strcmp(tool_string, "workshop") == 0)
        {
             return "";
        }
    }
    return NULL;
}


/* ******************************************************************** */
/*                         get_debug_program_command                    */
/*  Purpose: helper function that allocates the command string that     */
/*           can be used to invoke the debugger and attach to the       */
/*           current program.                                           */
/*      NOTE: we're not actually putting a pid in yet                   */
/*  109567  -  2006-08-22 MEM                                           */
/* ******************************************************************** */
char * get_debug_program_command(const char * tool, const char * program, int pid) 
{
    char * command = NULL;
    char program_pid[256];
    memset(program_pid, 0, sizeof(program_pid));

    if (program == NULL || *program == '\0') return NULL;
    const char * program_path = tr_find_file("PATH", program);
    if (program_path == NULL) return NULL;

    if (must_add_prd(tool, program)) // workshop needs a prd file.
                                     // this creates it and guarantees tool is not null
    {
        int command_len = strlen(tool) + strlen(program) + strlen("-D /.prd &") + 5;
        command_len += strlen(program_path);
        command_len += 0; // VAL currentMethod->methodDir() ? strlen(currentMethod->methodDir()) + 1 : 0;

        char * pid_string = NULL;
        if (pid >= 0)
        {
            // add_program_string returns NULL or a static string
            const char * pid_arg = add_program_string( tool );
            sprintf(program_pid, "%s%d", pid_arg?pid_arg:"",pid);

            // add the string size to the tally
            int pid_len = strlen(program_pid);
            command_len += pid_len;

            pid_string = new char[pid_len+10];
            memset(pid_string, 0, pid_len+10);
            strcpy(pid_string, program_pid);
        }
        command = new char[command_len + 10];
        memset(command, 0, command_len+10);

        // workshop -D program <pid>
        sprintf(command, "%s -D %s %s %s/%s.prd &",
                tool, program_path, pid_string?pid_string:"",
		"", program);  // VAL currentMethod->methodDir() ? currentMethod->methodDir() :"", program);


        if (pid_string)
        {
            delete [] pid_string;
            pid_string = NULL;
        }
    }
    else if ( must_add_xterm( tool ) )// gdb needs an xterm to run in and this guarantees tool is not null
    {
        // starting with the xterm command, tally how much memory to allocate and a few extra for spaces
        const char* xterm = "xterm -geom 90x50+30+30 -bg LavenderBlush3 -fg black -e ";
        int command_len = strlen(tool) + strlen(xterm) + strlen(program_path) + 5;

        // b/c we may be passed a pid, work around adding this into the command
        char * pid_string = NULL;
        if (pid >= 0)
        {
            // add_program_string returns NULL or a static string
            const char * pid_arg = add_program_string( tool );
            sprintf(program_pid, "%s%d", pid_arg?pid_arg:"",pid);

            // add the string size to the tally
            int pid_len = strlen(program_pid);
            command_len += pid_len;

            pid_string = new char[pid_len+10];
            memset(pid_string, 0, pid_len+10);
            strcpy(pid_string, program_pid);
        }
        // allocate the memory and fill it in plus an arbitrary 10
        command = new char[command_len + 10];
        memset(command, 0, command_len+10);

        // command = xterm + tool + program_path  + pid string
        sprintf (command, "%s %s %s %s&", xterm, tool,  program_path,
                        pid_string?pid_string:"");
        if (pid_string)
        {
            delete [] pid_string;
            pid_string = NULL;
        }
    }
    else if ( tool ) // nothing special for this tool and it's not NULL
    {
        // tally how much memory to allocate and a few extra for spaces
        int command_len = strlen(tool) +  strlen(program_path) + 5;

        // b/c we may be passed a pid, work around adding this into the command
        char * pid_string = NULL;
        if (pid >= 0)
        {
            // add_program_string returns NULL or a static string
            const char * pid_arg = add_program_string( tool );
            sprintf(program_pid, "%s%d", pid_arg?pid_arg:"",pid);

            // add the string size to the tally
            int pid_len = strlen(program_pid);
            command_len += pid_len;

            pid_string = new char[pid_len+10];
            memset(pid_string, 0, pid_len+10);
            strcpy(pid_string, program_pid);
        }

        // allocate the memory and fill it in plus an arbitrary 10
        command = new char[command_len+10];
        memset(command, 0, command_len);

        // command = tool + program_path + pid string
        sprintf (command, "%s %s %s&", tool, program_path, pid_string?pid_string:"");
        if (pid_string)
        {
            delete [] pid_string;
            pid_string = NULL;
        }
    }
    return command;
}

#include  <sys/types.h>     	  	// include file for directory calls l
#include  <sys/stat.h>      	  	// include file for chmod system call


/* ******************************************************************** */
/*                         get_debug_tool                               */
/*  Purpose: helper function finds the debugger path and sets up work-  */
/*           shop's project files as necessary                          */
/*  109567  -  2006-08-22 MEM                                           */
/* ******************************************************************** */
const char * get_debug_tool(const char *debugger_path, const char *debugger_name ) 
{
    TR_DEBUG1(LAM_TOOL,BIT_9,0,"get_debug_tool() debugger_path = %s", EV_NS(debugger_path));
    TR_DEBUG1(LAM_TOOL,BIT_9,0,"get_debug_tool() debugger_name = %s", EV_NS(debugger_name));

    if ((debugger_name == NULL || *debugger_name == '\0')
       || (debugger_path == NULL || *debugger_path == '\0'))
    {
        return NULL;
    }

    const char *tool = tr_find_file ( getenv(debugger_path), debugger_name ); // go fish 9-30-97 VG
    if (tool == NULL)
    {
        if (strchr(debugger_name, '/')) // this has a path so tr_find_file won't
        {
            struct stat stat_buf; // ignored, need to pass stat something
            if (stat (debugger_name, &stat_buf) == 0)
            {
                tool = debugger_name;
            }
        }
    }

    if (tool == NULL || *tool == '\0')
    {
        char * msg = new char[strlen(debugger_name)
                    + strlen("Unable to find the debugger named ") + 10];
        sprintf(msg, "Unable to find the debugger named %s",   debugger_name);
        AlertStatus(msg);
        delete [] msg;
        return NULL; // in case tool is the empty string
    }
    return tool;
}


#include <unistd.h>



void tb_nextd_cb( Widget, XtPointer, XtPointer)  // 112722 add next,prev toolbar buttons
{
  if (gdt_instrument) // already have some context...
    {
      cSheet *sheet = gdt_instrument->get_sheet_view(); // returns sheet view
      if (sheet)
	{
	  if ( sheet->next_diagram() == 1 )
	    AlertStatus ( "At last diagram, will wrap around to first diagram." );
	}
    }
}

void tb_prevd_cb( Widget, XtPointer, XtPointer)
{
  if (gdt_instrument) // already have some context...
    {
      cSheet *sheet = gdt_instrument->get_sheet_view(); // returns sheet view
      if (sheet)
	{
	  if ( sheet->prev_diagram() == 1 )
	    AlertStatus ( "At first diagram, will wrap around to last diagram." );
 	}
    }
}

void tb_nextb_cb( Widget, XtPointer, XtPointer)  // 112722 add next,prev toolbar buttons
{
  if (gdt_instrument) // already have some context...
    {
      cSheet *sheet = gdt_instrument->get_sheet_view(); // returns sheet view
      if (sheet)
	{
	  if ( sheet->next_block() == 1 )
	    AlertStatus ( "At last diagram, will wrap around to first diagram." );
	}
    }
}

void tb_prevb_cb( Widget, XtPointer, XtPointer)
{
  if (gdt_instrument) // already have some context...
    {
      cSheet *sheet = gdt_instrument->get_sheet_view(); // returns sheet view
      if (sheet)
	{
	  if ( sheet->prev_block() == 1 )
	    AlertStatus ( "At first diagram, will wrap around to last diagram." );
 	}
    }
}


/** gdt help is a derived fast_help class that adds the
    ability to encode a set of entries to prune dynamically,
    since the block diagrams bring in a whole set of tooltips
    when they are loaded, you can end up with a bloated set
    of tooltips. 112722
    I am going to add a value to the "where" field in the
    fast_help_item and hope that it is not used outside of
    the api to implement this feature.
*/
gdt_help::gdt_help(Widget ww, int delay )
  : fast_help(ww, delay)
{
}

gdt_help::~gdt_help()
{
  for ( int ii=0; ii<void_ptr_length; ii++ )
    dealloc_node(ii);
}

void gdt_help::add_diagram_help ( Widget widget,
				  const char *str,
				  int wh,
				  int dur )
{
  TR_DEBUG3(LAM_TOOL,BIT_11,0,"add_diagram_help(0x%X(%s), %s)",
	    widget,
	    widget?EV_NS(XtName(widget)) : "None",
	    EV_NS(str) );
  add_help ( widget, str, wh | GDT_HELP_FLAG, dur );
}

void gdt_help::clear_diagram_help()  // removes all diagram help entries
{
  int count = 0;
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if ( fhi && ( fhi->get_where() > GDT_HELP_FLAG) )
	{
	  dealloc_node(ii);
	  count ++;
	}
    }
  compress_array();
  TR_DEBUG2(LAM_TOOL,BIT_12,0,"clear_diagram_help() removed %d of %d entries",count,void_ptr_length );
}

int gdt_help::get_help_where( Widget widget )  /// need to filter the added flag
{
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if ( fhi)
	if ( fhi->get_widget() == widget )
	  {
	    if ( fhi->get_where() > GDT_HELP_FLAG) // remove filter
	      return fhi->get_where() - GDT_HELP_FLAG;
	    else return fhi->get_where();
	  }
    }
  return FH_NONE;
}

int gdt_help::is_diagram_help ( Widget widget )  /// is this entry related to a block diagram?
{
  fast_help_item *fhi = NULL;
  for ( int ii=0; ii<void_ptr_length; ii++ )
    {
      fhi = (fast_help_item *)get_index( ii );
      if (fhi && fhi->get_widget() == widget )
	return ( fhi->get_where() > GDT_HELP_FLAG );
    }
  return False;
}


// 148063 2014-01-29 MEM Added the following support for the Site Control
extern void watch_cursor();

// 148063 2014-01-29 MEM The actual call to EV_CURTP is stored and then
// when the timer goes off, it makes the call.
XtIntervalId GDTSITESTimerdb = 0; // the duration timer

// the tool tip duration timer was triggered. Close down
// the pop-up
void TimedUpdateForSites(XtPointer cdata, XtIntervalId *)
{
  GDTSitesDataSource *dataSource = (GDTSitesDataSource *)cdata;
  if (dataSource && !SiteBarx->IsPending())
  {
	SharedMemory::lock shmLock;

	GDTSITESTimerdb = 0; // tell the timer we're done

	EV_CURTP->SetViewableSites(dataSource->GetViewableSites());
  }
  else if (dataSource)
  {
	GDTSITESTimerdb = 0; // start the timer again
	dataSource->StartSiteUpdate();
  }
}

// event handler on the drawingarea that calls the tool tip routine
// of our sites summary class.
void GDTSitesDataSource::StartSiteUpdate()
{
  if (main_window == NULL)
  {
	return;
  }

  // timer is already started
  if (GDTSITESTimerdb > 0)
  {
	XtRemoveTimeOut(GDTSITESTimerdb);
	GDTSITESTimerdb = 0;
//	fprintf(stderr, "removing timer\n");
  }

 // fprintf(stderr, "starting timer\n");
  // we need to start the timer
  GDTSITESTimerdb = XtAppAddTimeOut(XtWidgetToApplicationContext(main_window),
									 700,(XtTimerCallbackProc)TimedUpdateForSites,
									 this);
}

// GDT's derived SitesDataSource. We only need this to have a place defined in the
// tool that either updates the tool pages or pushes out the SetViewable. UpdateForSites
// is used for this
GDTSitesDataSource::GDTSitesDataSource(int num_sites, ev_SiteInfo& selected, ev_SiteInfo& viewable)
:SitesDataSource(num_sites, selected, viewable)
{
}

// GDT actually sends the changed viewable sites out to the system.
// the system reponds by sending a client message so the tool's
// content is automatically updated.
void GDTSitesDataSource::UpdateForSites()
{
  // go start the timer to actually make the change in EV_CURTP
  StartSiteUpdate();
}
