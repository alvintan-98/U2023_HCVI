#include <ctype.h>
#include <Xm/LabelG.h>
#include <Xm/SeparatoG.h>
#include <Xm/TextF.h>

//#include "classlib/hstring.hxx"
#include "xclasslib/shell.hxx"

#include <eim.hxx>
#include <program.hxx>
#include <iostream>
using namespace std;
static Widget eim_box;
static Widget insert_object_button;
static Widget delete_object_button;
static Widget insert_method_button;
static Widget delete_method_button;
static Widget options_button;

static SList* objects_slist;
static SList* methods_slist;

static Widget insert_box;
static Widget insert_ok_button;
static SList* insert_slist;
static Widget insert_object_box;
static Widget insert_object_text;
static Widget options_box;
static Widget options_text;

static string current_object;
static string selected_object;
static string selected_method;

const int TextFieldColumns = 32;

static ButtonBox* b_box1 = 0;
static ButtonBox* b_box2 = 0;
static ButtonBox* b_box3 = 0;
static ButtonBox* b_box4 = 0;

// Table of Contents
static void insert_object_callback(Widget, XtPointer, XmAnyCallbackStruct* cbs);
static void insert_object_ok_callback(Widget, XtPointer, XtPointer);
static void insert_object_cancel_callback(Widget, XtPointer, XtPointer);
static void insert_object_check_callback(Widget w, XtPointer, XtPointer call);
static void make_insert_object_box(XEvent* event);
static void make_options_box(XEvent* event);

static void delete_callback(Widget, XtPointer, XtPointer);
static void delete_object_callback(Widget, XtPointer, XtPointer);
static void dismiss_callback(Widget, XtPointer, XtPointer);
static void insert_callback(Widget, XtPointer, XmAnyCallbackStruct* cbs);
static void insert_cancel_callback(Widget, XtPointer, XtPointer);
static void insert_ok_callback(Widget, XtPointer, XtPointer);
static void insert_selection_callback(Widget, XtPointer,
                                      XmListCallbackStruct* cbs);
static void make_eim_box();
static void make_insert_box(XEvent* event);
static void method_selected(string selection, void*);
static void method_selected(char * selection, void*);
static void object_selected(char *selection, void*);
static void ok_callback(Widget, XtPointer, XtPointer);
static void update();

//
// callback for the Insert Object button on the External Equipment dialog
static void insert_object_callback(Widget, XtPointer, XmAnyCallbackStruct* cbs)
{
    if (!insert_object_box)
        make_insert_object_box(cbs->event);
    if (!raise_if_managed(insert_object_box))
        XtManageChild(insert_object_box);
}

//
// callback for the OK button on the Insert External Interface dialog
static void insert_object_ok_callback(Widget, XtPointer, XtPointer)
{
    char *new_selection = XmTextFieldGetString(insert_object_text);
    if (new_selection)
    {
        if (!objects_slist->inList(new_selection))
        {
            program->insertEquipObject (new_selection);
            objects_slist->addItemAlphabetically(new_selection);
            objects_slist->selectItem(new_selection, True);
            modified_program = True;
        }
        else
        {
            errMgr->issue(ERR_ERROR, "Object \"%s\" already exists",
                          new_selection);
        }
        XtFree (new_selection);
    }
    XtUnmanageChild(insert_object_box);
}

//
// callback for the cancel button on the Insert External Interface dialog
static void insert_object_cancel_callback(Widget, XtPointer, XtPointer)
{
    XtUnmanageChild(insert_object_box);
}

//
// callback for the value check on the Insert External Interface dialog
static void insert_object_check_callback(Widget w, XtPointer, XtPointer call)
{
    XmTextVerifyPtr cbs = (XmTextVerifyPtr) call;
    if (!cbs->text->ptr)
        return;

    for (int i = 0; i < cbs->text->length; ++i)
    {
        char c = cbs->text->ptr[i];
        if (!isalnum(c) && (c == '.') && (c == ','))
        {
            cbs->doit = False;
            XBell(XtDisplay(w), 50);
            return;
        }
    }
}

//
// callback for the Options button on the External Equipment dialog
static void options_callback(Widget, XtPointer, XmAnyCallbackStruct* cbs)
{
    if (!options_box)
        make_options_box(cbs->event);
    if (!raise_if_managed(options_box))
        XtManageChild(options_box);
}

