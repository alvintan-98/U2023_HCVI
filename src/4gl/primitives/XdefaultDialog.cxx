////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// started  1-15-93 VG
// 4/1/93 VG, making it a modular entity, for inclusion into SAD.
// 10-29-93 VG, finished making it a modular.

#include <X11/Xos.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Intrinsic.h>
#include <Xm/Text.h>
#include <Xm/Form.h>
#include <Xm/List.h>

#include <Xm/BulletinB.h>
#include <Xm/PushB.h>
#include <Xm/ScrolledW.h>
#include <Xm/SelectioB.h>
#include <Xm/DrawingA.h>
#include <Xm/Scale.h>
#include <Xm/Frame.h>
#include <Xm/FileSB.h>
#include <Xm/DrawnB.h>
#include <Xm/MessageB.h>

#include <xdef_list.hxx>
#include <stdlib.h>
#include <string.h>
#include <evm_menu.hxx>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <Xm/CascadeB.h>
#include <motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <ev_motif_common.hxx>
#include <ctype.h>
#include <signal.h>

#include "ColorNames.h"

/*  
!! widget names
xdefaultsColorDialog
  mainRowColumn
  colorSeedLabel
  colorSeedList
  colorFrame
  colorRowColumn
  scaleRowColumn
  redScale
  greenScale
  blueScale
  selectColorLabel
  selectedColorLabel
  currentColorFrame
  colorRowColumn
  currentColorLabel
  actualColorLabel
xdefaultsGenericDialog
xdefaultsFontDialog
  spawnXfontselButton 
xdefaultsPopup
xdefaultsEditorDialog
  xdefaultStateFrame
  xdefaultScrolledWindow
  xdefaultScrollbar
  xdefaultDrawingArea

 **************************************************************************************
 **                                                                                  **
 ** See $ms/4gl/primitives/XdefaultDialog.ad for the recommended apps-defaults file  **
 **  to cat on to the end of your tool's app-default file                            **
 **                                                                                  **
 **************************************************************************************

*/


#define XCELL_HEIGHT 40
static int first_time_flag = False;  // 10-29-93 VG
static int initialized_flag = False;  // 10-29-93 VG
static xdef_list *xdef_cell_head = NULL;  // new list class needed for tool_states 6-15-92 VG
static iCOORD *xdef_coord = NULL;         // coordinate object
static Gcm *gcm_pointer = NULL;           // reference to program GCM object
static char program_pointer[80];          // local program name
static int select_red=0, select_green=0, select_blue=0;  // internal selection calcs
static xdef_bgo *last_xdef_bgo  = NULL;     // last xdef bgo selected
static evm_popup *evm_m3_xdefaults = NULL;   // m3 popup menu 
static Widget xdefault_color_dialog = NULL;  // locally know widgets
static Widget xdefault_font_dialog = NULL;
static Widget xdefault_generic_dialog = NULL;
static Widget selected_color_area = NULL, current_color_area = NULL;
static Widget red_scale = NULL, green_scale = NULL, blue_scale = NULL;
static Widget state_area = NULL, state_scroll = NULL;
static Widget main_area = NULL, save_button = NULL, save_dialog = NULL; // 5-4-93 VG
static Widget xdefault_dialog = NULL, xdef_vsb = NULL, bgo_area = NULL;  // global references


////////////////////////////////////////////////////////////////////////////////////////
////////////////////// application specific function prototypes  ////////////////////////
////////////////////////////////////////////////////////////////////////////////////////


// This function is used to create an Xdefault Dialog instance. It will return a valid 
// widget if the call is successful. It creates the default xdef_list, where the resources
// are held, and then it goes to the gcm and extracts all valid colors and fonts and puts
// them in the list. This means that this call should be made after the gcm had been
// created.
Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer,
     const char* local_program_name, XtCallbackProc update_callback );


// this function is used to add application specific resource objects, such as
// int_resource, double_resource, and string_resource. These can be found in 
// $ms/include/ProgRes.hxx. This should be done before initializing the xdefault list. 
void evm_add_xdefault_resource ( base_program_resource_object *app_resource );


// This function will initialize the list of resources in the xdefaults dialog. It goes
// out and finds and collects xdefaults for gcm colors and fonts, and it also will 
// generically initialize and onther resource objects that have been placed in the 
// xdefaults list.  This step needs to be done before any resource value is queried.
// If it has not been done before the xdefault dialog is mapped for the first time, it
// will be done at this time.
void evm_initialize_xdefault_list ();


// This function is used to show Xdefault Dialog, if you're too lazy to do your own
// XtManageChild.
void evm_show_xdefault_dialog ();


// This function is used to destroy an Xdefault Dialog. It will dump the widget tree
// and other allocated objects used in the dialog.
void evm_destroy_xdefault_dialog ();



////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////

/************************************************************************
 *  function : resize_handler                                           * 
 *  Purpose:   This function provides the geometry management for the   *
 *             selection box. It causes the selection box's work area   *
 *             child to get new height value based upon the resize event*
 *             fixed "finder growth" 95700 MEM 03-06-2005               *
 ************************************************************************/
static void 
resize_handler ( Widget, XtPointer , XEvent *event) 
{
    switch( event->type ) {
        case ConfigureNotify : 
            {
                Dimension height = 0;
                if (main_area) {
                    XtVaGetValues(main_area, XmNheight, &height, NULL);
                    // magic number 146 represents the area that the buttons
                    // use of the entire selection box.
                    height = ((event->xconfigure.height - 146) > 0) 
                                ? event->xconfigure.height - 146
                                : height;
                    XtVaSetValues(main_area, XmNheight, height, NULL);
                }
            }
            break;
        default:
            break;
    }
}

