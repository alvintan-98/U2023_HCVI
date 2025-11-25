#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/PanedW.h>
#include <Xm/SeparatoG.h>
#include <Xm/Text.h>

#include <Xm/Notebook.h>

#include "classlib/hstring.hxx"
#include "include/tkn.h"
#include "xclasslib/shell.hxx"
#include "xclasslib/textf.hxx"

#include <cstdint>
#include <info.hxx>
#include <optool.hxx>
#include <program.hxx>

enum CommentsButton {
    CommentsOK,
    CommentsApply,
    CommentsDismiss
};

class Comment;
void clear_callback(Widget, Comment* cd, XtPointer);
void reset_callback(Widget, Comment* cd, XtPointer);
void restore_callback(Widget, Comment* cd, XtPointer);
Boolean setPaneMinProc(Comment* cd);

const int CommentsRows = 10;
class Comment
{
  private:
    HString reset_comment;
    HString saved;
    Widget form;
    Widget text;
    Widget clear_button;
    Widget restore_button;
    Widget reset_button;

    ButtonBox* b_box;

  public:
    EVX_COMMENT_TYPE type;
    Boolean changed;

    Comment(EVX_COMMENT_TYPE t)
        {
            type = t;
            changed = False;
            b_box = 0;
        }

    ~Comment()
        {
            if (b_box) delete b_box;
        }
    char* data();
    Widget initialize(Widget parent);
    void setChanged();
    void update(const char* p = NULL);
    const char* headerLabel();
    Widget getText() { return text; }

    friend void clear_callback(Widget, Comment* cd, XtPointer);
    friend void reset_callback(Widget, Comment* cd, XtPointer);
    friend void restore_callback(Widget, Comment* cd, XtPointer);
    friend Boolean setPaneMinProc(Comment* cd);
};

class Tab
{
  private:
    EVX_COMMENT_TYPE type;
    Comment* header;
    Comment* comment;

  public:
    Boolean up_to_date;

    Tab(EVX_COMMENT_TYPE ht, EVX_COMMENT_TYPE ct)
        {
            type = ht;
            header = new Comment(ht);
            comment = new Comment(ct);
        }
    ~Tab()
        {
            if (header) delete header;
            if (comment) delete comment;
        }

    Boolean changed()
        {
            return (header->changed || comment->changed);
        }

    static void command(char* new_comment, EVX_COMMENT_TYPE type);

    void genCommands(Boolean update);

    void initialize(Widget tab_mgr);
    void processTraversal()
        {
            XmProcessTraversal(header->getText(), XmTRAVERSE_CURRENT);
        }

    const char* tabLabel();
    Boolean update()
        {
            if (up_to_date)
                return False;
            up_to_date = True;
            header->update();
            comment->update();
            return True;
        }
};

static Tab tab_table[] = {
    Tab(EVX_CommentProgramHeader, EVX_CommentProgramComment),
    Tab(EVX_CommentDatalogHeader, EVX_CommentDatalogComment),
    Tab(EVX_CommentSummaryHeader, EVX_CommentSummaryComment),
    Tab(EVX_CommentInitializationHeader, EVX_CommentInitializationComment),
};
static int num_tabs = sizeof(tab_table) / sizeof(tab_table[0]);

static struct {
    EVX_COMMENT_TYPE type;
    const char* name;
} comment_table[] = {
    {EVX_CommentProgramHeader, "program_header"},
    {EVX_CommentProgramComment, "program_comment"},
    {EVX_CommentDatalogHeader, "dlog_header"},
    {EVX_CommentDatalogComment, "dlog_comment"},
    {EVX_CommentSummaryHeader, "summary_header"},
    {EVX_CommentSummaryComment, "summary_comment"},
    {EVX_CommentInitializationHeader, "init_header"},
    {EVX_CommentInitializationComment, "init_comment"},
};
static int num_comments = sizeof(comment_table) / sizeof(comment_table[0]);

static Widget comments_box;
static Widget tab_mgr;
static Widget ok_button;
static Widget apply_button;

static ButtonBox* b_box = 0;


// Table of Contents
static void comments_callback(Widget, XtPointer, XtPointer);
static const char* comment_name(EVX_COMMENT_TYPE type);
static void comment_sensitive_callback(Widget, Comment* cd, XtPointer);
static void ok_button_sensitive();
static void page_change_callback(Widget, XtPointer, XtPointer );
static Boolean traverse_proc(XtPointer page);
static Boolean update_tab_proc(XtPointer);


char* Comment::data()
{
    return ((changed) ? XmTextGetString(text) : NULL);
}

