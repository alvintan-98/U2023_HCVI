//////////////////////////////////////////////////////////////////////
//             Copyright 2003, LTX Corporation, Westwood, MA
//
// Author: David Phu
// gem.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <sys/time.h>
#include <Xm/SelectioB.h>
#include <Xm/Text.h>
#include <Xm/List.h>
#include <Xm/Label.h>
#include <Xm/LabelG.h>
#include <Xm/SeparatoG.h>
#include <Xm/PushBG.h>
#include <Xm/Frame.h>
#include <Xm/MainW.h>
#include <Xm/RowColumn.h>
#include <Xm/CascadeB.h>
#include <Xm/ComboBox.h>
#include <Xm/PanedW.h>
#include <Xm/ToggleB.h>
#include <Xm/Xm.h>
#include <Xm/Protocols.h>

#include <string>    // for C++ string data type
#include "gem.hxx"
#include "optool.hxx"
#include "util/ltx_trans_path.h"
#include "info.hxx"
#include "program.hxx"
#include "include/button_box.hxx"
#include "include/helpmgr.hxx"
#include "xclasslib/shell.hxx"
#include "xclasslib/file_select.hxx"
#include "engr_prod.hxx"

using namespace std;

// Extern globals
bool in_remote_control_mode = false;

// typedefs, defines and macros
//#define DEBUG_MSG
#define MAX_FILENAME_LEN 128

typedef enum {
    Disabled,
    Enabled,
    MaxCommState
} CommunicationState;

typedef enum {
    c_Offline,
    c_OnlineLocal,
    c_OnlineRemote,
    MaxCurCtrlState
} CurrentControlState;

typedef enum {
    d_EquipmentOffline,
    d_AttemptOnline,
    d_HostOffline,
    d_OnlineLocal,
    d_OnlineRemote,
    MaxDftCtrlState
} DefaultControlState;


// Global widgets
/* Widgets for the pp_management dialog */
static Widget pp_management_dialog, create_button, edit_button, delete_button;
static Widget upload_button, download_button, management_text, management_list;
/* Widget for gem_load_dialog */
static Widget gem_load_dialog, load_dialog_list, load_dialog_text, load_button;
/* Widgets for the ppid create dialog */ 
static Widget pp_create_dialog, ppid_name, create_create_button, create_text;
/* Widgets for the ppid editor dialog */ 
static Widget pp_editor, editor_text, editor_save_button;
/* Widgets for state dialog */
static Widget gem_state_dialog, dft_comm_combo, cur_comm_combo, dft_control_combo, cur_control_combo;
static Widget cur_spool_state;
/* Widgets for term service dialog */
static Widget term_service_dialog, incoming_text, ack_button, buffered_toggle, time_toggle;
static Widget outgoing_text, clear_button, send_button;

// variables
/* variables for pp management */
static char pp_extension[] = "*.un[ao]";
static const char *pp_editor_title = "Recipe Editor";
static std::string editing_recipe;
static std::string cgem_file_contents;
static char editing_ppid[MAX_FILENAME_LEN] = "";
static bool need_save = false;
static bool buffer_text = false;
static bool show_time = false;
XtInputId gemNotificationInputId = (XtInputId)0;
/*variables for gem states */
static bool gem_connected = false;  // set to true if connected to gem
/* Others */
extern const char* selected_tester;  // defined in testhead.hxx

// Prototypes
/* prototypes for ppid load */
static void make_gem_load_box(void);
static void update_recipes_list(Widget);
static void load_callback(Widget, XtPointer, XtPointer);
static void update_callback(Widget, XtPointer, XtPointer);
static void browse_callback(Widget, XtPointer, XtPointer);
static void dismiss_callback(Widget, XtPointer, XtPointer);
/* prototypes for pp management */
static void make_pp_management_box(void);
static void create_callback(Widget, XtPointer, XtPointer);
static void text_widget_callback(Widget, XtPointer, XtPointer);
static void edit_callback(Widget, XtPointer, XtPointer);
static void delete_callback(Widget, XtPointer, XtPointer);
static void upload_callback(Widget, XtPointer, XtPointer);
static void download_callback(Widget, XtPointer, XtPointer);
static void show_pp_create_dialog(Widget, XtPointer, XtPointer);
static void cut_paste(Widget, XtPointer, XtPointer);
static void save_callback(Widget, XtPointer, XtPointer);
static void save_file(const char *);
static void update_pp_management(void);
static void set_management_buttons(bool);
static void make_pp_editor(void);
static void editor_dismiss_callback(Widget, XtPointer, XtPointer);
/* prototypes for gem states managment */
static void make_state_dialog(void);
static void selection_callback(Widget, XtPointer, XtPointer);
static char *convert_string(const CommunicationState);
static char *convert_string(const CurrentControlState);
static char *convert_string(const DefaultControlState);
static void update_control_box(void);
static void fix_combo_box();
/* prototypes for terminal service */
static void clear_callback(Widget, XtPointer, XtPointer);
static void send_callback(Widget, XtPointer, XtPointer);
static void help_callback(Widget, XtPointer, XtPointer);
static void text_changed_callback(Widget w, XtPointer, XtPointer);
static void display_msg(const char *, bool append = false);
static void toggle_callback(Widget, XtPointer, XtPointer);
/* others */
static void gem_mode_evh(Widget, XtPointer, XEvent*, Boolean*);
static void unmanage_gem_gui(void);
static void update_gem_states(void);
static void clear_gem_states(void);
static void closing_recipe();


// Function Implementations
static void make_pp_management_box(void)
    {
    
    // Create the main working form
    pp_management_dialog = CreateDialogShell(uic_widget, NULL, "Process Program Management");

    // Create the pp directory text box
    Widget selection_dialog =
        XtVaCreateManagedWidget("SelectionDialog", xmSelectionBoxWidgetClass,
                                pp_management_dialog, NULL);

    // Setting dialog resources
    XmString list_label_str =  XmStringCreateLocalized(const_cast<char*>("PP IDs"));
    XmString dialog_title =  XmStringCreateLocalized(const_cast<char*>("Process Program Management"));
    XmString create_label =  XmStringCreateLocalized(const_cast<char*>("Create")); 
    XmString edit_label =  XmStringCreateLocalized(const_cast<char*>("Edit")); 
    XmString delete_label =  XmStringCreateLocalized(const_cast<char*>("Delete")); 
    XmString dismiss_label =  XmStringCreateLocalized(const_cast<char*>("Dismiss")); 

    XtVaSetValues(selection_dialog,
                  XmNbottomAttachment, XmATTACH_FORM,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNlistLabelString, list_label_str,
                  XmNdialogTitle, dialog_title,
                  XmNmustMatch, True,
                  XmNokLabelString, edit_label,  
                  XmNapplyLabelString, create_label,  
                  XmNcancelLabelString, delete_label,  
                  XmNhelpLabelString, dismiss_label,  
                  XmNdefaultButton, edit_button,
                  XmNresizePolicy, XmRESIZE_NONE,
                  XmNchildPlacement, XmPLACE_BELOW_SELECTION,
                  NULL);

    // Get a hanlde to child widgets
    edit_button = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_OK_BUTTON);
    create_button = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_APPLY_BUTTON); 
    delete_button = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_CANCEL_BUTTON); 
    management_list = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_LIST);
    management_text = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_TEXT);
    
    // Add callbacks to buttons
    XtAddCallback(edit_button, XmNactivateCallback, edit_callback, NULL);
    //XtAddCallback(selection_dialog, XmNokCallback, edit_callback, NULL);
    XtAddCallback(selection_dialog, XmNapplyCallback, show_pp_create_dialog, NULL);
    XtAddCallback(selection_dialog, XmNcancelCallback, delete_callback, NULL);
    XtAddCallback(selection_dialog, XmNhelpCallback, dismiss_callback, pp_management_dialog);
    XtAddCallback(management_text, XmNvalueChangedCallback, text_widget_callback, NULL);
    XtVaSetValues(selection_dialog, XmNdefaultButton, edit_button, NULL);
                  
    // Manage the apply button
    XtManageChild(edit_button);
    
    // Free any XmString that were created previously
    XmStringFree(list_label_str); XmStringFree(dialog_title);
    XmStringFree(create_label); XmStringFree(edit_label);
    XmStringFree(delete_label); XmStringFree(dismiss_label);

    // Create additional buttons to this dialog
    // Need to create an unmanaged work area widget to the selection dialog box
    // first so that additional PushButtons will be placed in the action area
    // after the OK button.
    XtVaCreateWidget("b_form", xmFrameWidgetClass, selection_dialog, NULL);

    XmString xm_str;
    xm_str        =  XmStringCreateLocalized(const_cast<char*>("Upload")); 
    upload_button = XtVaCreateManagedWidget("upload", xmPushButtonWidgetClass,
                                            selection_dialog,
                                            XmNlabelString, xm_str,
                                            NULL);
    xm_str =  XmStringCreateLocalized(const_cast<char*>("Download"));
    download_button = XtVaCreateManagedWidget("download", xmPushButtonWidgetClass,
                                              selection_dialog,
                                              XmNlabelString, xm_str,
                                              NULL);
    XtAddCallback(upload_button,XmNactivateCallback, upload_callback, NULL);
    XtAddCallback(download_button,XmNactivateCallback, download_callback, NULL);

    // disable all the buttons
    XtSetSensitive(upload_button, False);
    XtSetSensitive(download_button, False);
    XtSetSensitive(edit_button, False);
    XtSetSensitive(delete_button, False);
    // Setting dialog resources
    XtVaSetValues(pp_management_dialog, XmNwidth, 370, XmNheight, 450, NULL);
    }


static void edit_callback(Widget, XtPointer, XtPointer)
    {
    FILE *fp = NULL;
    static char buf[1000];
    std::string recipe;
    char yes_label[] = "Yes";
    char no_label[] = "No";
    const char *user_ans;

    char *ppid = XmTextGetString(management_text);

    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "Failed to perform Edit PPID request because FusionGem\n"
		      " is not currently running in this tester session.  Please check again!");
	return;
        }