static void change_value( Widget selection_dialog, XtPointer, XmSelectionBoxCallbackStruct *callback_data)
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "change_value()" );
   char *string = NULL;
   if ( (selection_dialog == xdefault_font_dialog) && (callback_data->reason == XmCR_CANCEL) ) {
       XtUnmanageChild( xdefault_font_dialog );
       return;
   }
   if ( last_xdef_bgo == NULL ) return; 
   XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
   last_xdef_bgo->setCurrentString( string );
   last_xdef_bgo->show();
   if ( last_xdef_bgo->get_holder() ) {
     base_program_resource_object *b = last_xdef_bgo->get_holder();
     b->change_xrdb_state ( program_pointer );
   }
   XtFree ( string );
   if ( (selection_dialog == xdefault_font_dialog) && (callback_data->reason != XmCR_APPLY) ) {
      XtUnmanageChild( xdefault_font_dialog );
   }
   XtCallCallbacks ( xdefault_dialog, XmNapplyCallback, NULL );
}

static void map_value_changer ( Widget selection_dialog, XtPointer, XmAnyCallbackStruct *)
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "map_value_changer ()" );
   if ( last_xdef_bgo == NULL ) return; 
   Widget text = XmSelectionBoxGetChild( selection_dialog, XmDIALOG_TEXT); 
       // send value to text widget in prompt dialog
   XmTextReplace( text, (XmTextPosition) 0, XmTextGetLastPosition(text),
     last_xdef_bgo->getCurrentString() );  // the way with the fewest memory leaks
}

static void change_color(Widget, XtPointer, XmSelectionBoxCallbackStruct)
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "change_color()" );
   char buffer[20];
   if ( last_xdef_bgo == NULL ) return; 
   sprintf( buffer, "%c%02X%02X%02X%02X%02X%02X", '#',  // expand color to full 16 bits
	    select_red, select_red,
	    select_green, select_green,
	    select_blue, select_blue );
   last_xdef_bgo->setCurrentString( buffer );
   last_xdef_bgo->show();
   if ( last_xdef_bgo->get_holder() ) {
      base_program_resource_object *b = last_xdef_bgo->get_holder();
      b->change_xrdb_state ( program_pointer );
   }
   XtCallCallbacks ( xdefault_dialog, XmNapplyCallback, NULL );
}

static void map_color_changer ( Widget, XtPointer, XmAnyCallbackStruct *)
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "map_color_changer ()" );
   if ( last_xdef_bgo == NULL ) return; 
   if ( last_xdef_bgo->getResourceType() == PRO_COLOR_CLASS ) {
      color_resource *color_res = (color_resource*)last_xdef_bgo->get_holder();
      if ( color_res ) {
         XColor ctemp;
         signed int pixel_cell = color_res->GetValue(); // get color map index of color
         XtVaSetValues( current_color_area, XmNbackground, pixel_cell, NULL );
         XtVaSetValues( selected_color_area, XmNbackground, pixel_cell, NULL );
         ctemp.flags = DoRed | DoGreen | DoBlue;
         ctemp.pixel = pixel_cell;
         XQueryColor ( gcm_pointer->get_display(), gcm_pointer->get_cmap(), &ctemp ); // go get RGB's
         select_red = ctemp.red >> 8;
         select_blue = ctemp.blue >> 8;
         select_green = ctemp.green >> 8;
         XmScaleSetValue( red_scale, select_red );
         XmScaleSetValue( green_scale, select_green );
         XmScaleSetValue( blue_scale, select_blue );
      }
   }
}

static void change_seed_color ( Widget, XtPointer, XmListCallbackStruct *callback_data )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "change_seed_color ()" );
   char *string = NULL;
   XColor ctemp;
   XmStringGetLtoR( callback_data->item, XmSTRING_DEFAULT_CHARSET, &string);
   gcm_pointer->change_color( GCM_MAX_COLORS-1, string );  // change the color
   signed int pixel_cell = gcm_pointer->get_color(GCM_MAX_COLORS-1); // get color map index of color
   XtVaSetValues( selected_color_area, XmNbackground, pixel_cell, NULL );
   ctemp.flags = DoRed | DoGreen | DoBlue;
   ctemp.pixel = pixel_cell;
   XQueryColor ( gcm_pointer->get_display(), gcm_pointer->get_cmap(), &ctemp ); // go get R G B's
   select_red = ctemp.red >> 8;
   select_blue = ctemp.blue >> 8;
   select_green = ctemp.green >> 8;
   XmScaleSetValue( red_scale, select_red );
   XmScaleSetValue( green_scale, select_green );
   XmScaleSetValue( blue_scale, select_blue );
   XtFree ( string );
}

static void change_rgb ( Widget, XtPointer client_data, XmScaleCallbackStruct *callback_data )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "change_rgb ()" );
    char buffer [20];
    switch ( reinterpret_cast<intptr_t>(client_data) ) 
    {
      case DoRed:
       select_red = callback_data->value;
       break;
      case DoGreen:
       select_green = callback_data->value;
       break;
      case DoBlue:
       select_blue = callback_data->value;
       break;
    }
    sprintf( buffer, "%c%02X%02X%02X%02X%02X%02X", '#',  // expand color to full 24 bits
	    select_red, select_red,
	    select_green, select_green,
	    select_blue, select_blue );  
    gcm_pointer->change_color ( GCM_MAX_COLORS-1, buffer );
    XtVaSetValues( selected_color_area, XmNbackground, 
       gcm_pointer->get_color( GCM_MAX_COLORS-1 ), NULL );
}

