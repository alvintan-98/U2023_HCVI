#ifndef _ev_motif_common_hxx_
#define _ev_motif_common_hxx_

// This file is for utility functions that that reference both
// enVision product files and motif calls.
// started 1-5-93 VG
//
// REVISION HISTORY
//
// YY-MM-DD  NAME      DESCRIPTION
// --------  --------  -----------
// 00-04-06  JHJ       LTXun04604: Added matrix navigation routines.
// 99-08-05  JHJ       LTXun04604: Added icon finder routines.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <X11/Intrinsic.h>
#include <Xm/Xm.h>
#include <Xm/List.h>
#include <Xm/FileSB.h>
#include <Xm/SelectioB.h>
#include <TestProg.hxx>
#include <char_list_xt.hxx>
#include <stipple.hxx>
#include <gcm_enh.hxx>

namespace MotifCommon
{
    void SetPrivacyLabel(Widget w, bool isPrivate);
}

//// the next three functions are "pledges" from the old OD tool legacy...
void EV_SetToolTitle ( signed int window, Display *display, const char *prog_name, const char *tester_name,
                         int tcid_number, int test_number, ev_SiteNumber SiteID );

// LTXun07512 Need head information in tool icons and titles
void EV_SetIconTitle(Widget widget, const char *prog_name, int tcid_number, int test_number );

Stipple *EV_SetToolIcon ( signed int window, Display *display, const char *bitmap_file, int tool_name);

Pixmap EV_SetToolXpmIcon( Widget displayWindow,const char *bitmap_file);

// diana, 99182 - change to refer to max name length from symtab.hxx
#define OBJECT_NAME_LENGTH EV_SYMBOL_NAME_LEN    // change the maximum length


#define EV_TYPE_FILTER_USED  0x80000000
#define EV_TYPE_MSDI_FILETER 0x40000000
#define EV_TYPE_MASK         0x3FFFFFFF

/*

Widget enVision_va_object_list (
   Widget selection_dialog,
   Widget parent,
   XtCallbackProc ok_callback,
   char *list_name,
   ev_type which_evtypes[]  // EV_NOTHING terminated array of ev_type
   );
*/

Widget enVision_object_list (                // returns selection_dialog 9-30-93 VG
   Widget selection_dialog,  // widget reference of the target enVision object finder
   Widget parent = NULL,               // parent widget for the selection dialog box
   ev_type which_evtype = EV_NOTHING,  // what type of envision object to search for
   XtCallbackProc ok_callback = NULL,     // callback when the OK button is
										 // activated.
   const char * list_name	= NULL, // If non-NULL, puts this string as the
						// XmNlistLabelString. 940831mft
   const char * widget_name = NULL // if non-NULL, names the created widget this
                             // otherwise names it enVisionObjectDialog 88916 MEM for GUITEST
   );

void enVision_print_utility ( // function to access the window storage/print utility
    Widget parent,             // widget that is the dialog's parent, only used for creation of the dialog
    Window window_to_print,    // window Id of the thing you want printed
    const char* program );           // name of the program, used to create default file names

Widget enVision_comment_dialog ( // function to create and use a common comment dialog box
    Widget parent,                // parent widget, from which the comment dialog is created
    Widget comment_dialog,        // widget id of the comment dialog
    BaseSymbol *object_4gl );     // pointer to the 4gl object
// this function generates the string that is to go into an applications
// window title string area at the top of the tool.  program_string is
// the name of the calling application.
char *generate_title_string ( const char *program_string = NULL,ev_SiteNumber SiteID = 1 );

// this function creates a site-dialog popup
Widget enVision_site_dialog(Widget,Widget,XtCallbackProc,ev_SiteNumber inSite = ev_NoSite);
// return 0>site#<ev_MaxSite, ev_DisplayableSite,ev_NoSite by reading the site-dialog
const ev_SiteNumber enVision_get_site(Widget);

