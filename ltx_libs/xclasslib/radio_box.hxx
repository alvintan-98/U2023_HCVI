//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Steve Gorin
// radio_box.hxx  --  
//
//
// Revision History:
//
// 99-05-07  Shah Alam  Added resetAllToggles()
//
//////////////////////////////////////////////////////////////////////
#ifndef RADIO_BOX_HXX
#define RADIO_BOX_HXX

#include <Xm/RowColumn.h>

/*
#ifdef CLASSDOC
CLASS NAME    RadioBox
    
BASES         None
    
USES          This class consists of a row-column widget configured as a
              simple radio box. It contains toggle button widgets with labels
              specified by the caller.  The buttons are displayed vertically
              or horizontally as specified. The initial selection is specified
              in the call. The call can specify its own callback or use the
              class default, which saves the user's selection.

PROPERTIES    
    Widget wRadio              // the radio box widget
    int numToggles             // the number of toggles in the radio box
    WidgetList toggles         // array of widgets in the box
    
    
METHODS
     RadioBox(Widget parent,
                         int button_count,
                         char **button_labels,
                         int* initial_choice,
                         Boolean vertical = False;
                         XtCallbackProc RadioBoxCallback = NULL,
                         XtPointer client_data = NULL);
    parent           - parent widget for the radio box
    num_buttons      - the number of buttons to be added
    button_labels    - An array of labels, one per button
    initial_choice   - points to the location that contains the index of
                       the toggle to be set
    vertical         - True to align the buttons vertically; otherwise, they
                       are aligned horizontally.
    RadioBoxCallback - the value changed callback added to each button
    client_data      - passed to RadioBoxCallback

    Widget toggle(int toggle);
    toggle - index of the toggle widget to be returned (0 is the first one).
    This routine returns the Widget id of the specified toogle button.

    void resetToggles(int selected_toggle)
    selected_toggle - index of the toggle widget to be set (0 is the first one).
    This routine sets the XmNset resource of the selected toggle to True and
    the other toggles to False.

    void resetAllToggles()
    This routine sets the XmNset resources of all of the  toggles to False

    void notifyProc(void (*func)(XtPointer), XtPointer cd);
    func() - function called when the selected toggle changes
    cd     - client data passed to func()
    This routine saves func() and cd. The class default callback calls func()
    after it stores the new choice.
    
EVENTS
                
EXAMPLE
                        
#endif // CLASSDOC
*/

class RadioBox
    {
        int numToggles;     // the number of toggles in the radio box
        WidgetList toggles; // array of widgets in the box
        int *which;         // ponter to selected_toggle;
        void (*notify_proc)(XtPointer);
        XtPointer notify_cd;
        friend void radio_box_callback(Widget widget, XtPointer,
                                       XmToggleButtonCallbackStruct* state);
        friend void delete_rb(Widget, RadioBox* rb, XtPointer);
public:

        Widget wRadio;      // the button box widget

        RadioBox(Widget parent,
                 int button_count,
                 char** button_labels,
                 int* initial_choice,
                 Boolean vertical = False,
                 XtCallbackProc RadioBoxCallback = NULL,
                 XtPointer client_data = NULL);
        ~RadioBox() {};
        Widget toggle(int toggle);
        void resetToggles(int selected_toggle);
        void notifyProc(void (*func)(XtPointer), XtPointer cd)
        {
            notify_proc = func;
            notify_cd = cd;
        }
};

// Friend doesn't constitute a declaration in the new compiler.
void radio_box_callback(Widget widget, XtPointer,
                               XmToggleButtonCallbackStruct* state);
void delete_rb(Widget, RadioBox* rb, XtPointer);

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