//
// create the insert external interface object dialog box
static void make_insert_object_box(XEvent* event)
{
    insert_object_box = CreateDialogShell(eim_box, event,
                                         "Insert External Interface Object");
    Widget form = insert_object_box;
    ButtonBox* b_box = new ButtonBox(form);
    b_box1 = b_box;
    b_box->addButton("Ok", NULL, insert_object_ok_callback, (XtPointer) 0, true);
    b_box->addButton("Cancel", NULL, insert_object_cancel_callback, (XtPointer) 0);
    XtVaSetValues(form, XmNdefaultButton, b_box->defaultButton, NULL);
    insert_ok_button = b_box->children[0];

    Widget label
    = XtVaCreateManagedWidget("New External Interface Object Name",
                              xmLabelGadgetClass, form,
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNtopOffset, 5,
                              XmNleftAttachment, XmATTACH_FORM,
                              XmNleftOffset, 5,
                              XmNrightAttachment, XmATTACH_FORM,
                              XmNrightOffset, 5,
                              XmNalignment, XmALIGNMENT_BEGINNING,
                              NULL);

    insert_object_text
    = XtVaCreateManagedWidget("objectText",
                              xmTextFieldWidgetClass, form,
                              XmNcolumns, TextFieldColumns,
                              XmNtopAttachment, XmATTACH_WIDGET,
                              XmNtopWidget, label,
                              XmNtopOffset, 5,
                              XmNleftAttachment, XmATTACH_FORM,
                              XmNleftOffset, 5,
                              XmNrightAttachment, XmATTACH_FORM,
                              XmNrightOffset, 5,
                              NULL);

    XtVaCreateManagedWidget("separator",
                            xmSeparatorGadgetClass, form,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_FORM,
                            XmNtopAttachment, XmATTACH_WIDGET,
                            XmNtopWidget, insert_object_text,
                            XmNtopOffset, 10,
                            XmNbottomAttachment, XmATTACH_WIDGET,
                            XmNbottomWidget, b_box->wBox,
                            NULL);

    XtAddCallback(insert_object_text, XmNmodifyVerifyCallback,
                  (XtCallbackProc) insert_object_check_callback, (XtPointer) 0);
}

//
// callback for delete equipment button on the setup external interface dialog
static void delete_callback(Widget, XtPointer, XtPointer)
{
    if (!selected_method.empty() && !selected_object.empty())
    {
        program->clearStatus();
        if (program->deleteRobotEquip (selected_object, selected_method) == EVXA::OK)
        {
            modified_program = True;
            methods_slist->deleteItem((char*) selected_method.c_str());
            method_selected(string(), NULL);
        }
        else
            display_program_error_status("deleteRobotEquip");
    }
}

//
// callback for delete object button on the setup external interface dialog
static void delete_object_callback(Widget, XtPointer, XtPointer)
{
    if (!selected_object.empty())
    {
        program->clearStatus();
        if (program->deleteEquipObject(selected_object) == EVXA::OK)
        {
            modified_program = True;
            objects_slist->deleteItem((char*) selected_object.c_str());
            if (current_object == selected_object)
            {
                object_selected(NULL, NULL);
            }
            else
            {
                objects_slist->selectItem((char *)current_object.c_str(), True);
            }
        }
        else
            display_program_error_status("deleteEquipObject");
    }
}

//
// Callback for the cancel button on the Setup External Interface dialog
static void dismiss_callback(Widget, XtPointer, XtPointer)
{
    XtUnmanageChild(eim_box);
}

//
// Callback for the insert equipment button on the Setup External Equipment dialog
static void insert_callback(Widget, XtPointer, XmAnyCallbackStruct* cbs)
{
    if (!insert_box)
        make_insert_box(cbs->event);

    insert_slist->setItems(0, (char**)0);
    program->clearStatus();
    vector<string> robotNames;
    if (program->getRobotNames(robotNames) == EVXA::OK)
    {
        for (vector<string>::iterator robotNamesIter = robotNames.begin(); robotNamesIter != robotNames.end(); robotNamesIter++)
        {
            char *non_const_robot_name = strdup (robotNamesIter->c_str());
            if (!methods_slist->inList(non_const_robot_name))
                insert_slist->addItemAlphabetically(non_const_robot_name);
            free (non_const_robot_name);
        }
    }
    else
        display_program_error_status("getRobotNames()");

    XtSetSensitive(insert_ok_button, False);

    if (!raise_if_managed(insert_box))
        XtManageChild(insert_box);
}

//
// callback for the cancel button on the insert equipment dialog
static void insert_cancel_callback(Widget, XtPointer, XtPointer)
{
    XtUnmanageChild(insert_box);
}

//
// callback for the ok button on the insert equipment dialog
static void insert_ok_callback(Widget, XtPointer, XtPointer)
{
    int item_count;
    XmStringTable selected_items;

    XtVaGetValues(insert_slist->wList,
                  XmNselectedItemCount, &item_count,
                  XmNselectedItems, &selected_items,
                  NULL);

    char* p = NULL;
    if (item_count > 0 && XmStringGetLtoR(selected_items[0], XmSTRING_DEFAULT_CHARSET, &p))
    {
        //
        // first delete any existing robot equipment since there can be only 1
        program->clearStatus();
        methods_slist->setItems(0, (char**)0);
        string old_equip = program->getRobotEquipFromObject (selected_object);
        if (!old_equip.empty())
            if (program->deleteRobotEquip (selected_object, old_equip) != EVXA::OK)
                display_program_error_status("deleteRobotEquip()");
        //
        // now insert the new robot equip
        program->clearStatus();
        if (program->insertRobotEquip(selected_object, string (p)) == EVXA::OK)
        {
            modified_program = True;
            methods_slist->addItemAlphabetically(p);
            methods_slist->selectItem(p, True);
        }
        else
            display_program_error_status("insertRobotEquip");
        if (p)
            XtFree(p);
    }
    XtUnmanageChild(insert_box);
}

//
// called when a selection is made on the insert equipment dialog
static void insert_selection_callback(Widget, XtPointer,
                                      XmListCallbackStruct* cbs)
{
    XtSetSensitive(insert_ok_button, (Boolean)(cbs->selected_item_count != 0));
}

