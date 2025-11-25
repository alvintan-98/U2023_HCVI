#ifndef TEXTF_HXX
#define TEXTF_HXX

#include <Xm/Form.h>
#include <Xm/LabelG.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>

#include "include/button_box.hxx"


void HandleTextFieldTraversal(Widget w);
void check_integer(Widget text);
void check_unsigned(Widget text);
void check_printable(Widget text);
void integer_check_callback(Widget w, XtPointer, XtPointer call);
void unsigned_check_callback(Widget w, XtPointer, XtPointer call);
void printable_check_callback(Widget w, XtPointer, XtPointer call);


class SimpleInput
{
    Boolean hide_input;
    char* input_data;
    void (*return_proc)(void* context, char*input);
    void* retn_context;
    Boolean (*valid_proc)(void* context, char*input);
    void* valid_context;

    ButtonBox* b_box;
    Widget form;
    Widget text;

    friend void deleteSimpleInput(Widget, XtPointer me, XtPointer);
    friend void button_sensitive_callback(Widget w, XtPointer me, XtPointer);
    friend void simple_input_callback(Widget w, XtPointer tag, XtPointer);
    friend void hide_input_callback(Widget w, XtPointer me, XtPointer cb);
    friend void exit_callback(Widget, XtPointer, XtPointer);

  public:

    SimpleInput(Widget parent,
                const char* shell_title,
                const char* prompt,
                void (*return_proc)(void* context, char* input),
                void* return_context = NULL,
                char* initial_input = NULL,
                XtCallbackProc verify_callback = NULL,
                XEvent* event = NULL,
                Boolean immediate_display = True);
    ~SimpleInput();

    void display();
    void hideInput();
    Widget getFormWidget(){ return(form);};
    Widget getTextWidget(){ return(text);};
    void validateProc(Boolean (*proc)(void* context, char* input),
                      void* validate_context = NULL);
};

// Friend doesn't constitute a declaration in the new compiler.
void deleteSimpleInput(Widget, XtPointer me, XtPointer);
void button_sensitive_callback(Widget w, XtPointer me, XtPointer);
void simple_input_callback(Widget w, XtPointer tag, XtPointer);
void hide_input_callback(Widget w, XtPointer me, XtPointer cb);
void exit_callback(Widget, XtPointer, XtPointer);


//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