static void create_color_changer ( Widget parent )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "create_color_changer ()" );
   if ( xdefault_color_dialog == NULL )   // create it 
   {
      Widget main_rc = NULL, current_color_frame = NULL, select_color_frame = NULL,
        select_color_rc = NULL, select_scale_rc = NULL, current_color_rc = NULL, 
        /*current_color_label = NULL, select_color_label = NULL,  seed_list_label = NULL,*/
        seed_list = NULL;
      xdefault_color_dialog = XmCreatePromptDialog( parent, (String)"xdefaultsColorDialog", NULL, 0 );
      XtManageChild( XmSelectionBoxGetChild( xdefault_color_dialog, XmDIALOG_APPLY_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_color_dialog, XmDIALOG_HELP_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_color_dialog, XmDIALOG_TEXT) );
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_color_dialog, XmDIALOG_SELECTION_LABEL ));
      main_rc = XtVaCreateManagedWidget("mainRowColumn", xmRowColumnWidgetClass,
          xdefault_color_dialog, NULL);
      /*seed_list_label =*/ XtVaCreateManagedWidget("colorSeedLabel", xmLabelWidgetClass, main_rc, NULL);
      seed_list = XmCreateScrolledList( main_rc, (String)"colorSeedList", NULL, 0 );
      XtAddCallback(seed_list, XmNbrowseSelectionCallback, (XtCallbackProc)change_seed_color, NULL);
      XtAddCallback(seed_list, XmNdefaultActionCallback,(XtCallbackProc)change_seed_color, NULL);
      XtManageChild( seed_list );
      select_color_frame = XtVaCreateManagedWidget(  "colorFrame", xmFrameWidgetClass, main_rc, NULL );
      select_color_rc = XtVaCreateManagedWidget("colorRowColumn", xmRowColumnWidgetClass,
          select_color_frame, NULL);
      select_scale_rc = XtVaCreateManagedWidget("scaleRowColumn", xmRowColumnWidgetClass, 
          select_color_rc, NULL);
      red_scale = XtVaCreateManagedWidget("redScale", xmScaleWidgetClass, select_scale_rc, NULL);
      XtAddCallback( red_scale, XmNdragCallback, (XtCallbackProc)change_rgb, (XtPointer)DoRed );
      XtAddCallback( red_scale, XmNvalueChangedCallback, (XtCallbackProc)change_rgb, (XtPointer)DoRed);
      green_scale = XtVaCreateManagedWidget("greenScale", xmScaleWidgetClass, select_scale_rc, NULL);
      XtAddCallback(green_scale, XmNdragCallback, (XtCallbackProc)change_rgb, (XtPointer)DoGreen);
      XtAddCallback(green_scale, XmNvalueChangedCallback, (XtCallbackProc)change_rgb, (XtPointer)DoGreen);
      blue_scale = XtVaCreateManagedWidget("blueScale", xmScaleWidgetClass, select_scale_rc, NULL);
      XtAddCallback(blue_scale, XmNdragCallback, (XtCallbackProc)change_rgb, (XtPointer)DoBlue);
      XtAddCallback(blue_scale, XmNvalueChangedCallback, (XtCallbackProc)change_rgb, (XtPointer)DoBlue);
      /*select_color_label =*/ XtVaCreateManagedWidget("selectColorLabel", xmLabelWidgetClass, 
            select_color_rc,  NULL);
      selected_color_area = XtVaCreateManagedWidget("selectedColorLabel", xmLabelWidgetClass, 
            select_color_rc, NULL);
      current_color_frame = XtVaCreateManagedWidget( "currentColorFrame", xmFrameWidgetClass, main_rc, NULL );
      current_color_rc = XtVaCreateManagedWidget("colorRowColumn",
           xmRowColumnWidgetClass, current_color_frame, XmNorientation, XmVERTICAL, NULL);
      /*current_color_label =*/ XtVaCreateManagedWidget("currentColorLabel", xmLabelWidgetClass,
           current_color_rc, NULL);
      current_color_area = XtVaCreateManagedWidget("actualColorLabel", xmLabelWidgetClass,
           current_color_rc, NULL);
      XtAddCallback ( xdefault_color_dialog, XmNmapCallback, (XtCallbackProc)map_color_changer, NULL);
      XtAddCallback ( xdefault_color_dialog, XmNokCallback, (XtCallbackProc)change_color, NULL);
      XtAddCallback ( xdefault_color_dialog, XmNapplyCallback, (XtCallbackProc)change_color, NULL);
      gcm_pointer->init_color( GCM_MAX_COLORS-1, gcm_pointer->get_display(), 
         gcm_pointer->get_cmap(), "#000000000000", "ColorTemp", program_pointer, GCM_BLACK );
 // function to grab the alleged X color names from
 // the rgb.txt hopefully the server started from... 6-10-91 VG
 // finished 7-1-91 VG, ported 1-19-93 VG
      int num_colors = 0;
      char_list_xt *Items = NULL;
      if ( gcm_pointer->get_planes() > 1 ) // its color now ...
      {
        num_colors = stgcore::x11ColorNames.size();
        Items = new char_list_xt ( num_colors, 80 );   // create container for strings
        for(size_t it = 0; it < stgcore::x11ColorNames.size(); ++it)
            Items->set_entry ( it, stgcore::x11ColorNames[it] );
        Items->sort_list(); // added 4-5-93 VG
        XmListAddItems ( seed_list, Items->create_string_table(), num_colors, 0 );
        delete Items;
     }
     else  // were mono-a-mono !
     {
        num_colors = 2; // count number of colors
        Items = new char_list_xt ( num_colors, 80 );
        Items->set_entry ( 0, "black" );
        Items->set_entry ( 1, "white" );
        XmListAddItems ( seed_list, Items->create_string_table(), num_colors, 0 );
        delete Items; 
     }
  }
}