#ifdef DEBUG_MSG
    fprintf(stderr, "Spawning an editor to edit ppid %s\n", ppid);
#endif    
    if (!pp_editor)
        make_pp_editor();
    else if (raise_if_managed(pp_editor))
        {
	if (strcmp(editing_ppid, ppid) != 0)
	    {
	    sprintf(buf, "You are currently editing '%s'.  Would you like to close\n"
		    " '%s' and open '%s'?", editing_ppid, editing_ppid, ppid);
	    user_ans = errMgr->question(ERR_WARNING, yes_label, no_label, NULL, no_label, buf);
	     
	    if (strcmp(user_ans, yes_label) == 0)
		closing_recipe();
	    else
		return;
	    }
	else
	    return;
        }

    std::string s_ppid(ppid);
    if (program->gemOpenRecipe(s_ppid, recipe) != EVX_GEM_GOOD)
        {
	errMgr->issue(ERR_ERROR, "Could not open recipe with ppid = %s", ppid);
	return;
	}

    // Permission to edit the request recipe is granted.
    // Check if the user is currently editing another recipe.
    // Can only edit one recipe at a time.
    // Save the recipe name and ppid
    editing_recipe = recipe;
    strcpy(editing_ppid, ppid);

    // Clear the content of the text widget first
    XmTextSetString( editor_text, NULL );
    
    // In cgem, the recipe is what is returned.
    XmTextInsert(editor_text, XmTextGetLastPosition(editor_text), (char *)recipe.c_str());

    // Set the dialog title to ppid
    char title[MAX_FILENAME_LEN];
    sprintf(title, "%s - %s", pp_editor_title, ppid);
    XmString dialog_title = XmStringCreateLocalized(title);
    XtVaSetValues(pp_editor, XmNdialogTitle, dialog_title, NULL);
    XmStringFree(dialog_title);

    // Manage the editor
    need_save = false;
    XtSetSensitive(editor_save_button, False);
    if(!XtIsManaged(pp_editor))
	XtManageChild(pp_editor);
    }


static void delete_callback(Widget, XtPointer, XtPointer)
    {
    char *ppid = XmTextGetString(management_text);
    
    if (!is_gem_connected())
         {
	errMgr->issue(ERR_ERROR, "Failed to perform Delete PPID request because FusionGem\n"
		      " is not currently running in this tester session.  Please check again!");
	return;
        }

    // Send gem a request to delete a recipe identified by ppid
    std::string s_ppid(ppid);
    if (program->gemDeleteRecipe(s_ppid) != EVX_GEM_GOOD)
	errMgr->issue(ERR_ERROR, "Failed to delete recipe identified by ppid = %s", ppid);
        
    update_recipes_list(management_list);
    XmTextSetString(management_text, NULL);
    }


static void upload_callback(Widget, XtPointer, XtPointer)
    {
    char *ppid = XmTextGetString(management_text);
    
    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "Failed to perform Upload PPID request because FusionGem\n"
		      " is not currently running in this tester session.  Please check again!");
	return;
        }

    // Send gem a request to upload a recipe identified by ppid
    std::string s_ppid(ppid);
    if (program->gemUploadRecipe(s_ppid) != EVX_GEM_GOOD)
	errMgr->issue(ERR_ERROR, "Failed to upload PPID = %s", ppid); 

    }


static void download_callback(Widget, XtPointer, XtPointer)
    {
    char *ppid = XmTextGetString(management_text);
    
    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "Failed to perform Download PPID request because FusionGem\n"
		      " is not currently running in this tester session.  Please check again!");
	return;
        }

    // Send gem a request to download a recipe identified by ppid
    std::string s_ppid(ppid);
    if (program->gemDownloadRecipe(s_ppid) != EVX_GEM_GOOD)
	errMgr->issue(ERR_ERROR, "Failed to download PPID = %s", ppid);

    update_recipes_list(management_list);
    }


static void set_management_buttons(bool yes_no)
    {
    if (XtIsManaged(edit_button))
	XtSetSensitive(edit_button, yes_no);
    if (XtIsManaged(delete_button))
	XtSetSensitive(delete_button, yes_no);

    bool link_state = false;
    link_state = (program->gemGetLinkState() == EVX_communicating);
    if (yes_no && link_state)
	{
	XtSetSensitive(upload_button, yes_no);
	XtSetSensitive(download_button, yes_no);
        }
    else
        {
	XtSetSensitive(upload_button, False);
	XtSetSensitive(download_button, False);
        }
    }


static void make_pp_editor(void)
    {
#ifdef DEBUG_MSG
    fprintf(stderr, "Creating the pp_editor\n");
#endif
    int n;
    Arg args[15];

    pp_editor = CreateDialogShell(uic_widget, (XEvent *)0, (char *)pp_editor_title);
    
    XmAddWMProtocolCallback(XtParent(pp_editor),
                            XmInternAtom(XtDisplay (toplevel), const_cast<char*>("WM_DELETE_WINDOW"), False),
                            (XtCallbackProc)editor_dismiss_callback, (XtPointer) 0);

    // Create the menu bar
    Widget menuBar = XmCreateMenuBar (pp_editor, const_cast<char*>("menuBar"), NULL, 0);
    XtManageChild (menuBar);
    XtVaSetValues(menuBar, XmNtopAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  NULL);

    Widget filePullDown = XmCreatePulldownMenu(menuBar, const_cast<char*>("filePullDown"), NULL, 0);
    
    // Create the File menu that contains just an Exit item
    XmString label =  XmStringCreateLocalized(const_cast<char*>("File"));
    XtVaCreateManagedWidget("File", xmCascadeButtonWidgetClass, menuBar,
                            XmNlabelString, label,
                            XmNmnemonic, 'F',
                            XmNsubMenuId, filePullDown,
                            NULL);
    XmStringFree(label);

    // Add items to the File menu
    XtVaCreateManagedWidget("separator", xmSeparatorGadgetClass, filePullDown, NULL);
    Widget exit = 
        XtVaCreateManagedWidget("Exit", xmPushButtonWidgetClass, filePullDown, NULL, NULL);
    XtAddCallback(exit, XmNactivateCallback, editor_dismiss_callback, pp_editor);
    XtVaSetValues(exit, XmNmnemonic, 'E', NULL);


    // Create the Edit file menu
    Widget editPullDown = XmCreatePulldownMenu(menuBar, const_cast<char*>("filePullDown"), NULL, 0);
    label =  XmStringCreateLocalized(const_cast<char*>("Edit"));
    XtVaCreateManagedWidget("File", xmCascadeButtonWidgetClass, menuBar,
                            XmNlabelString, label,
                            XmNmnemonic, 'E',
                            XmNsubMenuId, editPullDown,
                            NULL);
    
    XmStringFree(label);

    // Add the following items to the Edit menu
    Widget cut = 
        XtVaCreateManagedWidget("Cut", xmPushButtonWidgetClass, editPullDown, NULL, NULL);
    XtAddCallback(cut, XmNactivateCallback, (XtCallbackProc) cut_paste, (XtPointer) 0);
    XtVaSetValues(cut, XmNmnemonic, 'u', NULL);

    Widget copy =  
        XtVaCreateManagedWidget("Copy", xmPushButtonWidgetClass, editPullDown, NULL, NULL);
    XtAddCallback(copy, XmNactivateCallback, (XtCallbackProc) cut_paste, (XtPointer) 1);
    XtVaSetValues(copy, XmNmnemonic, 'C', NULL);

    Widget paste =  
        XtVaCreateManagedWidget("Paste", xmPushButtonWidgetClass, editPullDown, NULL, NULL);
    XtAddCallback(paste, XmNactivateCallback, (XtCallbackProc) cut_paste, (XtPointer) 2);
    XtVaSetValues(paste, XmNmnemonic, 'P', NULL);

    XtVaCreateManagedWidget("separator", xmSeparatorGadgetClass, editPullDown, NULL);
    
    Widget clear =  
        XtVaCreateManagedWidget("Clear", xmPushButtonWidgetClass, editPullDown, NULL, NULL);
    XtAddCallback(clear, XmNactivateCallback, (XtCallbackProc) cut_paste, (XtPointer) 3);
    XtVaSetValues(clear, XmNmnemonic, 'l', NULL);

    //Create the action area that contains some buttons
    Widget action_area = XtVaCreateManagedWidget("action_area",
                                          xmFormWidgetClass, pp_editor,
                                          XmNleftAttachment, XmATTACH_FORM,
                                          XmNrightAttachment, XmATTACH_FORM,
                                          XmNbottomAttachment, XmATTACH_FORM,
                                          NULL);
    ButtonBox* b_box = new ButtonBox(action_area);
    b_box->addButton("Save", NULL, save_callback, NULL);
    b_box->addButton("Dismiss", NULL, editor_dismiss_callback, pp_editor);
    editor_save_button = b_box->children[0];

    Widget sep = XtVaCreateManagedWidget("sep",
                                         xmSeparatorGadgetClass, pp_editor,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, action_area,
                                         NULL); 

    // Create a standard scrolled text
    n = 0;
    XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNtopAttachment, XmATTACH_WIDGET); n++;
    XtSetArg(args[n], XmNtopWidget, menuBar); n++;
    XtSetArg(args[n], XmNbottomAttachment, XmATTACH_WIDGET); n++;
    XtSetArg(args[n], XmNbottomWidget, sep); n++;
    XtSetArg(args[n], XmNbottomOffset, 10); n++;
    XtSetArg(args[n], XmNeditable, True); n++;
    XtSetArg(args[n], XmNcursorPositionVisible, True); n++;
    XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT); n++;
    XtSetArg(args[n], XmNrows, 30); n++;
    XtSetArg(args[n], XmNcolumns, 60); n++;
    editor_text = XmCreateScrolledText(pp_editor, const_cast<char*>("editor_text"), args, n);
    XtManageChild(editor_text);

    // Set a callback to the editor_text
    XtAddCallback(editor_text, XmNvalueChangedCallback, text_widget_callback, NULL);
    }