//
// create the Setup External Equipment dialog
static void make_eim_box()
{
    eim_box = CreateDialogShell(uic_widget, uic_callback_struct->event,
                               "Setup External Equipment");

    XtVaSetValues(eim_box,
                  XmNmarginWidth, 3,
                  XmNmarginHeight, 10,
                  NULL);
    ButtonBox* b_box = new ButtonBox(eim_box);
    b_box2 = b_box;
    b_box->addButton("Ok", NULL, ok_callback, (XtPointer) 0);
    b_box->addButton("Cancel", NULL, dismiss_callback, (XtPointer)0);

    Widget sep
    = XtVaCreateManagedWidget("separator",
                              xmSeparatorGadgetClass, eim_box,
                              XmNleftAttachment, XmATTACH_FORM,
                              XmNrightAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_WIDGET,
                              XmNbottomWidget, b_box->wBox,
                              XmNbottomOffset, 10,
                              NULL);

    b_box = new ButtonBox(eim_box);
    b_box3 = b_box;
    XtVaSetValues(b_box->wBox,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget, sep,
                  XmNbottomOffset, 10,
                  NULL);
    b_box->addButton("Insert Object...", NULL,
                     (XtCallbackProc)insert_object_callback, (XtPointer) 0);
    b_box->addButton("Delete Object", NULL,
                     (XtCallbackProc)delete_object_callback, (XtPointer) 0);
    b_box->addButton( "Insert Equipment...", NULL,
                     (XtCallbackProc)insert_callback, (XtPointer) 0);
    b_box->addButton("Delete Equipment", NULL,
                     (XtCallbackProc)delete_callback, (XtPointer) 0);
    b_box->addButton("Options...", NULL,
                     (XtCallbackProc)options_callback, (XtPointer) 0);
    insert_object_button = b_box->children[0];
    delete_object_button = b_box->children[1];
    insert_method_button = b_box->children[2];
    delete_method_button = b_box->children[3];
    options_button = b_box->children[4];

    objects_slist = new SList(eim_box, "External Interface Objects:",
                              object_selected, 0);
    XtVaSetValues(objects_slist->wMain,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget, b_box->wBox,
                  XmNbottomOffset, 0,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_POSITION,
                  XmNrightPosition, 50,
                  XmNrightOffset, 5,
                  NULL);

    methods_slist = new SList(eim_box, "", method_selected, 0);
    XtVaSetValues(methods_slist->wMain,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget, b_box->wBox,
                  XmNbottomOffset, 0,
                  XmNleftAttachment, XmATTACH_POSITION,
                  XmNleftPosition, 50,
                  XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNrightOffset, 5,
                  NULL);

}

//
// Create the insert equipment dialog box
static void make_insert_box(XEvent* event)
{
    insert_box = CreateDialogShell(eim_box, event,
                                   "Equipment in object");
    Widget form = insert_box;
    ButtonBox* b_box = new ButtonBox(form);
    b_box4 = b_box;
    b_box->addButton("Ok", NULL, insert_ok_callback, (XtPointer) 0, true);
    b_box->addButton("Cancel", NULL, insert_cancel_callback, (XtPointer) 0);
    XtVaSetValues(form, XmNdefaultButton, b_box->defaultButton, NULL);
    insert_ok_button = b_box->children[0];

    insert_slist = new SList(form, "Equipment");
    XtVaSetValues(insert_slist->wList,
                  XmNselectionPolicy, XmBROWSE_SELECT,
                  NULL);
    XtAddCallback(insert_slist->wList, XmNbrowseSelectionCallback,
                  (XtCallbackProc) insert_selection_callback, (XtPointer) 0);
    XtVaSetValues(insert_slist->wMain,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNrightOffset, 5,
                  NULL);
    XtAddCallback(insert_slist->wList, XmNdefaultActionCallback,
                  (XtCallbackProc) insert_ok_callback, (XtPointer) 0);

    XtVaCreateManagedWidget("separator",
                            xmSeparatorGadgetClass, form,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_FORM,
                            XmNtopAttachment, XmATTACH_WIDGET,
                            XmNtopWidget, insert_slist->wMain,
                            XmNtopOffset, 10,
                            XmNbottomAttachment, XmATTACH_WIDGET,
                            XmNbottomWidget, b_box->wBox,
                            NULL);
}

//
// callback for selection of robot equipment (std::string wrapper)
static void method_selected (string selection, void *)
{
    char *non_const_selection = strdup (selection.c_str());
    if (non_const_selection)
    {
        method_selected (non_const_selection, NULL);
        free (non_const_selection);
    }
}

//
// callback for selection of robot equipment
static void method_selected(char *selection, void*)
{
    selected_method = selection;
    Boolean ok = (strlen (selection) > 0);
    XtSetSensitive(delete_method_button, ok);
    XtSetSensitive(options_button, ok);
}


