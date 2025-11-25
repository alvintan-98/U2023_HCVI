
#include "flowcontrol.hxx"
#include <optool.hxx>
#include <program.hxx>
#include <string>
#include <sstream>


static EVX_QA_MODE inline_qa_mode = EVX_QA_INLINE;

static Widget make_toggle_box(Widget parent, Boolean top, Widget bottom);

static Widget make_qa_box(Widget parent, Boolean top, const char* label, Widget bottom, Widget right);
FlowControlDialog * flowControlDialog = NULL;

void FlowControlDialog::dismiss_callback(Widget, XtPointer data, XtPointer)
{
    FlowControlDialog * dlog = (FlowControlDialog*)data;
    if (dlog)
    {
        XtUnmanageChild(dlog->Form());
    }
}
void FlowControlDialog::ok_callback(Widget, XtPointer data, XtPointer)
{
    FlowControlDialog * dlog = (FlowControlDialog*)data;
    if (dlog)
    {
        program->setQAMode(inline_qa_mode);
        program->setSamplingEnable(dlog->IsSampling()) ;
        program->setSkippingEnable(dlog->IsSkipping()) ;
        XtUnmanageChild(dlog->Form());
    }
}

bool FlowControlDialog::IsSampling()
{
    return sampling_checkbox && XmToggleButtonGetState(sampling_checkbox);
}
bool FlowControlDialog::IsSkipping()
{
    return skipping_checkbox && XmToggleButtonGetState(skipping_checkbox);
}

static void inline_qa_changed(Widget widget, XtPointer,
                        XmToggleButtonCallbackStruct* state)
{
    RadioBox* rb = NULL;

    XtVaGetValues(widget, XmNuserData, &rb, NULL);

    if (state->set)
    {
        Widget qaOff = rb->toggle(EVX_QA_OFF);
        Widget qaOn = rb->toggle(EVX_QA_INLINE);
        Widget qa100 = rb->toggle(EVX_QA_100PCT);

        if (widget == qaOff)
        {
            inline_qa_mode = EVX_QA_OFF; 
        }
        else if (widget == qaOn)    
        {
            inline_qa_mode = EVX_QA_INLINE; 
        }
        else
        {
            inline_qa_mode = EVX_QA_100PCT; 
        }
    }
}


FlowControlDialog::FlowControlDialog()
: flow_control_form(NULL), qa_radio_box(NULL), sampling_checkbox(NULL), skipping_checkbox(NULL)
{
    int i=0;
    flow_control_form = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                         "FlowControl");
    constrainShellSize(XtParent(flow_control_form), ShellMaxHeight);
    XtVaSetValues(flow_control_form,
                  XmNresizePolicy, XmRESIZE_NONE,
                  XmNmarginWidth, 3,
                  XmNmarginHeight, 10,
                  XmNwidth, 250,
                  NULL);

    ButtonBox* b_box = new ButtonBox(flow_control_form);
    b_box1 = b_box;
    b_box->addButton("Ok", NULL,
                     FlowControlDialog::ok_callback, (XtPointer) this);

    b_box->addButton("Cancel", NULL,
                     FlowControlDialog::dismiss_callback, (XtPointer) this);

    Widget sep = XtVaCreateManagedWidget("separator",
                                         xmSeparatorGadgetClass,
                                         flow_control_form,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, b_box->wBox,
                                         XmNbottomOffset, 10,
                                         NULL);

    Widget toggle_box = make_toggle_box(flow_control_form, True, sep);
    sampling_checkbox = XtVaCreateManagedWidget("Sampling",
                                     xmToggleButtonWidgetClass, toggle_box,
                                     XmNnavigationType, XmTAB_GROUP,
                                     NULL);

    skipping_checkbox = XtVaCreateManagedWidget("Skipping",
                                    xmToggleButtonWidgetClass, toggle_box,
                                    XmNtopAttachment, XmATTACH_WIDGET,
                                    XmNtopWidget, sampling_checkbox,
                                     XmNnavigationType, XmTAB_GROUP,
                                     NULL);

    Widget qa_mode_mgr = make_qa_box(flow_control_form, True, "QA Mode", sep, toggle_box);

      char* inline_qa_labels[] = {
          const_cast<char*>("Off"),
          const_cast<char*>("Inline QA"),
          const_cast<char*>("100%")
       };

    qa_radio_box =
       new RadioBox(qa_mode_mgr, XtNumber(inline_qa_labels), inline_qa_labels,
                    (int*)&inline_qa_mode, True,(XtCallbackProc) inline_qa_changed);
}

FlowControlDialog::~FlowControlDialog()
{

}

void FlowControlDialog::MapDlog()
{
    if (qa_radio_box)
    {
        qa_radio_box->resetToggles(program->getQAMode());
    }

    if (sampling_checkbox)
    {
        XmToggleButtonSetState(sampling_checkbox, program->getSamplingEnable(), False);
    }

    if (skipping_checkbox)
    {
        XmToggleButtonSetState(skipping_checkbox, program->getSkippingEnable(), False);
    }
}

void show_flow_control_box()
{
    if (!flowControlDialog)
        flowControlDialog = new FlowControlDialog();
    else if (raise_if_managed(flowControlDialog->Form()))
        return;

    flowControlDialog->MapDlog();
    XtManageChild(flowControlDialog->Form());

}

/**
   make_qa_box is a composition function that is used in 
   the flow control dialog to create the its controls. This
   will need to be updated when we do the skipping and 
   sampling. 
*/
static Widget make_qa_box(Widget parent, Boolean top, const char* label, Widget bottom, Widget right)
{
    Widget frame
        = XtVaCreateManagedWidget("generic_frame",
                                  xmFrameWidgetClass, parent,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNleftOffset, 5,
                                  XmNrightAttachment, XmATTACH_WIDGET,
                                  XmNrightWidget, right,
                                  XmNrightOffset, 5,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, bottom,
                                  XmNbottomOffset,  10,
                                  NULL);
    if (top)
        XtVaSetValues(frame,
                      XmNtopAttachment, XmATTACH_FORM,
                      XmNtopOffset, 10,
                      NULL);

    XtVaCreateManagedWidget(const_cast<char*>(label),
                            xmLabelWidgetClass, frame,
                            XmNchildType, XmFRAME_TITLE_CHILD,
                            NULL);

    Widget form = XtVaCreateManagedWidget("inline_qa_form",
                                          xmFormWidgetClass, frame,
                                          NULL);
    return form;
}
/**
   make_toggle_box is a composition function that is used 
   in the flow control dialog to create the its controls. 

*/
static Widget make_toggle_box(Widget parent, Boolean top, Widget bottom)
{
    Widget form
        = XtVaCreateManagedWidget("toggle_box",
                                  xmFormWidgetClass, parent,
                                  XmNleftAttachment, XmATTACH_NONE,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrightOffset, 5,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, bottom,
                                  XmNbottomOffset,  10,
                                  NULL);
    if (top)
        XtVaSetValues(form,
                      XmNtopAttachment, XmATTACH_FORM,
                      XmNtopOffset, 20,
                      NULL);

    return form;
}