static void cut_paste(Widget, XtPointer client_data, XtPointer call_data)
    {
#ifdef DEBUG_MSG
    fprintf(stderr, "cut_paste() got called\n");
#endif
    
    intptr_t reason = reinterpret_cast<intptr_t>(client_data); // 32_to_64_porting
    XEvent *event = ((XmPushButtonCallbackStruct *) call_data)->event;
    Time when;
    
    if (event != NULL)
        {
        switch (event->type)
            {
            case ButtonRelease:
                when = event->xbutton.time;
                break;
            case KeyRelease:
                when = event->xkey.time;
                break;
            default:
                when = CurrentTime;
            }
        }
    
    switch (reason)
        {
        case 0:
            XmTextCut(editor_text, when);
            break;
        case 1:
            XmTextCopy(editor_text, when);
            break;
        case 2:
            XmTextPaste(editor_text);
            break;
        case 3:
            XmTextSetString(editor_text, (char*)"");
            break;
        }
    }


static void save_callback(Widget, XtPointer, XtPointer)
    {
    save_file(editing_recipe.c_str());
    need_save = false;
    XtSetSensitive(editor_save_button, False);
    }


static void save_file(const char *filename)
    {
    if (!filename)
	return;

#ifdef DEBUG_MSG
    fprintf(stderr, "Saving file %s\n", filename);
#endif

    // copy contents so they can be used during closing_recipe.
    char *contents = XmTextGetString(editor_text);
    cgem_file_contents = contents;
    }


static void text_widget_callback(Widget w, XtPointer, XtPointer)
    {
    if (w == management_text)
        {
        if (strlen(XmTextGetString(management_text)))
	    set_management_buttons(true);    
        else
	    set_management_buttons(false);    
        }
    else if (w == editor_text)
        {
	XtSetSensitive(editor_save_button, True);
	need_save = true;
        }
    else if (w == ppid_name)
        {
        if (strlen(XmTextGetString(ppid_name)))
            XtSetSensitive(create_create_button, True);
	else
            XtSetSensitive(create_create_button, False);
        }
    else if (w == create_text)
        {
        char * ppid = XmTextGetString(create_text);
        XmTextSetString(ppid_name, ppid);
        }
    }
    

static void show_pp_create_dialog(Widget, XtPointer, XtPointer)
    {
#ifdef DEBUG_MSG
    fprintf(stderr, "Spawning PPID Create Dialog\n");
#endif
    
    if (!pp_create_dialog)
        {
        pp_create_dialog =
            CreateFileSelectionDialog(pp_management_dialog,
                                      "pp create dialog",
                                      (XtCallbackProc)create_callback,
                                      0);

        // Set dialog resources (ie., filter)
	std::string ppFileLoadFilter;
	if (program)
	     program->getDefaultFileFilter("load", ppFileLoadFilter);
	
        static char buf[MAX_FILENAME_LEN];
        bzero(buf, MAX_FILENAME_LEN);
        sprintf(buf, "%s", (ppFileLoadFilter.empty() ? pp_extension : ppFileLoadFilter.c_str()));
        XmString pattern      = XmStringCreateSimple(buf);
        XmString dialog_title =  XmStringCreateLocalized(const_cast<char*>("Create PPID"));
        XmString ok_label     =  XmStringCreateLocalized(const_cast<char*>("Create")); 
        XtVaSetValues(pp_create_dialog, XmNpattern, pattern,
                      XmNwidth, 370, XmNdialogTitle, dialog_title,
                      XmNokLabelString, ok_label,
                      XmNchildPlacement, XmPLACE_BELOW_SELECTION,
                      NULL);
        XmStringFree(pattern);
        XmStringFree(dialog_title);
        XmStringFree(ok_label);

        // Get the handle to the create button and the Selection text box
        create_create_button  = XmSelectionBoxGetChild(pp_create_dialog, XmDIALOG_OK_BUTTON);
        create_text = XmSelectionBoxGetChild(pp_create_dialog, XmDIALOG_TEXT);
            
        // Add a text box below the Selection text box for naming the new ppid
        Widget form = XtVaCreateManagedWidget("pp_create_form",
                                              xmFormWidgetClass, pp_create_dialog,
                                              XmNbottomAttachment, XmATTACH_FORM,
                                              XmNleftAttachment, XmATTACH_FORM,
                                              XmNrightAttachment, XmATTACH_FORM,                                              
                                              NULL);

        Widget label_w = XtVaCreateManagedWidget("PPID",
                                                 xmLabelWidgetClass, form,
                                                 XmNtopAttachment, XmATTACH_FORM,
                                                 XmNleftAttachment, XmATTACH_FORM,
                                                 NULL);
        
        ppid_name = XtVaCreateManagedWidget("ppid_name", xmTextWidgetClass, form,
					    XmNautoShowCursorPosition, True,
					    XmNeditable, True,
					    XmNeditMode, XmSINGLE_LINE_EDIT,
					    XmNtopAttachment, XmATTACH_WIDGET,
					    XmNtopWidget, label_w,
					    XmNbottomAttachment, XmATTACH_FORM,
					    XmNleftAttachment, XmATTACH_FORM,
					    XmNrightAttachment, XmATTACH_FORM,       
					    NULL);
        
        XtAddCallback(ppid_name, XmNvalueChangedCallback, text_widget_callback, NULL);
        XtAddCallback(create_text, XmNvalueChangedCallback, text_widget_callback, NULL);
        }
    else if (raise_if_managed(pp_create_dialog))
        return;

    XtManageChild(pp_create_dialog);
    }


static void create_callback(Widget w, XtPointer, XtPointer call_data)
    {
    char *program_path;
    char *ppid;
    XmFileSelectionBoxCallbackStruct *cbs =
        (XmFileSelectionBoxCallbackStruct *)call_data;
    
    switch(cbs->reason)
        {
        case XmCR_OK:
	    if (!is_gem_connected())
		{
		errMgr->issue(ERR_ERROR, "Failed to perform Create PPID request because FusionGem\n"
			      " is not currently running in this tester session.  Please check again!");
		return;
		}

            if (!XmStringGetLtoR(cbs->value, XmFONTLIST_DEFAULT_TAG, &program_path))
                return;

	    ppid = XmTextGetString(ppid_name);

            if(program_path)
                {
                // Check if we can read file
                if (access(program_path, R_OK) == -1) // Bad
                    {
                    char szError[1024];
                    errMgr->issue(ERR_ERROR, "'%s'cannot be selected: %s", program_path, strerror_r(errno, szError, 1024));
                    XtFree(program_path);
                    return;
                    }

                // Create a new ppid in the PP library
#ifdef DEBUG_MSG
    fprintf(stderr, "create_ppid: PPID = %s, PPBODY = %s\n", XmTextGetString(ppid_name), program_path);
#endif

    		std::string s_ppid(ppid);
		std::string s_path(program_path);
		if (program->gemCreateRecipe(s_ppid, s_path) != EVX_GEM_GOOD)
		    {
		    errMgr->issue(ERR_ERROR, "Failed to create PPID = %s", ppid);
		    //program->gemDeleteRecipe(ppid); // remove the ppid from TOC - gwgem's bug!
		    }
		update_recipes_list(management_list);
		XtFree(program_path);
                }
            break;
        case XmCR_CANCEL:
            break;
        }
    
    XtUnmanageChild(w);
    }


static void update_pp_management()
    {
    update_recipes_list(management_list);

    if (selected_user_mode == ProductionUserMode)
        {
	XtUnmanageChild(create_button);
	XtUnmanageChild(delete_button);
	XtUnmanageChild(edit_button);
        }
    else
        {
	XtManageChild(create_button);
	XtSetSensitive(create_button, True);
	XtManageChild(delete_button);
	XtManageChild(edit_button);
        }
    }


static void make_gem_load_box(void)
    {
    
    // Create the main working form
    gem_load_dialog = CreateDialogShell(uic_widget, NULL, "Select PPID to Load");

    // Create the pp directory text box
    Widget selection_dialog =
        XtVaCreateManagedWidget("SelectionDialog", xmSelectionBoxWidgetClass,
                                gem_load_dialog, NULL);

    // Setting dialog resources
    XmString list_label_str =  XmStringCreateLocalized(const_cast<char*>("PP IDs"));
    XmString dialog_title   =  XmStringCreateLocalized(const_cast<char*>("Select PPID to Load"));
    XmString load_label     =  XmStringCreateLocalized(const_cast<char*>("Load")); 
    XmString update_label   =  XmStringCreateLocalized(const_cast<char*>("Update"));
    XmString cancel_label   =  XmStringCreateLocalized(const_cast<char*>("Cancel"));
    XmString browse_label   =  XmStringCreateLocalized(const_cast<char*>("Browse")); 

    XtVaSetValues(selection_dialog,
                  XmNbottomAttachment, XmATTACH_FORM,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNlistLabelString, list_label_str,
                  XmNdialogTitle, dialog_title,
                  XmNmustMatch, True,
                  XmNokLabelString, load_label,
                  XmNapplyLabelString, update_label,
                  XmNcancelLabelString, browse_label,
                  XmNhelpLabelString, cancel_label,
                  XmNresizePolicy, XmRESIZE_NONE,
                  //XmNchildPlacement, XmPLACE_BELOW_SELECTION,
                  NULL);

    // Get a hanlde to child widgets
    load_dialog_list = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_LIST);
    load_dialog_text = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_TEXT);
    load_button      = XmSelectionBoxGetChild(selection_dialog, XmDIALOG_OK_BUTTON);

    // Add callbacks
    //XtAddCallback(selection_dialog, XmNokCallback, load_callback, NULL);
    XtAddCallback(load_button, XmNactivateCallback, load_callback, NULL);
    XtAddCallback(selection_dialog, XmNapplyCallback, update_callback, NULL);
    XtAddCallback(selection_dialog, XmNcancelCallback, browse_callback, NULL);
    XtAddCallback(selection_dialog, XmNhelpCallback, dismiss_callback, gem_load_dialog);
    XtAddCallback(load_dialog_text, XmNvalueChangedCallback, text_changed_callback, 0);


    // Manage the apply button
    XtManageChild(XmSelectionBoxGetChild(selection_dialog, XmDIALOG_APPLY_BUTTON));
    XtSetSensitive(load_button, False);
    
    // Free any XmString that were created previously
    XmStringFree(list_label_str); XmStringFree(dialog_title);
    XmStringFree(load_label); XmStringFree(update_label);
    
    // Setting dialog resources
    XtVaSetValues(gem_load_dialog, XmNwidth, 370, XmNheight, 450, NULL);
    }