//
// callback for selection of object container
static void object_selected(char *selection, void *)
{
    selected_object = (selection) ? selection : "";
    char buffer[64];
    sprintf (buffer, "Equipment in Object: %s", selected_object.c_str());
    methods_slist->label(buffer);
    methods_slist->setItems(0, (char**)0);

    program->clearStatus();
    if (!selected_object.empty())
    {
        string robotEquip = program->getRobotEquipFromObject (selected_object);
        if (display_program_error_status("getRobotEquipFromObject()") && !robotEquip.empty())
            methods_slist->addItemAlphabetically((char *)robotEquip.c_str());
        methods_slist->selectItem ((char *)robotEquip.c_str(), True);
        XtSetSensitive(delete_object_button, True);
        XtSetSensitive(insert_method_button, True);
    }
    else
    {
        XtSetSensitive(delete_object_button, False);
        XtSetSensitive(insert_method_button, False);
    }
}

static void ok_callback(Widget, XtPointer, XtPointer)
{
    program->clearStatus();
    if (program->setActiveExtInterfaceObject(selected_object) == EVXA::OK)
        modified_program = True;
    else
        display_program_error_status("setActiveExtInterfaceObject");
    XtUnmanageChild(eim_box);
}

void show_eim_box()
{
    if (!eim_box)
        make_eim_box();

    update();

    if (!raise_if_managed(eim_box))
        XtManageChild(eim_box);
}

static void update()
{
    XtSetSensitive(insert_method_button, False);
    XtSetSensitive(delete_method_button, False);
    XtSetSensitive(options_button, False);
    XtSetSensitive(delete_object_button, False);
    current_object.clear();
    selected_object.clear();
    selected_method.clear();

    //
    // populate the object container list with the external interface names
    vector<string> objects;
    program->clearStatus();
    if (program->getExtInterfaceNames ( objects ) == EVXA::OK)
    {
        objects_slist->setItems(0, (char**)0); // clear the existing list
        for (vector<string>::iterator objectIter = objects.begin(); objectIter != objects.end(); objectIter++)
            objects_slist->addItemAlphabetically((char *)objectIter->c_str());
    }
    else
    {
        display_program_error_status("getExtInterfaceObjects()");
        return;
    }
    //
    // get the currently active container and mark it as selected in the list
    program->clearStatus();
    current_object = program->getActiveExtInterfaceObject();
    if (!display_program_error_status("getActiveExtInterfaceObject()"))
        return;
    if (!current_object.empty())
    {
        objects_slist->selectItem((char *)current_object.c_str(), True);
    }
    else
    {
        object_selected(NULL, NULL);
    }
}

void release_memory_for_eim_box()
{
    if (b_box1) delete b_box1;
    if (b_box2) delete b_box2;
    if (b_box3) delete b_box3;
    if (b_box4) delete b_box4;
}


// #define DEBUGDUMP  
#define EMPTY_ROW "EMPTY_OPTIONS_EXPR_ROW"

options_frame *optionsFrame = NULL;
static ButtonBox* b_box = NULL;
//extern dlog_frame *dlogFrame;

static void focusto(void *data, XtIntervalId *)
{
    XmProcessTraversal((Widget) data, XmTRAVERSE_CURRENT);
}

// for spreadsheet command line focus
static void evm_ProcessTraversal( Widget widget, XmTraversalDirection )
{
    XtAppAddTimeOut(
                   XtWidgetToApplicationContext( XtParent(widget)), 
                   0, focusto, widget);
}


static void close_box(Widget, XtPointer widget, XtPointer)
{
    XtUnmanageChild((Widget)widget);
}

void dup_options_error(string str, int existing_row, int attempted_row)
{
    errMgr->issue(ERR_ERROR, "Warning: Attempted to duplicate variable '%s' in row %i.\n\nField '%s' already exists in row %i!\n\nPlease choose a unique variable name and try again.\n", \
                  str.c_str(), attempted_row, str.c_str(), existing_row);

    if (!raise_if_managed(options_box))
         XtManageChild(options_box);
}

