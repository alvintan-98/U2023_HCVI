////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mylene Marquez (MEM)
// Module:      DigitalToolbars.cxx
// Created:     5 24, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// Purpose:     This file contains the toolbar handling code for the Digital 
//              Tool.
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************

// X Includes

// C Includes
#include <strings.h>
#include <stdlib.h>

// Envision Includes
#include <evm_fast_help.hxx>

// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes
#include "tool_frames.hxx"
#include "tool_globals.hxx"
#include "dt_list.hxx"

// CONSTANT DECLARATION *******************************************************

// MODULE DATA STRUCTURES DECLARATIONS ****************************************

// GLOBAL DECLARATIONS ********************************************************

extern char *UnknownNewObjectString;
extern fast_help * fhelp;// 100195 05-20-2005 MEM

// MODULE DECLARATIONS ********************************************************              

// variables for the tool bars
evm_toolbar *Toolbarx = NULL;               // digital tool's toolbar
pm_cache *Tb_icons    = NULL;               // tool bar icons...
Widget ActiveObject   = NULL;
Widget ValueMenu      = NULL;
Widget UndoButton     = NULL;
Widget RedoButton     = NULL;

// PROTOTYPES *****************************************************************    
void toolBarOpen_cb( Widget, XtPointer, XtPointer  );
void UpdateToolbars();
void DisplayMode_cb( Widget, XtPointer client_data, XtPointer );
extern void Comment_cb(Widget, XtPointer, XtPointer);
extern Boolean OpenObject(char * string, ev_type type, XtCallbackProc openCallback);
extern void Print_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void Open_cb( Widget w, XtPointer client_data, XtPointer call_data);
extern void ZoomIn( Widget w, XtPointer client_data, XtPointer call_data);
extern void ZoomOut( Widget w, XtPointer client_data, XtPointer call_data);
extern void tbiUndo( Widget w, XtPointer client_data, XtPointer call_data);
extern void tbiRedo( Widget w, XtPointer client_data, XtPointer call_data);
extern void edit_cut(Widget, XtPointer, XtPointer );
extern void edit_copy(Widget, XtPointer, XtPointer );
extern void edit_paste(Widget, XtPointer, XtPointer );
extern void New_cb ( Widget, XtPointer client_data, XtPointer );
extern void SaveGeometry_cb( Widget w, XtPointer client_data, XtPointer call_data );
extern void SetSensitive(Widget w, Boolean bSet);
extern void SetupMenus();
extern void do_search_string( Widget, XtPointer, XtPointer);
//extern void do_search_string( Widget, XtPointer, XtPointer);
extern void CreateObjectOK( Widget, XtPointer, XtPointer );

extern UndoList SharedUndoList;

