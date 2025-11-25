//
// Revision History
// ----------------
// 96-10-15    sgorin  Created.


#include <stdio.h>
#include <Xm/RowColumn.h>
#include <Xm/CascadeB.h>
#include <Xm/CascadeBG.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/ToggleBG.h>

#include "include/menus.hxx"


static void HelpCB(void);
static void add_help(char *filename, Widget w);
static void free_button_data(Widget , char *button_data,
                             XmAnyCallbackStruct * );
static void set_attributes(Widget widget,
                           MenuItem * p, void *menubar_context);
static Widget build_pulldown_menu(Widget parent,
                                  MenuItem * item,
                                  void *menubar_context);


static void HelpCB(void)
    {
    }


static void add_help(char *filename, Widget widget)
    {
    static XtTranslations help_parsed;
    static char helpTranslations[] = "<Btn2Down>: Help()";

    if (filename)
        {
        if (!help_parsed)
            help_parsed = XtParseTranslationTable(helpTranslations);
        XtAddCallback(widget, XmNhelpCallback,
                      (XtCallbackProc) HelpCB, (XtPointer) 0);
        XtOverrideTranslations(widget, help_parsed);
        }
    }


static void free_button_data(Widget , char *button_data,
                             XmAnyCallbackStruct * )
    {
    XtFree(button_data);
    }


static void set_attributes(Widget widget,
                           MenuItem * p, void *menubar_context)
    {
    XmString string;
    ButtonData *button_data;

    if (p->fontlist)
        XtVaSetValues(widget, XmNfontList, *p->fontlist, NULL);

    /* Whether the item is a real item or a cascade button with a menu, it
     * can still have a mnemonic. */
    if (p->mnemonic)
        XtVaSetValues(widget, XmNmnemonic, p->mnemonic, NULL);

    if (p->code & UnSensitive)
        XtSetSensitive(widget, False);

    /* any item can have an accelerator, except cascade menus.  But, we
     * don't worry about that; we know better in our declarations. */
    if (p->accelerator)
        {
        string = XmStringCreateLtoR(p->accel_text, XmFONTLIST_DEFAULT_TAG);
        XtVaSetValues(widget,
                      XmNaccelerator, p->accelerator,
                      XmNacceleratorText, string,
                      NULL);
        XmStringFree(string);
        }
    p->button_data.menubar_context = menubar_context;
    button_data = new ButtonData;
    *button_data = p->button_data;
    XtAddCallback(widget, XmNdestroyCallback,
                  (XtCallbackProc) free_button_data, (XtPointer) button_data);
    XtVaSetValues(widget, XmNuserData, button_data, NULL);

    /* If there is help data, add the help callback and add the translation
     * for mouse button 2 to activate the help callback. */

    add_help(p->button_data.filename, widget);

    if (p->activate_cb)
        XtAddCallback(widget, XmNactivateCallback,
                      (XtCallbackProc) p->activate_cb, p->activate_data);

    if (p->code & ActivateHelpCB)
        XtAddCallback(widget, XmNactivateCallback,
                      (XtCallbackProc) HelpCB, (XtPointer) 0);
    if (p->create_cb)
        (p->create_cb) (widget, p);
    }


/*
 * Pulldown menus are built from cascade buttons, so this function also
 * includes pullright menus.  Create the menu, the cascade button that owns
 * the menu, and then the submenu items.
 */