static void load_callback(Widget, XtPointer, XtPointer)
    {
    char *ppid = XmTextGetString(load_dialog_text);

    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "Failed to perform Load PPID request because FusionGem\n"
		      " is not currently running in this tester session.  Please check again!");
	return;
        }

    // Send program load request to gem
    std::string s_ppid(ppid);
    if (program->gemLoadRecipe(s_ppid) != EVX_GEM_GOOD)
        {
	errMgr->issue(ERR_ERROR, "Could not load recipe identified by ppid = %s", ppid);
	return;
	}
    XtUnmanageChild(gem_load_dialog);
    }


static void update_callback(Widget, XtPointer, XtPointer)
    {
#ifdef DEBUG_MSG
    fprintf(stderr, "update_callback got called!\n");
#endif
    update_recipes_list(load_dialog_list);
    }


static void browse_callback(Widget, XtPointer, XtPointer)
    {
#ifdef DEBUG_MSG
    fprintf(stderr, "browse_callback got called!\n");
#endif
    show_normal_load_program_box();
    XtUnmanageChild(gem_load_dialog);
    }


static void dismiss_callback(Widget, XtPointer client_data, XtPointer)
    {
    Widget w = (Widget) client_data;
    XtUnmanageChild(w);
    }


static void editor_dismiss_callback(Widget, XtPointer, XtPointer)
    {
    closing_recipe();
    XtUnmanageChild(pp_editor);
    }

static void closing_recipe()
    {
    // check if the recipe needs to be saved before closed.
    if (need_save)
        {
	char yes[] = "Yes";
	char no[] = "No";
	char msg[MAX_FILENAME_LEN];
	sprintf(msg, "Save %s?", editing_ppid);
	const char *ans = errMgr->question(ERR_INFO, yes, no , NULL, no, msg);
	if (strcmp(ans, yes) == 0)
	    save_file(editing_recipe.c_str());
        }

    // Now close
    std::string contents;
    if (cgem_file_contents.size() == 0) 
        {
	// save was not done.  Put original back.
	contents = editing_recipe;
	}
    else
        {
	    contents = cgem_file_contents;
	}
    std::string s_ppid(editing_ppid);
    std::string s_recipe(contents);
    if (program->gemCloseRecipe(s_ppid, s_recipe) != EVX_GEM_GOOD)
	errMgr->issue(ERR_ERROR, "Failed to close recipe with PPID = '%s'", editing_ppid);

    // Clear the editing_ppid and editing_recipe
    bzero(editing_ppid, MAX_FILENAME_LEN); 
    editing_recipe.clear();
    cgem_file_contents.clear();
    }

static void update_recipes_list(Widget list)
    {
#ifdef DEBUG_MSG
    fprintf(stderr, "update_recipes_list() got called!\n");
#endif

    XmString *xmStr;
    int noRecipes = 0;

    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "Failed to update the recipe list because FusionGem is not\n"
		      " currently running in this tester session.  Please check again!");
	return;
        }

    // Get a list of recipes available
    std::vector<std::string> recipeList;
    if (program->gemGetRecipeList(recipeList) != EVX_GEM_GOOD)
        {
	errMgr->issue(ERR_ERROR, "Failed to obtain a list of recipes from GEM");
	return;
	}
     
    // Clear all the current values in the selection box
    XmListDeleteAllItems(list);

    noRecipes = recipeList.size();
    if (noRecipes)  // has at least one recipe
        {
	xmStr = (XmString *) XtMalloc (noRecipes * sizeof(XmString)); 
	for (int i = 0; i < noRecipes; i++) 
	    xmStr[i] = XmStringCreateLocalized((char *)recipeList[i].c_str());
	    
	// now update the selection box with the new list
	XmListAddItemsUnselected(list, xmStr, noRecipes, 1);

        // free motif strings we just created
	for (int i = 0; i < noRecipes; i++) 
	    XmStringFree(xmStr[i]);

	XtFree((char*)xmStr);
        }
    }


void show_gem_load_box()
    {
    if (!gem_load_dialog)
        make_gem_load_box();
    else if (raise_if_managed(gem_load_dialog))
        {;}

    update_recipes_list(load_dialog_list);
    XtManageChild(gem_load_dialog);
    }


void show_gem_pp_management_box()
    {
    if (!pp_management_dialog)
        make_pp_management_box();
    else if (raise_if_managed(pp_management_dialog))
        {;}

    update_pp_management();

    XtManageChild(pp_management_dialog);
    }