const char* Comment::headerLabel()
{
    switch (type)
    {
      case EVX_CommentProgramHeader:
        return "Test Program Header";
      case EVX_CommentProgramComment:
        return "Test Program Comment";
      case EVX_CommentDatalogHeader:
        return "Datalog Header";
      case EVX_CommentDatalogComment:
        return "Datalog Comment";
      case EVX_CommentSummaryHeader:
        return "Summary Header";
      case EVX_CommentSummaryComment:
        return "Summary Comment";
      case EVX_CommentInitializationHeader:
        return "Initialization Header";
      case EVX_CommentInitializationComment:
        return "Initialization Comment";
    }

    return "";
}

Widget Comment::initialize(Widget parent)
{
    form = XtVaCreateManagedWidget(comment_name(type),
                                   xmFormWidgetClass, parent,
                                   NULL);

    b_box = new ButtonBox(form);
    b_box->addButton("Clear", NULL,
                     (XtCallbackProc)clear_callback, (XtPointer) this);
    b_box->addButton("Restore", NULL,
                     (XtCallbackProc)restore_callback, (XtPointer) this);
    b_box->addButton("Reset", NULL,
                     (XtCallbackProc)reset_callback, (XtPointer) this);
    clear_button = b_box->children[0];
    restore_button = b_box->children[1];
    reset_button = b_box->children[2];

    Widget label = XtVaCreateManagedWidget(headerLabel(),
                                           xmLabelWidgetClass, form,
                                           XmNtopAttachment, XmATTACH_FORM,
                                           XmNtopOffset, 10,
                                           XmNleftAttachment, XmATTACH_FORM,
                                           XmNleftOffset, 5,
                                           NULL);

    Arg arg[2];
    int n = 0;
    XtSetArg(arg[n], XmNeditMode, XmMULTI_LINE_EDIT); n++;   //LTXun18528 -phu
    XtSetArg(arg[n], XmNscrollHorizontal, False); n++;       //LTXun18528 -phu

    text = XmCreateScrolledText(form, const_cast<char*>("EditCommentsText"), arg, n);
    XtVaSetValues(text,
                  XmNrows, CommentsRows,
                  XmNwordWrap, True,
                  NULL);
    XtVaSetValues(XtParent(text),
                  XmNtopAttachment, XmATTACH_WIDGET,
                  XmNtopWidget, label,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget, b_box->wBox,
                  XmNbottomOffset, 5,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNrightOffset, 5,
                  NULL);
    XtManageChild(text);
    check_printable(text);
    XtAddCallback(text, XmNvalueChangedCallback,
                  (XtCallbackProc)comment_sensitive_callback,
                  (XtPointer) this);

    XtAppAddWorkProc(app_context,
                     (XtWorkProc)setPaneMinProc, (XtPointer) this);

    return form;
}

void Comment::setChanged()
{
    char* p = XmTextGetString(text);
    changed = (strcmp(p, (const char*)reset_comment) != 0);
    XtSetSensitive(clear_button, (Boolean) (*p != 0));
    XtSetSensitive(restore_button, (Boolean) (*(const char*)saved != '\0'));
    XtSetSensitive(reset_button, (Boolean) (changed != 0));
    XtFree(p);
    ok_button_sensitive();
}

void Comment::update(const char* p)
{
    if (!p)
    {
        program->clearStatus();
        p = program->getComments(type);
        PrintTimeMessage("Comment::update(): %s is \"%s\"\n", headerLabel(), p);
    }

    reset_comment = p;

    changed = False;
    XmTextSetString(text, (char*)reset_comment.data());
    XtSetSensitive(clear_button, (Boolean) (*(const char*)reset_comment != 0));
    XtSetSensitive(restore_button, False);
    XtSetSensitive(reset_button, False);
}

const char* Tab::tabLabel()
{
    switch (type)
    {
      case EVX_CommentProgramHeader:
      case EVX_CommentProgramComment:
        return "Test Program";

      case EVX_CommentDatalogHeader:
      case EVX_CommentDatalogComment:
        return "Datalog";

      case EVX_CommentSummaryHeader:
      case EVX_CommentSummaryComment:
        return "Summary";

      case EVX_CommentInitializationHeader:
      case EVX_CommentInitializationComment:
        return "Initialization";

      default:
        printf("%s Tab::tabLabel(): Unrecognized EVX_COMMENT_TYPE\n",
               application_name);
    }

    return "";
}

void Tab::command(char* new_comment, EVX_COMMENT_TYPE type)
{
    HString cmd = "set_comment ";
    const char* name = comment_name(type);
    cmd += name;

    program->clearStatus();
    PrintTimeMessage("Tab::command(): setting comment type %s to \"%s\"\n",
                     name, new_comment);
    program->setComments(type, new_comment);
    display_program_error_status(cmd);
}

