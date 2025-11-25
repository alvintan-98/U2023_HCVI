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
// 3-30-93 VG added pullright class to support pull right menus elegantly.
//

#ifndef EVM_MENU_HXX
#include <evm_menu.hxx>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <stdlib.h>
#include <Xm/CascadeB.h>
#include <stdio.h>
#endif
#ifndef DO_SAUILIB
#include <tr_typedefs.h>
#else
#include <SaUi_Utility.hxx>
#endif

evm_menu::evm_menu ( const char* name )
{
   if ( name == NULL )  // didnt name it, create a dummy name
   {
     menu_name = new char[8];
     strcpy ( menu_name,"_menu");
   } 
   else  // cache name 
   {
     int len = strlen ( name );
     menu_name = new char[len+1];
     strcpy ( menu_name,name );
   }
}

evm_menu::~evm_menu()
{
    delete menu_name;  // dump cached name
    menu_name = NULL;
    menu_callback_pointer = NULL;
}

evm_popup::evm_popup ( Widget parent, const char* name, 
   XtCallbackProc menu_callback, int radioBehavior )
     : evm_menu ( name ) 
{
  Arg wargs[1];
  menu_callback_pointer = menu_callback;  // cache callback
  XtSetArg ( wargs[0], XmNradioBehavior, radioBehavior ); 
  menu_widget = XmCreatePopupMenu ( parent,(char*)name, wargs, 1 );
}

evm_popup::~evm_popup()
{
    XtUnrealizeWidget ( menu_widget ); // dump parent
    menu_widget = NULL;
}

evm_pulldown::evm_pulldown( Widget parent, const char* name, 
   XtCallbackProc menu_callback, int radioBehavior )
     : evm_menu (  name )
{
   Arg wargs[1];
   char cascade_name[MENU_BUFFER_SIZE];
   sprintf ( cascade_name, "%s_cascade", EV_NS(name) );
   menu_callback_pointer = menu_callback;   // cache callback
   XtSetArg ( wargs[0], XmNradioBehavior, radioBehavior ); 
   menu_widget = XmCreatePulldownMenu ( parent, (String)name, wargs, 1 );
   cascade_widget = XtVaCreateManagedWidget( cascade_name, 
      xmCascadeButtonWidgetClass, parent,
      XmNsubMenuId, menu_widget,
      NULL);
}

evm_pulldown::~evm_pulldown()
{
    XtUnrealizeWidget ( menu_widget );    // dump parent
    XtUnrealizeWidget ( cascade_widget ); // dump parent
    menu_widget = NULL;
    cascade_widget = NULL;
}

evm_pullright::evm_pullright( Widget parent, const char* name, 
   XtCallbackProc menu_callback, int radioBehavior )
     : evm_menu (  name )
{
   Arg wargs[1];
   menu_callback_pointer = menu_callback;   // cache callback
   XtSetArg ( wargs[0], XmNradioBehavior, radioBehavior ); 
   menu_widget = XmCreatePulldownMenu ( parent, (String)name, wargs, 1 );
}

evm_pullright::~evm_pullright()
{
    XtUnrealizeWidget ( menu_widget );    // dump parent
    menu_widget = NULL;
}

const Widget evm_menu::get_menu_widget()
{
   return menu_widget;
}

void evm_menu::menu_entry 
(
   int XmVaType, // type of  menu entry widget, see p770, bluebook, leave off "Va"
   int is_sensitive,  // is widget initialized sensitive 
   int is_set,        // is widget initialized set ( if avaliable )
   Widget subMenuId   // widget id for pulldown menu 3-29-93 VG
)     
{
  Arg wargs[MENU_ARG_SIZE];
  int num_args = 0;
  char local_name[MENU_BUFFER_SIZE];
  int location = 0;
  Widget entry = NULL;

  // get number of children in pulldown menu ...
  XtVaGetValues ( menu_widget, XmNnumChildren, &location, NULL );
 
  // generate widget name as menuname_entryN
  sprintf ( local_name, "%s_entry%d", EV_NS(menu_name), location );
  switch ( XmVaType )
  {
    case XmSEPARATOR :
      entry = XmCreateSeparator ( menu_widget, local_name, wargs, num_args ); 
      break;
    case XmTITLE :
      entry = XmCreateLabel( menu_widget, local_name, wargs, num_args );
      break;
    case XmPUSHBUTTON: 
      XtSetArg ( wargs[num_args], XmNsensitive, is_sensitive );  num_args++;
      entry = XmCreatePushButton ( menu_widget, local_name, wargs, num_args); 
      if ( menu_callback_pointer != NULL )
        XtAddCallback ( entry, XmNactivateCallback,
          (XtCallbackProc)menu_callback_pointer,  reinterpret_cast<XtPointer>(location));
      break;
    case XmCHECKBUTTON:
      XtSetArg ( wargs[num_args], XmNsensitive, is_sensitive );  num_args++;
      XtSetArg ( wargs[num_args], XmNset, is_set );  num_args++;
      XtSetArg ( wargs[num_args], XmNindicatorType, XmN_OF_MANY );
      num_args++;
      entry = XmCreateToggleButton ( menu_widget, local_name,
         wargs, num_args ); 
      if ( menu_callback_pointer != NULL )
         XtAddCallback ( entry, XmNvalueChangedCallback,
           (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(location));
       break;
    case XmRADIOBUTTON:
      XtSetArg ( wargs[num_args], XmNsensitive, is_sensitive ); num_args++;
      XtSetArg ( wargs[num_args], XmNset, is_set );  num_args++;
      XtSetArg ( wargs[num_args], XmNindicatorType, XmONE_OF_MANY );
      num_args++;
      entry = XmCreateToggleButton ( menu_widget, local_name,
         wargs, num_args ); 
       if ( menu_callback_pointer != NULL )
         XtAddCallback ( entry, XmNvalueChangedCallback,
           (XtCallbackProc)menu_callback_pointer, reinterpret_cast<XtPointer>(location));
      break;
     case XmCASCADEBUTTON: // added cascade-menu 3-29-93 VG
      XtSetArg ( wargs[num_args], XmNsensitive, is_sensitive ); num_args++;
      XtSetArg ( wargs[num_args], XmNsubMenuId, subMenuId );  num_args++;
      entry = XmCreateCascadeButton ( menu_widget, local_name,
         wargs, num_args ); 
    default :
      break;
  }
  if ( entry != NULL ) XtManageChild ( entry );
}

// returns a widget for a given location
const Widget evm_menu::get_entry_widget ( int entry_number )
{
   Widget *children = NULL;
   int number = 0;

   XtVaGetValues ( menu_widget, XmNchildren, &children,
       XmNnumChildren, &number, NULL );
   if ( entry_number < 0 || entry_number > number ) return NULL;
   if ( children == NULL ) return NULL;
   if ( children[entry_number] != NULL )
      return children[entry_number];
   return NULL;
}

// makes a popup menu appear a user request
void evm_popup::popup_menu ( XButtonPressedEvent *event )
{
   XmMenuPosition( menu_widget, event);
   XtManageChild( menu_widget );
}