// this is the data needed for the standard toolbar. we should be able to move 
// the elements around and the program should be ok. Once we're cooking, we'll 
// have to change this to pre-loaded images
// WARNING: Maximum number of items is 30! as defined by the evm_multi_menu
ToolBarConfig Standard_tb_config[] =
{   
/*0 B_NEW    */  {"New", blankdoc_xpm, "New", XmPUSHBUTTON,
        -1, New_cb},
/*1 B_OPEN   */  {"Open", open_xpm, "Open", XmPUSHBUTTON,
        -1, Open_cb},
/*2 B_PRINT  */  {"Print", printer_xpm, "Print",
        XmPUSHBUTTON, -1, Print_cb},
/*3 separator */ {NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*4 B_CUT    */  {"Cut", cut_xpm, "Cut",
        XmPUSHBUTTON, -1, edit_cut},
/*5 B_COPY   */  {"Copy", copy_xpm, "Copy",
        XmPUSHBUTTON, -1, edit_copy},
/*6 B_PASTE  */  {"Paste", paste_xpm, "Paste",
        XmPUSHBUTTON, -1, edit_paste},
/*7 separator */ {NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*8 B_UNDO   */  {"Undo", undo_xpm, "Undo", XmPUSHBUTTON, -1, NULL},
/*9 B_REDO   */  {"Redo", redo_xpm, "Redo", XmPUSHBUTTON, -1, NULL},
/*10 separator */ {NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/*11 B_FIND   */  {"Find", find_xpm,"Search String", XmPUSHBUTTON, -1, do_search_string},
/*12 B_EXPR */    {"Expression Wizard", func_xpm,"Expression Wizard",
        XmPUSHBUTTON, -1, NULL },
/*13 B_COMMENTS */{"Comments", comment_xpm,"Comment Editor",
        XmPUSHBUTTON, -1, Comment_cb},
/*14 B_SAVE_GEO */{"Save Geometry", ev_savegeo_xpm,"Save Geometry",
        XmPUSHBUTTON, -1, SaveGeometry_cb},
/*15 separator */ {NULL, NULL, NULL, XmSEPARATOR, -1, NULL},
/*16 B_ZOOM_OUT */{"Zoom Out", zoomout_xpm,"Zoom Out", XmPUSHBUTTON,
        -1, ZoomOut},
/*17 B_ZOOM_IN */ {"Zoom In", zoomin_xpm,"Zoom In", XmPUSHBUTTON,
        -1, ZoomIn},
};

ToolBarConfig Tool_tb_config[] = 
{
/* Title    */     {"Active Object:", NULL, "Object Finder",XmPUSHBUTTON, -1, Open_cb}, 
/* separator */ {NULL, NULL, NULL,XmSEPARATOR, -1, NULL},
/* Field    */     {"Active Object Name", NULL, "Name of currently loaded object", XmValTEXTFIELD,
                    -1, toolBarOpen_cb},
/* Display mode */ {"Display", NULL, "Display Mode", XmValOPTIONMENU, 0, NULL}, 
};



/*
 * FUNCTION:    SetUpToolbars
 * PURPOSE:     Set up the pixmaps, widgets, and tips for out toolbars. Currently only the
 *              Standard toolbar is defined.
 */
void SetUpToolbars() 
{
    evm_shadow_bar *currentTB  = NULL;
    Widget          widget     = NULL;    
    int             max_std_toolbar_buttons  = 0; 
    int             max_tool_toolbar_buttons = 0;
    int             max_pseq_toolbar_buttons = 0;
    int             current_cache_id         = 0;
    int             ii;

    // programatically determine the number of items in our array
    max_std_toolbar_buttons = sizeof(Standard_tb_config)/sizeof(ToolBarConfig);
    max_tool_toolbar_buttons = sizeof(Tool_tb_config)/sizeof(ToolBarConfig);

    // create the holder of xpm icons for our toolbar icons
    Tb_icons = new pm_cache (mainWindow);

    // note that we don't have all the pixmaps installed here. we miss the separator and
    // spaces around the separators.
    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        if(Standard_tb_config[ii].pixmap_data != NULL) {
            // fprintf(stderr, "loading %s in cache location %d.\n", (char*)Standard_tb_config[ii].armed_pixmap, ii);
	  /// Tb_icons->get_pm ((char*)Standard_tb_config[ii].pixmap_data ); // embed XPMs... 8-30-02 VG
	  Tb_icons->load_xpm_data ((char**) Standard_tb_config[ii].pixmap_data, current_cache_id );

            Standard_tb_config[ii].id = current_cache_id++;
        }
    }

    // create the toolbar construct
    Toolbarx = new evm_toolbar ( toolbar, MAX_TOOLBARS ); 

    // this points at the thing/object that gets passed as the client data
    // pointer in the callback. ( none in this demo ).
    Toolbarx->set_info_pointer ( (XtPointer)NULL );

    // create our standard toolbar.
    Toolbarx->create_toolbar ( TB_STANDARD, "StandardToolbar", (XtCallbackProc)NULL );

    // create our digital tool toolbar.
    Toolbarx->create_toolbar ( TB_PACKAGE_TOOL, "PackageToolbar", (XtCallbackProc)NULL );

 
    // create our option menu for the display setting
    Toolbarx->add_menu ( 0, "Display", (XtCallbackProc)DisplayMode_cb ); 

    // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Standard_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, -1, 
                                                Tb_icons->get_pm_at(Standard_tb_config[ii].id), 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmTITLE:
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmValTEXTFIELD:
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Standard_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type ); 
                break;

            case XmValOPTIONMENU:
                Toolbarx->create_toolbar_entry( TB_STANDARD, Standard_tb_config[ii].button_type, 
                                                True, True, Standard_tb_config[ii].id, 0,
                                                Standard_tb_config[ii].name); 

                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "Value" ); 
                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "Expression" ); 
                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "MultiValue" ); 
                Toolbarx->add_menu_entry ( Standard_tb_config[ii].id, XmPUSHBUTTON, True, True, -1, 0, "MultiRange" ); 

                break;
        }
    }

        // these are the pixmaps that get attached to toolbar widgets
    for(ii = 0; ii < max_tool_toolbar_buttons; ii++) {
        // check what type of button we are
        switch(Tool_tb_config[ii].button_type) {
            case XmPUSHBUTTON:
	      //       fprintf(stderr, "creating button %s at location %d.\n", (char*)Tool_tb_config[ii].name, ii);
                 if(Tool_tb_config[ii].id >= 0) {
                     Toolbarx->create_toolbar_entry( TB_PACKAGE_TOOL, Tool_tb_config[ii].button_type, 
                                                     True, True, -1, 
                                                     Tb_icons->get_pm_at(Tool_tb_config[ii].id), 
                                                     Tool_tb_config[ii].name ); 
                 }
                 else {
                     Toolbarx->create_toolbar_entry( TB_PACKAGE_TOOL, Tool_tb_config[ii].button_type, 
                                                     True, True, -1, 0, 
                                                     Tool_tb_config[ii].name ); 
                 }
                break;
            case XmTITLE:
	      //   fprintf(stderr, "creating title %s at location %d.\n", Tool_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_PACKAGE_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;
            case XmSEPARATOR:
              //   fprintf(stderr, "creating separator at location %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_PACKAGE_TOOL, Tool_tb_config[ii].button_type ); 
                break;
            case XmValTEXTFIELD:
                // fprintf(stderr, "creating title %d.\n", ii);
                Toolbarx->create_toolbar_entry( TB_PACKAGE_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, -1, 0, 
                                                Tool_tb_config[ii].name ); 
                break;

            case XmValOPTIONMENU:
	      //   fprintf(stderr, "creating option menu %s at location %d.\n", Tool_tb_config[ii].name, ii);
                Toolbarx->create_toolbar_entry( TB_PACKAGE_TOOL, Tool_tb_config[ii].button_type, 
                                                True, True, 0, 0,
                                                Tool_tb_config[ii].name); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "Value" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "Expression" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "MultiValue" ); 
                Toolbarx->add_menu_entry ( 0, XmPUSHBUTTON, True, True, -1, 0, "MultiRange" ); 

                break;
        }
    }

    // do necessary items for the correct operation of the toolbars
    Toolbarx->finalize(); 

    // Now add the tool tips. cannot do this until after the finalize
    
    currentTB = Toolbarx->get_toolbar(TB_STANDARD);

    // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_STANDARD),"Standard Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Standard Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        widget = currentTB->get_widget(ii);
        if(widget) {
            if(Standard_tb_config[ii].tip !=  NULL) {
                AddToolTip ( widget, Standard_tb_config[ii].tip );
            }
            if(Standard_tb_config[ii].activateCallback != NULL) {
                XtAddCallback ( widget, XmNactivateCallback,  
                                Standard_tb_config[ii].activateCallback, 
                                reinterpret_cast<XtPointer>(ii));
            }
            if(Standard_tb_config[ii].button_type == XmSEPARATOR) {
               XtVaSetValues ( widget, XmNwidth, SEPARATOR_WIDTH, NULL ); 
            }

            // ok, this is pretty lazy, but for now, save these buttons for
            // later use by the editor Manager.
            if(Standard_tb_config[ii].name != NULL) {
                if(strcmp(Standard_tb_config[ii].name, "Undo") == 0) {
                    UndoButton = widget;   
                }
                if(strcmp(Standard_tb_config[ii].name, "Redo") == 0) {
                    RedoButton = widget;   
                }
            }
        }
    }


    // Now add the tool tips. cannot do this until after the finalize
    currentTB = Toolbarx->get_toolbar(TB_PACKAGE_TOOL);
    // 100195 05-22-2005 MEM
    fhelp->add_help(Toolbarx->get_toolbar_proxy(TB_PACKAGE_TOOL),"Object Toolbar",FH_POPUP|FH_STATUS);
    fhelp->add_help(currentTB->get_undocker(), "Object Toolbar",FH_POPUP|FH_STATUS);

    for(ii = 0; ii < max_std_toolbar_buttons; ii++) {
        widget = currentTB->get_widget(ii);
        if(widget) {
            if(Tool_tb_config[ii].tip !=  NULL) {
                AddToolTip ( widget, Tool_tb_config[ii].tip );
            }
            if(Tool_tb_config[ii].button_type == XmSEPARATOR) {
                XtVaSetValues ( widget, XmNwidth, 2, NULL ); 
            }
            else if(Tool_tb_config[ii].button_type == XmValTEXTFIELD) {
               if(strcmp(Tool_tb_config[ii].name, "Active Object Name") == 0) {
                    ActiveObject = widget;
                    XmProcessTraversal( ActiveObject, XmTRAVERSE_CURRENT);
                } 
            }

            else if(Tool_tb_config[ii].button_type == XmValOPTIONMENU) {
               if(strcmp(Tool_tb_config[ii].name, "Display") == 0) {
                    ValueMenu = widget;
                } 
            }
            if(Tool_tb_config[ii].activateCallback != NULL) {
                XtAddCallback ( widget, XmNactivateCallback,  
                                Tool_tb_config[ii].activateCallback, 
                                reinterpret_cast<XtPointer>(ii));
            }
        }
    }