void Tab::genCommands(Boolean update)
{
    char* p = header->data();
    if (p)
    {
        command(p, header->type);
        if (update)
            header->update(p);
        XtFree(p);
    }

    p = comment->data();
    if (p)
    {
        command(p, comment->type);
        if (update)
            comment->update(p);
        XtFree(p);
    }
}

void Tab::initialize(Widget tab_mgr)
{
  // Make the XmPAGE before the XmMAJOR_TAB part of the XmNotebook
  // otherwise it behaves oddly. 2/14/05 VG
  Widget page = XtVaCreateManagedWidget(const_cast<char*>("comment_tab_page"),
					xmFormWidgetClass, tab_mgr,
					XmNnotebookChildType, XmPAGE, 
					NULL);
  
  XmString tab_button_string = XmStringCreateSimple (const_cast<char*>(tabLabel()) );
  Widget tab_button = XtVaCreateManagedWidget( const_cast<char*>("tabLabel"),
					       xmPushButtonWidgetClass, tab_mgr, 
					       XmNlabelString, tab_button_string,
					       XmNnotebookChildType, XmMAJOR_TAB,
					       NULL);  
  XmStringFree(tab_button_string);
    
  Widget mgr = XtVaCreateManagedWidget(const_cast<char*>("comment_tab_mgr"),
				       xmPanedWindowWidgetClass, page,
				       XmNleftAttachment, XmATTACH_FORM,
				       XmNrightAttachment, XmATTACH_FORM,
				       XmNsashHeight, 6,
				       XmNsashIndent, -8,
				       XmNsashWidth, 16,
				       NULL);

    Widget cmt = header->initialize(mgr);

    cmt = comment->initialize(mgr);
}

static void comments_callback(Widget, XtPointer cd, XtPointer)
{
    if (reinterpret_cast<uintptr_t>(cd) != CommentsDismiss) // 32_to_64_porting
    {
        modified_program = True;
        for (int i = 0; i < num_tabs; ++i)
        {
            tab_table[i].genCommands((Boolean) (reinterpret_cast<uintptr_t>(cd) == CommentsApply)); // 32_to_64_porting
        }
    }

    if (reinterpret_cast<uintptr_t>(cd) != CommentsApply) // 32_to_64_porting
        XtUnmanageChild(comments_box);
}

void clear_callback(Widget, Comment* cd, XtPointer)
{
    char* p = XmTextGetString(cd->text);
    cd->saved = (const char*) p;
    XtFree(p);
    XmTextSetString(cd->text, const_cast<char*>(""));
    cd->setChanged();
}

static void page_change_callback(Widget, XtPointer, XtPointer cbs)
{
  XmNotebookCallbackStruct *cb = (XmNotebookCallbackStruct*)cbs;
  if (cb && cb->reason != XmCR_NONE ) 
    {
      int real_page = cb->page_number - 1; // stupid XmNotebook pages start at 1.
      tab_table[real_page].update();

      // Was this an XRT specific issue ??? 2/14/05 VG
      // if (cbs->reason == XRTGEAR_REASON_PAGE_END)
      //    XtAppAddWorkProc(app_context, traverse_proc,
      //         (XtPointer) cbs->page_number);
    }
}

void reset_callback(Widget, Comment* cd, XtPointer)
{
    char* p = XmTextGetString(cd->text);
    cd->saved = (const char*) p;
    XtFree(p);
    XmTextSetString(cd->text, (char*)cd->reset_comment.data());
    XmTextSetInsertionPosition(cd->text, XmTextGetLastPosition(cd->text));
    cd->setChanged();
}

void restore_callback(Widget, Comment* cd, XtPointer)
{
    XmTextSetString(cd->text, (char*)cd->saved.data());
    XmTextSetInsertionPosition(cd->text, XmTextGetLastPosition(cd->text));
    cd->saved = "";
    cd->setChanged();
}

static const char* comment_name(EVX_COMMENT_TYPE type)
{
    for (int i = 0; i < num_comments; ++i)
    {
        if (comment_table[i].type == type)
            return comment_table[i].name;
    }

    return NULL;
}

static void comment_sensitive_callback(Widget, Comment* cd, XtPointer)
{
    cd->setChanged();
}

static Boolean comment_type(char* name, EVX_COMMENT_TYPE* type)
{
    for (int i = 0; i < num_comments; ++i)
    {
        if (strcmp(comment_table[i].name, name) == 0)
        {
            *type = comment_table[i].type;
            return True;
        }
    }

    return False;
}