static void make_options_box(XEvent* event) // keys to the options city.
{
    if ( options_box == NULL )
    {
        Arg wargs[11];
        XmString xmstr[2];
        Widget fw = NULL, sw = NULL, da = NULL, vs = NULL, hs = NULL, cl = NULL;

        options_box = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                       "Options");

        b_box = new ButtonBox( options_box );

        XtVaSetValues( b_box->wBox, XmNbottomAttachment,
                       XmATTACH_FORM, NULL );

        if ( XmIsForm ( options_box ))
            fw = 
            XtVaCreateManagedWidget("optionsForm",
                                    xmFormWidgetClass, options_box,
                                    XmNtopAttachment, XmATTACH_FORM,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_FORM,
                                    XmNwidth, 400, XmNheight, 300, NULL);
        else
            fw = 
            XtVaCreateManagedWidget("optionsForm",
                                    xmFormWidgetClass, options_box,
                                    XmNwidth, 400, XmNheight, 300, NULL);
        cl =
        XtVaCreateManagedWidget("commandLine",
                                xmTextFieldWidgetClass, fw,
                                XmNtopAttachment, XmATTACH_FORM,
                                XmNleftAttachment, XmATTACH_FORM,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNtopOffset, 5,
                                XmNleftOffset, 5,
                                NULL);

        sw =
        XtVaCreateManagedWidget("optionsWindow",
                                xmScrolledWindowWidgetClass,
                                fw,
                                XmNscrollingPolicy, XmAPPLICATION_DEFINED,
                                XmNscrollBarDisplayPolicy, XmSTATIC,
                                XmNvisualPolicy,  XmVARIABLE,
                                XmNtopAttachment, XmATTACH_WIDGET,
                                XmNtopWidget, cl,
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
        da =
        XtVaCreateManagedWidget("sDrawingArea",
                                xmDrawnButtonWidgetClass, sw,
                                XmNmarginHeight, 0,
                                XmNmarginWidth, 0,
                                XmNshadowThickness, 0,
                                XmNleftAttachment, XmATTACH_FORM,
                                XmNwidth, 375,
                                XmNheight, 275,
                                NULL);

        XtVaSetValues( fw,
                       XmNbottomAttachment, XmATTACH_WIDGET,
                       XmNbottomWidget, b_box->wBox, NULL );

        XtVaSetValues( options_box, XmNdefaultButton, cl, NULL);

        if ( gcm == NULL ) create_support_objects( options_box );

        optionsFrame = new options_frame ( gcm, da, vs, cl, sw, fw ); 

        b_box->addButton("Ok", NULL,
                         (XtCallbackProc)options_frame::do_spreadsheet_ok,
                         (XtPointer)optionsFrame, true);
        b_box->addButton("Apply", NULL,
                         (XtCallbackProc)options_frame::do_spreadsheet_apply,
                         (XtPointer)optionsFrame);
        b_box->addButton("Cancel", NULL,
                         (XtCallbackProc)close_box, (XtPointer)options_box);
        XtAddCallback( options_box, XmNmapCallback,
                       (XtCallbackProc)options_frame::do_spreadsheet_map,
                       (XtPointer)optionsFrame);
        XtManageChild(options_box);              // required to guarentee mapping !
        XSync( XtDisplay (options_box), False ); // required to guarentee mapping !!
    }
    if (!raise_if_managed(options_box))
        XtManageChild(options_box);
}

void options_row::DebugDump()
{
    fprintf ( stderr, "options_row::DebugDump() this = 0x%tX\n", reinterpret_cast<uintptr_t>(this) );  // 32_to_64_porting
    fprintf ( stderr, "  field name = %s\n", field.c_str());
    fprintf ( stderr, "  field value = %s\n", value.c_str());
}

void options_cache::user_edit ( int row, int col, string str ) // user edits some cell.
{
    if (str == get_string (row, col))
        return;

    if (row >= (int)cache.size())
        cache.resize (row+1);

    if ( col == OPTIONS_FIELD )
    {
        for (int ii = 0; ii < (int)cache.size(); ii++)
        { // check for duplicate options names
            if (str.size() > 0 && row != ii && cache[ii].get_field() == str)
            {
                dup_options_error(str, ii+1, row+1); // add 1 since 0 is valid
                return;
            }
        }
        cache[row].set_field (str);
    }
    else if (col == OPTIONS_VALUE)
    {
        cache[row].set_value (str);
    }
}

void options_cache::user_apply_ok() // user wants to transfer to OS
{
    vector<string> fields, values;
    vector<string> badFields, badValues;
    for (vector<options_row>::iterator cache_iter = cache.begin(); cache_iter != cache.end(); cache_iter++)
    {
        string field = cache_iter->get_field(), value = cache_iter->get_value();
        if (!field.empty() && !value.empty()) // both name and value are present
        {
            fields.push_back (field);
            values.push_back (value);
        }
        else if (field.empty() && !value.empty()) // there's a value, but no field name
            badValues.push_back(value);
        else if (!field.empty() && value.empty()) // there's a field name, but no value
            badFields.push_back(field);
    }
    // 
    // errors for bad options
    string buffer;
    if (!badFields.empty())
    {
        buffer += "These fields have no assigned values and will not be set: ";
        for (vector<string>::iterator badFieldsIter = badFields.begin(); badFieldsIter != badFields.end(); badFieldsIter++)
            buffer += *badFieldsIter + ((badFieldsIter != (badFields.end()-1)) ? ", " : "\n");
    }
    if (!badValues.empty())
    {
        buffer += "These values have no field name and will not be set: ";
        for (vector<string>::iterator badValuesIter = badValues.begin(); badValuesIter != badValues.end(); badValuesIter++)
            buffer += *badValuesIter + ((badValuesIter != (badValues.end()-1)) ? ", " : "\n");
    }
    if (!buffer.empty())
        errMgr->issue (ERR_ERROR, "%s", buffer.c_str());

    program->clearStatus();
    if (!fields.empty() && fields.size() == values.size())
    {
        if (program->setRobotOptions (selected_object, fields, values) != EVXA::OK)
            display_program_error_status("setRobotOptions()");
    }
}


void options_cache::user_map() // initialize cache with os data.
{
    vector<string> fields, values;
    program->clearStatus();
    if (program->getRobotOptionsFromObject(selected_object, fields, values) == EVXA::OK)
    {
        init();
        vector<string>::iterator fieldsIter = fields.begin(), valuesIter = values.begin();
        for (; fieldsIter != fields.end() && valuesIter != values.end(); fieldsIter++, valuesIter++)
        {
            string field, value;
            if (fieldsIter != fields.end())
                field = *fieldsIter;
            if (valuesIter != values.end())
                value = *valuesIter;
            cache.push_back (options_row(field, value));
        }
    }
    else
        display_program_error_status("getRobotOptionsFromObject()");
}