static void create_value_changer (Widget parent )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "create_value_changer ()" );
   if ( xdefault_generic_dialog == NULL ) {  // create it 
      xdefault_generic_dialog = XmCreatePromptDialog( parent, (String)"xdefaultsGenericDialog", NULL, 0 );
      XtManageChild( XmSelectionBoxGetChild( xdefault_generic_dialog, XmDIALOG_APPLY_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_generic_dialog, XmDIALOG_HELP_BUTTON));
      XtAddCallback ( xdefault_generic_dialog, XmNmapCallback, (XtCallbackProc)map_value_changer, NULL);
      XtAddCallback ( xdefault_generic_dialog, XmNokCallback, (XtCallbackProc)change_value, NULL);
      XtAddCallback ( xdefault_generic_dialog, XmNapplyCallback, (XtCallbackProc)change_value, NULL);
   }
}

static void invoke_xfontsel()
{
  TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "invoke_xfontsel()" );
  const char *found = NULL;
  found = tr_find_file ( getenv("PATH"), "xfontsel");
  TR_DEBUG1 ( UI_SUPPORT, BIT_29, 0, "invoke_xfontsel() = %s", EV_NS (found) );
  if ( found )
    {
      char buffer[2048];
      sprintf ( buffer, "%s & ", EV_NS (found) ); 
      TR_DEBUG1 ( UI_SUPPORT, BIT_29, 0, "invoke_xfontsel() = %s, spawning", EV_NS (buffer) );
      
      system( buffer ); // run command

    }
  else // couldnt find it... error anyone ?
    tr_error_handler(ADVISORY,UI_SUPPORT,TR,"ERROR_2_STR",0,__FILE__,__LINE__, 
		     "Could not locate the X11 program xfontsel",
		     "No font selection help is avaliable." );
}

static void create_font_changer ( Widget parent )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "create_font_changer ()" );
   if ( xdefault_font_dialog == NULL ) {  // create it 
      Arg wargs[3];
      Widget spawn_xfonsel = NULL;
      XtSetArg ( wargs[0], XmNautoUnmanage, False );   // dont go down at OK, CANCEL or spawn_xfontsel   
      xdefault_font_dialog = XmCreatePromptDialog( parent, (String)"xdefaultsFontDialog", wargs, 1 );
      XtManageChild( XmSelectionBoxGetChild( xdefault_font_dialog, XmDIALOG_APPLY_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_font_dialog, XmDIALOG_HELP_BUTTON));
      XtAddCallback ( xdefault_font_dialog, XmNmapCallback, (XtCallbackProc)map_value_changer, NULL);
      XtAddCallback ( xdefault_font_dialog, XmNokCallback, (XtCallbackProc)change_value, NULL);
      XtAddCallback ( xdefault_font_dialog, XmNapplyCallback, (XtCallbackProc)change_value, NULL);
      XtAddCallback ( xdefault_font_dialog, XmNcancelCallback, (XtCallbackProc)change_value, NULL);
      spawn_xfonsel = XtVaCreateManagedWidget(   // make a pushbutton for spawning xfontsel
           "spawnXfontselButton",          // widget name
           xmPushButtonWidgetClass,   // class
           xdefault_font_dialog,      // parent widget
           NULL );
      XtAddCallback ( spawn_xfonsel, XmNactivateCallback, (XtCallbackProc)invoke_xfontsel, NULL);
   }
}

static void xdefault_m3_action( Widget, int item_no, XmAnyCallbackStruct *)
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "xdefault_m3_action()" );
   if ( last_xdef_bgo == NULL ) return; // find the selected item, type  
   switch ( item_no ) {
   case 2:  // change entry 
      switch ( last_xdef_bgo->getResourceType () ) {
      case PRO_COLOR_CLASS:  // bring up color selection box
         XtManageChild( xdefault_color_dialog ); 
         break;
      case PRO_FONT_CLASS:   // bring up font selection box
         XtManageChild( xdefault_font_dialog ); 
         break;
      default:  // bring up generic prompt dialog 
         XtManageChild( xdefault_generic_dialog );
         break;
      }
      break;
   case 3:  // default the entry value ...
      last_xdef_bgo->revert_to_default();
      last_xdef_bgo->show();
      if ( last_xdef_bgo->get_holder() ) {
         base_program_resource_object *b = last_xdef_bgo->get_holder();
         b->change_xrdb_state ( program_pointer );
         XtCallCallbacks ( xdefault_dialog, XmNapplyCallback, NULL );
      }
      break;
   default:
      break;
   }
}

static void popup_m3_xdefaults( Widget parent, XEvent *event ) // 1/13/93 VG
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "popup_m3_xdefaults()" );
   if ( evm_m3_xdefaults == NULL ) {  // create it 1st invovation
      evm_m3_xdefaults = new evm_popup ( parent, "xdefaultsPopup", (XtCallbackProc)xdefault_m3_action );
      evm_m3_xdefaults->menu_entry ( XmTITLE );
      evm_m3_xdefaults->menu_entry ( XmSEPARATOR );
      evm_m3_xdefaults->menu_entry ( XmPUSHBUTTON );
      evm_m3_xdefaults->menu_entry ( XmPUSHBUTTON );
   }
   if ( evm_m3_xdefaults ) {
      evm_m3_xdefaults->popup_menu ( (XButtonPressedEvent *)event);
   }
}

