//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Val Greene
// Module: SjUi_Menus.hxx
// Created: Nov 22, 1995
// Description:
//

#ifndef MULTIMENU_HXX
#define MULTIMENU_HXX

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
// 3-29-93 VG added argument to support cascade-menu buttons in menus.
// 3-30-93 VG added pullright class to support pull right menus elegantly.
// 6-9-99  VG  handle condition where no menu has been defined, and tool
//             locks up NOT spawning a popup. LTXun04867
// char *SCCS = "%Z% %G% %I% %M% LTX";

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif
#ifndef _Xm_h
#endif
#ifndef _XmRowColumn_h
#endif
#ifndef _XmToggle_h
#endif
#ifndef _XmSeparator_h
#endif
#ifndef _XmCascadeBG_h
#endif
#ifndef _XmCascadeB_h
#endif
#ifndef _XmLabel_h
#endif
#ifndef _XmPButton_h
#endif

#define MENU_BUFFER_SIZE 128
#define MENU_ARG_SIZE 12
#define MULTIMENU_DEFAULT -1

class evm_menu
{
   protected :

     Widget menu_widget;
     char *menu_name;
     XtCallbackProc menu_callback_pointer;

   public :

    // creation methods 

     evm_menu ( const char* name );  // constructor
     virtual ~evm_menu();      // destructor
     void menu_entry (
       int XmVaType,            // type of widget as the menu entry
       int is_sensitive = True, // is widget initialized sensitive 
       int is_set = False,      // is widget initialized set ( for toggle buttons )
       Widget subMenuId = NULL  // widget id for pulldown menu 3-29-93 VG
   );     

     // using methods  
     Widget get_menu_widget();
     Widget get_entry_widget ( int entry_number ); 
         // get a widget in the menu.
};


class evm_popup : public evm_menu
{
   public :
     evm_popup ( Widget parent, const char* name = NULL, 
          XtCallbackProc menu_callback = NULL, int radioBehavior = False  );
     virtual ~evm_popup();
     void popup_menu ( XButtonPressedEvent *event ); 
        // popup the menu on request.
};


class evm_pulldown : public evm_menu
{
   private :
     Widget cascade_widget;
   public :
    evm_pulldown ( Widget parent, char* name = NULL, 
        XtCallbackProc menu_callback = NULL, int radioBehavior = False  );
    virtual ~evm_pulldown();
        // signal menu bar that this should be the help menu
};

class evm_pullright : public evm_menu
{
   public :
    evm_pullright ( Widget parent, char* name = NULL,
         XtCallbackProc menu_callback = NULL, int radioBehavior = False  );
    virtual ~evm_pullright();
};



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
//
// char *SCCS = "@(#) 8/3/94 8.6 evm_multimenu.hxx LTX";

#ifndef _XtIntrinsic_h
#endif
#ifndef _Xm_h
#endif
#ifndef _XmRowColumn_h
#endif
#ifndef _XmToggle_h
#endif
#ifndef _XmSeparator_h
#endif
#ifndef _XmCascadeB_h
#endif
#ifndef _XmLabel_h
#endif
#ifndef _XmPButton_h
#endif

#define MULTIMENU_ARG_SIZE 30

// This function is to be called on the widget passed thru
// the menu entry callback. It will return the XtPointer
// that holds application information. It uses the userData
// resource of the widget that is passed, whereas the Client
// data field of the callback holds the entry number of the
// selected widget. 9-9-93 VG
XtPointer evm_get_info_pointer ( Widget entry_widget );

class evm_shadow_menu
{
   protected :