static Widget build_pulldown_menu(Widget parent,
                                  MenuItem * item,
                                  void *menubar_context)
    {
    Widget pulldown, cascade, widget;
    XmString string;
    Arg al[10];
    int ac;
    int i;
    MenuItem *items;
    MenuItem *p;
    ButtonData *button_data;

    pulldown = XmCreatePulldownMenu(parent, (char *) "_menu_pane", NULL, 0);

    item->button_data.menubar_context = menubar_context;
    button_data = new ButtonData;
    *button_data = item->button_data;

    ac = 0;
    string = XmStringCreateLtoR(item->label, XmFONTLIST_DEFAULT_TAG);
    XtSetArg(al[ac], XmNlabelString, string);
    ac++;
    XtSetArg(al[ac], XmNsubMenuId, pulldown);
    ac++;
    XtSetArg(al[ac], XmNuserData, button_data);
    ac++;
    if (item->mnemonic)
        {
        XtSetArg(al[ac], XmNmnemonic, item->mnemonic);
        ac++;
        }
    if (item->fontlist)
        {
        XtSetArg(al[ac], XmNfontList, *item->fontlist);
        ac++;
        }
    if (item->code & UnSensitive)
        {
        XtSetArg(al[ac], XmNsensitive, False);
        ac++;
        }
    cascade = XtCreateManagedWidget(item->label,
                                    *item->obj_class, parent, al, ac);

    XtAddCallback(cascade, XmNdestroyCallback,
                  (XtCallbackProc) free_button_data, (XtPointer) button_data);
    XmStringFree(string);

    /* Now add the menu items */
    if (item->subitems)
        for (items = item->subitems, i = 0;
             !items[i].is_ptr || (items[i].is_ptr && items[i].ptr); ++i)
            {
            p = &items[i];
            while (p->is_ptr)
                p = p->ptr;
            /* If subitems exist, create the pull_right menu by
             * calling this function recursively.  Since the
             * function returns a cascade button, the widget
             * returned is used. */
            if (p->subitems)
                widget = build_pulldown_menu(pulldown, p, menubar_context);
            else if (p->fontlist)
                widget = XtVaCreateManagedWidget(p->label,
                                                 *p->obj_class, pulldown,
                                                 XmNfontList, *p->fontlist,
                                                 NULL);
            else
                widget = XtVaCreateManagedWidget(p->label,
                                                 *p->obj_class, pulldown, NULL);

            if (widget)
                set_attributes(widget, p, menubar_context);
            }
    if (item->create_cb)
        cascade = (item->create_cb) (cascade, item);
    return (cascade);
    }


Widget BuildMenu(Widget parent,
                 int menu_type,
                 char *menu_title,
                 char menu_mnemonic,
                 MenuItem * items,
                 void *menubar_context)
    {
    Widget p_menu, widget;
    Widget cascade=NULL;
    XmString string;
    int i;
    MenuItem *p;

    if (menu_type == XmMENU_PULLDOWN || menu_type == XmMENU_OPTION)
        p_menu = XmCreatePulldownMenu(parent, (char *) "_pulldown", NULL, 0);
    else if (menu_type == XmMENU_POPUP)
        p_menu = XmCreatePopupMenu(parent,(char *)  "_popup", NULL, 0);
    else
        {
        XtWarning("Invalid menu type passed to BuildMenu()");
        return (NULL);
        }

    if (menu_type == XmMENU_PULLDOWN)
        {
        if (!menu_title)
            menu_title = (char *) "";
        string = XmStringCreateLtoR(menu_title, XmFONTLIST_DEFAULT_TAG);
        cascade = XtVaCreateManagedWidget(menu_title,
                                          xmCascadeButtonGadgetClass, parent,
                                          XmNsubMenuId, p_menu,
                                          XmNlabelString, string,
                                          XmNmnemonic, menu_mnemonic,
                                          NULL);
        if (string)
            XmStringFree(string);
        }
    else if (menu_type == XmMENU_OPTION)
        {
        Arg args[2];
        int arg_count = 1;

        XtSetArg(args[0], XmNsubMenuId, p_menu);

        if (menu_title)
            {
            string = XmStringCreateLtoR(menu_title, XmFONTLIST_DEFAULT_TAG);
            }
        else
            {
            string = NULL;
            menu_title = (char *) "";
            }
        if (string)
            {
            XtSetArg(args[1], XmNlabelString, string);
            arg_count = 2;
            }
        cascade = XmCreateOptionMenu(parent, menu_title, args, arg_count);
        if (string)
            XmStringFree(string);
        }
    /* Now add the menu items */
    for (i = 0;
         !items[i].is_ptr || (items[i].is_ptr && items[i].ptr); ++i)
        {
        p = &items[i];
        while (p->is_ptr)
            p = p->ptr;
        if (p->subitems)
            if (menu_type == XmMENU_OPTION)
                {
                XtWarning("You can't have submenus from option menu items.");
                continue;
                }
            else
                widget = BuildMenu(p_menu, XmMENU_PULLDOWN,
                                   p->label, p->mnemonic,
                                   p->subitems, menubar_context);
        else
            widget = XtVaCreateManagedWidget(p->label,
                                             *p->obj_class, p_menu, NULL);
        set_attributes(widget, p, menubar_context);
        }
    return (menu_type == XmMENU_POPUP ? p_menu : cascade);
    }