void initialize_xdefault_list ()
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_29, 0, "initialize_xdefault_list () xdef_cell_head = 0x%X wid = 0x%X", xdef_cell_head, XtWindow(bgo_area)  );
   xdef_coord->swid = XtWindow(bgo_area);
   xdef_cell_head->view_initialize( xdef_coord, gcm_pointer );
   xdef_coord->setLimits ( 0, 0, xdef_coord->wsH(), xdef_cell_head->element_count() * XCELL_HEIGHT );
   if ( gcm_pointer ) 
   {
      EVM_configure_scrollbar ( xdef_vsb, xdef_coord->wsH(), xdef_coord->vpH(), 
         XCELL_HEIGHT, xdef_coord->vpH() );
      xdef_cell_head->geoManager ();
      xdef_cell_head->draw_list ();
   }
}

static void scroll_bgo_xdefaults ( Widget, char *, XmScrollBarCallbackStruct *cb_data )
{
   switch (cb_data->reason) 
   {
     case XmCR_VALUE_CHANGED:
     case XmCR_DRAG:
        xdef_coord->setViewportOrigin ( 0, cb_data->value );
        XClearWindow( gcm_pointer->get_display(), (int)xdef_coord->swid );
        XFlush( gcm_pointer->get_display() );
        xdef_cell_head->draw_list ();
        break;
     default : 
        break;
   }
}

static void xdefault_events ( Widget widget, XtPointer, XEvent *event )  // bgo-like event handler
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "xdefault_events ()" );
   xdef_bgo *trans_bgo = NULL;
   switch ( event->type ) {
     case Expose :
       if ( initialized_flag == False )  // see if the app programmer has done this yet... if not, do it.
           evm_initialize_xdefault_list();
       if ( first_time_flag == False )  // First time, clean up, build bgos for the list.
       {
          initialize_xdefault_list();
          first_time_flag = True; 
       }
       do {
          xdef_cell_head->redraw_list ( event->xexpose.x, event->xexpose.y,   // collect rectangles
           event->xexpose.width, event->xexpose.height );
       } while ( XCheckWindowEvent( gcm_pointer->get_display(), xdef_coord->swid, ExposureMask, event) );
       break;
       case ConfigureNotify :
        xdef_coord->setViewportExtents ( event->xconfigure.width, event->xconfigure.height  );
        xdef_coord->setLimits ( 0, 0, event->xconfigure.width, 
           xdef_cell_head->element_count()*XCELL_HEIGHT );
        xdef_cell_head->geoManager();
        XClearWindow( gcm_pointer->get_display(), xdef_coord->swid );
        XFlush( gcm_pointer->get_display() );
        EVM_configure_scrollbar ( xdef_vsb, xdef_coord->wsH(), xdef_coord->vpH(),
             XCELL_HEIGHT, xdef_coord->vpH() );
       break;
     case ButtonPress:
         trans_bgo = (xdef_bgo*)xdef_cell_head->find_object ( event->xbutton.x, event->xbutton.y );
         if ( trans_bgo ) {
             if ( event->xbutton.button == 3 ) {
                if ( last_xdef_bgo != NULL ) {
                  last_xdef_bgo->setSelect(0);
                  last_xdef_bgo->show();
                }
                trans_bgo->setSelect(1);
                trans_bgo->show( 0, 0, xdef_coord->vpW(), xdef_coord->vpH() );
                last_xdef_bgo = trans_bgo;
                popup_m3_xdefaults( widget, event );
             }
         }
       break;
     default :
       break;
  }
}

static void close_defaults( Widget widget, XtPointer, XmSelectionBoxCallbackStruct *)
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "close_defaults()" );
   XtUnmanageChild( widget );
}

// calling function responsible for releasing allocated memory
// use delete [] to delete it 102025 09-07-2005 MEM
static char * get_file_name ( char * filename )
{
    char *new_filename = NULL;
    
    if (filename && *filename)
    {
        if ( evm_need_to_evaluate(filename) ) 
        {
            // evm_evalute returns a pointer to a static buffer of size 1024
            char * buffered = evm_evaluate(filename);
            if (buffered && *buffered)
            {
                int len = strlen(buffered)+10;
                new_filename = new char[len];
                memset(new_filename, 0, len);
                strcpy(new_filename, buffered);
            }
        }
        else
        {
            int len = strlen(filename)+10;
            new_filename = new char[len];
            memset(new_filename, 0, len);
            strcpy(new_filename, filename);           
        }
    }
    return new_filename;
}

// helper function to wrapt the fopen
// 102025 09-07-2005 MEM
static FILE * get_file_ptr(char * filename)
{
    FILE * fp = NULL;

    if (filename && *filename)
    {
        fp = fopen(filename, "w");
    }
    return fp;
}