static void make_state_dialog(void)
    {
    XmStringTable str_list;
    int i;
    Widget sep, form, frame, label;

    // Create the main working form
    gem_state_dialog = CreateDialogShell(uic_widget, NULL, "GEM States");
    constrainShellSize(XtParent(gem_state_dialog), ShellMaxHeight);
    XtVaSetValues(gem_state_dialog, XmNmarginWidth, 3,  XmNmarginHeight, 10,  NULL);

    // Create some buttons to use
    ButtonBox* b_box = new ButtonBox(gem_state_dialog);
    b_box->addButton("Dismiss", NULL, dismiss_callback, gem_state_dialog);

    // The following code block creates the spool state area
    // Block 1 begins
    sep = XtVaCreateManagedWidget("separator",
				  xmSeparatorGadgetClass,
				  gem_state_dialog,
				  XmNleftAttachment, XmATTACH_FORM,
				  XmNrightAttachment, XmATTACH_FORM,
				  XmNbottomAttachment, XmATTACH_WIDGET,
				  XmNbottomWidget, b_box->wBox,
				  XmNbottomOffset, 10,
				  NULL);

    frame = XtVaCreateManagedWidget("SpoolStateFrame",
				    xmFrameWidgetClass, gem_state_dialog,
				    XmNbottomAttachment, XmATTACH_WIDGET,
				    XmNbottomWidget, sep,
				    XmNbottomOffset, 10,
				    XmNleftAttachment, XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_FORM,
				    NULL);
    
    XtVaCreateManagedWidget("Spool:", xmLabelWidgetClass, frame,
                            XmNchildType, XmFRAME_TITLE_CHILD, NULL);

    form = XtVaCreateManagedWidget("SpoolForm", xmFormWidgetClass, frame, NULL);

    label = XtVaCreateManagedWidget("Current Spool:",
				    xmLabelWidgetClass, form,
				    XmNalignment, XmALIGNMENT_BEGINNING,
				    XmNtopAttachment, XmATTACH_FORM,
				    XmNbottomAttachment, XmATTACH_FORM,
				    XmNleftAttachment, XmATTACH_FORM,
                                    XmNleftOffset, 40,
				    NULL);


    cur_spool_state =
        XtVaCreateManagedWidget("CurrentSpoolState", xmTextWidgetClass, form,
				XmNautoShowCursorPosition, False,
				XmNeditable, False,
				XmNeditMode, XmSINGLE_LINE_EDIT,
				XmNtopAttachment, XmATTACH_FORM,    
				XmNbottomAttachment, XmATTACH_FORM,
				XmNbottomOffset, 5,
				XmNleftAttachment, XmATTACH_WIDGET,
				XmNleftWidget, label,
				XmNrightAttachment, XmATTACH_FORM,
				XmNrightOffset, 5,
				NULL);

    // The following code block creates the control area for SECS remote control states.
    // Block 2 begins
    sep = XtVaCreateManagedWidget("separator",
				  xmSeparatorGadgetClass,
				  gem_state_dialog,
				  XmNleftAttachment, XmATTACH_FORM,
				  XmNrightAttachment, XmATTACH_FORM,
				  XmNbottomAttachment, XmATTACH_WIDGET,
				  XmNbottomWidget, frame,
				  XmNbottomOffset, 10,
				  NULL);

    frame = XtVaCreateManagedWidget("ControlStateFrame",
				    xmFrameWidgetClass, gem_state_dialog,
				    XmNbottomAttachment, XmATTACH_WIDGET,
				    XmNbottomWidget, sep,
				    XmNbottomOffset, 10,
				    XmNleftAttachment, XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_FORM,
				    NULL);
    
    XtVaCreateManagedWidget("Control:", xmLabelWidgetClass, frame,
                            XmNchildType, XmFRAME_TITLE_CHILD, NULL);

    form = XtVaCreateManagedWidget("ControlForm", xmFormWidgetClass, frame, NULL);

    /* create the List items */
    str_list = (XmStringTable) XtMalloc (MaxCurCtrlState * sizeof (XmString *));    
    for (i = 0; i < MaxCurCtrlState; i++)
        str_list[i] = XmStringCreateLocalized(convert_string((CurrentControlState)i));

    label = XtVaCreateManagedWidget("Current State:",
				    xmLabelWidgetClass, form,
				    XmNalignment, XmALIGNMENT_BEGINNING,
				    XmNtopAttachment, XmATTACH_FORM,
				    XmNleftAttachment, XmATTACH_FORM,
                                    XmNleftOffset, 40,
				    NULL);


    cur_control_combo =
        XtVaCreateManagedWidget("CurrentControlState", xmComboBoxWidgetClass, form,
                                XmNcomboBoxType, XmDROP_DOWN_LIST,
                                XmNleftAttachment, XmATTACH_WIDGET,
                                XmNleftWidget, label,
                                XmNleftOffset, 5,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNitems, str_list,
                                XmNitemCount, MaxCurCtrlState,
				XmNvisibleItemCount, MaxCurCtrlState,
                                NULL);

    XtAddCallback (cur_control_combo, XmNselectionCallback, (XtCallbackProc)selection_callback, NULL);
    
    for (i = 0; i < MaxCurCtrlState; i++)
	XmStringFree (str_list[i]);
    XtFree ((char *)str_list);

    str_list = (XmStringTable) XtMalloc (MaxDftCtrlState * sizeof (XmString *));    
    for (i = 0; i < MaxDftCtrlState; i++)
        str_list[i] = XmStringCreateLocalized (convert_string((DefaultControlState)i));
    
    label = XtVaCreateManagedWidget("Default State:",
				    xmLabelWidgetClass, form,
				    XmNalignment, XmALIGNMENT_BEGINNING,
				    XmNtopAttachment, XmATTACH_WIDGET,
				    XmNtopWidget, label,
                                    XmNtopOffset, 10,
				    //XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_OPPOSITE_WIDGET,
                                    XmNrightWidget, label,
				    XmNbottomAttachment, XmATTACH_FORM,
				    NULL);
    
    dft_control_combo =
        XtVaCreateManagedWidget("DefaultControlState", xmComboBoxWidgetClass, form,
                                XmNcomboBoxType, XmDROP_DOWN_LIST,
                                XmNleftAttachment, XmATTACH_WIDGET,
                                XmNleftWidget, label,
                                XmNleftOffset, 5,
                                XmNtopAttachment, XmATTACH_WIDGET,
                                XmNtopWidget, cur_control_combo,
                                XmNtopOffset, 10,
                                XmNbottomAttachment, XmATTACH_FORM,
                                XmNbottomOffset, 5,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNitems, str_list,
                                XmNitemCount, MaxDftCtrlState,
				XmNvisibleItemCount, MaxDftCtrlState,
                                NULL);
    
    XtAddCallback (dft_control_combo, XmNselectionCallback, (XtCallbackProc)selection_callback, NULL);
    
    
    for (i = 0; i < MaxDftCtrlState; i++)
        XmStringFree (str_list[i]);
    XtFree ((char *)str_list);
    // block 2 ends 
    
    // The following code block creates the control area for SECS comm link states.
    // Block 3 begins
    sep = XtVaCreateManagedWidget("separator",
				  xmSeparatorGadgetClass,
				  gem_state_dialog,
				  XmNleftAttachment, XmATTACH_FORM,
				  XmNrightAttachment, XmATTACH_FORM,
				  XmNbottomAttachment, XmATTACH_WIDGET,
				  XmNbottomWidget, frame,
				  XmNbottomOffset, 5,
				  NULL);

    frame = XtVaCreateManagedWidget("CommStateFrame",
				    xmFrameWidgetClass, gem_state_dialog,
                                    XmNtopAttachment, XmATTACH_FORM,
                                    XmNbottomAttachment, XmATTACH_WIDGET,
                                    XmNbottomWidget, sep,
                                    XmNbottomOffset, 10,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_FORM,
                                    NULL);
    
    XtVaCreateManagedWidget("Communication:", xmLabelWidgetClass, frame,
                            XmNchildType, XmFRAME_TITLE_CHILD, NULL);

    form = XtVaCreateManagedWidget("CommForm", xmFormWidgetClass, frame, NULL);

    // create the List items
    str_list = (XmStringTable) XtMalloc(MaxCommState * sizeof (XmString *));
    for (i = 0; i < MaxCommState; i++)
	str_list[i] = XmStringCreateLocalized(convert_string((CommunicationState)i));

    label = XtVaCreateManagedWidget("Current State:",
				    xmLabelWidgetClass, form,
				    XmNalignment, XmALIGNMENT_BEGINNING,
				    XmNtopAttachment, XmATTACH_FORM,
				    XmNleftAttachment, XmATTACH_FORM,
                                    XmNleftOffset, 40,
				    NULL);

    cur_comm_combo
        =  XtVaCreateManagedWidget("CurrentCommState", xmComboBoxWidgetClass, form,
                                   XmNcomboBoxType, XmDROP_DOWN_LIST,
                                   XmNleftAttachment, XmATTACH_WIDGET,
                                   XmNleftWidget, label,
                                   XmNleftOffset, 5,
                                   XmNrightAttachment, XmATTACH_FORM,
                                   XmNitems, str_list,
                                   XmNitemCount, MaxCommState,
                                   XmNvisibleItemCount, MaxCommState,
                                   NULL);
    
    XtAddCallback (cur_comm_combo, XmNselectionCallback, (XtCallbackProc)selection_callback, NULL);
    
    for (i = 0; i < MaxCommState; i++)
	XmStringFree (str_list[i]);
    XtFree ((char *)str_list);
    
    str_list = (XmStringTable) XtMalloc(MaxCommState * sizeof (XmString *));
    for (i = 0; i < MaxCommState; i++)
	str_list[i] = XmStringCreateLocalized(convert_string((CommunicationState)i));

    label = XtVaCreateManagedWidget("Default State:",
				    xmLabelWidgetClass, form,
				    XmNalignment, XmALIGNMENT_BEGINNING,
				    XmNtopAttachment, XmATTACH_WIDGET,
                                    XmNtopWidget, label,
                                    XmNtopOffset, 10,
                                    XmNrightAttachment, XmATTACH_OPPOSITE_WIDGET,
                                    XmNrightWidget, label,
				    XmNbottomAttachment, XmATTACH_FORM,
				    NULL);

    dft_comm_combo =
        XtVaCreateManagedWidget("DefaultCommState", xmComboBoxWidgetClass, form,
                                XmNcomboBoxType, XmDROP_DOWN_LIST,
                                XmNleftAttachment, XmATTACH_WIDGET,
                                XmNleftWidget, label,
                                XmNleftOffset, 5,
                                XmNtopAttachment, XmATTACH_WIDGET,
                                XmNtopWidget, cur_comm_combo,
                                XmNtopOffset, 10,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNbottomAttachment, XmATTACH_FORM,
                                XmNbottomOffset, 5,
                                XmNitems, str_list,
                                XmNitemCount, MaxCommState,
				XmNvisibleItemCount, MaxCommState,
                                NULL);

    XtAddCallback (dft_comm_combo, XmNselectionCallback, (XtCallbackProc)selection_callback, NULL);

    for (i = 0; i < MaxCommState; i++)
        XmStringFree (str_list[i]);
    XtFree ((char *)str_list); 
    // Block 3 ends
    }


static void selection_callback(Widget w, XtPointer, XtPointer call_data)
    {
    XmComboBoxCallbackStruct *cb = (XmComboBoxCallbackStruct *) call_data;

    if (!is_gem_connected())
        {
	// This statement will cause the mouse to freeze.  This is the Xlib/Xmotif issue.
	// Temporarily disable this statement. The user can tell if the action failed or not
	// by checking the status area in Optool's front panel.
	//errMgr->issue(ERR_ERROR, "Failed to perform the requested action because FusionGem is not\n"
		      //" currently running in this tester session.  Please check again!");
	return;
        }

    if (w == dft_comm_combo)
        {
        CommunicationState new_state = (CommunicationState)cb->item_position;
	program->gemSetDefaultLinkState(new_state == Disabled ? false : true);
        }
    else if (w == cur_comm_combo)
        {
	CommunicationState new_state = (CommunicationState)cb->item_position;
	program->gemSetLinkState(new_state == Disabled ? false : true);

	/* The communication and control state models are two independent models.
	 * While current comm state is not active, the user would still be able
	 * to configure the current control state. */
        //if (new_state == Disabled)
        //    XtSetSensitive(cur_control_combo, False);
        //else
        //    XtSetSensitive(cur_control_combo, True);

        }
    else if (w == dft_control_combo)
        {
	DefaultControlState st = (DefaultControlState) cb->item_position;
	EVX_GemControlState new_state;
	switch (st)
	    { 
	    case d_EquipmentOffline:
		new_state = EVX_equipOffline;
		break;
	    case d_AttemptOnline:
		new_state = EVX_attemptOnline;
		break;
	    case d_HostOffline:
		new_state = EVX_hostOffline;
		break;
	    case d_OnlineLocal:
		new_state = EVX_onlineLocal;
		break;
	    case d_OnlineRemote:
		new_state = EVX_onlineRemote;
		break;
	    default:
		errMgr->issue(ERR_ERROR, "Unrecognised Default Control State: (%d)", st);
		return;
	    }
	program->gemSetDefaultControlState(new_state);
	}
    else if (w == cur_control_combo)
        {
        CurrentControlState new_state = (CurrentControlState)(cb->item_position);
	switch (new_state)
	    {
	    case c_Offline: 
		program->gemSetControlState(EVX_equipOffline);
		break;
	    case c_OnlineLocal:
		program->gemSetControlState(EVX_onlineLocal);
		break;
	    case c_OnlineRemote:
		program->gemSetControlState(EVX_onlineRemote);
		break;
	    case MaxCurCtrlState:
	    default:
		errMgr->issue(ERR_ERROR, "Unrecognised Current Control State: (%d)", new_state);
		break;
	    }
        }
    }


static char *convert_string(const EVX_GemControlState state)
    {
    static char desc[MAX_FILENAME_LEN];
    switch (state)
        {
	case EVX_controlDisabled:
	     strcpy(desc, "Disabled");
	     break;
	case EVX_equipOffline:
	     strcpy(desc, "Equipment Offline");
	     break;
	case EVX_attemptOnline:
	     strcpy(desc, "Attempt Online");
	     break;
	case EVX_hostOffline:
	     strcpy(desc, "Host Offline");
	     break;
	case EVX_onlineLocal:
	     strcpy(desc, "Online Local");
	     break;
	case EVX_onlineRemote:
	     strcpy(desc, "Online Remote");
	     break;
	case EVX_controlNoConnect:
	     strcpy(desc, "No Connect");
	     break;
	default:
	     sprintf(desc, "Unknown Control State: (%d)", (int)state);
        }
     
    return desc;
    }


