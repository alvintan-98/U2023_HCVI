//   This object creates an "open menu", meaning the contents of the menu
// are accessable, and changable at run time. The "simple" menus are easy
// to create, but once created, are opaque to the programmer, all you can
// do is use them and call their one callback. What this object will do is
// to provide similiar functionality, but also give the programmer options
// such as graying out options or getting access to the entry widgets.
//
// started 1-11-93 VG
// 1-12-93 VG Added open_popup and open_pulldown derived classes.
// 1-13-93 VG changed naming convention for (pulldown)cascade_button and
//           menu entries.
// 1-15-93 VG added set_toggle() and is_toggle_set() methods
// 2-4-93  VG changed syntax of create entry statements for apps-defaults,
//            creating menus dynamically in the program in case there are
//            more than 1 per manager widget.
// 7-17-93 VG made multimenus for OD ports that require more than 1 popup
//            per drawingArea ( Bgos )
// 9-9-93  VG added local_pointer support, to aid highly integrated apps
//            that cant pass a pointer thru the client part of the callback.
// 9-12-93 VG ( somewhat elegant ) cascade button support, all you supposidly
//            have to do is make another menu in evm_multimenu, and pass it's
//            pointer as an arg in a menu entry. The rest should be automatic.
// 1-14-94 VG Fixed enable_entry(), disable_entry() and set_toggle() to
//            update cascade menus properly.
// 5-5-94  VG Adding Pixmaps to pushbuttons and cascade buttons, also installing
//            activate_callbacks on cascade buttons.
// 6-9-99 VG  handle condition where no menu has been defined, and tool
//             locks up NOT spawning a popup. LTXun04867
// 5-21-00 YUX Added functionality to show/hide a menu item
//

#ifndef EVM_MULTIMENU_HXX
#include <evm_multimenu.hxx>
#include "include/primitives.h"
#endif

// This function is to be called on the widget passed thru
// the menu entry callback. It will return the XtPointer
// that holds application information. It uses the userData
// resource of the widget that is passed, whereas the Client
// data field of the callback holds the entry number of the
// selected widget. 9-9-93 VG
XtPointer evm_get_info_pointer(Widget entry_widget)
{
    XtPointer pointer = NULL;
    if (entry_widget != 0)
        XtVaGetValues(entry_widget, XmNuserData, &pointer, NULL);
    return (pointer);
}

//used for the dummy menu
static void dummy_callback(Widget, XtPointer, XtPointer)
{
    ;
}

void evm_shadow_menu::DebugDump()
{
    fprintf(stderr, "DebugDump() for evm_shadow_menu %s\n", EV_NS(menu_name));
    fprintf(stderr, "%d entries, Active = %d, callback = 0x%tX, local_ptr = 0x%tX\n",
            num_entries, active_menu, (uintptr_t)menu_callback_pointer, (uintptr_t)local_info_pointer); // 32_to_64_porting
    for (int n = 0; n < num_entries; n++)
    {
        fprintf(stderr,
                "   entry %d : shown=%d, gray=%d, set=%d, type=%d, %d.Menu=0x%tX, Pix = 0x%lX, optname = %s\n",
                n, Shown[n], Gray[n], Set[n], Entry[n], Cascade[n], (uintptr_t)Pull[n], Pix[n],
                wname[n] ? wname[n] : "NULL"); // 32_to_64_porting
                                               //      if ( Pull[n] != NULL ) Pull[n]->DebugDump();
    }
    fprintf(stderr, "\n");
}

evm_shadow_menu::evm_shadow_menu(const char* name, XtCallbackProc callback, XtPointer info)
    : menu_name(0)
{
    if (name == NULL) // didnt name it, create a dummy name
    {
        menu_name = new char[8];
        strcpy(menu_name, "_menu"); // autogen name
    }
    else // cache name
    {
        int len   = strlen(name);
        menu_name = new char[len + 1];
        strcpy(menu_name, name);
    }
    menu_callback_pointer = callback; // cache callback
    active_menu           = False;
    num_entries           = 0;
    menu_widget           = NULL;
    local_info_pointer    = info;                   // 9-9-93 VG
    for (int ii = 0; ii < MULTIMENU_ARG_SIZE; ii++) // array of shadow Menu pointers
    {
        Pull[ii]    = NULL;
        Entry[ii]   = 0;     //array of menu entries widget type
        Shown[ii]   = True;  // array of menu entries managed
        Gray[ii]    = True;  // array of menu entries sensitives
        Set[ii]     = False; // array of menu entries sets
        Pix[ii]     = None;  // array of pixmaps for buttons
        Cascade[ii] = -1;    // array of indexes to other menus FOR BUILDING! 6-14-99
        wname[ii]   = NULL;
    }
}

