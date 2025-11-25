#ifndef _BUTTON_BOX_
#define _BUTTON_BOX_

// Revision History
//
// 99-05-11    alam    Changed addButton() to return the widget id of the
//                     button created
// 97-04-23    sgorin  Added support for non-pushbutton children and a non-
//                     uniform mode where the children maintain their natural
//                     width, instead of the width of the widest child.
// 97-04-12    sgorin  Created

#include <Xm/Form.h>
#include <Xm/PushB.h>


/*
#ifdef CLASSDOC
CLASS NAME    ButtonBox

BASES         None

USES          This class consists of a button box form widget that contains
              pushbutton widgets with labels specified by the caller.  The
              buttons are maintained vertically centered in the box with equal
              spacing between them.  All the buttons have the same width.  This
              geometry is maintained when the button box is resized.

PROPERTIES
    Widget wBox;               // the button box widget
    int numChildren;           // the number of widgets in the box
    WidgetList children;       // array of widgets in the box
    Dimension maxButtonWidth;  // width of the widest button
    Widget defaultButton;      // the default button, if any;


METHODS
    ButtonBox(Widget parent,
                          int num_buttons = 0,
                          char **button_labels = NULL,
                          void *user_data = NULL,
                          XtCallbackProc ActivateCallback = NULL,
                          int start_tag = 0);
    parent           - parent widget for the buttton box
    num_buttons      - the number of buttons to be added
    button_labels    - An array of labels, one per button
    user_data        - user data to be set on the button box and each of
                       its children
    ActivateCallback - the activate callback added to each button
    start_tag        - the tag to be passed as client data to the
                       activate callback for the first button.  The
                       start tag is incremented by one for each button.
    This constructor creates a form widget and pushbutton children.

    void setDefaultButton(int button_num);
    button_num - number of the button to be made the default button.
                 0 sets the current default button, if any, to normal.
    This routine sets the show as default resource on the specified button
    and its Widget id as the default button.
    When the shell's child widget is a sub-class of bulletin board, you can
    set the shell child widget's defaultButton resource to box->defaultButton.
    Then the button will be activated when the user types KActivate (Return)
    when the shell has focus.  An alternative to setting the defaultButton
    resource is to specify defaultButtonActivate() as the XtCallbackProc in
    XtAddCallback() for the default action.  For example:
        XtAddCallback(some_list_widget,
                      XmNdefaultActionCallback,
                      defaultButtonActivate,
                      (XtPointer) box->defaultButton);
    will cause the default button's activate callback to be called when the
    user types KActivate in the list widget.  It will look as if the user
    pressed BSelect on the pushbutton.

    Widget addButton(char* button_label,
                   void* user_data,
                   XtCallbackProc ActivateCallback,
                   XtPointer client_data,
                   bool make_default);
    button_label     - the label for this button
    user_data        - user data to be set on this button
    ActivateCallback - the activate callbakc for this button
    client_data      - client data to be passed to the activate callback
    make_default     - if true set this button default
    Creates a button widget with the specified label and user data.  The button
    is attached on the left to the last button created, if any. The widget
    id of the button is returned.

    void setDefaultButtonSensitive(Boolean state)
    state - the sensitivity state to be set.
    If a default button exists, this routine sets its sensitivity.

EVENTS

EXAMPLE

#endif // CLASSDOC
*/

//  Callback to activate the default button.  It calls the ArmAndActivate
//  action on the button widget passed in as client data.  Pass this routine
//  to XtAddCallback().
void defaultButtonActivate(Widget, XtPointer default_button, XtPointer cbs);


class ButtonBox
    {
    Boolean uniform;
    friend void position_buttons_evh(Widget, XtPointer cd,
                                     XEvent * ev, Boolean *);
    void positionButtons();
    void setChildrenWidth();
    static void deleteButtonBox(Widget, XtPointer me, XtPointer)
        { delete (ButtonBox*) me; }

public:

    // Data
    Widget wBox;               // the button box widget
    int numChildren;           // the number of widgets in the box
    WidgetList children;       // array of widgets in the box
    int children_width;        // width of all the children
    Widget defaultButton;      // the default button, if any;

    // Methods
    ButtonBox(Widget parent,
                          int num_buttons = 0,
                          char **button_labels = NULL,
                          void *user_data = NULL,
                          XtCallbackProc ActivateCallback = NULL,
                          int start_tag = 0);
    ~ButtonBox() {}
    Widget addButton(const char *button_label,
                   void* user_data,
                   XtCallbackProc ActivateCallback,
                   XtPointer client_data,
                   bool make_default = false);
    void addChild(Widget child);
    void setDefaultButton(int button_num);
    void setDefaultButtonSensitive(Boolean state)
    {
    if (defaultButton)
        XtSetSensitive(defaultButton, state);
    }
    };

 #endif // _BUTTON_BOX_
