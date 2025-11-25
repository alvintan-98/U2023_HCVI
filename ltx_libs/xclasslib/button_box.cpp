//  Revision History
//
//  99-05-11    alam    Changed addButton() to return the widget id of the
//                     button created
//  97-04-26    sgorin  Add left, right, and bottom offsets, so shadows show.
//  97-04-23    sgorin  Added support for non-pushbutton children and a non-
//                      uniform mode where the children maintain their natural
//                      width, instead of the width of the widest child.
//  97-04-12    sgorin  Created


#include "include/button_box.hxx"


//-h- void defaultButtonActivate(Widget,
//                               XtPointer default_button, XtPointer cbs)
//
//       default_button - button widget to activate
//       cbs            - XmAnyCallbackStruct*
//
//  Callback to activate the default button.  It calls the ArmAndActivate
//  action on the button widget passed in as client data.  Pass this routine
//  to XtAddCallback().
//
void defaultButtonActivate(Widget, XtPointer default_button, XtPointer cbs)
    {
    if (default_button && XtIsSensitive((Widget) default_button))
        XtCallActionProc((Widget)default_button,
                         "ArmAndActivate",
                         ((XmAnyCallbackStruct*)cbs)->event,
                         NULL, 0);
    }


//-h- void ButtonBox::setDefaultButton(int button_num)
//
//       button_num - number of the button to be made the default button.
//                    0 sets the current default button, if any, to normal.
//
//  This routine sets the show as default resource on the specified button
//  and its Widget id as the default button.
//  When the shell's child widget is a sub-class of bulletin board, you can
//  set the shell child widget's defaultButton resource to box->defaultButton.
//  Then the button will be activated when the user types KActivate (Return)
//  when the shell has focus.  An alternative to setting the defaultButton
//  resource is to specify defaultButtonActivate() as the XtCallbackProc in
//  XtAddCallback() for the default action.  For example:
//      XtAddCallback(some_list_widget,
//                    XmNdefaultActionCallback,
//                    defaultButtonActivate,
//                    (XtPointer) box->defaultButton);
//  will cause the default button's activate callback to be called when the
//  user types KActivate in the list widget.  It will look as if the user
//  pressed BSelect on the pushbutton.
//
void ButtonBox::setDefaultButton(int button_num)
    {
    if (defaultButton)
        XtVaSetValues(defaultButton,
                      XmNshowAsDefault, False,
                      NULL);

    if ((button_num < 1) || (button_num > numChildren))
        {
        defaultButton = 0;
        return;
        }

    defaultButton = children[button_num-1];
    XtVaSetValues(defaultButton,
                  XmNshowAsDefault, True,
                  NULL);
    }


//-h- void ButtonBox::setButtonsWidth()
//
// This routine sets the width of all the buttons to the width of the widest
// button.  It also sets the top and bottom offsets on all the buttons, so
// that they are vertically centered within the button box.
//
void ButtonBox::setChildrenWidth()
    {
    int i, offset;
    Dimension box_height, child_width;
    XtWidgetGeometry  pref_geo;
    int max_child_width = 0;

    children_width = 0;
    XtQueryGeometry(wBox, NULL, &pref_geo);
    box_height = pref_geo.height;

    // update numChildren and children list here to be sure
    XtVaGetValues(wBox,
                  XmNnumChildren, &numChildren,
                  XmNchildren, &children,
                  NULL);
    
    for (i = 0; i < numChildren; i++)
        {
        XtVaGetValues(children[i],
                      XmNwidth, &child_width,
                      NULL);
        if (uniform && (child_width > max_child_width))
            max_child_width = child_width;
        else
            children_width += child_width;

        XtQueryGeometry(children[i], NULL, &pref_geo);
        offset = (box_height-pref_geo.height)/2;
        if (offset > 0)
            XtVaSetValues(children[i],
                          XmNtopOffset, offset,
                          XmNbottomOffset, offset,
                          NULL);
        }

    if (!uniform)
        return;

    for (i = 0; i < numChildren; i++)
        XtVaSetValues(children[i], XmNwidth, max_child_width, NULL);

    children_width = numChildren * max_child_width;
    }

//-h- void ButtonBox::positionButtons()
// Sets the width of each button equal to the width of the widest button,
// centers each button vertically within the button box. and sets equal spacing
// between the buttons.
void ButtonBox::positionButtons()
    {
    setChildrenWidth();

    Dimension width;
    XtVaGetValues(wBox,
                  XmNwidth, &width,
                  NULL);

    int h_spacing;

    if ((h_spacing = ((int) width - children_width) / (numChildren + 1)) < 0)
        h_spacing = 0;
    XtVaSetValues(wBox,
                  XmNhorizontalSpacing, h_spacing,
                  NULL);
    }