static char *convert_string(const EVX_GemLinkState state)
     {
     static char desc[MAX_FILENAME_LEN];
     switch (state)
         {
	 case EVX_linkDisabled:
              strcpy(desc, "Disabled");
	      break;
	 case EVX_notCommunicating:
	      strcpy(desc, "Not Communicating");
	      break;
	 case EVX_communicating:
	      strcpy(desc, "Communicating");
	      break;
	 case EVX_linkNoConnect:
              strcpy(desc, "No Connect");
	      break;
         default:
	      sprintf(desc, "Unknown Comm State: (%d)", (int) state);
         }
     
     return desc;
     }


static char *convert_string(const EVX_GemSpoolState state)
     {
     static char desc[MAX_FILENAME_LEN];
     switch (state)
         {
	 case EVX_spoolDisabled:
	      strcpy(desc, "Disabled");
	 case EVX_spoolInactive:
	      strcpy(desc, "Not Active");
	      break;
	 case EVX_spoolActive:
	      strcpy(desc, "Active");
	      break;
	 case EVX_spoolNoConnect:
	      strcpy(desc, "No Connect");
	      break;
	 default:
	      sprintf(desc, "Unknown Spool State: (%d)", (int)state);
         }
     
     return desc;
     }


static char *convert_string(const CommunicationState state)
    {
    static char desc[MAX_FILENAME_LEN];
    switch (state)
        {
	case Disabled:
	    strcpy(desc, "Disabled");
	    break;
	case Enabled:
	    strcpy(desc, "Enabled");
	    break;
	default:
	    strcpy(desc, "Unknown Communication State");
        }

    return desc;
    }


static char *convert_string(const CurrentControlState state)
    {
    static char desc[MAX_FILENAME_LEN];
    switch (state)
        {
	case c_Offline:
	    strcpy(desc, "Offline");
	    break;
	case c_OnlineLocal:
	    strcpy(desc, "Online: Local");
	    break;
	case c_OnlineRemote:
	    strcpy(desc, "Online: Remote");
	    break;
	default:
    	    strcpy(desc, "Unknown Control State");
        }

    return desc;
    }


static char *convert_string(const DefaultControlState state)
    {
    static char desc[MAX_FILENAME_LEN];
    switch (state)
        {
	case d_EquipmentOffline:
	    strcpy(desc, "Offline: Equipment Off-Line");
	    break; 
	case d_AttemptOnline:
    	    strcpy(desc, "Offline: Attempt On-Line");
	    break;
	case d_HostOffline:
	    strcpy(desc, "Offline: Host Off-Line");
	    break;
	case d_OnlineLocal:
	    strcpy(desc, "Online: Local");
	    break;
	case d_OnlineRemote:
    	    strcpy(desc, "Online: Remote");
	    break;
	default:
    	    strcpy(desc, "Unknown Control State");
        }

    return desc;
    }


static void update_control_box(void)
    {
    XmString selected_item;

    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "It appeared that FusionGem is not currently running in this\n"
		      " tester session. Please check again!");
	return;
        }

    // Update the cur_comm_state
    EVX_GemLinkState llstate = program->gemGetLinkState();
    if (llstate == EVX_linkDisabled)
	selected_item = XmStringCreateLocalized(convert_string(Disabled));
    else
	selected_item = XmStringCreateLocalized(convert_string(Enabled));
    XtVaSetValues(cur_comm_combo, XmNselectedItem, selected_item, NULL);
    XmStringFree(selected_item);
    
   
    // Update the dft_comm_state
    llstate = program->gemGetDefaultLinkState();
    if (llstate == EVX_linkDisabled)
	selected_item = XmStringCreateLocalized(convert_string(Disabled));
    else
	selected_item = XmStringCreateLocalized(convert_string(Enabled));
    XtVaSetValues(dft_comm_combo, XmNselectedItem, selected_item,NULL);
    XmStringFree(selected_item);

    // Update the cur_control_state
    EVX_GemControlState ccstate = program->gemGetControlState();
    switch (ccstate)
        {
	case EVX_equipOffline:
	case EVX_attemptOnline:
	case EVX_hostOffline:
	    selected_item = XmStringCreateLocalized(convert_string(c_Offline));
	    break;
	case EVX_onlineLocal:
	    selected_item = XmStringCreateLocalized(convert_string(c_OnlineLocal));
	    break;
	case EVX_onlineRemote:
	    selected_item = XmStringCreateLocalized(convert_string(c_OnlineRemote));
	    break;
	default:
	    break;
	}
    XtVaSetValues(cur_control_combo, XmNselectedItem, selected_item, NULL);
    XmStringFree(selected_item);
    
    // Update the dft_control_state
    ccstate = program->gemGetDefaultControlState();
    switch (ccstate)
        {
	case EVX_equipOffline:
	    selected_item = XmStringCreateLocalized(convert_string(d_EquipmentOffline));
	    break;
	case EVX_attemptOnline:
	    selected_item = XmStringCreateLocalized(convert_string(d_AttemptOnline));
	    break;
	case EVX_hostOffline:
	    selected_item = XmStringCreateLocalized(convert_string(d_HostOffline));
	    break;
	case EVX_onlineLocal:
	    selected_item = XmStringCreateLocalized(convert_string(d_OnlineLocal));
	    break;
	case EVX_onlineRemote:
	    selected_item = XmStringCreateLocalized(convert_string(d_OnlineRemote));
	    break;
	default:
	    break;
	}
    XtVaSetValues(dft_control_combo, XmNselectedItem, selected_item, NULL);
    XmStringFree(selected_item);

    // Update the cur_spool_state
    XmTextSetString(cur_spool_state, convert_string(program->gemGetSpoolState()));	
    }



// This function is a hack to fix the XmNvisibleItemCount bug
// in the combo box widget.  It should be removed from the code when
// the bug is fixed.
static void fix_combo_box(void)
    {
    // Fix the dft_comm_combo
    if (XtIsManaged(dft_comm_combo)) 
	{
	XtUnmanageChild(dft_comm_combo);
	XtVaSetValues(dft_comm_combo, XmNvisibleItemCount, MaxCommState, NULL);
	XtManageChild(dft_comm_combo);
        }
    // Fix the cur_comm_combo
    if (XtIsManaged(cur_comm_combo)) 
	{
	XtUnmanageChild(cur_comm_combo);
	XtVaSetValues(cur_comm_combo, XmNvisibleItemCount, MaxCommState, NULL);
	XtManageChild(cur_comm_combo);
        }
    // Fix the dft_control_combo
    if (XtIsManaged(dft_control_combo)) 
	{
	XtUnmanageChild(dft_control_combo);
	XtVaSetValues(dft_control_combo, XmNvisibleItemCount, MaxDftCtrlState, NULL);
	XtManageChild(dft_control_combo);
        }
    // Fix the cur_control_combo
    if (XtIsManaged(cur_control_combo)) 
	{
	XtUnmanageChild(cur_control_combo);
	XtVaSetValues(cur_control_combo, XmNvisibleItemCount, MaxCurCtrlState, NULL);
	XtManageChild(cur_control_combo);
        }
    }


static void gem_mode_evh(Widget w, XtPointer cd, XEvent* ev, Boolean*)
{
    if (ev->type != MapNotify)
	return;

    if (!is_gem_connected())
	unmanage_gem_gui();

    // no longer needed
    XtRemoveEventHandler(w, StructureNotifyMask, False, gem_mode_evh, cd);
}


static void unmanage_gem_gui(void)
    {
    uic->unmanageButtonGroup("gem_grp");
    set_panel_height();
    }


	

void manage_gem_gui()
    {
    uic->manageButtonGroup("gem_grp");
    set_panel_height();
    }


void show_gem_control_box()
    {
    if (!gem_state_dialog)
        make_state_dialog();
    else if (raise_if_managed(gem_state_dialog))
        return;

    update_control_box();
    XtManageChild(gem_state_dialog);

    fix_combo_box();
    }



// set_up_connection() performs the followings:
// optool uses evxa to talk to cgem.
// just return true.
bool set_up_connection()
{
    return true;
}


// init_gem_connection() attempts to establish a socket connection to GEM
// and register for GEM notifications.  The function calls the auxillary 
// function set_up_connection() to perform the actual work.
bool init_gem_connection()
    {
    if (program->isGemRunning())  // check to see if gem is running in this tester
        { // gem is running
	if (set_up_connection())
	    {
	    gem_connected = true;
	    manage_gem_gui();
	    uic->setSensitivity("gem_btn_grp", (Boolean) True);  // eventually, turn_off_envision_tools gets called
	    }
	else
	    {
	    gem_connected = false;
	    cleanup_gem_connection();
	    uic->setSensitivity("gem_btn_grp", (Boolean) False);
	    }
        }
    else // gem is not running
        {
	gem_connected = false;
 	uic->setSensitivity("gem_btn_grp", (Boolean) False);
        }

    update_gem_states();
    return gem_connected; // return current status of gem connection
    }   


static void update_gem_states(void)
    {
    if (gem_connected)
        {
	uic->setStatusArea("GemState", "Ready");
	// Assume all API calls are completed successfully.
	// Not critical calls so don't need to check for each call's status.
	uic->setStatusArea("CommState", convert_string(program->gemGetLinkState()));
	uic->setStatusArea("CtrlState", convert_string(program->gemGetControlState()));
	uic->setStatusArea("SpoolState", convert_string(program->gemGetSpoolState()));
	if (cur_spool_state)
	    XmTextSetString(cur_spool_state, convert_string(program->gemGetSpoolState()));
	in_remote_control_mode = (program->gemGetControlState() == EVX_onlineRemote);
        }
    else
        {
	clear_gem_states();
	if (cur_spool_state)
	    XmTextSetString(cur_spool_state, const_cast<char*>(""));
	uic->setStatusArea("GemState", "Not Ready");
        }

    update_gem_button_group();
    }


