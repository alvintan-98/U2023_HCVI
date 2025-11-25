#include <Xm/LabelG.h>
#include <Xm/SeparatoG.h>

#include "include/tkn.h"
#include "xclasslib/shell.hxx"

#include <program.hxx>
#include "lot_info.hxx"
#include "classlib/hstring.hxx"

void object_ok_callback(Widget, XtPointer me, XtPointer);
void object_cancel_callback(Widget, XtPointer me, XtPointer);
void object_selected(char *selection, void* me);

class ActiveObject
{
  private:
    const char* status_area_name;
    HString current_object;
    HString selected_object;
    Widget form;
    SList* slist;
    ButtonBox* b_box;
    static const struct CommandList {
        EVX_ACTIVEOBJECT_TYPE type;
        char* command;
    } command_list[7];

    friend void object_ok_callback(Widget, XtPointer me, XtPointer);
    friend void object_cancel_callback(Widget, XtPointer me, XtPointer);
    friend void object_selected(char *selection, void* me);

  public:
    EVX_ACTIVEOBJECT_TYPE type;

    ActiveObject(EVX_ACTIVEOBJECT_TYPE t, char* uic_status);

    void displayDialog();
    const char* getActiveObject(Boolean program_loaded);
    void initialize();
    const char* typeLabel();
    const char* lookupCommand();
    static Boolean lookupType(char* command, EVX_ACTIVEOBJECT_TYPE* type);
    Boolean updateList();
    void updatePanelDisplay(Boolean program_loaded, const char *value = NULL);
};


static ActiveObject object_table[] = {
    ActiveObject(EVX_ActiveFlow,    const_cast<char*>("Flow")),
    ActiveObject(EVX_ActiveBinmap,  const_cast<char*>("BinMap")),
    ActiveObject(EVX_ActiveAdapter, const_cast<char*>("AdapterBoard")),
    ActiveObject(EVX_ActiveTrigger, const_cast<char*>("")),
    ActiveObject(EVX_ActivePatternMap, const_cast<char*>("")),
    ActiveObject(EVX_ActiveLimitTable, const_cast<char*>("")),
    
};
static const int num_objects = sizeof(object_table) / sizeof(object_table[0]);



// Table of Contents
static void display(EVX_ACTIVEOBJECT_TYPE type);
static ActiveObject* getObject(EVX_ACTIVEOBJECT_TYPE type);


const ActiveObject::CommandList ActiveObject::command_list[7] =
{
    {EVX_ActiveFlow,    const_cast<char*>("flow")},
    {EVX_ActiveBinmap,  const_cast<char*>("binmap")},
    {EVX_ActiveWafer,   const_cast<char*>("wafer")},
    {EVX_ActiveAdapter, const_cast<char*>("adapter")},
    {EVX_ActiveTrigger, const_cast<char*>("trigger")},
    {EVX_ActivePatternMap, const_cast<char*>("patternmap")},
    {EVX_ActiveLimitTable, const_cast<char*>("limittable")},
   
};


ActiveObject::ActiveObject(EVX_ACTIVEOBJECT_TYPE t, char* uic_status)
{
    type = t;
    status_area_name = uic_status;
    selected_object = NULL;
    form = NULL;
}

void ActiveObject::displayDialog()
{
    if (!form)
        initialize();
    else if (raise_if_managed(form))
        return;

    if (updateList())
        XtManageChild(form);
}

const char* ActiveObject::getActiveObject(Boolean program_loaded)
{
    if (program_loaded)
    {
        program->clearStatus();
        current_object = program->getActiveObject(type);
    }
    else
        current_object = "";

    return current_object;
}

void ActiveObject::initialize()
{
    form = CreateDialogShell(uic_widget, uic_callback_struct->event,
                             "SetupActiveObject");
    b_box = new ButtonBox(form);
    b_box->addButton("Ok", NULL,
                     object_ok_callback, (XtPointer) this, true);
    b_box->addButton("Cancel", NULL,
                     object_cancel_callback, (XtPointer) this);
    XtVaSetValues(form, XmNdefaultButton, b_box->defaultButton, NULL);

    slist = new SList(form, typeLabel(), object_selected, this);
    XtVaSetValues(slist->wMain,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNrightOffset, 5,
                  NULL);
    XtAddCallback(slist->wList, XmNdefaultActionCallback,
                  (XtCallbackProc) object_ok_callback, (XtPointer) this);

    XtVaCreateManagedWidget("separator",
                            xmSeparatorGadgetClass, form,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_FORM,
                            XmNtopAttachment, XmATTACH_WIDGET,
                            XmNtopWidget, slist->wMain,
                            XmNtopOffset, 10,
                            XmNbottomAttachment, XmATTACH_WIDGET,
                            XmNbottomWidget, b_box->wBox,
                            NULL);
}

const char* ActiveObject::lookupCommand()
{
    for (int i = 0; i < num_objects; ++i)
    {
        if (command_list[i].type == type)
            return command_list[i].command;
    }

    return "";
}