// UNDO_CHANGE
    if (UndoButton) SharedUndoList.RegisterUndoButton(UndoButton);
    if (RedoButton) SharedUndoList.RegisterRedoButton(RedoButton);
   

    // these calls can be done at any time, but if they are done here,
    // the tool wont be a-flashin.

    Toolbarx->max_toolbar (TB_STANDARD);
    Toolbarx->max_toolbar (TB_PACKAGE_TOOL);
    UpdateToolbars();
    Toolbarx->min_toolbar (TB_STANDARD);

}

/*
 * FUNCTION:    toolBarOpen_cb
 * PURPOSE:     This is the toolbal open/create call back when using the
 *              text field on the toolbar.
 *
 */
void toolBarOpen_cb( Widget, XtPointer, XtPointer  )
{
    // get the text string from out active object toolbar text widget
    char * string = XmTextGetString( ActiveObject );
    
    if((string) && (string[0])) {
        // if object exists, then get the type and then send that to the open command.
        SharedMemory::lock shmLock;
        // if it doesn't exist, then report it as an error
        OpenObject(string, EV_LOADBOARD, CreateObjectOK);
    }
    if(string) {
        XtFree(string);
    }
}


/*
 * FUNCTION:    UpdateToolbars
 * PURPOSE:     Set the sensitivity on/off of the toolbar items depending upon 
 *              conditions.
 */
