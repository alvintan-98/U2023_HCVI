//
// special_option.cxx
//

// Revision History:
//
// 96-11-26     shm     Fixed purify problem.
// 96-11-06     shm     created.
//


#include "special_option.hxx"

#include <Xm/RowColumn.h>
#include <Xm/PushBG.h>
#include <Xm/PushB.h>
#include <Xm/MenuShell.h>

const INT SEMI_COLON = TKN_MAX_TYP + 1;
const INT COMMA = TKN_MAX_TYP + 2;

extern TEXT *makeOptionEntries(TEXT *optionName);

static void set_parent_height(Widget w, Widget option_menu, XEvent* ev,
                              Boolean*)
    {
    if ((ev->type != MapNotify) && (ev->type != ConfigureNotify))
        return;

    Dimension ht;
    XtWidgetGeometry geometry;
    XtVaGetValues(w, XmNheight, &ht, NULL);
    XtQueryGeometry((Widget) option_menu, NULL, &geometry);
    if (geometry.height != ht)
        XtVaSetValues(w, XmNheight, geometry.height, NULL);
    }

// The constructor
SPECIAL_OPTION::SPECIAL_OPTION(INTERFACE* if_ptr, Widget parent, TEXT* label,
                               TEXT* optionName)
    {
    Arg       args[5];
    INT       n=0;
    TEXT      function[256];
    TEXT      value[128];
    TEXT      btn_label[256];
    TEXT      whole_function[1024];
    jmp_buf   tkn_jmp;
    COUNT     i;
    XmString  str;

    num_options = 0;
    name = (TEXT *)XtNewString(optionName);

    specMenu = XmCreatePulldownMenu(parent, const_cast<char *>("spec_menu"), NULL, 0);

    str = XmStringCreateLocalized (label);

    XtSetArg(args[n], XmNsubMenuId, specMenu); n++;
    XtSetArg(args[n], XmNlabelString, str); n++;
    specOption = XmCreateOptionMenu (parent, const_cast<char *>("spec_option"), args, n);

    XmStringFree(str);

    // call the wellknown fucntion provided by the tool
    TEXT *list = makeOptionEntries(optionName);

    // any tokenizing errors return here */
    // NOTES:
    //    setjmp()/longjmp() make programs hard to understand and maintain.
    //    Try to find an alternative.  (POSIX Programmer's Guide pg. 404)
    //     DM
    memset(&tkn_jmp, 0, sizeof(jmp_buf));  //init to all 0
    i = setjmp (tkn_jmp);
    if (i)
        {
        printf("%s\n", tkn_err_msg);
        return;
        }
    else
        tkn_set_longjmp (tkn_jmp);

    tkn_set_white_space (" ");
    tkn_set_delims (", ;",COMMA, SEMI_COLON);
    tkn_set_line (list);
    COUNT tkn_typ=tkn_get();
    INT index=0;

    function[0] = '\0';
    //The string (list) has the following format:
    // command; label, value; label, value; label, value [, group1, group2]; ...
    while (tkn_typ != SEMI_COLON && tkn_typ != TKN_EOL)
        {
        strncat(function, tkn_cur_tok.str, sizeof(function) - strlen(function) - 1);
        strncat(function, " ", sizeof(function) - strlen(function) - 1);
        tkn_typ=tkn_get();
        }
    //discard the SEMI_COLON
    while(tkn_typ == SEMI_COLON)
        tkn_typ=tkn_get();

    //get the sets of labels and arguments for the function
    //and call OPTION_BUTTON to create a button
    while (tkn_typ != SEMI_COLON && tkn_typ != TKN_EOL)
        {
        btn_label[0] = '\0';
        value[0] = '\0';
        //This helps parsing labels which have more than one word.
        //A comma separates the label from the value
        while (tkn_typ != COMMA && tkn_typ != TKN_EOL)
            {
            strncat(btn_label, " ", sizeof(btn_label) - strlen(btn_label) - 1);
            strncat(btn_label, tkn_cur_tok.str, sizeof(btn_label) - strlen(btn_label) - 1);
            tkn_typ=tkn_get();
            }
        while (tkn_typ == COMMA)
            tkn_typ=tkn_get();

        strcpy(value,tkn_cur_tok.str);
        //create the whole command by putting the command and the
        //argument together (i.e. view all)
        sprintf(whole_function, "%s %s", function, value);

        opt_buttons[index] = new OPTION_BUTTON(specMenu, if_ptr, btn_label,
                                               whole_function, value);
        tkn_typ=tkn_get();
        while (tkn_typ == COMMA)
            {
            if ((tkn_typ=tkn_get() == TKN_ID))
                if_ptr->addButtonToGroup(tkn_cur_tok.str,
                                         opt_buttons[index]->getWidget());
            tkn_typ=tkn_get();
            }
        while (tkn_typ == SEMI_COLON)
            tkn_typ=tkn_get();
        index++;
        }

    XtManageChild(specOption);
    num_options = index;

    size_t user_data;
    XtVaGetValues(parent, XmNuserData, &user_data, NULL);
    if (!user_data)
        {
        XtWidgetGeometry geometry;
        XtQueryGeometry(specOption, NULL, &geometry);
        XtVaSetValues(parent, XmNheight, geometry.height, NULL);
        XtAddEventHandler(parent, StructureNotifyMask, False,
                          (XtEventHandler) set_parent_height,
                          (XtPointer) specOption);
        XtVaSetValues(parent, XmNuserData, True, NULL);
        }
    }


// The destructor
SPECIAL_OPTION::~SPECIAL_OPTION()
    {
    XtFree(name);
    for(size_t it = 0; it < sizeof(opt_buttons)/sizeof(OPTION_BUTTON*); ++it)
        delete opt_buttons[it];
    }



//
//     OPTION_BUTTON methods
//

//-h- static VOID optionItemCB(Widget w, OPTION_BUTTON *btn_ptr, XmAnyCallbackStruct *)
static VOID optionItemCB(Widget w, OPTION_BUTTON *btn_ptr, XmAnyCallbackStruct *)
    {
    btn_ptr->parent_interface->execute_syntax (btn_ptr->getFunction(), w);
    }


// The constructor
OPTION_BUTTON::OPTION_BUTTON(Widget parent, INTERFACE* interface, TEXT* label,
                             TEXT* funct, TEXT *val)
    {
    parent_interface = interface;
    function = (TEXT *)XtNewString(funct);
    value = (TEXT *)XtNewString(val);
    optWidget = XtVaCreateManagedWidget(label,
                                        xmPushButtonGadgetClass, parent,
                                        NULL);
    XtAddCallback (optWidget,
                   XmNactivateCallback,
                   (XtCallbackProc)optionItemCB,
                   (XtPointer)this);
    }


void OPTION_BUTTON::setValue(TEXT *val)
{
  if(value)
  {
    XtFree(value);
  }
  value = (TEXT *)XtNewString(val);
}
void OPTION_BUTTON::setFunction(TEXT *whole_function)
{
  if(function)
  {
    XtFree(function);
  }
  function = (TEXT *)XtNewString(whole_function);
}


// The destructor
OPTION_BUTTON::~OPTION_BUTTON()
    {
    XtFree(value);
    XtFree(function);
    }