string options_cache::get_string ( int row, int col )
{
    if (row < (int)cache.size())
    {
        if ( col == OPTIONS_FIELD )
            return( cache[row].get_field());
        else if ( col == OPTIONS_VALUE )
            return( cache[row].get_value ());
    }
    return string();
}

options_frame:: options_frame(Gcm *lgcm, Widget da, Widget vsb, Widget cl,
                              Widget win, Widget frame )
{
    optionsWindow = win; // scrolled window
    vScroll = vsb;  // vertical scrollbar
    dArea = da;     // drawing area
    cmdline = cl;
    framework = frame; // form widget to contain them all
    program_state = OPTIONS_ENG_MODE; //eng mode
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

    setAppRows( ROW_EXTRA + optionscache.get_num_rows() );
    setLocalRows( ROW_EXTRA + optionscache.get_num_rows() );
    setAppCols(  OPTIONS_COLS );
    setLocalCols(  OPTIONS_COLS );
    setHeight(-1,34);
    setWidth (-1, 0);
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
    menus->add_menu ( 1, "field", (XtCallbackProc)do_param_menu );
    menus->add_menu_entry( 1, XmTITLE  );      // field
    menus->add_menu_entry( 1, XmSEPARATOR );
    menus->add_menu_entry( 1, XmPUSHBUTTON );  // clear
    menus->add_menu_entry( 1, XmPUSHBUTTON );  // cut
    menus->add_menu_entry( 1, XmPUSHBUTTON );  // copy
    menus->add_menu_entry( 1, XmPUSHBUTTON );  // paste
    menus->add_menu_entry( 1, XmPUSHBUTTON );  // insert row
    menus->add_menu_entry( 1, XmPUSHBUTTON );  // delete row

    menus->add_menu ( 2, "value" , (XtCallbackProc)do_value_menu );
    menus->add_menu_entry( 2, XmTITLE  );     // value
    menus->add_menu_entry( 2, XmSEPARATOR );
    menus->add_menu_entry( 2, XmPUSHBUTTON );  // clear
    menus->add_menu_entry( 2, XmPUSHBUTTON );  // cut
    menus->add_menu_entry( 2, XmPUSHBUTTON );  // copy
    menus->add_menu_entry( 2, XmPUSHBUTTON );  // paste
    menus->add_menu_entry( 2, XmPUSHBUTTON );  // insert row
    menus->add_menu_entry( 2, XmPUSHBUTTON );  // delete row

    update();  // Layout BGOS, see how many will be on screen,
    // then adjust the scroll bars too.
    int slider_size = getCreatedRows()-2;
    if (getCreatedRows() < 2)
        slider_size = 1;
    x_configure_scrollbar(getVsb(), getLocalRows(),
                          slider_size, 1, slider_size);
    int winWidth;
    XtVaGetValues ( dArea, XmNwidth, &winWidth, NULL );
    int colWidth = (375 -10) / OPTIONS_COLS;
//    int colWidth = (winWidth -10) / OPTIONS_COLS;
    for (int ii = 0; ii < OPTIONS_COLS; ii++)
        setWidth (ii, colWidth);
    XtAddCallback ( getVsb(), XmNvalueChangedCallback,
                    (XtCallbackProc) scroll_vert, (XtPointer)this );
    XtAddCallback ( getVsb(), XmNdragCallback, 
                    (XtCallbackProc) scroll_vert, (XtPointer)this );
    setMoveDirection ( MOVE_DIR_RIGHT );
}

options_frame::~options_frame()
{
    if ( local_coord ) delete local_coord;
    if (menus ) delete menus;
}

bgo_frame* options_frame::userCreateBgo()
{
    optionBgo *return_bgo = new optionBgo ( local_coord, local_gcm, wfontlist );
    return( (bgo_frame *)return_bgo );   // send it back to matrix_frame::getBgo()
}

bgo_frame* options_frame::get_frame_bgo(int row, int col)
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
                    return(bgo_cache[count]);
            }
    }
    return(NULL);
}

