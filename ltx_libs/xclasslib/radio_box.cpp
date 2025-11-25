//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Steve Gorin
// radio_box.cxx  --
//
// Revision History:
//
// 99-05-07  Shah Alam  Added resetAllToggles()
//
//////////////////////////////////////////////////////////////////////

#include <Xm/ToggleB.h>
#include <radio_box.hxx>

RadioBox::RadioBox(Widget parent,
                   int button_count,
                   char **button_labels,
                   int *initial_choice,
                   Boolean vertical,
                   XtCallbackProc RadioBoxCallback,
                   XtPointer client_data)
{
    Arg args[20];
    int n = 0;

    notify_proc = NULL;
    which = initial_choice;

    XtSetArg(args[n], XmNorientation,
             (vertical) ? XmVERTICAL : XmHORIZONTAL);
    n++;
    XtSetArg(args[n], XmNuserData, this);
    n++;
    wRadio = XmCreateRadioBox(parent, (char *) "radio", args, n);
    XtAddCallback(wRadio, XmNdestroyCallback,
                  (XtCallbackProc)delete_rb, (XtPointer)this);

    XtCallbackProc the_cb
        = (RadioBoxCallback)
           ? RadioBoxCallback
           : (XtCallbackProc) radio_box_callback;

    for (int i = 0; i < button_count; ++i)
    {
        Widget this_toggle = XtVaCreateManagedWidget(
            button_labels[i],
            xmToggleButtonWidgetClass, wRadio,
            XmNuserData, this,
            XmNset, (*which == i),
            NULL);

        XtAddCallback(this_toggle, XmNvalueChangedCallback,
                      the_cb, (XtPointer)client_data);
    }

    XtManageChild(wRadio);

    XtVaGetValues(wRadio,
                  XmNchildren, &toggles,
                  XmNnumChildren, &numToggles,
                  NULL);
}

void radio_box_callback(Widget widget, XtPointer,
                        XmToggleButtonCallbackStruct* state)
{
    if (state->set)
    {
        RadioBox* rb;

        XtVaGetValues(widget, XmNuserData, &rb, NULL);
        for (int i = 0; i < rb->numToggles; ++i)
        {
            if (widget == rb->toggles[i])
            {
                *rb->which = i;
                if (rb->notify_proc)
                    (rb->notify_proc)(rb->notify_cd);
                return;
            }
        }
    }
}

void RadioBox::resetToggles(int selected_toggle)
{
    if (selected_toggle >= numToggles)
        return;

    *which = selected_toggle;
    for (int i = 0; i < numToggles; ++i)
        XtVaSetValues(toggles[i],
                      XmNset, (Boolean) (i==selected_toggle),
                      NULL);
}


Widget RadioBox::toggle(int toggle)
{
    if (toggle < numToggles)
        return toggles[toggle];
    else
        return NULL;
}

void delete_rb(Widget, RadioBox* rb, XtPointer)
{
    rb->wRadio = NULL;
    delete rb;
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//