static void make_comments_box()
{
    comments_box = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                    "EditComments");

    XtVaSetValues( comments_box, XmNwidth, 575, NULL);

    b_box = new ButtonBox(comments_box);
    b_box->addButton("Ok", NULL,
                     comments_callback, (XtPointer) CommentsOK);
    b_box->addButton("Apply", NULL,
                     comments_callback, (XtPointer) CommentsApply);
    b_box->addButton("Dismiss", NULL,
                     comments_callback, (XtPointer) CommentsDismiss);
    ok_button = b_box->children[0];
    apply_button = b_box->children[1];

    Widget sep
        = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass, comments_box,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, b_box->wBox,
                                  XmNbottomOffset, 10,
                                  NULL);

    tab_mgr = XtVaCreateManagedWidget("comments_tab", 
				      xmNotebookWidgetClass, comments_box,
				      XmNorientation, XmVERTICAL, // vertical tabs
				      XmNbackPagePlacement, XmTOP_RIGHT, // put tabs on top
				      XmNbindingType, XmNONE, // the goofy-spiral remover!
				      XmNbindingWidth, 0,     // show minimum binding
                                      XmNtopAttachment, XmATTACH_FORM,
                                      XmNtopOffset, 10,
                                      XmNbottomAttachment, XmATTACH_WIDGET,
                                      XmNbottomWidget, sep,
                                      XmNbottomOffset, 10,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNleftOffset, 5,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNrightOffset, 5,
                                      NULL);
    
    for (int i = 0; i < num_tabs; ++i)
        tab_table[i].initialize(tab_mgr);

    XtAddCallback(tab_mgr, XmNpageChangedCallback,
                  (XtCallbackProc)page_change_callback, NULL);
}

static void ok_button_sensitive()
{
    for (int i = 0; i < num_tabs; ++i)
    {
        if (tab_table[i].changed())
        {
            XtSetSensitive(ok_button, True);
            XtSetSensitive(apply_button, True);
            return;
        }
    }

    XtSetSensitive(ok_button, False);
    XtSetSensitive(apply_button, False);
}

void set_comment()
{
    HString cmd = tkn_cur_tok.str;

    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL)
    {
        errMgr->issue(ERR_ERROR,
                      "\"set_comment\" command has no parameters");
        return;
    }

    EVX_COMMENT_TYPE type;
    if (!comment_type(tkn_cur_tok.str, &type))
    {
        errMgr->issue(ERR_ERROR,
                      "\"set_comment\" command has invalid comment type: %s",
                      tkn_cur_tok.str);
        return;
    }

    cmd += " ";
    cmd += tkn_cur_tok.str;

    tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL)
    {
        errMgr->issue(ERR_ERROR,
                      "\"%s\" command has no comment");
        return;
    }

    program->clearStatus();
    program->setComments(type, tkn_cur_tok.str);
    display_program_error_status(cmd);
}

Boolean setPaneMinProc(Comment* cd)
{
    XtWidgetGeometry form_geom;
    XtQueryGeometry(cd->form, NULL, &form_geom);

    XtWidgetGeometry text_geom;
    XtQueryGeometry(cd->text, NULL, &text_geom);

    XtVaSetValues(cd->form, XmNpaneMinimum,
                  form_geom.height -
                  text_geom.height*(CommentsRows-1)/CommentsRows + 8,
                  NULL);

    return True;
}

void show_comments_box()
{
    if (!comments_box)
        make_comments_box();
    else if (raise_if_managed(comments_box))
        return;

    for (int i = 0; i < num_tabs; ++i)
        tab_table[i].up_to_date = False;

    intptr_t page = 0;
    XtVaGetValues ( tab_mgr, XmNcurrentPageNumber, &page, NULL );
    page--; // SPR 138644. First tab is 1, not 0
    if (page < 0)
        page = 0;
    tab_table[page].update();

    XtAppAddWorkProc(app_context, update_tab_proc, (XtPointer) NULL);
    XtAppAddWorkProc(app_context, traverse_proc, reinterpret_cast<XtPointer>(page));

    XtManageChild(comments_box);
}

static Boolean traverse_proc(XtPointer page)
{
    tab_table[reinterpret_cast<uintptr_t>(page)].processTraversal(); // 32_to_64_porting

    return True;
}

static Boolean update_tab_proc(XtPointer)
{
    for (int i = 0; i < num_tabs; ++i)
    {
        if (tab_table[i].update())
            return False;
    }

    return True;
}

void release_memory_for_comments_box()
{
    if (b_box) delete b_box;
}



//
// Local Variables:
// c-file-style: "envision"
// End:
//