// code that actually saves the file data has been moved here
// 102025 09-07-2005 MEM
static void save_file_data(char * filename)
{
    if (filename)
    {
        FILE *fp = get_file_ptr(filename);
        if ( fp != NULL )
        {
            xdef_bgo *xdefs_bgo = NULL;
            fprintf ( fp, "%s\n", EV_NS("!~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~!"));
            fprintf ( fp, "%s\n", EV_NS("!                                                    !"));
            fprintf ( fp, "%s%20s%s\n", EV_NS("!                "), EV_NS(program_pointer), EV_NS("            !"));
            fprintf ( fp, "%s\n", EV_NS("!                                                    !"));
            fprintf ( fp, "%s\n", EV_NS("!~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~!"));
            int max_defaults = xdef_cell_head->element_count();
            for ( int i=0; i < max_defaults; i++ )
            {
                xdefs_bgo = (xdef_bgo*) xdef_cell_head->get_xdef_bgo ( i );
                if ( xdefs_bgo )
                {
                    fprintf ( fp, "%s*", EV_NS(program_pointer) );
                    fprintf ( fp, "%s:", EV_NS(xdefs_bgo->GetXdefaultString()) );
                    fprintf ( fp, "\t%s\n", EV_NS(xdefs_bgo->getCurrentString()) );
                }
            }
            fclose ( fp );
        }
        delete [] filename;
    }       
}


// callback to the warning that the file exists. This is called when the 
// usece clicks Cancel. IT is also called if there is no filename. Although 
// there is no need, you can tell the difference of which way it was called 
// by whether you have a dlog widget. 102025 09-07-2005 MEM

static void cancel_save( Widget dlog, XtPointer client_data, XtCallbackProc *)
{
    char * new_filename = (char *) client_data;
    
    // release the stored buffer
    if (new_filename)
    {
        delete [] new_filename;
    }
    // close the save dialog if it exists
    if (save_dialog) XtUnmanageChild ( save_dialog );

    // close and destroy the message dialog if that's how this was called
    if (dlog)
    {
        XtUnmanageChild ( dlog );
        XtDestroyWidget( dlog);
    }
}

// callback to the warning that the file exists. This is called when the user
// clicks OK. It is also called if the file doesn't exist. Although there is no
// need, you can tell the difference of which way it was called by whether you
// have a dlog widget. 102025 09-07-2005 MEM
static void save_it ( Widget dlog, XtPointer client_data,  XtCallbackProc  * )
{
    // user said it was ok to overwrite the current file if it exists 
    // or just create and write it otherwise
    char * new_filename = (char *) client_data;

    // close the save dialog if it exists
    if (save_dialog) XtUnmanageChild ( save_dialog );

    // will release the stored buffer
    save_file_data(new_filename);
    
    // close and destroy the message dialog if that's how this was called
    if (dlog)
    {
        XtUnmanageChild ( dlog );
        XtDestroyWidget( dlog);
    }
}

// simple helper function to check if the file exists
// returns 1 if the file is readable else returns 0
// 102025 09-07-2005 MEM
int file_exists(char * filename)
{
    int exists = 0;

    if (filename && *filename)
    {
        FILE * fp = fopen(filename,"r");
        if (fp != NULL) 
        {
            fclose(fp);
            exists = 1;
        }
    }
    return exists;
}


// this pop-up gets the user's response to overwriting an existing file.
// 102025 09-07-2005 MEM
void pop_up_message(char * filename)
{
    if (save_dialog)
    {
        Arg              arg[10];
        int              ac = 0;
        
        // create the message dialog that the file exists
        XmString xms = XmStringCreateLocalized ((char *)"OK to overwrite existing file?");
        XtSetArg (arg[ac], XmNmessageString, xms); ac++;
        XtSetArg (arg[ac], XmNautoUnmanage, False); ac++;
        XtSetArg (arg[ac], XmNdialogType, XmDIALOG_QUESTION); ac++;
        XmString xmt = XmStringCreateLocalized((char *)"File Exists");
        XtSetArg (arg[ac], XmNdialogTitle, xmt);ac++;
        XtSetArg (arg[ac], XmNdialogStyle, XmDIALOG_APPLICATION_MODAL);ac++;
        Widget over_write_dlog = XmCreateQuestionDialog (save_dialog, (String)"file_exists_question", arg, ac);
        
        // attache the dreaded callbacks
        XtAddCallback ( over_write_dlog, XmNokCallback, (XtCallbackProc)save_it, filename );
        XtAddCallback ( over_write_dlog, XmNcancelCallback, (XtCallbackProc)cancel_save, filename );
        
        // don't need no stink'n help button
        XtUnmanageChild(XmMessageBoxGetChild(over_write_dlog, XmDIALOG_HELP_BUTTON));
        
        // release the temporary XmStrings
        XmStringFree (xms);
        XmStringFree (xmt);

        // now show what we made
        XtManageChild(over_write_dlog);
    }
    else 
    {
        // Tonight springfield, there'll be no callbacks...
        // so we'd better dump the filename buffer
        if (filename) delete [] filename;
    }
}

// expanded the do_file_save callback to handle the possible existence of the target file.
// we now check if the file exists and warn the user before save the data to the target file.
// 102025 09-07-2005 MEM 
static void do_file_save ( Widget dialog, XtPointer,  XmFileSelectionBoxCallbackStruct  *call_data )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "do_file_save ()" );
   char *text = NULL;
   if ( call_data != NULL ) 
   {
      switch ( call_data->reason ) 
      {
         case XmCR_CANCEL :
           XtUnmanageChild ( dialog );
           break;
         case XmCR_OK :
           if ( XmStringGetLtoR ( call_data->value, XmSTRING_DEFAULT_CHARSET, &text ) ) 
           {
               // 102025 09-07-2005 MEM -begin

               // expand the text into a filename as necessary
               // the returned filename buffer is either NULL or contains
               // a fully expanded name. This memory has to be deleted when
               // done.
              char * new_filename = get_file_name(text);

              // new_filename will belong to the callbacks 
              if (file_exists(new_filename))
              {
                  // pop-up a message
                  pop_up_message(new_filename);
              }
              else if (new_filename)
              {
                  // The file doesn't exist, so we don't need the
                  // popup. Call our save callback directly so that we
                  // can save it.
                  save_it(NULL, new_filename, NULL);
              }
              else
              {
                  // oops, there is no filename so call our cancel
                  // callback so that we can close the save_dialog
                  cancel_save(NULL, new_filename, NULL);
              }
           }
           // 102025 09-07-2005 MEM -end

           if ( text ) XtFree ( text );
         break;
     }
   }
}


