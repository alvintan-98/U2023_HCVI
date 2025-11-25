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

#ifndef EVM_MENU_HXX
#define EVM_MENU_HXX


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
     const Widget get_menu_widget();
     int match_entry_string ( const char *string );
     const Widget get_entry_widget ( int entry_number ); 
         // get a widget in the menu.
     int is_entry_sensitive ( int entry_number ); 
        // check an entry's sensitivy
     void set_toggle ( int entry_number, int set_state );  // added 1-15-93 VG
     int is_toggle_set ( int entry_number );   // added 1-15-93 VG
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
    evm_pulldown ( Widget parent, const char* name = NULL, 
        XtCallbackProc menu_callback = NULL, int radioBehavior = False  );
    virtual ~evm_pulldown();
    
        // signal menu bar that this should be the help menu
    const Widget get_cascade_widget();  // return cascade button widget
};

class evm_pullright : public evm_menu
{
   public :
    evm_pullright ( Widget parent, const char* name = NULL,
         XtCallbackProc menu_callback = NULL, int radioBehavior = False  );
    virtual ~evm_pullright();
};

#endif



