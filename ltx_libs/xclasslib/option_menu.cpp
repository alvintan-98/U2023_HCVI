//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// option_menu.cxx  --
//
//////////////////////////////////////////////////////////////////////

#include <Xm/PushBG.h>
#include <option_menu.hxx>

OptionMenu::OptionMenu(Widget parent,
                       char *label,
                       int option_count,
                       char **option_labels,
                       int *initial_choice,
                       Boolean vertical,
                       XtCallbackProc OptionMenuCallback,
                       XtPointer client_data)
{
    Arg args[20];
    int n = 0;
    XmString str;
    notify_proc = NULL;
    which = initial_choice;

    Widget subMenu = XmCreatePulldownMenu(parent, (char *) "sub_menu", NULL, 0);
    
    str = XmStringCreateLocalized (label);
    XtSetArg(args[n], XmNlabelString, str); n++;
    XtSetArg(args[n], XmNsubMenuId, subMenu); n++;
    XtSetArg(args[n], XmNorientation,
             (vertical) ? XmVERTICAL : XmHORIZONTAL); n++;
    XtSetArg(args[n], XmNuserData, this); n++;

    wOptionMenu = XmCreateOptionMenu(parent, (char *) "opt_menu", args, n);

    XmStringFree(str);

    XtAddCallback(wOptionMenu, XmNdestroyCallback,
                  (XtCallbackProc)delete_om, (XtPointer)this);

    XtCallbackProc the_cb
        = (OptionMenuCallback)
            ? OptionMenuCallback
            : (XtCallbackProc) option_menu_callback;
    

    for (int i = 0; i < option_count; ++i)
    {
        Widget this_option = XtVaCreateManagedWidget(
            option_labels[i],
            xmPushButtonGadgetClass, subMenu,
            XmNuserData, this,
            NULL);

        XtAddCallback(this_option,
                      XmNactivateCallback,
                      the_cb,
                      (XtPointer)client_data);
    }

    XtVaGetValues(subMenu,
                  XmNchildren, &options,
                  XmNnumChildren, &numOptions,
                  NULL);

    XtVaSetValues(wOptionMenu,
                  XmNmenuHistory, options[*which],
                  NULL);

    XtManageChild(wOptionMenu);
}

void option_menu_callback(Widget widget, XtPointer, XmPushButtonCallbackStruct*)
{
    OptionMenu* om;

    XtVaGetValues(widget, XmNuserData, &om, NULL);
    for (int i = 0; i < om->numOptions; ++i)
    {
        if (widget == om->options[i])
        {
            *om->which = i;
            if (om->notify_proc)
                (om->notify_proc)(om->notify_cd);
            return;
        }
    }
}

void delete_om(Widget, OptionMenu* om, XtPointer)
{
    om->wOptionMenu = NULL;
    delete om;
}

OptionMenu::~OptionMenu()
{
    if (wOptionMenu)
        XtRemoveCallback(wOptionMenu, XmNdestroyCallback,
                         (XtCallbackProc)delete_om, (XtPointer)this);
    XtDestroyWidget(wOptionMenu);
}

// end of file