static void save_xdefaults_file ( Widget widget, XtPointer, XmAnyCallbackStruct * )
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "save_xdefaults_file ()" );
     if ( save_dialog == NULL ) // create it
     { 
	save_dialog = enVision_FileSelectionDialog( widget, program_pointer );
	XtAddCallback ( save_dialog, XmNokCallback, (XtCallbackProc)do_file_save, NULL );
	XtAddCallback ( save_dialog, XmNcancelCallback, (XtCallbackProc)do_file_save, NULL );
        XtUnmanageChild ( XmFileSelectionBoxGetChild ( save_dialog, XmDIALOG_HELP_BUTTON )); // 9-10-93 VG
     }
     XmFileSelectionDoSearch(save_dialog, NULL);   /* force a rescan of the directory */
     XtManageChild ( save_dialog );
}

Widget evm_create_xdefault_dialog ( Widget parent, Gcm *local_gcm_pointer, const char* local_program_name, XtCallbackProc update_callback )
{
   TR_DEBUG4 ( UI_SUPPORT, BIT_29, 0, "evm_create_xdefault_dialog ( %s, 0x%X, %s )  Dialog = 0x%X",
         XtName(parent), local_gcm_pointer,  local_program_name,  xdefault_dialog );
   if ( xdefault_dialog == NULL )  // create it 
   {
      Arg wargs[10];
      gcm_pointer = local_gcm_pointer;  // make a local pointer to aid modularity.
      strcpy ( program_pointer, local_program_name ); // cache name for ToolSate ( phaseII ) operations
      XtSetArg( wargs[0], XmNautoUnmanage, False );   // dont go down at OK, CANCEL or spawn_xfontsel   
      XtSetArg( wargs[1], XmNheight, 518);

      // added these resize resources so that we can grow/shrink 
      // the insides of the selection box 95700 03-05-2005 MEM
      XtSetArg( wargs[2], XmNresizePolicy, XmRESIZE_NONE); // 95700 03-05-2005 MEM
      XtSetArg( wargs[3], XmNnoResize, False);             // 95700 03-05-2005 MEM
      xdefault_dialog = XmCreatePromptDialog( parent, (String)"xdefaultsEditorDialog", 
                                              wargs, 4 );
      // unmanage the parts we dont need 
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_dialog, XmDIALOG_TEXT));
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_dialog, XmDIALOG_SELECTION_LABEL ));
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_dialog, XmDIALOG_HELP_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild( xdefault_dialog, XmDIALOG_CANCEL_BUTTON));
      
      // changed main_area from a row column to a form so that we can 
      // grow/shrink the insides of the selection box 95700 03-05-2005 MEM
      //main_area = XtVaCreateManagedWidget("saveRowColumn", xmRowColumnWidgetClass, xdefault_dialog, 
      //     XmNorientation, XmVERTICAL,  NULL);
      
      main_area = XtVaCreateManagedWidget("saveMainForm", xmFormWidgetClass, 
                                          xdefault_dialog,
                                          XmNshadowType, XmSHADOW_OUT,
                                          // resources required for the resize
                                          XmNresizePolicy, XmRESIZE_ANY, 
                                          XmNnoResize, False, 
                                          XmNheight, 442, NULL);
      save_button = XtVaCreateManagedWidget( "saveXdefaultsButton", 
                                             xmPushButtonWidgetClass, main_area, 
                                             XmNtopAttachment, XmATTACH_FORM, 
                                             XmNleftAttachment, XmATTACH_FORM, 
                                             XmNrightAttachment, XmATTACH_FORM, 
                                             XmNbottomAttachment, XmATTACH_NONE, NULL );
      XtAddCallback ( save_button, XmNactivateCallback, (XtCallbackProc)save_xdefaults_file, NULL);
      
      // removed state_area b/c we're using a form. the frame is no longer needed. 95700 03-05-2005 MEM
      // state_area = XtVaCreateManagedWidget( "xdefaultStateFrame", xmFrameWidgetClass, main_area,
          // XmNshadowType, XmSHADOW_IN, NULL );

      // added resources to hook the scroll  window up to the form 95700 03-05-2005 MEM
      state_scroll = XtVaCreateManagedWidget( "xdefaultScrolledWindow", 
                                              xmScrolledWindowWidgetClass,
                                              main_area, XmNheight, 442, 
                                              XmNscrollingPolicy, XmAPPLICATION_DEFINED, 
                                              XmNscrollBarDisplayPolicy, XmSTATIC,
                                              // resources required for the resize
                                              XmNresizable, True,
                                              XmNvisualPolicy,  XmVARIABLE, 
                                              XmNtopAttachment, XmATTACH_WIDGET, 
                                              XmNbottomAttachment, XmATTACH_FORM, 
                                              XmNleftAttachment, XmATTACH_FORM, 
                                              XmNrightAttachment, XmATTACH_FORM, 
                                              XmNtopWidget, save_button,
                                              XmNleftOffset, 0, 
                                              XmNrightOffset, 0, XmNbottomOffset, 0, 
                                              XmNtopOffset, 4, NULL );

      xdef_vsb = XtVaCreateManagedWidget( "xdefaultScrollbar", xmScrollBarWidgetClass, state_scroll, 
                                          XmNorientation, XmVERTICAL,XmNheight, 442, NULL );
      XtAddCallback ( xdef_vsb, XmNvalueChangedCallback, (XtCallbackProc)scroll_bgo_xdefaults, NULL);
      XtAddCallback ( xdef_vsb, XmNdragCallback, (XtCallbackProc)scroll_bgo_xdefaults, NULL);
      bgo_area = XtVaCreateManagedWidget( "xdefaultDrawingArea",  
                                          xmDrawnButtonWidgetClass, 
                                          state_scroll,  XmNmarginHeight, 0, 
                                          XmNmarginWidth, 0, XmNshadowThickness, 0, 
                                          XmNwidth, 250, XmNheight, 442, NULL );
       XtAddEventHandler ( bgo_area, ButtonPressMask | MotionNotify | ButtonReleaseMask | ExposureMask
           | StructureNotifyMask | OwnerGrabButtonMask, False, (XtEventHandler) xdefault_events,  NULL ); 
      XmScrolledWindowSetAreas( state_scroll, NULL, xdef_vsb, bgo_area );
      create_value_changer ( parent );  // precreate these to avoid the bizzare bug that cuases
      create_font_changer ( parent );   // the font changers "find font" pushbutton to become
      create_color_changer ( parent );  // abnormally large if created after the color changer.
      XtAddCallback ( xdefault_dialog, XmNokCallback, (XtCallbackProc)close_defaults, NULL);
      if ( update_callback )  // user access
         XtAddCallback ( xdefault_dialog, XmNapplyCallback, (XtCallbackProc)update_callback, NULL );
      if ( xdef_cell_head == NULL ) xdef_cell_head = new xdef_list;
      if ( xdef_coord == NULL ) xdef_coord = ( iCOORD* ) new ( iCOORD );
      xdef_coord->swid = XtWindow(bgo_area);
      xdef_coord->setLimits ( 0, 0, 250, 18 * XCELL_HEIGHT );
      xdef_coord->setScaling ( 1.0, 1.0 );     // scaling
      xdef_coord->setViewportOrigin ( 0, 0 );  // viewport origin
      xdef_coord->setViewportExtents ( 250, 300 );
      TR_DEBUG4 ( UI_SUPPORT, BIT_29, 0, "evm_create_xdefault_dialog () XdefDialog = 0x%X gfx = 0x%X xdef_coord = 0x%X, xdef_cell_head = 0x%X",
         xdefault_dialog, bgo_area, xdef_coord, xdef_cell_head );

      // heres the final bit of magic, add the resize handler so that when the 
      // selectionbox gets resized, we go and adjust the inards ourselves. 95700 03-05-2005 MEM
      XtAddEventHandler ( xdefault_dialog, StructureNotifyMask, False, 
                          (XtEventHandler)resize_handler, (XtPointer)NULL );  

   }
   return ( xdefault_dialog );
}