Boolean ActiveObject::lookupType(char* command, EVX_ACTIVEOBJECT_TYPE* type)
{
    for (int i = 0; i < num_objects; ++i)
    {
        if (strcmp(command_list[i].command, command) == 0)
        {
            *type = command_list[i].type;
            return True;
        }
    }

    return False;
}

const char* ActiveObject::typeLabel()
{
    switch (type)
    {
      case EVX_ActiveFlow:
        return "Flow";
      case EVX_ActiveBinmap:
        return "Bin Map";
      case EVX_ActiveWafer:
        return "Wafer";
      case EVX_ActiveAdapter:
        return "Adapter Board";
      case EVX_ActiveTrigger:
        return "Trigger";
      case EVX_ActivePatternMap:
        return "Pattern Map";
      case EVX_ActiveLimitTable:
        return "LimitTable";
     
    }

    return "";
}

Boolean ActiveObject::updateList()
{
    slist->setItems(0, (char**)0);

    program->clearStatus();
    int n = program->getNumActiveObjects(type);
    if (!display_program_error_status("getNumActiveObjects()"))
        return False;

    for (int i = 0; i < n; ++i)
    {
        program->clearStatus();
        char* p = (char*) program->returnActiveObjects(type, i);
        slist->addItemAlphabetically(p);
        if (!display_program_error_status("returnActiveObjects()"))
            return False;
    }
    getActiveObject(True);
    b_box->setDefaultButtonSensitive(False);
    slist->selectItem((char*) current_object.data(), True);

    return True;
}

void ActiveObject::updatePanelDisplay(Boolean program_loaded, const char *value)
{
    if (!*status_area_name)
        return;

    if (!value)
        value = getActiveObject(program_loaded);

    uic->setStatusArea(status_area_name, value);
}

void object_ok_callback(Widget, XtPointer me, XtPointer)
{
    ActiveObject* o = (ActiveObject*) me;

    HString cmd("set_activeobject ");
    cmd += o->lookupCommand();
    cmd += " ";
    cmd += o->selected_object;
    uic_callback(NULL, (char*) cmd.data(), NULL);
    modified_program = True;

    XtUnmanageChild(o->form);
}

void object_cancel_callback(Widget, XtPointer me, XtPointer)
{
    ActiveObject* o = (ActiveObject*) me;

    XtUnmanageChild(o->form);
}

void object_selected(char *selection, void* me)
{
    ActiveObject* o = (ActiveObject*) me;

    o->selected_object = selection;
    Boolean state = (strcmp(o->selected_object, o->current_object) != 0);
    o->b_box->setDefaultButtonSensitive(state);
}

static void display(EVX_ACTIVEOBJECT_TYPE type)
{
    ActiveObject* o = getObject(type);
    o->displayDialog();
}

static ActiveObject* getObject(EVX_ACTIVEOBJECT_TYPE type)
{
    int i;
    for (i = 0; object_table[i].type != type; ++i);

    return &object_table[i];
}

void set_activeobject()
{
    HString cmd(tkn_cur_tok.str);
    EVX_ACTIVEOBJECT_TYPE type;

    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_EOL)
    {
        cmd += " ";
        cmd += tkn_cur_tok.str;
        if (!ActiveObject::lookupType(tkn_cur_tok.str, &type))
        {
            errMgr->issue(ERR_ERROR,
                          "\"%s\" command invalid active object type",
                          (const char*)cmd);
            return;
        }
    }
    else
        errMgr->issue(ERR_ERROR,
                      "\"%s\" command has no parameters", (const char*)cmd);

    tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL)
    {
        errMgr->issue(ERR_ERROR,
                      "\"%s\" command has no active object",
                      (const char*)cmd);
        return;
    }

    cmd += " ";
    cmd += tkn_cur_tok.str;
    program->clearStatus();
    program->setActiveObject(type, tkn_cur_tok.str);
    if (!display_program_error_status(cmd))
        return;

    ActiveObject* o = getObject(type);
    o->updatePanelDisplay(True);
}

void show_adapter_board_box()
{
    display(EVX_ActiveAdapter);
}

void show_bin_map_box()
{
    display(EVX_ActiveBinmap);
}

void show_flow_box()
{
    display(EVX_ActiveFlow);
}

void show_trigger_box()
{
    display(EVX_ActiveTrigger);
}

void show_wafer_box()
{
    display(EVX_ActiveWafer);
}

void show_pattern_map_box()
{
    display(EVX_ActivePatternMap);
}
void show_limittable_box()
{
    display(EVX_ActiveLimitTable);
}
void update_object_status()
{
    Boolean ok = program->isProgramLoaded();

    for (int i = 0; i < num_objects; ++i)
        object_table[i].updatePanelDisplay(ok);
}


void update_object_status(EVX_ACTIVEOBJECT_TYPE type, const char *data)
{
    for (int i = 0; i < num_objects; ++i)
        if (object_table[i].type == type)
        {
            object_table[i].updatePanelDisplay(True, data);
            break;
        }
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