// This routine creates and installs a bitmap into a label ( or pushbutton ) from
// just a filename specification and label widget reference. It returns the allocated
// pixmap so YOU can dealloc it later. 7-30-93 VG, for use with builderXcessory.
Pixmap install_label_pixmap ( const char *file_name, Widget label );

// The function XmProcessTraversal does not work correctly
// under Motif 1.2. I replaced it with the workaround from
// the FAQ.  -Bob
void ev_ProcessTraversal( Widget , XmTraversalDirection );
void move_insert_position( Widget text_widget ); // for LTXtr04961 Cursor inconsitance in all tools

Widget enVision_FileSelectionDialog( Widget parent, const char *program_name );
Widget enVision_DirSelectionDialog( Widget parent, const char *program_name );

void evm_do_dirsearch( Widget fs,
	XmFileSelectionBoxCallbackStruct *cbs,
	XmFileSelectionBoxCallbackStruct *cbs1 );

char *evm_evaluate( const char *name );


int evm_need_to_evaluate( const char *name );

// New service that the envision tools can call to see if the string
// passed in is a valid parameter name before calling the spec finder.
// In an effort to make the tools take ownership for their own actions,
// tr_errors are being removed from the tools, and are handled in the
// status area for issues that do not require user interaction, the
// embedded tr_error in spawn_spec_param() is of this varity. 86643
int evm_is_spec_param( const char *param_name ); // returns true is param is known.

EV_Comm *spawn_spec_param  // general purpose function to spawn SpecTool with a
(                          //  specific parameter context.               9-29-93 VG
      EV_Comm *user_comm,  // user comm object, if NULL, gets created.
      Window tool_window,  // user window id, needed for comm creation only
      const char *param_name     // the parameter that will be shown 1st in the spectool
);             // returns generated comm, so the application can manage/clean it up.

// This function takes a bx generated selection dialog and adds the enVisionObjectFinder
// behavior to it. It is recommended that no map, cancel callbacks get assigned because
// this function will add them to the dialog box. It also removes the help and apply
// buttons. It should be called after the UI is initialized. 9-30-93 VG
void morph_bx_selection_dialog ( Widget selection_dialog, ev_type which_evtype,
   XtCallbackProc ok_callback = NULL );

// This function takes a bx generated selection dialog and adds the enVision_FileSelection
// behavior to it. It assigns a cancel callback and also removes the help button.
// 9-30-93 VG
void morph_bx_file_selection ( Widget file_selection_dialog,
    XtCallbackProc ok_callback = NULL );
/************************************************************************
 *  function : enVision_pattern_finder                                  *
 *  Purpose  : This function brings up a dialog box to allow for pattern*
 *             selection. A list containing the pattern groups and      *
 *             patten names is displayed.  The user then selects the    *
 *             the pattern group and the pattern thread.  This creates  *
 *             the pattern expression.                                  *
 ************************************************************************/
Widget enVision_pattern_finder( Widget parent, Widget finder_dialog, XtCallbackProc usercallback );


/************************************************************************
 *  function : enVision_pin_finder                                      *
 *  Purpose:   This function brings up a dialog box to allow for pin    *
 *             selection.  A list containing pins and a list containing *
 *             pin groups is displayed.  The user may then select items *
 *             from the list (selecting + and -), thus creating an      *
 *             expression.                                              *
 ************************************************************************/
Widget enVision_pin_finder( Widget parent, Widget finder_dialog, Expr *pin_expr_ptr, XtCallbackProc usercallback );


/************************************************************************
 *  function : enVision_pin_finder                                      *
 *  Purpose:   This function brings up a dialog box to allow for pin    *
 *             selection.  A list containing pins and a list containing *
 *             pin groups is displayed.  The user may then select items *
 *             from the list (selecting + and -), thus creating an      *
 *             expression.                                              *
 ************************************************************************/
Widget enVision_pin_finder( Widget parent, Widget finder_dialog, XtCallbackProc usercallback );