void options_frame::scroll_vert(Widget, XtPointer client, XmScrollBarCallbackStruct*acs )
{
    options_frame *frame = (options_frame *)client; 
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

void options_frame::change_text(Widget text_widget, XtPointer client, XtPointer) // command line
{
    options_frame *frame = (options_frame *)client; 
    char *new_data = XmTextFieldGetString(text_widget);
    if (new_data)
    {
        int row = frame->getSelectRow();
        int col = frame->getSelectCol();
        frame->set_string ( row, col, new_data ); 
        XtFree (new_data);

        if ( frame->selectNextCell() ) // turn on traverse to next cell down
        {
            char *non_const_char = strdup (frame->get_string(frame->getSelectRow(), frame->getSelectCol()).c_str());
            if (non_const_char)
            {
                XmTextFieldSetString( text_widget, non_const_char);
                free (non_const_char);
            }
        }
    }
    frame->update();
    frame->draw_list();
}

int options_frame::displayable() // 8-10-98 VG
{
    if ( local_coord )
        if (local_coord->swid > 0 ) return True;
    return False;
}

void options_frame::x_events(Widget dav, XtPointer xframe, XEvent *event)
{
    options_frame* frame = (options_frame*)xframe;
    bgo_frame * foundBgo = NULL, *lastBgo = NULL;
    static int firstXpose = True;
    static int in_drag_area = False;
    static unsigned int last_serial = 0;
    static unsigned int last_btn = 0;
    static char *val = NULL;

    switch (event->type)
    {
    case Expose:
        if (firstXpose)
        {
            iCOORD* xco = frame->get_coord();
            xco->swid = XtWindow(dav);
            frame->update();
            if (frame->displayable() ) frame->draw_list();
            firstXpose = False;
        }
        else
        {
            do
            {
                ;
            } // to compress the expose events in the queue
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

            int ncol = frame->getCreatedCols()-1;
            int colWidth = frame->getWindowWidth() / ncol;
            frame->setWidth (-1, 0);
            for (int ii = 0; ii < ncol; ii++)
                frame->setWidth (ii, colWidth);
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
                    frame->set_command ( frame->get_command_line ( xrow, xcol ) );
                    frame->setAppSelect(xrow, xcol);
                    evm_ProcessTraversal ( frame->getCmd(), XmTRAVERSE_CURRENT );
                }
            }
            else
                frame->setAppSelect(-2,-2);

            if ( event->xany.serial != last_serial+1 ) // dont allow m3 double clicks.
            {
                if (event->xbutton.button == 3 )
                {
                    evm_multimenu *menu = frame->get_menu();
                    if ( xrow < 0 ) menu->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event);
                    else menu->popup_menu(xcol+1, (XButtonPressedEvent*)event);
                    last_serial = event->xany.serial; // dont allow M3 double clicks...
                }
                else
                    last_btn = event->xbutton.button;
            }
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
        break;

    default :
        last_btn = 0;
        break;
    }
}

void options_frame::do_spreadsheet_map(Widget, XtPointer pointer, XtPointer)
{
    options_frame *frame = (options_frame *)pointer;
    frame->map_options(); 
}

void options_frame::map_options()
{
    if ( get_program_state() !=  OPTIONS_NOPROG_MODE )
    {
        setAppRows( ROW_EXTRA + optionscache.get_num_rows());
        setLocalRows( ROW_EXTRA + optionscache.get_num_rows());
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
    optionscache.user_map();
    setScrollRow( 0 );
    setScrollCol( 0 );
    update(); // and scroll there, genius...
    set_command ( string() );
    x_position_scrollbar ( getVsb(), 0, False );
}


void options_frame::apply_options()
{
    optionscache.user_apply_ok();
    optionscache.user_map();
    update();
    draw_list();
}

void options_frame::insert_row ( int this_row )  // 10-5-98 VG
{
    optionscache.insert_row (this_row);

    setAppRows( optionscache.get_num_rows() );  // fix the frame
    setLocalRows( optionscache.get_num_rows() );
    update();
    int slider_size =  getCreatedRows()-2;
    if ( getCreatedRows() < 2) slider_size = 1;
    x_configure_scrollbar( getVsb(), getLocalRows(), slider_size, 1, slider_size);
    draw_list();
}

void options_frame::delete_row ( int this_row )  // 10-5-98 VG
{
    optionscache.remove_row( this_row );  
    setAppRows( optionscache.get_num_rows() );  // fix the frame
    setLocalRows( optionscache.get_num_rows() );
    update();
    int slider_size = getCreatedRows()-2;
    if ( getCreatedRows() < 2) slider_size = 1;
    x_configure_scrollbar( getVsb(), getLocalRows(), slider_size, 1, slider_size);
    draw_list();
}

void options_frame::do_spreadsheet_apply(Widget, XtPointer pointer, XtPointer)
{
    options_frame *frame = (options_frame *)pointer; 
    frame->set_command ( string() );
    frame->apply_options (); 
    modified_program = True;
}

void options_frame::do_spreadsheet_ok(Widget, XtPointer pointer, XtPointer)
{
    options_frame *frame = (options_frame *)pointer; 
    frame->apply_options();
    XtUnmanageChild ( XtParent(frame->getFrame()) ); // close dialog box
    modified_program = True;
}

void options_frame::simpleConnect()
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

                // make the cells values right
                configure_bgo(bgo_cache[count]);
            }
    }
}

string options_frame::get_command_line(int row, int col )
{
    if ( row >= 0 )
        return( optionscache.get_string ( row, col) );
    return string();
}

string options_frame::get_string(int row, int col )
{
    if (row == -1) // do column headers
    {
        if ( col == OPTIONS_FIELD )  return("Field"); //static strings
        else if ( col == OPTIONS_VALUE ) return( "Value" );
    }
    return( optionscache.get_string ( row, col ) );
}

void options_frame::set_string(int row, int col, string value )
{
    if ( row >= 0 )
    {
        optionscache.user_edit( row, col, value );
    }
}

int options_frame::selectNextCell( int do_update )
{
    int row = getSelectRow();  // returns select obj row
    int col = getSelectCol();  // returns select obj col
    int new_row = row;
    int new_col = (col + 1) % getLocalCols();
    if (new_col == 0)
        new_row = (row + 1) % getLocalRows();
    setAppSelect( new_row, new_col );

    if ( do_update == True )
    {
        update();
        iCOORD *cx = get_coord(); 
        if ( cx )
            if ( cx->swid > 0 )
                draw_list();
    }
    return( true ); 
}