void UpdateToolbars() 
{
    evm_shadow_bar *currentTB  = NULL;
    Widget          widget     = NULL;  
    Widget          focus      = XmGetFocusWidget( mainWindow );
    char * string = XmTextGetString( ActiveObject );
    boolean         bSet = ((string != NULL) && (string[0]));
    
    SetupMenus();

    if (!bSet) {
        // one more chance!
        bSet = (current_obj.GetType() != gbt_none );
    }
    currentTB = Toolbarx->get_toolbar(TB_STANDARD);

    widget = currentTB->get_widget(4);   // cut
    if(widget && CurrentEd) {
       SetSensitive(widget, bSet && CurrentEd->CCPOk()); 
    }
    widget = currentTB->get_widget(5);   // copy 
    if(widget && CurrentEd) {
       SetSensitive(widget, bSet && CurrentEd->CCPOk()); 
    }
    widget = currentTB->get_widget(6);   // paste
    if(widget && CurrentEd) {
       SetSensitive(widget,bSet && CurrentEd->CCPOk()); 
    }

    widget = currentTB->get_widget(11);
    if(widget) {
       SetSensitive(widget, LastSheet != NULL); 
    }
    widget = currentTB->get_widget(12);
    if(widget) {
       SetSensitive(widget,False); 
    }

    widget = currentTB->get_widget(13);    // comment
    if(widget) {
       SetSensitive(widget,bSet); 
    }

    if(string) {
        XtFree(string);
    }

}