/****************

BELOW IS A SAMPLE OF THE USAGE OF THIS FUNCTION.......
   You will need:
      Your own Widget for the labelbuilder text string that\'s built
	  Your own XtCallbackProc for the OK button.
	  Four function declarations.


Widget labelbuilder_text = NULL;  // the main widget for the labelbuilder

int  evm_get_labelbuilder_mode () ;  // returns the current mode
void evm_dump_labelbuilder();        // this takes down the labelbuilder gracefully.



   // sample callback:
 void labelbuildOK_cb( Widget widget, XtPointer client_data, XmAnyCallbackStruct * callback_data)
 {
   char *string = XmTextGetString (labelbuilder_text); // the resulting string.
   .
   .
   dosomethingwith(string);
   .
   .
   if ( callback_data )
     if ( callback_data->reason == XmCR_OK )
       evm_dump_labelbuilder();
	   }
*********/

// used to be in LabelBuilder.cxx, 4gl_tools/pseq_motif
int  evm_get_labelbuilder_mode (  );
void evm_dump_labelbuilder();

#ifndef EV_SELECT_SUPER_SUB_LABEL
#define EV_SELECT_SUPER_SUB_LABEL 0
#define EV_SELECT_SUPER_SUB       1
#define EV_SELECT_SUPER           2
#endif

#ifndef EV_START_LABEL
#define EV_START_LABEL         0
#define EV_STOP_LABEL          1
#define EV_START_OR_STOP_LABEL 2
#endif


#define ICON_DIALOG_NAME  "enVisionIconFinder"
#define ICON_FILTER       "*.pm"
#define ICON_DEF_WIDTH    48
#define ICON_DEF_HEIGHT   48
#define BITMAP_PATH_ENV   "BITMAP_PATH"


typedef enum {
    EV_MATRIX_ACTION_NONE,
    EV_MATRIX_ACTION_EDIT,
    EV_MATRIX_ACTION_APPLY
} EV_Matrix_Action;

extern const char *matrix_translation_table;

void matrix_install_translations (  // installs translations for key events
    Widget w,                       // text[field] widget in which to install
                                    //   translations
    const char *table = matrix_translation_table
                                    // translation table to install
    );

int matrix_get_action (             // translates key event to action/direction
    XtPointer call,                 // Motif callback structure
    EV_Matrix_Action *act           // value from last call to this routine /
                                    //   new action to take
    );                              // returns direction to go

Stipple *EV_SetToolXpmIcon ( signed int window,
                          Display *display,
                          const char *bitmap_file,
                          int tool_name);

// this function attempts to determine the widget that has the
// motif focus, and see it is can copy something to the clipboard.
void evm_paste ( Widget mainw_widget );
void evm_cut ( Widget mainw_widget );
void evm_copy ( Widget mainw_widget );

//this generates a unique name based on teh object type.
char * getUniqueName(ev_type type);

// this event handler reacts to a paned windows configure notify message
// to cause the sash to be squished or stretched so as to fit all the
// way across the window. 103094 08-25-2005 MEM
void ev_sash_handler ( Widget widget, XtPointer, XEvent *event) ;


// =================================
//  Unified "About" text management
// =================================
const char* GetProductName();  // <-- "Unison"
const char* GetCompanyName(); // <-- "LTX-Credence"
char* GetVersionString(const char* toolname);


// 138994 testgroup finder -- seeks testgroups and concurrent testgroups
// universal api for motif tools
// testgroup_mode lists 0=TestGroups, 1=ConcurrentTestGroups, 2=Both kinds of TestGroups
Widget unison_testgroup_finder (Widget selection_dialog,
				Widget parent,
				int testgroup_mode, // list 0=tg, 1=ctg, 2=tg+ctgs
				XtCallbackProc ok_callback,
				const char *list_name,
				const char *dialog_name);

//143380 mouse wheel support for widgets
void xmAddMouseEventHandler( Widget );

#endif