// Optool has been disconnected to GEM.
void gem_disconnected()
    {
    gem_connected = false;
    cleanup_gem_connection();

    uic->setSensitivity("gem_btn_grp", (Boolean) False); // don't need to call turn_off_envision tools here since False
    update_gem_states();
    }


void cleanup_gem_connection()
    {
    }

static void clear_gem_states(void)
    {
    uic->setStatusArea("GemState", "");
    uic->setStatusArea("CommState", "");
    uic->setStatusArea("SpoolState", "");
    uic->setStatusArea("CtrlState", "");
    }


static void clear_callback(Widget, XtPointer, XtPointer)
    {
    XmTextSetString(outgoing_text, NULL);
    }


static void send_callback(Widget, XtPointer, XtPointer)
    {
    static char *msg; 
    msg =  XmTextGetString(outgoing_text);

    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "Failed to send the message to Host because FusionGem is not\n"
		      " currently running in this tester session. Please check again!");
	return;
        }

    std::string s_msg(msg);
    if (program->gemSendMsgToHost(s_msg) != EVX_GEM_GOOD)
	errMgr->issue(ERR_ERROR, "Sending the message to host failed");
        
    XmTextSetString(outgoing_text, NULL);
    if (msg)
        XtFree(msg);
    }


static void ack_callback(Widget, XtPointer, XtPointer)
    {
    if (!is_gem_connected())
        {
	errMgr->issue(ERR_ERROR, "Failed to acknowledge the Host because FusionGem is not\n"
		      " currently running in this tester session. Please check again!");
	return;
        }

    if (program->gemAckMsgReceived() != EVX_GEM_GOOD)
	errMgr->issue(ERR_ERROR, "Message acknowledgement failed");
        
    XtSetSensitive(ack_button, False);
    }

static void help_callback(Widget, XtPointer client_data, XtPointer)
    {
    HelpManager *helpMgr;
    HelpWidgetOutput helpWidget(NULL);
    const char *dir = NULL;
    intptr_t button_id = reinterpret_cast<intptr_t>(client_data);

    switch (button_id)
        {
	case 0: // term_service_dialog
	    dir = ltx_transform_path("/ltx/help/optool");
	    helpMgr = new HelpManager("gem_term_serv", dir, ".hlp");
	    helpWidget.setWidget(toplevel);
	    helpMgr->setOutput (&helpWidget);
	    helpMgr->display("@gem_term_serv");
	    break;
	default:
    	    break;
        }

    if (dir) delete [] dir; 
    }

static void text_changed_callback(Widget w, XtPointer, XtPointer)
    {  
    if (w == incoming_text)
        {	
        if (strlen(XmTextGetString(incoming_text)))
	    {
            XtSetSensitive(ack_button, True);
	    }
	else
	    {
            XtSetSensitive(ack_button, False);
	    }
        }
    else if (w == outgoing_text)
        {
	if (strlen(XmTextGetString(outgoing_text)))
	    {
            XtSetSensitive(send_button, True);
	    XtSetSensitive(clear_button, True);
	    }
        else
	    {
	    XtSetSensitive(send_button, False);
	    XtSetSensitive(clear_button, False);
	    }
        }
    else if (w == load_dialog_text)
        {
        if (strlen(XmTextGetString(load_dialog_text)))
            XtSetSensitive(load_button, True);
        else
	    XtSetSensitive(load_button, False);
        }
    }


static void display_msg(const char *message, bool append)
    {
    static struct timeval time;
    static char buf[12] = "";

    if (append)
        {
        XmTextInsert(incoming_text, XmTextGetLastPosition(incoming_text), (char *)message); 
        }
    else
        {
	//case 1: Empty text message sent from host to clear the screen
	if (!message || strlen(message) == 0)
	    {
	    XmTextSetString(incoming_text, NULL);
	    return;
	    }

	//case 2: A meaningful message
	if (buffer_text)
	    XmTextInsert(incoming_text, XmTextGetLastPosition(incoming_text), const_cast<char*>("\n"));
	else
	    XmTextSetString(incoming_text, const_cast<char*>(""));

	if (show_time)
	    {
	    if (gettimeofday(&time, NULL))
	        {	
		fprintf(stdout, "error while trying to get the current system time\n");
		strcpy(buf, "<hh:mm:ss>: ");
		}
	    else
                {
                tm t;
                strftime(buf, sizeof(buf), "<%T>", localtime_r((const time_t *)&time.tv_sec, &t));
                }

	    XmTextInsert(incoming_text, XmTextGetLastPosition(incoming_text), buf); 
	    }
	XmTextInsert(incoming_text, XmTextGetLastPosition(incoming_text), (char *)message);
        }
    
    // Pop up the tool
    Display *display=XtDisplay(term_service_dialog);
    Window winID=XtWindow(term_service_dialog);
    XMapRaised(display, winID);
    XAllowEvents(display, AsyncBoth, CurrentTime);
    XBell(XtDisplay(toplevel), 100);  // play an attention bell
    }