     Widget menu_widget;   // when active the created menu's widget
     char *menu_name;      // name of the menu
     XtCallbackProc menu_callback_pointer;
     int Entry[MULTIMENU_ARG_SIZE];  //array of menu entries widget type
     int Gray[MULTIMENU_ARG_SIZE];  // array of menu entries sensitives
     int Set[MULTIMENU_ARG_SIZE]; // array of menu entries sets
     Pixmap Pix[MULTIMENU_ARG_SIZE]; // array of pixmaps for buttons
     evm_shadow_menu *Pull[MULTIMENU_ARG_SIZE]; // array of shadow Menu pointers
     int Cascade[MULTIMENU_ARG_SIZE]; // array of indexes to other menus FOR BUILDING! 6-14-99
     int num_entries;  // how many entries defined in the menu
     int active_menu;  // flag for current created menu.
     void build_entry ( int entry_number, int wtype, int gray, int set,
            evm_shadow_menu *pullright_menu, Pixmap pix );
        // called in create_menu()
     XtPointer local_info_pointer;   // 9-9-93 VG

   public :
				   
    // creation methods 

     evm_shadow_menu ( const char* name, XtCallbackProc callback=NULL, XtPointer info = NULL );
     virtual ~evm_shadow_menu();      // destructor
     void menu_entry (
       int XmVaType,  // type of widget as the menu entry,
                      // see p770, bluebook, leave off the "Va" prefix.
       int is_sensitive = True, // is widget initialized sensitive 
       int is_set = False,  // is widget initialized set ( for toggle buttons )
       int pullright_entry = -1,  // set to the menu number of the wanted menu
       Pixmap label_pixmap = None
    );     

     // usage methods  

     int get_num_entries ();
     void  set_active ( int value );
     int get_active ();
     void set_callback ( XtCallbackProc callback );
     Widget get_menu_widget();  // returns widget, or NULL if inactive
     void enable_entry ( int entry_number );  
         // enable an entry in the menu.
     void disable_entry ( int entry_number ); 
         // disable an entry in the menu.
     int is_entry_sensitive ( int entry_number ); 
        // check an entry's sensitivy
     void set_toggle ( int entry_number, int set_state=True );
     int is_toggle_set ( int entry_number ); 
     void create_menu ( Widget parent );
     void destroy_menu ();
     void DebugDump();
     void create_pullright ( Widget parent ); // casade button support 9-12-93 VG

     void entry_pullright ( int entry_number, evm_shadow_menu *menu_ref ); // 8-3-94 VG
     int get_cascade_menu ( int entry_number ); // 6-14-99 VG
     int get_entry ( int entry_number ); // 6-14-99 VG
};


class evm_multimenu 
{
   protected :

    evm_shadow_menu *dummy; // LTXun04867 Tools hang if clicked too fast ( Task 7432 )
    evm_shadow_menu **menus;  // array of shadow menus
    int num_menus;
    int current_active;
    Widget creation_parent;
    XtPointer info_pointer; // added 9-9-93 VG to get a pointer to the end callback

   public :
 
     evm_multimenu ( Widget parent_widget, int number_of_menus );
     ~evm_multimenu();
     evm_shadow_menu *get_menu ( int menu_number );

     void popup_menu ( int menu_number, XButtonPressedEvent *event ); 

     void remove_menu ( int menu_number );
     void add_menu ( int menu_number, const char* name=NULL, XtCallbackProc callback=NULL );

     // menu access methods
     void add_menu_entry ( int menu_number,
           int XmVaType,  // type of widget as the menu entry,
                          // see p770, bluebook, leave off the "Va" prefix.
           int is_sensitive = True, // is widget initialized sensitive 
           int is_set = False, // is widget initialized set ( for toggle buttons )
           int pullright_menu = -1, // changed to menu number 6-15-99 VG
           Pixmap label_pix = None
        ); 
     void set_menu_callback ( int menu_number, XtCallbackProc callback );
     void enable_menu_entry ( int menu_number, int entry_number );  
     void disable_menu_entry ( int menu_number, int entry_number ); 
     void set_menu_toggle (  int menu_number, int entry_number, int set_state=True );
     int menu_entry_sensitive ( int menu_number, int entry_number ); 
     int menu_toggle_set ( int menu_number, int entry_number ); 
     void DebugDump();

     void set_info_pointer ( XtPointer information ); // to get information to callback
     XtPointer get_info_pointer ();                   // 9-9-93 VG  

     void re_resolve_pullrights(  int target_shadow ); // LTXun04867

};

#endif