void evm_initialize_xdefault_list ()
{
   int num = 0;
   for ( num = GCM_MAX_FONTS; num >= 0;  num-- )   // collect fonts
     if ( gcm_pointer->get_font_resource ( num ) != NULL ) //if its kicking, let it in.
         xdef_cell_head->insert_resource ( (base_program_resource_object *)
             gcm_pointer->get_font_resource (num) );

   for ( num = GCM_MAX_COLORS-2; num >= 2;  num-- )   // collect colors, ignore GCM_BLACK, GCM_WHITE, temp
     if ( gcm_pointer->get_color_resource ( num ) != NULL ) //if its kicking, let it in.
         xdef_cell_head->insert_resource ( (base_program_resource_object *)
              gcm_pointer->get_color_resource (num) );

   int num_res = xdef_cell_head->element_count();  // process xdefaults for list
   base_program_resource_object *xres = NULL;
   char *option = NULL;
   for ( num = 0; num <num_res; num++ )
   {
      xres = xdef_cell_head->get_resource( num );
      if ( xres )
      {
         option = xres->ProcessXdefaults( gcm_pointer->get_display(), program_pointer ); 
         if ( option ) xres->SetCurrentValue( option );
         xres->UpdateData(); 
      }
   }
   initialized_flag = True;
}

void evm_show_xdefault_dialog ()
{
   TR_DEBUG1 ( UI_SUPPORT, BIT_29, 0, "evm_show_xdefault_dialog () xdefault_dialog = 0x%X", xdefault_dialog );
   if ( xdefault_dialog )
      XtManageChild( xdefault_dialog );
}

void evm_add_xdefault_resource ( base_program_resource_object *app_resource )
{
   TR_DEBUG2 ( UI_SUPPORT, BIT_29, 0, "evm_add_xdefault_resource (0x%X) xdef_cell_head = 0x%X ", app_resource, xdef_cell_head );
   if ( app_resource )
     xdef_cell_head->insert_resource ( (base_program_resource_object *)app_resource );
}

void evm_destroy_xdefault_dialog ()
{
   TR_DEBUG0 ( UI_SUPPORT, BIT_29, 0, "evm_destroy_xdefault_dialog ()" );
   delete evm_m3_xdefaults;
   delete xdef_cell_head;
   delete xdef_coord;
}








