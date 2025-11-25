//  This object creates an "open menu", meaning the contents of the menu
// are accessable, and changable at run time. The "simple" menus are easy
// to create, but once created, are opaque to the programmer, all you can
// do is use them and call their one callback. What this object will do is
// to provide similiar functionality, but also give the programmer options
// such as graying out options or getting access to the entry widgets.
// started 1-11-93 VG
// 1-12-93 VG Added open_popup and open_pulldown derived classes.
// 1-15-93 VG added set_toggle() and is_toggle_set() methods
// 2-4-93  VG changed syntax of create entry statements for apps-defaults
// 7-17-93 VG start multimenu concept for OD ports
// 9-9-93  VG added local_pointer support, to aid highly integrated apps.
// 9-12-93 VG ( somewhat elegant ) cascade button support
// 6-9-99 VG  handle condition where no menu has been defined, and tool
//             locks up NOT spawning a popup. LTXun04867
// 5-21-00 YUX Added functionality to show/hide a menu item
//

#ifndef EVM_MULTIMENU_HXX
#define EVM_MULTIMENU_HXX

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmRowColumn_h
#include <Xm/RowColumn.h>
#endif
#ifndef _XmToggle_h
#include <Xm/ToggleB.h>
#endif
#ifndef _XmSeparator_h
#include <Xm/Separator.h>
#endif
#ifndef _XmCascadeB_h
#include <Xm/CascadeB.h>
#endif
#ifndef _XmLabel_h
#include <Xm/Label.h>
#endif
#ifndef _XmPButton_h
#include <Xm/PushB.h>
#endif
#ifndef DO_SAUILIB
#ifndef PRIMITIVES_H // for EV_ASSERTn
#endif
#else
#endif

#define MULTIMENU_ARG_SIZE 30
#define MULTIMENU_DEFAULT -1
// This function is to be called on the widget passed thru
// the menu entry callback. It will return the XtPointer
// that holds application information. It uses the userData
// resource of the widget that is passed, whereas the Client
// data field of the callback holds the entry number of the
// selected widget. 9-9-93 VG
XtPointer evm_get_info_pointer(Widget entry_widget);

class evm_shadow_menu
{
protected:
    Widget           menu_widget; // when active the created menu's widget
    char*            menu_name;   // name of the menu
    XtCallbackProc   menu_callback_pointer;
    int              Entry[MULTIMENU_ARG_SIZE];   //array of menu entries widget type
    int              Shown[MULTIMENU_ARG_SIZE];   // array of menu entries managed
    int              Gray[MULTIMENU_ARG_SIZE];    // array of menu entries sensitives
    int              Set[MULTIMENU_ARG_SIZE];     // array of menu entries sets
    Pixmap           Pix[MULTIMENU_ARG_SIZE];     // array of pixmaps for buttons
    evm_shadow_menu* Pull[MULTIMENU_ARG_SIZE];    // array of shadow Menu pointers
    int              Cascade[MULTIMENU_ARG_SIZE]; // array of indexes to other menus FOR BUILDING! 6-14-99
    char*            wname[MULTIMENU_ARG_SIZE];   // LTXun13600 hardwaretool menu is broken 10-10-00 VG
    int              num_entries;                 // how many entries defined in the menu
    int              active_menu;                 // flag for current created menu.
    void             build_entry(int entry_number, int wtype, int shown, int gray, int set,
                                 evm_shadow_menu* pullright_menu, Pixmap pix, char* oname); // called in create_menu()
    XtPointer        local_info_pointer;                                                    // 9-9-93 VG

public:
    // creation methods

    evm_shadow_menu(const char* name, XtCallbackProc callback = NULL, XtPointer info = NULL);
    virtual ~evm_shadow_menu(); // destructor
    void menu_entry(
        int XmVaType,                        // type of widget as the menu entry,
                                             // see p770, bluebook, leave off the "Va" prefix.
        int         is_sensitive    = True,  // is widget initialized sensitive
        int         is_set          = False, // is widget initialized set ( for toggle buttons )
        int         pullright_entry = -1,    // for cascade buttons 9-12-93 VG
        Pixmap      label_pixmap    = 0,
        const char* optname         = NULL);
    // usage methods

    int          get_num_entries();
    void         set_active(int value);
    int          get_active();
    void         set_entry_label(int entry_number, const char* label); // sbadalya 152167 03-10-2014
    void         show_entry(int entry_number);
    void         hide_entry(int entry_number);
    void         set_callback(XtCallbackProc callback);
    const Widget get_menu_widget(); // returns widget, or NULL if inactive
    void         enable_entry(int entry_number);
    // enable an entry in the menu.
    void disable_entry(int entry_number);
    // disable an entry in the menu.
    int is_entry_sensitive(int entry_number);
    // check an entry's sensitivy
    void      set_toggle(int entry_number, int set_state = True);
    int       is_toggle_set(int entry_number);
    void      create_menu(Widget parent);
    void      destroy_menu();
    void      DebugDump();
    void      set_local_info_pointer(XtPointer information);                // to get information to callback
    XtPointer get_local_info_pointer();                                     // 9-9-93 VG
    void      create_pullright(Widget parent);                              // casade button support 9-12-93 VG
    void      entry_pullright(int entry_number, evm_shadow_menu* menu_ref); // 8-3-94 VG

    int get_cascade_menu(int entry_number); // 6-14-99 VG
    int get_entry(int entry_number);        // 6-14-99 VG
};


class evm_multimenu
{
protected:
    evm_shadow_menu*  dummy; // LTXun04867 Tools hang if clicked too fast ( Task 7432 )
    evm_shadow_menu** menus; // array of shadow menus
    int               num_menus;
    int               current_active;
    Widget            creation_parent;
    XtPointer         info_pointer; // added 9-9-93 VG to get a pointer to the end callback

public:
    evm_multimenu(Widget parent_widget, int number_of_menus);
    ~evm_multimenu();
    evm_shadow_menu* get_menu(int menu_number);

    void popup_menu(int menu_number, XButtonPressedEvent* event, bool forceRemake = false);
    void remove_menu(int menu_number);
    void add_menu(int menu_number, const char* name = NULL, XtCallbackProc callback = NULL);

    // menu access methods
    void add_menu_entry(int menu_number,
                        int XmVaType,                       // type of widget as the menu entry,
                                                            // see p770, bluebook, leave off the "Va" prefix.
                        int         is_sensitive   = True,  // is widget initialized sensitive
                        int         is_set         = False, // is widget initialized set ( for toggle buttons )
                        int         pullright_menu = -1,    // for cascade buttons 9-12-93 VG
                        Pixmap      label_pix      = 0,
                        const char* optname        = NULL);

    void set_menu_callback(int menu_number, XtCallbackProc callback);
    void enable_menu_entry(int menu_number, int entry_number);
    void disable_menu_entry(int menu_number, int entry_number);
    void show_menu_entry(int menu_number, int entry_number);
    void hide_menu_entry(int menu_number, int entry_number);
    void set_menu_label(int menu_number, int entry_number, const char* label); // sbadalya 152167 03-10-2014
    void set_menu_toggle(int menu_number, int entry_number, int set_state = True);
    int  menu_entry_sensitive(int menu_number, int entry_number);
    int  menu_toggle_set(int menu_number, int entry_number);
    void DebugDump();

    void      set_info_pointer(XtPointer information);                                            // to get information to callback
    XtPointer get_info_pointer();                                                                 // 9-9-93 VG
    void      pullright_menu_entry(int menu_number, int entry_number, evm_shadow_menu* menu_ref); // 8-3-94 VG
    void      re_resolve_pullrights(int target_shadow);
};

#endif