evm_shadow_menu::~evm_shadow_menu()
{
    for (int i = 0; i < num_entries; i++) // depopulate it
    {
        if (Pull[i] != NULL)
        {
            Pull[i]->destroy_menu();
            Pull[i] = NULL;
        }
        if (wname[i] != NULL)
        {
            // 99182 06-24-2005 MEM
            delete[] wname[i];
            wname[i] = NULL;
        }
    }
    if (menu_name)
        delete[] menu_name; // dump cached name
                            // this causes a crash if X is already gone  val_SUSTAINING_79759
                            //   if ( menu_widget )
                            //     XtUnrealizeWidget ( menu_widget );
    active_menu = False;
    num_entries = 0;
    menu_widget = NULL;
}

void evm_shadow_menu::destroy_menu()
{
    for (int i = 0; i < num_entries; i++) // depopulate it
        if (Pull[i] != NULL)
        {
            Pull[i]->destroy_menu();
            Pull[i] = NULL;
        }
    if (menu_widget)
    {
        XtUnrealizeWidget(menu_widget);
        XtDestroyWidget(menu_widget); // 88916 12-02-2004 MEM make the popups get recalculated
    }
    active_menu = False;
    menu_widget = NULL;
}

const Widget evm_shadow_menu::get_menu_widget()
{
    return menu_widget;
}

int evm_shadow_menu::get_num_entries()
{
    return (num_entries);
}

void evm_shadow_menu::set_active(int value)
{
    active_menu = value;
}

int evm_shadow_menu::get_active()
{
    return (active_menu);
}

void evm_shadow_menu::set_callback(XtCallbackProc callback)
{
    menu_callback_pointer = callback; // cache callback
}