int options_frame::get_editable ( int row, int col )
{
    if ( row < 0 ) return 1;
    return 0; // otherwise its editable
}

void options_frame::set_command ( string value )
{
    char *non_const_value = strdup (value.c_str());
    if (non_const_value)
    {
        XmTextFieldSetString( getCmd(), non_const_value ); 
        free (non_const_value);
    }
}

void  options_frame::configure_bgo(bgo_frame *bgox)
{
    if (bgox)
    {
        // retrieve the normalized cell location that has
        // been encoded in it during update().
        int arow = bgox->getAppRow();
        int acol = bgox->getAppCol();

        bgox->setIdentity(BGO_SELECT_DISABLE, get_editable(arow,acol) );
        // get the string for the cell.
        char *non_const_char = strdup (get_string(arow, acol).c_str());
        if (non_const_char)
        {
            bgox->labelString(non_const_char);
            free (non_const_char);
        }
    }
}

void options_frame::do_param_menu(Widget widget, XtPointer client, XtPointer) 
{
    options_frame *frame = (options_frame *) evm_get_info_pointer ( widget ); 
    int row, col; intptr_t number = reinterpret_cast<uintptr_t>(client);  // 32_to_64_porting
    row = frame->getSelectRow();
    col = frame->getSelectCol();
    switch ( number )
    {
    case 2:// clear
        frame->set_string( row, col, string() ); 
        frame->set_command ( string() );
        break; 
    case 3:// cut
        frame->set_paste (frame->get_string( row, col ) ) ;
        frame->set_string( row, col, string() );
        frame->set_command ( string() );
        break; 
    case 4: // copy
        frame->set_paste (frame->get_string( row, col ) ) ;
        break;
    case 5: // paste
        frame->set_string( row, col, frame->get_paste() );
        frame->set_command (frame->get_paste());
        break;
    case 6: // insert row
        frame->insert_row( row );
        frame->set_command ( string() );
        break;
    case 7: // delete row
        frame->delete_row( row );
        frame->set_command ( string() );
        break;
    }
    frame->update();
    if ( frame->displayable() )frame->draw_list();
}

void options_frame::do_value_menu(Widget widget, XtPointer client, XtPointer)
{
    options_frame *frame = (options_frame *) evm_get_info_pointer ( widget ); 
    int row, col; intptr_t number = reinterpret_cast<uintptr_t>(client);  // 32_to_64_porting
    row = frame->getSelectRow();
    col = frame->getSelectCol();
    switch ( number )
    {
    case 2:// clear
        frame->set_string( row, col, string() ); 
        frame->set_command ( string() );
        break; 
    case 3:// cut
        frame->set_paste (frame->get_string( row, col ) ) ;
        frame->set_string( row, col, string() );
        frame->set_command ( string() );
        break; 
    case 4: // copy
        frame->set_paste (frame->get_string( row, col ) ) ;
        break;
    case 5: // paste
        frame->set_string( row, col, frame->get_paste() );
        frame->set_command ( frame->get_paste() );
        break;
    case 6: // insert row
        frame->insert_row( row );
        frame->set_command ( string() );
        break;
    case 7: // delete row
        frame->delete_row( row );
        frame->set_command ( string() );
        break;
    }
    frame->update();
    if ( frame->displayable() )frame->draw_list();
}

void options_frame::set_paste ( string value )
{
    paste_buff = value;
}

string options_frame::get_paste() // 10-5-98 VG
{
    return paste_buff;
}



// reconditions bgos back to a default state for reuse
void optBgo::resetSafe()
{
    identity[BGO_SAFE] = False;       // make bgo undisplayable
    identity[BGO_SELECT_DISABLE] = 0; // not disabled
    identity[BGO_SELECT] = 0;         // unselected
    labelString(NULL);                // fast dump of string
    setName(NULL);
}


void optBgo::display(int x_entry, int y_entry)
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
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(RO_COLOR));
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

optionBgo::optionBgo( COORD *system, Gcm *GCm, XmFontList flx ) : bgo_frame ( system, GCm ) 
{
    setType ( 1211 ); 
    setFont ( 1 );
    setColors( 4, 6 );
    set_fontlist ( flx ); 
}

void optionBgo::set_fontlist ( XmFontList fl) 
{
    ifontlist = fl;
}

void optionBgo::resetSafe() 
{
    identity[BGO_FG] = 4;  
    identity[BGO_BG] = 6; 
    identity[BGO_SAFE] = False;       // make bgo undisplayable
    identity[BGO_SELECT_DISABLE] = 0; // not disabled
    identity[BGO_SELECT] = 0;  // unselected
    labelString ( NULL );
    setName( NULL);
}

void optionBgo::display ( int x_entry, int y_entry )    // final displayer in chain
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
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( RO_COLOR ) );
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else if ( identity[BGO_SELECT] > 0 )
    {
        XSetForeground ( Gcmo->get_display(), (GC)Gcmo->get_GC(4), Gcmo->get_color( identity[BGO_FG] ) );
        XFillRectangles ( Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1 );
    }
    else
        XClearArea ( Gcmo->get_display(), Cso->swid, x_entry, y_entry, Rect[0].width, Rect[0].height, False );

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


//
// Local Variables:
// c-file-style: "envision"
// End:
//