//-h- void position_buttons_evh(Widget, XtPointer cd, XEvent* ev, Boolean*)
//
//       cd - Pointer to the ButtonBox
//       ev - Pointer to a Structure Notify event structure
//
//  This is a Structure Notify event handler on the button box form.  Only
//  map notify and configure notify events are handled.  It calls the
//  positionButtons method to set all button widths equal and equalize
//  vertical and horizontal spacing for the buttons.
//
void position_buttons_evh(Widget, XtPointer cd, XEvent* ev, Boolean*)
    {
    if ((ev->type != MapNotify) && (ev->type != ConfigureNotify))
        return;

    ButtonBox* box = (ButtonBox*) cd;

    if (box)
        box->positionButtons();
    }


//-h-  ButtonBox::ButtonBox(Widget parent,
//                                     int num_buttons,
//                                     char** button_labels,
//                                     void* user_data,
//                                     XtCallbackProc ActivateCallback,
//                                     int start_tag)
//
//       parent           - parent widget for the buttton box
//       num_buttons      - the number of buttons to be added
//       button_labels    - An array of labels, one per button
//       user_data        - user data to be set on the button box and each of
//                          its children
//       ActivateCallback - the activate callback added to each button
//       start_tag        - the tag to be passed as client data to the
//                          activate callback for the first button.  The
//                          start tag is incremented by one for each button.
//
//  This constructor creates a form widget and pushbutton children.
//
 ButtonBox::ButtonBox(Widget parent,
                                 int num_buttons,
                                 char** button_labels,
                                 void* user_data,
                                 XtCallbackProc ActivateCallback,
                                 int start_tag)
    {
    wBox = XtVaCreateWidget("ButtonForm",
                            xmFormWidgetClass, parent,
                            XmNuserData, user_data,
                            XmNtopAttachment, XmATTACH_NONE,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNleftOffset, 5,
                            XmNrightAttachment, XmATTACH_FORM,
                            XmNrightOffset, 5,
                            XmNbottomAttachment, XmATTACH_FORM,
                            XmNbottomOffset, 5,
                            NULL);
    XtAddCallback(wBox, XmNdestroyCallback, (XtCallbackProc) deleteButtonBox,
                  (XtPointer) this);

    numChildren = 0;
    children = NULL;
    defaultButton = NULL;
    uniform = True;

    XtAddEventHandler(wBox, StructureNotifyMask, False,
                      position_buttons_evh, (XtPointer) this);

    for (int i = 0; i < num_buttons; ++i)
        addButton(button_labels[i],
                  user_data,
                  ActivateCallback,
                  reinterpret_cast<XtPointer>(start_tag+i));

    XtManageChild(wBox);
    }


//-h- void ButtonBox::addButton(char* button_label,
//                              void* user_data,
//                              XtCallbackProc ActivateCallback,
//                              XtPointer client_data,
//                              bool make_default)
//
//       button_label     - the label for this button
//       user_data        - user data to be set on this button
//       ActivateCallback - the activate callbakc for this button
//       client_data      - client data to be passed to the activate callback
//       make_default     - if set true, then make this button the default
//
//  Creates a button widget with the specified label and user data.  The button
//  is attached on the left to the last button created, if any.
//
Widget ButtonBox::addButton(const char *button_label,
                          void* user_data,
                          XtCallbackProc ActivateCallback,
                          XtPointer client_data,
                          bool make_default)
    {
    Widget button =
        XtVaCreateManagedWidget(const_cast<char *>(button_label),
                                xmPushButtonWidgetClass, wBox,
                                XmNuserData, user_data,
                                NULL);
    XtAddCallback(button, XmNactivateCallback, ActivateCallback, client_data);

    addChild(button);
    if (make_default)
       setDefaultButton(numChildren);

    return button;
    }


void ButtonBox::addChild(Widget child)
    {
    int i = numChildren;

    XtVaGetValues(wBox,
                  XmNnumChildren, &numChildren,
                  XmNchildren, &children,
                  NULL);

    XtVaSetValues(child,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNtopOffset, 10,
                  XmNleftAttachment, XmATTACH_WIDGET,
                  XmNleftWidget,
                  (i == 0) ? NULL : children[i - 1],
                  XmNbottomAttachment, XmATTACH_FORM,
                  NULL);

    positionButtons();

    XtAddEventHandler(child, StructureNotifyMask, False,
                      position_buttons_evh, (XtPointer) this);
    }