void evm_shadow_menu::build_entry(int entry_number, int wtype, int shown, int gray, int set,
                                  evm_shadow_menu* pullright_menu, Pixmap pix, char* oname) // for cascade buttons 9-12-93 VG
{
    Arg    wargs[12];
    int    num_args = 0;
    char   local_name[80];
    Widget entry = NULL;

    // generate widget name as menuname_entryN
    if (oname == NULL)
        sprintf(local_name, "%s_entry%d", EV_NS(menu_name), entry_number);
    else
        sprintf(local_name, "%s", EV_NS(oname));
    switch (wtype)
    {
    case XmSEPARATOR:
        entry = XmCreateSeparator(menu_widget, local_name, wargs, num_args);
        break;
    case XmTITLE:
        entry = XmCreateLabel(menu_widget, local_name, wargs, num_args);
        break;
    case XmPUSHBUTTON:
        XtSetArg(wargs[num_args], XmNuserData, local_info_pointer);
        num_args++;
        if (pix != 0) // 5-5-9 VG
        {
            XtSetArg(wargs[num_args], XmNlabelType, XmPIXMAP);
            num_args++;
            XtSetArg(wargs[num_args], XmNlabelPixmap, pix);
            num_args++;
        }
        entry = XmCreatePushButton(menu_widget, local_name, wargs, num_args);
        if (menu_callback_pointer != NULL)
            XtAddCallback(entry, XmNactivateCallback,
                          (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(entry_number));
        break;
    case XmCHECKBUTTON:
        XtSetArg(wargs[num_args], XmNuserData, local_info_pointer);
        num_args++;
        XtSetArg(wargs[num_args], XmNset, set);
        num_args++;
        XtSetArg(wargs[num_args], XmNindicatorType, XmN_OF_MANY);
        num_args++;
        entry = XmCreateToggleButton(menu_widget, local_name,
                                     wargs, num_args);
        if (menu_callback_pointer != NULL)
            XtAddCallback(entry, XmNvalueChangedCallback,
                          (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(entry_number));
        break;
    case XmRADIOBUTTON:
        XtSetArg(wargs[num_args], XmNuserData, local_info_pointer);
        num_args++;
        XtSetArg(wargs[num_args], XmNset, set);
        num_args++;
        XtSetArg(wargs[num_args], XmNindicatorType, XmONE_OF_MANY);
        num_args++;
        entry = XmCreateToggleButton(menu_widget, local_name,
                                     wargs, num_args);
        if (menu_callback_pointer != NULL)
            XtAddCallback(entry, XmNvalueChangedCallback,
                          (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(entry_number));
        break;
    case XmCASCADEBUTTON: // added cascade-menu 9-12-93 VG
        XtSetArg(wargs[num_args], XmNuserData, local_info_pointer);
        num_args++;
        if (pix != 0) // 5-5-9 VG
        {
            XtSetArg(wargs[num_args], XmNlabelType, XmPIXMAP);
            num_args++;
            XtSetArg(wargs[num_args], XmNlabelPixmap, pix);
            num_args++;
        }
        entry = XmCreateCascadeButton(menu_widget, local_name, wargs, num_args);
        if (pullright_menu)
        {
            pullright_menu->create_pullright(entry); // create menu
            XtVaSetValues(entry, XmNsubMenuId, pullright_menu->get_menu_widget(), NULL);
        }
        break;
    default: // 6-10-99 VG
        entry = XmCreateLabel(menu_widget, (String) "NoSelection", wargs, num_args);
        break;
    }
    if (entry != NULL)
    {
        XtSetSensitive(entry, gray); // apply sensitivity
        if (shown)
            XtManageChild(entry);
    }
}


void evm_shadow_menu::entry_pullright(int entry_number, evm_shadow_menu* menu_ref) // 8-3-94 VG
{
    if (entry_number >= 0 && entry_number < num_entries)
        Pull[entry_number] = menu_ref; // do the data structure 1st
}

void evm_shadow_menu::create_pullright(Widget parent)
{
    menu_widget = XmCreatePulldownMenu(parent, menu_name, NULL, 0); // create menu
    for (int i = 0; i < num_entries; i++)                           // populate it
        build_entry(i, Entry[i], Shown[i], Gray[i], Set[i], Pull[i], Pix[i], wname[i]);
    active_menu = False; // set flag, mulitmenu will manage it
}

// member function to make a menu entry sensitive ( un-grayed )
void evm_shadow_menu::enable_entry(int entry_number)
{
    if (entry_number >= 0 && entry_number < num_entries)
    {
        Gray[entry_number] = True; // do the data structure 1st
        if (menu_widget)           // go get the offending widget
        {
            Widget* children = NULL;
            int     number   = 0;
            XtVaGetValues(menu_widget, XmNchildren, &children,
                          XmNnumChildren, &number, NULL);
            if (entry_number < 0 || entry_number > number)
                return;
            if (children == NULL)
                return;
            if (children[entry_number] != NULL)
                XtSetSensitive(children[entry_number], True);
        }
    }
}

// member function to make a menu entry insensitive ( grayed )
void evm_shadow_menu::disable_entry(int entry_number)
{
    if (entry_number >= 0 && entry_number < num_entries)
    {
        Gray[entry_number] = False; // do the data structure 1st
        if (menu_widget)            // go get the offending widget
        {
            Widget* children = NULL;
            int     number   = 0;
            XtVaGetValues(menu_widget, XmNchildren, &children,
                          XmNnumChildren, &number, NULL);
            if (entry_number < 0 || entry_number > number)
                return;
            if (children == NULL)
                return;
            if (children[entry_number] != NULL)
                XtSetSensitive(children[entry_number], False);
        }
    }
}

void evm_shadow_menu::show_entry(int entry_number)
{
    if (entry_number >= 0 && entry_number < num_entries)
    {
        Shown[entry_number] = True;
        if (menu_widget)
        {
            Widget* childern = NULL;
            int     number   = 0;
            XtVaGetValues(menu_widget, XmNchildren, &childern,
                          XmNnumChildren, &number, NULL);
            if (entry_number > number)
                return;
            if (!childern)
                return;
            if (childern[entry_number] && !XtIsManaged(childern[entry_number]))
                XtManageChild(childern[entry_number]);
        }
    }
}

void evm_shadow_menu::hide_entry(int entry_number)
{
    if (entry_number >= 0 && entry_number < num_entries)
    {
        Shown[entry_number] = False;
        if (menu_widget)
        {
            Widget* childern = NULL;
            int     number   = 0;
            XtVaGetValues(menu_widget, XmNchildren, &childern,
                          XmNnumChildren, &number, NULL);
            if (entry_number > number)
                return;
            if (!childern)
                return;
            if (childern[entry_number] && XtIsManaged(childern[entry_number]))
                XtUnmanageChild(childern[entry_number]);
        }
    }
}

// sbadalya 152167 03-10-2014
void evm_shadow_menu::set_entry_label(int entry_number, const char* label)
{
    if (entry_number >= 0 && entry_number < num_entries)
    {
        if (wname[entry_number] != NULL)
        {
            delete[] wname[entry_number];
            wname[entry_number] = NULL;
        }

        if (label != NULL) // create the space, if required.
        {
            int ll              = strlen(label);
            wname[entry_number] = new char[ll + 1];
            strcpy(wname[entry_number], label);
        }
    }
}

// returns True if a given widget is sensitive
int evm_shadow_menu::is_entry_sensitive(int entry_number)
{
    if (entry_number >= 0 && entry_number < num_entries)
        return (Gray[entry_number]); // do the data structure
    return (False);
}

// sets the toggle state for a given widget
void evm_shadow_menu::set_toggle(int entry_number, int set_state) // added 1-15-93 VG
{
    if (entry_number >= 0 && entry_number < num_entries)
    {
        Set[entry_number] = set_state; // do the data structure 1st
        if (menu_widget)               // go get the offending widget
        {
            Widget* children = NULL;
            int     number   = 0;
            XtVaGetValues(menu_widget, XmNchildren, &children,
                          XmNnumChildren, &number, NULL);
            if (entry_number < 0 || entry_number > number)
                return;
            if (children == NULL)
                return;
            if (children[entry_number] != NULL)
                if (!XmIsToggleButton(children[entry_number]))
                    return;
            XtVaSetValues(children[entry_number],   // widget
                          XmNset, set_state, NULL); // get sens.
        }
    }
}

// returns True if a given toggle widget is "set"
int evm_shadow_menu::is_toggle_set(int entry_number) // added 1-15-93 VG
{
    if (entry_number >= 0 && entry_number < num_entries)
        return (Set[entry_number]); // do the data structure
    return (False);
}

void evm_shadow_menu::menu_entry(int XmVaType, int is_sensitive, int is_set,
                                 int pullright_entry, Pixmap label_pixmap, const char* optname)
{
    if (num_entries < MULTIMENU_ARG_SIZE)
    {
        Entry[num_entries]   = XmVaType;
        Shown[num_entries]   = True;
        Gray[num_entries]    = is_sensitive;
        Set[num_entries]     = is_set;
        Cascade[num_entries] = pullright_entry;
        Pull[num_entries]    = NULL;
        Pix[num_entries]     = label_pixmap;
        if (optname != NULL) // create the space, if required.
        {
            int ll             = strlen(optname);
            wname[num_entries] = new char[ll + 1];
            strcpy(wname[num_entries], optname);
        }
        else
            wname[num_entries] = NULL;
        num_entries++;
    }
}

void evm_shadow_menu::create_menu(Widget parent)
{
    menu_widget = XmCreatePopupMenu(parent, menu_name, NULL, 0); // create menu
    for (int i = 0; i < num_entries; i++)                        // populate it
        build_entry(i, Entry[i], Shown[i], Gray[i], Set[i], Pull[i], Pix[i], wname[i]);
    active_menu = True; // set flag, mulitmenu will manage it
}

int evm_shadow_menu::get_cascade_menu(int entry_number) // 6-14=99 VG
{
    if (entry_number >= 0 && entry_number < num_entries)
        return Cascade[entry_number];
    else
        return -1;
}

int evm_shadow_menu::get_entry(int entry_number) // 6-14=99 VG
{
    if (entry_number >= 0 && entry_number < num_entries)
        return Entry[entry_number];
    else
        return -1;
}

//////////////////////////////////////////////////////////////////////////////////////
//
//                      E V M___M U L I T M E N U
//
//////////////////////////////////////////////////////////////////////////////////////


evm_multimenu::evm_multimenu(Widget parent_widget, int number_of_menus)
    : menus(NULL)
    , dummy(NULL)
{
    EV_ASSERT0(parent_widget != NULL, "evm_multimenu, parent widget = NULL.");
    menus     = new evm_shadow_menu*[number_of_menus]; // array of shadow menus
    num_menus = number_of_menus;                       // note that the # you create with is the
                                                       // number you get for the life of the object.
    current_active  = -2;                              // nobody really active
    creation_parent = parent_widget;
    info_pointer    = NULL;
    for (int i = 0; i < num_menus; i++) // init pointer array 7-23-93 VG
        menus[i] = NULL;
    dummy = new evm_shadow_menu("Default", (XtCallbackProc)dummy_callback, NULL);
    EV_ASSERT0(dummy != NULL, "evm_multimenu, default menu is NULL.");
    dummy->menu_entry(0, False, False, -1, None, NULL);
}

evm_multimenu::~evm_multimenu()
{
    if (menus)
    {
        for (int i = 0; i < num_menus; i++) // de-populate it
        {
            if (menus[i])
                delete menus[i];
            menus[i] = NULL;
        }
        delete[] menus;
    }
    menus = NULL;

    if (dummy)
        delete dummy;
    dummy = NULL;
}

void evm_multimenu::DebugDump()
{
    fprintf(stderr, "DebugDump() for evm_multimenu 0x%tX\n", (uintptr_t)this); // 32_to_64_porting
    fprintf(stderr, "%d menu slots, active menu = %d, info_ptr = 0x%tX\n",
            num_menus, current_active, (uintptr_t)info_pointer); // 32_to_64_porting
    fprintf(stderr, "Creation parent widget = 0x%tX ( %s )\n",
            (uintptr_t)creation_parent, EV_NS(XtName(creation_parent))); // 32_to_64_porting
    for (int i = 0; i < num_menus; i++)
        if (menus[i] == NULL)
            fprintf(stderr, "menu[%d] = NULL\n", i);
        else
        {
            fprintf(stderr, " ----  menu[%d] = 0x%tX\n", i, (uintptr_t)menus[i]); // 32_to_64_porting
            if (menus[i])
                menus[i]->DebugDump();
        }
    fprintf(stderr, " ----  menu[dummy] = 0x%tX\n", (uintptr_t)dummy); // 32_to_64_porting
    if (dummy)
        dummy->DebugDump();
}

void evm_multimenu::popup_menu(int menu_number, XButtonPressedEvent* event, bool forceRemake)
{                                                       // can only have 1 active popup menu at a time... so we'll have to manage this situation
    if (!forceRemake && current_active == menu_number)  //see if they want the last one we created...
    {                                                   // just bring up the last created menu
        evm_shadow_menu* smenu = get_menu(menu_number); //can now be -1
        if (smenu)
        {
            const Widget mmenu = smenu->get_menu_widget();
            XmMenuPosition(mmenu, event);
            XtManageChild(mmenu);
        }
    }
    else
    {
        evm_shadow_menu* oldmenu = get_menu(current_active); // get last menu
        if (oldmenu)
            oldmenu->destroy_menu();                     // and dump it
        evm_shadow_menu* numenu = get_menu(menu_number); // get new menu
        if (numenu)
        {
            re_resolve_pullrights(menu_number);   // 6-14-99 VG to fix dissappearing cascades
            numenu->create_menu(creation_parent); // and install it.
            const Widget xmenu = numenu->get_menu_widget();
            XmMenuPosition(xmenu, event);
            XtManageChild(xmenu);
            current_active = menu_number;
        }
    }
}

void evm_multimenu::add_menu(int menu_number, const char* name, XtCallbackProc callback)
{
    char gen_name[40];
    if (menu_number >= 0 && menu_number < num_menus)
    {
        if (menus[menu_number] != NULL) // dump old, if exists
        {
            delete menus[menu_number];
            menus[menu_number] = NULL;
        }
        if (name == NULL) // make name if none given
        {
            sprintf(gen_name, "Popup%d", menu_number);
            menus[menu_number] = new evm_shadow_menu(gen_name, callback, get_info_pointer());
        }
        else
        {
            menus[menu_number] = new evm_shadow_menu(name, callback, get_info_pointer());
        }
    }
}

void evm_multimenu::remove_menu(int menu_number)
{
    if (menu_number >= 0 && menu_number < num_menus)
    {
        if (menus[menu_number] != NULL)
        {
            if (current_active != menu_number) // if this isn't the current one, then we'll
                                               // destroy it now... otherwise, let the destruction happen
                                               // when we destroy the current one.
            {
                evm_shadow_menu* smenu = get_menu(menu_number);
                if (smenu)
                    smenu->destroy_menu(); // and dump it
            }

            // we always destroy the active one, b/c we need to not have residual widgets hanging around.
            // if the menu we just destroyed is a sub menu of the active, then this is the only way to
            // clear it out.
            if (current_active >= 0)
            { // just bring up the last created menu
                evm_shadow_menu* smenu = get_menu(current_active);
                if (smenu)
                    smenu->destroy_menu(); // and dump it
                current_active = -2;       // resetting to the default value
            }

            // now actually delete the menu we were destined to remove
            delete menus[menu_number];
            menus[menu_number] = NULL;
        }
    }
}


evm_shadow_menu* evm_multimenu::get_menu(int menu_number)
{
    if (menu_number >= 0 && menu_number < num_menus)
        return (menus[menu_number]);
    return dummy;
}

void evm_multimenu::add_menu_entry(int menu_number, int XmVaType, int is_sensitive, int is_set,
                                   int pullright_entry, Pixmap label_pix, const char* optname) // for cascade buttons 9-12-93 VG
{
    evm_shadow_menu* tmenu = get_menu(menu_number);
    if (tmenu)
        tmenu->menu_entry(XmVaType, is_sensitive, is_set, pullright_entry, label_pix, optname);
}

void evm_multimenu::enable_menu_entry(int menu_number, int entry_number)
{
    evm_shadow_menu* tmenu = get_menu(menu_number);
    if (tmenu)
        tmenu->enable_entry(entry_number);
}

void evm_multimenu::disable_menu_entry(int menu_number, int entry_number)
{
    evm_shadow_menu* tmenu = get_menu(menu_number);
    if (tmenu)
        tmenu->disable_entry(entry_number);
}

void evm_multimenu::show_menu_entry(int menu_number, int entry_number)
{
    evm_shadow_menu* tmenu = get_menu(menu_number);
    if (tmenu)
        tmenu->show_entry(entry_number);
}

void evm_multimenu::hide_menu_entry(int menu_number, int entry_number)
{
    evm_shadow_menu* tmenu = get_menu(menu_number);
    if (tmenu)
        tmenu->hide_entry(entry_number);
}

// sbadalya 152167 03-10-2014
void evm_multimenu::set_menu_label(int menu_number, int entry_number, const char* label)
{
    evm_shadow_menu* tmenu = get_menu(menu_number);
    if (tmenu)
        tmenu->set_entry_label(entry_number, label);
}

void evm_multimenu::set_menu_toggle(int menu_number, int entry_number, int set_state)
{
    evm_shadow_menu* tmenu = get_menu(menu_number);
    if (tmenu)
        tmenu->set_toggle(entry_number, set_state);
}

void evm_multimenu::set_info_pointer(XtPointer information) // to get information to callback 9-9-93 VG
{
    info_pointer = information;
}

XtPointer evm_multimenu::get_info_pointer() // 9-9-93 VG
{
    return (info_pointer);
}

void evm_multimenu::re_resolve_pullrights(int target_shadow) // 6-14-99 VG
{
    // this fixes any old pointers for pullright menus which get
    // blasted when the popup is destroyed.
    int              nn = 0, nmax = 0, nmenu = -1;
    evm_shadow_menu* tmenu = get_menu(target_shadow);
    if (tmenu)
    {
        nmax = tmenu->get_num_entries();
        for (nn = 0; nn < nmax; nn++)
        {
            if (tmenu->get_entry(nn) == XmCASCADEBUTTON)
            {
                nmenu = tmenu->get_cascade_menu(nn);
                if (nmenu > -1)
                {
                    tmenu->entry_pullright(nn, menus[nmenu]);
                    re_resolve_pullrights(nmenu); // recurse down too.
                }
            }
        }
    }
}
