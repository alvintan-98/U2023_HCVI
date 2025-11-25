//
//  special_option.hxx
//

//  Revision History:
//
//  96-11-06    shm    Created.
// 

#ifndef SPECIAL_OPTION_HXX
#define SPECIAL_OPTION_HXX

#include "include/interface.hxx"
#include "include/tkn.h"

//
//   class OPTION_BUTTON
//
//   Class to create option menu items.
//
class OPTION_BUTTON
{
private:
    Widget       optWidget;
    TEXT*        function;
    TEXT*        value;

public:
      OPTION_BUTTON(Widget parent, INTERFACE *interface,
			       TEXT *label, TEXT *funct, TEXT *val);
       ~OPTION_BUTTON();
    INTERFACE*   parent_interface;
    //returns the push button widget id for the item in the menu
    Widget       getWidget() {return this->optWidget; };
    //returns the syntax value for the item
    TEXT         *getValue() {return this->value; };
    //returns the function that the item is supposed to do
    TEXT         *getFunction() {return this->function; }; 

    //sets the value and whole function
    void setValue(TEXT *val);
    void setFunction(TEXT *whole_function);
};   



//
//  class SPECIAL_OPTION
//
//  Class to create option menus on the panel, where the contents of the
//  menu (the items) and their functions and assosiated values are given
//  by the caller tool.
//
class SPECIAL_OPTION
{
public:
       SPECIAL_OPTION(INTERFACE* if_ptr, Widget parent, TEXT* label, TEXT* arg);
        ~SPECIAL_OPTION();
    INT           num_options;
    //returns the name of the option menu
    TEXT*         getName() {return name;};
    //returns the syntax value  for the menu item that requested by its index
    TEXT*         getValue(INT i) {return opt_buttons[i]->getValue(); };
    //returns the pulldown menu widget id of this instance
    Widget        getMenuId() {return specMenu;};
    //returns the option menu widget id 
    Widget        getOptionId() {return specOption;};
    //returns the widget id of the menu item requested by its index
    Widget        getWidgetId(INT i) {return opt_buttons[i]->getWidget(); };

    //returns the option button requested by its index
    OPTION_BUTTON* getOptionButton(INT i) {return opt_buttons[i];};
    
private:
    Widget           specMenu;
    Widget           specOption;  
    TEXT*            name;
    OPTION_BUTTON*   opt_buttons[20]; 
};    

#endif   //  SPECIAL_OPTION_HXX
