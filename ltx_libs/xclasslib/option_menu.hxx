//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// Author: Mark Zimarowski
// option_menu.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef OPTION_MENU_HXX
#define OPTION_MENU_HXX

#include <Xm/RowColumn.h>

/*
#ifdef CLASSDOC
CLASS NAME    OptionMenu
    
BASES         None
    
USES          This class consists of a row-column widget configured as an
              option_menu. It contains a pulldown menu widget with push button
              gadgets with labels specified by the caller.  The menu label is
              displayed vertically (above the pulldown menu) or horizontally
              (to the left), as specified.  The initial selection is specified
              in the call to the constructor. The calling program can specify
              its own callback or use the class default, which saves the
              user's selection and updates the int variable passed in as the
              initial choice.

PROPERTIES    
    Widget wOptionMenu         // the option menu widget
    int numOptions             // the number of items in the menu
    WidgetList options         // array of button widgets in the menu
    
    
METHODS
     OptionMenu(Widget parent,
                           char *label,
                           int option_count,
                           char **option_labels,
                           int* initial_choice,
                           Boolean vertical = False;
                           XtCallbackProc OptionMenuCallback = NULL,
                           XtPointer client_data = NULL);
        parent               - parent widget for the option menu
        label                - The menu label
        option_count         - the number of menu items to be added
        option_labels        - An array of labels, one per menu item
        initial_choice       - points to the location that contains the index of
                               the option to be set
        vertical             - True to display the menu label above the pulldown
                               menu, otherwise it will be displayed to the left.
        OptionMenuCallback   - the value-changed callback added to each button
        client_data          - passed to OptionMenuCallback

    Widget option(int option);
        option - index of the option button widget to be returned
                 (indices start at 0)
        This routine returns the Widget id of the specified option button.

    void setOption(int selected_option)
        selected_option - index of the option button widget to be set
        This routine sets the XmNmenuHistory resource to the selected menu
        button widget.

    void notifyProc(void (*func)(XtPointer), XtPointer cd);
        func() - function called when the selected toggle changes
        cd     - client data passed to func()
        This routine saves func() and cd. The class default callback calls
        func() after it stores the new choice.
    
EVENTS
                
EXAMPLE
                        
#endif // CLASSDOC */

class OptionMenu
    {
        int numOptions;     // the number of options in the menu
        WidgetList options; // array of option button widgets in the menu
        int *which;         // pointer to selected_option;
        void (*notify_proc)(XtPointer);
        XtPointer notify_cd;
        friend void option_menu_callback(Widget widget, XtPointer,
                                         XmPushButtonCallbackStruct* state);
        friend void delete_om(Widget, OptionMenu* om, XtPointer);
public:

        Widget wOptionMenu;      // the option menu widget

        OptionMenu(Widget parent,
                   char *label,
                   int option_count,
                   char **option_labels,
                   int *initial_choice,
                   Boolean vertical = False,
                   XtCallbackProc OptionMenuCallback = NULL,
                   XtPointer client_data = NULL);

        ~OptionMenu();

        void notifyProc(void (*func)(XtPointer), XtPointer cd)
        {
            notify_proc = func;
            notify_cd = cd;
        }
};

// Friend doesn't constitute a declaration in the new compiler.
void option_menu_callback(Widget widget, XtPointer,
                                 XmPushButtonCallbackStruct* state);
void delete_om(Widget, OptionMenu* om, XtPointer);

#endif