static void make_term_service_box()
{
    int n;
    Arg args[20];
    const int rows = 6, cols = 50; 

    // Creating a main window
    term_service_dialog = CreateDialogShell(uic_widget, (XEvent *)0, "Terminal Services");
    
    // Create a menu bar and file menus
    Widget menuBar = XmCreateMenuBar (term_service_dialog, const_cast<char*>("menuBar"), NULL, 0);
    XtManageChild (menuBar);
    XtVaSetValues(menuBar,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  NULL);

    // Create the File menu
    Widget fileMenu = XmCreatePulldownMenu(menuBar, const_cast<char*>("fileMenu"), NULL, 0);
    XmString label_str =  XmStringCreateLocalized(const_cast<char*>("File"));
    XtVaCreateManagedWidget("File", xmCascadeButtonWidgetClass, menuBar,
                            XmNlabelString, label_str,
                            XmNmnemonic, 'F',
                            XmNsubMenuId, fileMenu,
                            NULL);
    XmStringFree(label_str);

    // Add items to the File menu
    XtVaCreateManagedWidget("separator", xmSeparatorGadgetClass, fileMenu, NULL);
    Widget file_item = 
        XtVaCreateManagedWidget("Exit", xmPushButtonWidgetClass, fileMenu, NULL, NULL);
    XtAddCallback(file_item, XmNactivateCallback, dismiss_callback, term_service_dialog);
    XtVaSetValues(file_item, XmNmnemonic, 'E', NULL);

     // Create the Help menu
    Widget helpMenu = XmCreatePulldownMenu(menuBar, const_cast<char*>("helpMenu"), NULL, 0);
    XtVaSetValues(helpMenu, XmNrightAttachment, XmATTACH_FORM, NULL);
    label_str =  XmStringCreateLocalized(const_cast<char*>("Help"));
    Widget help_w = XtVaCreateManagedWidget("Help", xmCascadeButtonWidgetClass, menuBar,
                            XmNlabelString, label_str,
                            XmNmnemonic, 'H',
                            XmNsubMenuId, helpMenu,
                            NULL);
    XmStringFree(label_str);
    XtVaSetValues(menuBar, XmNmenuHelpWidget, help_w, NULL); 

    // Add the menu items
    XtVaCreateManagedWidget("separator", xmSeparatorGadgetClass, helpMenu, NULL);
    file_item =  XtVaCreateManagedWidget("On This Tool", xmPushButtonWidgetClass, helpMenu, NULL, NULL);
    XtAddCallback(file_item, XmNactivateCallback, (XtCallbackProc)help_callback, (XtPointer)0);
    XtVaSetValues(file_item, XmNmnemonic, 'O', NULL);
    
    // Create a topForm for this main window widget
    Widget topForm = XtVaCreateManagedWidget("topForm",
                                      xmFormWidgetClass, term_service_dialog,
                                      XmNfractionBase, 7,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNbottomAttachment, XmATTACH_FORM,
                                      XmNtopAttachment, XmATTACH_WIDGET,
                                      XmNtopWidget, menuBar,
                                      NULL);

    // Create clear, send/ack, exit buttons
    send_button = XtVaCreateManagedWidget("Send", xmPushButtonWidgetClass, topForm,
                                           XmNbottomAttachment, XmATTACH_FORM,
                                           XmNleftAttachment, XmATTACH_POSITION,
                                           XmNleftPosition, 1,
                                           XmNrightAttachment, XmATTACH_POSITION,  
                                           XmNrightPosition, 2,
                                           XmNshowAsDefault, True,
                                           XmNdefaultButtonShadowThickness, 1,
                                           NULL);
    
    clear_button = XtVaCreateManagedWidget("Clear", xmPushButtonWidgetClass, topForm,
                                          XmNbottomAttachment, XmATTACH_FORM,
                                          XmNleftAttachment, XmATTACH_POSITION,
                                          XmNleftPosition, 3,
                                          XmNrightAttachment, XmATTACH_POSITION,  
                                          XmNrightPosition, 4,
                                          XmNshowAsDefault, False,
                                          XmNdefaultButtonShadowThickness, 1,
                                          NULL);
    
    Widget exit_button = XtVaCreateManagedWidget("Quit", xmPushButtonWidgetClass, topForm,
                                          XmNbottomAttachment, XmATTACH_FORM,
                                          XmNleftAttachment, XmATTACH_POSITION,
                                          XmNleftPosition, 5,
                                          XmNrightAttachment, XmATTACH_POSITION,  
                                          XmNrightPosition, 6,
                                          XmNshowAsDefault, False,
                                          XmNdefaultButtonShadowThickness, 1,
                                          NULL);

    Widget sep = XtVaCreateManagedWidget("separator",
				  xmSeparatorGadgetClass, topForm,
				  XmNleftAttachment, XmATTACH_FORM,
				  XmNrightAttachment, XmATTACH_FORM,
				  XmNbottomAttachment, XmATTACH_WIDGET,
				  XmNbottomWidget, exit_button,
				  //XmNbottomOffset, 5,
				  NULL);

    XtAddCallback(clear_button, XmNactivateCallback, clear_callback, (XtPointer) 0);
    XtAddCallback(send_button, XmNactivateCallback, send_callback, (XtPointer) 0);
    XtAddCallback(exit_button, XmNactivateCallback, dismiss_callback, term_service_dialog);

    // create a paned window
    Widget paned_w = XtVaCreateManagedWidget("paned_w",
					     xmPanedWindowWidgetClass, topForm,
					     XmNtopAttachment, XmATTACH_FORM,
					     XmNbottomAttachment, XmATTACH_WIDGET,
					     XmNbottomWidget, sep,
					     XmNleftAttachment, XmATTACH_FORM,
					     XmNrightAttachment, XmATTACH_FORM,     
					     NULL);

    // create a text area to display incoming messages sent from the host
    Widget section_1 = XtVaCreateManagedWidget("section_1",
					       xmFormWidgetClass, paned_w,
					       XmNtopAttachment, XmATTACH_FORM,
					       XmNleftAttachment, XmATTACH_FORM,
					       XmNrightAttachment, XmATTACH_FORM,
					       XmNfractionBase, 7,
					       NULL);

    Widget label = XtVaCreateManagedWidget("From Host:",
                                    xmLabelWidgetClass, section_1,
                                    XmNalignment, XmALIGNMENT_BEGINNING,
                                    XmNtopAttachment, XmATTACH_FORM,
				    XmNtopOffset, 10,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    //XmNrightAttachment, XmATTACH_FORM,
                                    NULL);

    buffered_toggle = XtVaCreateManagedWidget("Buffered",
                                    xmToggleButtonWidgetClass, section_1,
                                    XmNtopAttachment, XmATTACH_FORM,
				    XmNtopOffset, 10,
                                    XmNrightAttachment, XmATTACH_FORM,
				    XmNrightOffset, 15,
				    XmNset, buffer_text,
                                    NULL);

    time_toggle = XtVaCreateManagedWidget("Show time",
                                    xmToggleButtonWidgetClass, section_1,
                                    XmNtopAttachment, XmATTACH_FORM,
				    XmNtopOffset, 10,
                                    XmNrightAttachment, XmATTACH_WIDGET,
				    XmNrightWidget, buffered_toggle,
				    XmNrightOffset, 15,
				    XmNset, show_time,
                                    NULL);

    XtAddCallback(buffered_toggle, XmNvalueChangedCallback, toggle_callback, NULL);
    XtAddCallback(time_toggle, XmNvalueChangedCallback, toggle_callback, NULL);

    n       = 0;
    XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNtopAttachment, XmATTACH_WIDGET); n++;
    XtSetArg(args[n], XmNtopWidget, label); n++;
    XtSetArg(args[n], XmNbottomAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNeditable, False); n++;
    XtSetArg(args[n], XmNcursorPositionVisible, False); n++;
    XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT); n++;
    XtSetArg(args[n], XmNrows, rows); n++;
    XtSetArg(args[n], XmNcolumns, cols); n++;

    incoming_text = XmCreateScrolledText(section_1, const_cast<char*>("incomingTextBox"), args, n);
    XtAddCallback(incoming_text, XmNvalueChangedCallback, (XtCallbackProc) text_changed_callback, (XtPointer) 0);
    XtManageChild(incoming_text);

    Widget section_2 = XtVaCreateManagedWidget("section_2",
					       xmFormWidgetClass, paned_w,
					       XmNtopAttachment, XmATTACH_WIDGET,
					       XmNtopWidget, section_1,
					       XmNtopOffset, 5,
					       XmNleftAttachment, XmATTACH_FORM,
					       XmNrightAttachment, XmATTACH_FORM,
					       XmNfractionBase, 7,
					       NULL);

    XtVaSetValues(section_1, XmNbottomAttachment, XmATTACH_WIDGET, XmNbottomWidget, section_2, NULL);

    ack_button = XtVaCreateManagedWidget("Ack", 
					  xmPushButtonWidgetClass, section_2,
                                          XmNtopAttachment, XmATTACH_FORM,
					  XmNbottomAttachment, XmATTACH_FORM,
                                          XmNleftAttachment, XmATTACH_POSITION,
                                          XmNleftPosition, 3,
                                          XmNrightAttachment, XmATTACH_POSITION,  
                                          XmNrightPosition, 4,
                                          XmNshowAsDefault, False,
                                          XmNdefaultButtonShadowThickness, 1,
                                          NULL);
    
    XtAddCallback(ack_button, XmNactivateCallback, (XtCallbackProc) ack_callback, (XtPointer) 0);    

    // create a text area for formating messages to be sent to the host
    Widget section_3 = XtVaCreateManagedWidget("section_3",
					       xmFormWidgetClass, paned_w,
					       XmNtopAttachment, XmATTACH_WIDGET,
					       XmNtopWidget, section_2,
					       XmNbottomAttachment, XmATTACH_FORM,
					       XmNleftAttachment, XmATTACH_FORM,
					       XmNrightAttachment, XmATTACH_FORM,  
					       NULL);

    label = XtVaCreateManagedWidget("To Host:",
                                    xmLabelWidgetClass, section_3,
                                    XmNalignment, XmALIGNMENT_BEGINNING,
                                    XmNtopAttachment, XmATTACH_FORM,
				    XmNtopOffset, 10,
                                    XmNleftAttachment, XmATTACH_FORM,
				    XmNrightAttachment, XmATTACH_FORM,
                                    NULL);

    n       = 0;
    XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNtopAttachment, XmATTACH_WIDGET); n++;
    XtSetArg(args[n], XmNtopWidget, label); n++;
    XtSetArg(args[n], XmNbottomAttachment, XmATTACH_FORM); n++;
    XtSetArg(args[n], XmNeditable, True); n++;
    XtSetArg(args[n], XmNcursorPositionVisible, True); n++;
    XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT); n++;
    XtSetArg(args[n], XmNrows, rows-3); n++;
    XtSetArg(args[n], XmNcolumns, cols); n++;
    XtSetArg(args[n], XmNmaxLength, 160), n++; // Max text length is 160 chars as specified in GEM manual
    outgoing_text = XmCreateScrolledText(section_3, const_cast<char*>("outgoingTextBox"), args, n);
    XtAddCallback(outgoing_text, XmNvalueChangedCallback, (XtCallbackProc) text_changed_callback, (XtPointer) 0);
    XtManageChild(outgoing_text);


    XtSetSensitive(send_button, False);
    XtSetSensitive(ack_button, False);
    XtSetSensitive(clear_button, False);
   
    XtManageChild(term_service_dialog);
}


static void toggle_callback(Widget w, XtPointer, XtPointer)
    {
    if (w == buffered_toggle)
	buffer_text = XmToggleButtonGetState(buffered_toggle);
    else if (w == time_toggle)
	show_time = XmToggleButtonGetState(time_toggle);
    }

void show_gem_term_srv_box()
    {
    if (!term_service_dialog)
        make_term_service_box();
    else if (raise_if_managed(term_service_dialog))
        {;}
    else
        XtManageChild(term_service_dialog);
    }


bool is_gem_connected()
    {
    return gem_connected;
    }



void enable_gem_comm()
{
    program->gemSetLinkState(true);
    if (cur_control_combo)
	XtSetSensitive(cur_control_combo, True);
}


void disable_gem_comm()
{
    program->gemSetLinkState(false);
    if (cur_control_combo)
	XtSetSensitive(cur_control_combo, False);
}


void set_gem_control_offline()
{
    program->gemSetControlState(EVX_equipOffline);
}


void set_gem_control_online_local()
{
    program->gemSetControlState(EVX_onlineLocal);
}


void set_gem_control_online_remote()
{
    program->gemSetControlState(EVX_onlineRemote);
}


void update_gem_button_group()
{
    if (gem_connected)
    {
        if (in_remote_control_mode)
        {
            uic->setSensitivity("prog_notrun", false); // don't need turn_off_envision_tools since false
            uic->setSensitivity("remote_ctrl", false);// don't need turn_off_envision_tools since false
            uic->setSensitivity("no_prog", false);// don't need turn_off_envision_tools since false
        }
        else // here is the tough part
        {
            if (program->isProgramRunning()) // program is running
                {;} // do nothing. The buttons will be updated when the test run finished.
            else if (program->isProgramLoaded()) // program is loaded
            {
                const char *pname = program->getProgramName();
                if (!pname || strlen(pname) == 0) // no program name is available -> program is loading
                    {;} // do nothing
                else // program is completely loaded
                    {
                    uic->setSensitivity("prog_notrun", true);
                    uic->setSensitivity("remote_ctrl", true);
                    uic->setSensitivity("abort_btn", true); // sensitize the abort button if it's managed
                    disableOverlay();
                    disableSaveAs();
                    }
            }
            else
            {
                uic->setSensitivity("no_prog", true);
            }
        }
        
        turn_off_non_session_tools();// internally check unison mode
    }
}
                
void update_cgem_comm_state()
{
    uic->setStatusArea("CommState", convert_string(program->gemGetLinkState()));
}

void update_cgem_ctrl_state()
{
    uic->setStatusArea("CtrlState", convert_string(program->gemGetControlState()));
    in_remote_control_mode = (program->gemGetControlState() == EVX_onlineRemote);
}

void update_cgem_spool_state()
{
    uic->setStatusArea("SpoolState", convert_string(program->gemGetSpoolState()));
    if (cur_spool_state)
	XmTextSetString(cur_spool_state, convert_string(program->gemGetSpoolState()));
}

void update_cgem_terminal_message(const char *pcMessage)
{
    PrintTimeMessage("update_terminal_message(): pid=%s\n"
		     "                      Message = '%s'\n", pid_string, pcMessage ? pcMessage : "");
    show_gem_term_srv_box();
    display_msg(pcMessage);

}
