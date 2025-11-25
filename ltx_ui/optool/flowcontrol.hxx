#ifndef LIMITTABLE_HXX
#define LIMITTABLE_HXX

#include <Xm/Frame.h>
#include <Xm/Label.h>
#include <Xm/RowColumn.h>
#include <Xm/SeparatoG.h>
#include <Xm/ToggleB.h>
#include <errno.h>
#include <string.h>

#include "include/button_box.hxx"
#include "xclasslib/shell.hxx"
#include "xclasslib/radio_box.hxx"

extern void show_flow_control_box();
//
// Local Variables:
// c-file-style: "envision"
// End:
//


class FlowControlDialog
{
    Widget flow_control_form;
    ButtonBox* b_box1;
    RadioBox * qa_radio_box;
    Widget sampling_checkbox;
    Widget skipping_checkbox;

    static void dismiss_callback(Widget, XtPointer, XtPointer);
    static void ok_callback(Widget, XtPointer, XtPointer);

public:
    FlowControlDialog();
    ~FlowControlDialog();

    Widget Form() {return flow_control_form;}
    void MapDlog();
    bool IsSampling();
    bool IsSkipping();


};
#endif

