// Revision History
// ~~~~~~~~~~~~~~~~
// 96-10-09    sgorin   Created
//

#include <malloc.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/param.h>

#include <Xm/CutPaste.h>
#include <Xm/DialogS.h>
#include <Xm/Form.h>
#include <Xm/Frame.h>
#include <Xm/Label.h>
#include <Xm/MessageB.h>
#include <Xm/Separator.h>
#include <Xm/Text.h>
#include <Xm/PushB.h>
#include <Xm/PanedW.h>


#include "include/build_version.h"
#include "include/helpmgr.hxx"
#include "util/ltx_trans_path.h"
#include "include/ltx_lib.h"  // for MAX_PATH_LEN

static char *title_arg;
static char *wmtitle_arg;
static char *text_arg;
static int args_help;
static int dialog_type                  = -1;
static char ProgName[]                  = "xmsg";
static char inputFileName[MAX_PATH_LEN] = "" ;
static int beep;
static int daemon_loc;
static int nodismiss;
static int nohelp;
static int nocopy;
static int icon;
enum DISPLAY_MODE {DISPLAY_MESSAGE, DISPLAY_FILE, UNKNOWN_DISPLAY};
static DISPLAY_MODE display_mode =  UNKNOWN_DISPLAY;

static Widget mbox;
static Widget copy_button, dismiss_button, help_button;
static char selection_text[8192];
static Display *display;
static XmStringCharSet charset = (XmStringCharSet) XmSTRING_DEFAULT_CHARSET;
static Widget toplevel;
static XmString regMsg = NULL, boldMsg = NULL;
static Widget ltx_logo_label;
static Pixmap ltx_pixmap;


#define ltx_width 74 //127447 the "stock" ltx icon
#define ltx_height 31
static unsigned char ltx_bits[] = {
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x03, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x0c, 0x60, 0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x60,
   0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x0c, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x0c, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x0c, 0x60, 0xcc, 0x83, 0xc1, 0x0f, 0x78, 0x60, 0x1e, 0x00, 0x0c, 0x60,
   0xec, 0x87, 0xe1, 0x1f, 0xfe, 0x61, 0x3f, 0x00, 0x0c, 0x60, 0x3c, 0x8e,
   0x71, 0x38, 0x87, 0xe3, 0x71, 0x00, 0x0c, 0x60, 0x1c, 0x8c, 0x31, 0x30,
   0x03, 0xe3, 0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c, 0x31, 0x80, 0x03, 0x67,
   0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c, 0x71, 0x80, 0x01, 0x66, 0x60, 0x00,
   0x0c, 0x60, 0x0c, 0x8c, 0xe1, 0x81, 0x01, 0x66, 0x60, 0x00, 0x0c, 0x60,
   0x0c, 0x8c, 0xc1, 0x8f, 0x01, 0x66, 0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c,
   0x01, 0x9e, 0x01, 0x66, 0x60, 0x00, 0x0c, 0x60, 0x0c, 0x8c, 0x01, 0xb8,
   0x01, 0x66, 0x60, 0x00, 0x1c, 0x70, 0x0c, 0x8c, 0x31, 0xb0, 0x03, 0x67,
   0x60, 0x00, 0x18, 0x30, 0x0c, 0x8c, 0x31, 0x30, 0x03, 0x63, 0x60, 0x00,
   0x38, 0x38, 0x0c, 0x8c, 0x61, 0x38, 0x87, 0x63, 0x60, 0x00, 0xf0, 0x1f,
   0x0c, 0x8c, 0xe1, 0x1f, 0xfe, 0x61, 0x60, 0x00, 0xc0, 0x07, 0x0c, 0x8c,
   0x81, 0x0f, 0x78, 0x60, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
   0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x03};



/* Table of Contents */
static void be_a_daemon(void);
static void byby(void);
static void copy_callback(Widget w, XtPointer, XtPointer);
static void help_callback(Widget w, XtPointer, XtPointer);
static void load_gui(char *title, char *msg, int msg_type);
static void get_args(int *argc_ptr, char ***argv_ptr);
static void explain_it(const char *intext, int argc, char **argv);
static void print_help(char *outputText = NULL);
static void prepare_to_display_message(void);
static void prepare_to_display_file(void);
static void convert_file_to_text();


static void be_a_daemon(void)
    {
    int pid, open_max, fd;

    if ( (pid = fork ()) < 0)
        {
        fprintf(stderr, "xmsg: can't fork child");
        exit(1);
        }
    else if (pid > 0)
        exit(0);	// Parent process

    chdir ("/");

    umask (0);

    if ( (open_max = sysconf (_SC_OPEN_MAX) < 0))
        open_max = NOFILE;
    for (fd = 0; fd < open_max; fd++)
        close(fd);

    return;
    }


static void byby(void)
    {
    if (regMsg)
        XmStringFree(regMsg);
    if (boldMsg)
        XmStringFree(boldMsg);
    if (ltx_pixmap)
        XFreePixmap (XtDisplay(toplevel), ltx_pixmap);
    exit(0);
    }



static void copy_callback(Widget w, XtPointer, XtPointer)
// 148072 vsargsya 2013_12_05
{
	long itemID = 0;
	XmString s=XmStringCreateSimple((char*)"xmsg");
	int stat = XmClipboardStartCopy(XtDisplay(w), XtWindow(w), s,
									XtLastTimestampProcessed(XtDisplay(w)), w, NULL, &itemID);
	XmStringFree(s);

	if (stat != ClipboardSuccess) 
		return;

	if (XmClipboardCopy(XtDisplay(w), XtWindow(w), itemID, (char *)"STRING",
			(XtPointer)text_arg, strlen(text_arg), 0, NULL) != ClipboardSuccess)
		return;

	XmClipboardEndCopy(XtDisplay(w), XtWindow(w), itemID);
}


static void help_callback(Widget, XtPointer, XtPointer)
    {
    static HelpManager *helpMgr;
    static HelpWidgetOutput helpWidget(NULL);

    if (!helpMgr)
        {
        const char *temp = ltx_transform_path("/ltx/help/xmsg");
	helpMgr = new HelpManager("xmsg", temp, ".hlp");
	delete [] temp;
        helpWidget.setWidget(toplevel);
        helpMgr->setOutput (&helpWidget);
        }

    helpMgr->display ("@xmsg");
    }

static void load_gui(char *title, char *msg, int msg_type)
{
    Widget topframe;
    Widget topform;
    Widget label;
    Widget sep;
    Widget subform1, subform2;
    Arg args[20];
    int n;
    XmString string;

    topframe = XtVaCreateManagedWidget("frame",
                                       xmFrameWidgetClass, toplevel,
                                       XmNallowShellResize, False,
                                       NULL);
    
    topform = XtVaCreateManagedWidget("topform",
                                      xmFormWidgetClass, topframe,
                                      NULL);
    
    // case 1: set up a message box for displaying an input text
    if (display_mode == DISPLAY_MESSAGE)
    {
// 148072 vsargsya 2013_12_05            
		int lines = 1;
		for (const char* pch = msg; *pch; pch++, lines += *pch=='\n');

		if (lines > 25)
		{
			// Create a form for ok and help buttons
			subform1 = XtVaCreateManagedWidget("form1", xmFormWidgetClass, topform,
										XmNfractionBase, 7,
										XmNleftAttachment, XmATTACH_FORM,
										XmNrightAttachment, XmATTACH_FORM,
										XmNbottomAttachment, XmATTACH_FORM,
										NULL);
									  

			copy_button = XtVaCreateManagedWidget("Copy", xmPushButtonWidgetClass, subform1,
												  XmNtopAttachment, XmATTACH_FORM,
												  XmNbottomAttachment, XmATTACH_FORM,
												  XmNleftAttachment, XmATTACH_POSITION,
												  XmNleftPosition, 1,
												  XmNrightAttachment, XmATTACH_POSITION,  
												  XmNrightPosition, 2,
												NULL);
			
			dismiss_button = XtVaCreateManagedWidget("Dismiss", xmPushButtonWidgetClass, subform1,
												XmNtopAttachment, XmATTACH_FORM,
												XmNbottomAttachment, XmATTACH_FORM,
												XmNleftAttachment, XmATTACH_POSITION,
												XmNleftPosition, 3,
												XmNrightAttachment, XmATTACH_POSITION,  
												XmNrightPosition, 4,
												XmNshowAsDefault, True,
												XmNdefaultButtonShadowThickness, 1,
												NULL);
			
			help_button = XtVaCreateManagedWidget("Help", xmPushButtonWidgetClass, subform1,
												  XmNtopAttachment, XmATTACH_FORM,
												  XmNbottomAttachment, XmATTACH_FORM,
												  XmNleftAttachment, XmATTACH_POSITION,
												  XmNleftPosition, 5,
												  XmNrightAttachment, XmATTACH_POSITION,  
												  XmNrightPosition, 6,
												  NULL);
			//XtAddCallback(copy_button, XmNactivateCallback, (XtCallbackProc) byby, (XtPointer) 0);
			XtAddCallback(dismiss_button, XmNactivateCallback, (XtCallbackProc) byby, (XtPointer) 0);
			XtAddCallback(help_button, XmNactivateCallback, (XtCallbackProc) help_callback, (XtPointer) 0);
			XtAddCallback(copy_button, XmNactivateCallback, (XtCallbackProc) copy_callback, (XtPointer) 0);


			if (nocopy)
				XtUnmanageChild(copy_button);

			if (nodismiss)
				XtUnmanageChild(dismiss_button);

			if (nohelp)
				XtUnmanageChild(help_button);
			

			// create a second form for the scrolled text box.  This form sits
			// on top of the first form.
			subform2 = XtVaCreateManagedWidget("form2", xmFormWidgetClass, topform,
										XmNleftAttachment, XmATTACH_FORM,
										XmNrightAttachment, XmATTACH_FORM,
										XmNtopAttachment, XmATTACH_FORM,
										XmNbottomAttachment, XmATTACH_WIDGET,
										XmNbottomWidget, subform1,
										NULL);

			// now create the scrolled text box within this form
			n       = 0;
			XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM); n++;
			XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM); n++;
			XtSetArg(args[n], XmNtopAttachment, XmATTACH_FORM); n++;
			XtSetArg(args[n], XmNbottomAttachment, XmATTACH_FORM); n++;
			XtSetArg(args[n], XmNeditable, False); n++;
			XtSetArg(args[n], XmNcursorPositionVisible, False); n++;
			XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT); n++;
			XtSetArg(args[n], XmNcursorPositionVisible, False); n++;
			XtSetArg(args[n], XmNtopAttachment, XmATTACH_FORM); n++;
			XtSetArg(args[n], XmNrows, 15); n++;
			XtSetArg(args[n], XmNcolumns, 90); n++;
			mbox = XmCreateScrolledText(subform2, (char *) "msgText", args, n);

			XtManageChild(mbox);
			XtManageChild(subform1);
			XtManageChild(subform2);

			XmTextInsert(mbox, XmTextGetLastPosition(mbox), msg);

			XmTextPosition pos = 0;
			XmTextSetInsertionPosition(mbox, pos);
		}
		else
		{
        regMsg = XmStringCreateLtoR(msg, (char *) "TAG1");
        boldMsg = XmStringCreateLtoR(msg, (char *) "TAG2"); 

        mbox = XtVaCreateManagedWidget("xmsg", xmMessageBoxWidgetClass,
                                topform,
                                XmNmessageString, regMsg,
                                XmNdialogType, msg_type,
                                XmNtraversalOn, False,
                                XmNautoUnmanage, False,
                                XmNleftAttachment, XmATTACH_FORM,
                                XmNrightAttachment, XmATTACH_FORM,
                                XmNtopAttachment, XmATTACH_FORM,
                                XmNtopOffset, 10,
                                NULL);

        if (!nocopy)
        {
            string = XmStringCreateLtoR((char *) "Copy", charset); /* charset = TAG1 */
            XtVaSetValues(
                copy_button = XmMessageBoxGetChild(mbox, XmDIALOG_OK_BUTTON),
                XmNlabelString, string,
                XmNdefaultButtonShadowThickness, (Dimension) 0,
                XmNtraversalOn, False,
                NULL);
            XmStringFree(string);
            XtAddCallback(mbox, XmNokCallback,
                          (XtCallbackProc) copy_callback, (XtPointer) 0);
        }
        else
            XtUnmanageChild(XmMessageBoxGetChild(mbox, XmDIALOG_OK_BUTTON));
        
        if (!nodismiss)
        {
            string = XmStringCreateLtoR((char *) "Dismiss", charset); /* charset = TAG1 */
            XtVaSetValues(
                XmMessageBoxGetChild(mbox, XmDIALOG_CANCEL_BUTTON),
                XmNlabelString, string,
                XmNdefaultButtonShadowThickness, (Dimension) 0,
                XmNtraversalOn, False,
                NULL);
            XmStringFree(string);
            XtAddCallback(mbox, XmNcancelCallback,
                          (XtCallbackProc) byby, (XtPointer) 0);
        }
        else
            XtUnmanageChild(XmMessageBoxGetChild(mbox, XmDIALOG_CANCEL_BUTTON));
        
        if (!nohelp)
        {
            string = XmStringCreateLtoR((char *) "Help", charset); /* charset = TAG1 */
            XtVaSetValues(
                XmMessageBoxGetChild(mbox, XmDIALOG_HELP_BUTTON),
                XmNlabelString, string,
                XmNdefaultButtonShadowThickness, (Dimension) 0,
                XmNtraversalOn, False,
                NULL);
            XmStringFree(string);
            
            XtAddCallback(mbox, XmNhelpCallback,
                          (XtCallbackProc) help_callback, (XtPointer) 0);
        }
        else
            XtUnmanageChild(XmMessageBoxGetChild(mbox, XmDIALOG_HELP_BUTTON));
// 148072 vsargsya 2013_12_05
			subform2 = mbox;
		}
    }
    else // set up to display a file
    {
        // Create a form for ok and help buttons
        subform1 = XtVaCreateManagedWidget("form1", xmFormWidgetClass, topform,
                                    XmNfractionBase, 5,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_FORM,
                                    XmNbottomAttachment, XmATTACH_FORM,
                                    NULL);
                                  

        dismiss_button = XtVaCreateManagedWidget("Dismiss", xmPushButtonWidgetClass, subform1,
                                            XmNtopAttachment, XmATTACH_FORM,
                                            XmNbottomAttachment, XmATTACH_FORM,
                                            XmNleftAttachment, XmATTACH_POSITION,
                                            XmNleftPosition, 1,
                                            XmNrightAttachment, XmATTACH_POSITION,  
                                            XmNrightPosition, 2,
                                            XmNshowAsDefault, True,
                                            XmNdefaultButtonShadowThickness, 1,
                                            NULL);
        
        help_button = XtVaCreateManagedWidget("Help", xmPushButtonWidgetClass, subform1,
                                              XmNtopAttachment, XmATTACH_FORM,
                                              XmNbottomAttachment, XmATTACH_FORM,
                                              XmNleftAttachment, XmATTACH_POSITION,
                                              XmNleftPosition, 3,
                                              XmNrightAttachment, XmATTACH_POSITION,  
                                              XmNrightPosition, 4,
                                              XmNshowAsDefault, True,
                                              XmNdefaultButtonShadowThickness, 1,
                                              NULL);
        XtAddCallback(dismiss_button, XmNactivateCallback, (XtCallbackProc) byby, (XtPointer) 0);
        XtAddCallback(help_button, XmNactivateCallback, (XtCallbackProc) help_callback, (XtPointer) 0);

        if (nodismiss)
            XtUnmanageChild(dismiss_button);

        if (nohelp)
            XtUnmanageChild(help_button);
        

        // create a second form for the scrolled text box.  This form sits
        // on top of the first form.
        subform2 = XtVaCreateManagedWidget("form2", xmFormWidgetClass, topform,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_FORM,
                                    XmNtopAttachment, XmATTACH_FORM,
                                    XmNbottomAttachment, XmATTACH_WIDGET,
                                    XmNbottomWidget, subform1,
                                    NULL);

        // first create the ltx logo
        ltx_pixmap = XCreatePixmapFromBitmapData ( XtDisplay(toplevel),
                                                   RootWindowOfScreen(XtScreen(toplevel)),
                                                   (char *)ltx_bits, ltx_width, ltx_height,
                                                   1, 0, 1);
        
        ltx_logo_label = XtVaCreateManagedWidget("LTX Logo", xmLabelWidgetClass,
                                                 subform2,
                                                 XmNlabelType, XmPIXMAP,
                                                 XmNlabelPixmap, ltx_pixmap,
                                                 XmNtopAttachment, XmATTACH_FORM,
                                                 XmNbottomAttachment, XmATTACH_NONE,
                                                 XmNleftAttachment, XmATTACH_FORM,
                                                 XmNrightAttachment, XmATTACH_NONE,
                                                 NULL);
        
        // now create the scrolled text box within this form
        n       = 0;
        XtSetArg(args[n], XmNleftAttachment, XmATTACH_WIDGET); n++;
        XtSetArg(args[n], XmNleftWidget, ltx_logo_label); n++;
        XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM); n++;
        XtSetArg(args[n], XmNtopAttachment, XmATTACH_FORM); n++;
        XtSetArg(args[n], XmNbottomAttachment, XmATTACH_FORM); n++;
        XtSetArg(args[n], XmNeditable, False); n++;
        XtSetArg(args[n], XmNcursorPositionVisible, False); n++;
        XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT); n++;
        XtSetArg(args[n], XmNcursorPositionVisible, False); n++;
        XtSetArg(args[n], XmNtopAttachment, XmATTACH_FORM); n++;
        XtSetArg(args[n], XmNrows, 5); n++;
        XtSetArg(args[n], XmNcolumns, 50); n++;
        mbox = XmCreateScrolledText(subform2, (char *) "fileText", args, n);

        XtManageChild(mbox);
        XtManageChild(subform2);

        // Read the content of the file and place it into the text box
        convert_file_to_text();
        
    }

    if (title)
    {
        label = XtVaCreateManagedWidget(title,
                                        xmLabelWidgetClass, topform,
                                        XmNleftAttachment, XmATTACH_FORM,
                                        XmNleftOffset, 20,
                                        XmNrightAttachment, XmATTACH_FORM,
                                        XmNrightOffset, 20,
                                        XmNtopAttachment, XmATTACH_FORM,
                                        XmNtopOffset, 10,
                                        NULL);
        
        sep = XtVaCreateManagedWidget("separator_widget",
                                      xmSeparatorWidgetClass, topform,
                                      XmNshadowThickness, 4,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNtopAttachment, XmATTACH_WIDGET,
                                      XmNtopWidget, label,
                                      XmNtopOffset, 10,
                                      NULL);
// 148072 vsargsya 2013_12_05
		XtVaSetValues(subform2,
                      XmNtopAttachment, XmATTACH_WIDGET,
                      XmNtopWidget, sep,
                      NULL);
    }
}


static void get_args(int *argc_ptr, char ***argv_ptr)
    {
    int argc;
    char **argv;

    argc = *argc_ptr;
    argv = *argv_ptr;

    if ((strcmp(*argv, "-b") == 0) ||
        (strcmp(*argv, "-beep") == 0)) {
        beep = 1;
    }
    else if ((strcmp(*argv, "-da") == 0) ||
         (strcmp(*argv, "-daemon") == 0)) {
        daemon_loc = 1;
    }
    else if ((strcmp(*argv, "-nd") == 0) ||
             (strcmp(*argv, "-nodismiss") == 0)) {
        nodismiss = 1;
    }
    else if ((strcmp(*argv, "-nh") == 0) ||
             (strcmp(*argv, "-nohelp") == 0)) {
        nohelp = 1;
    }
    else if ((strcmp(*argv, "-nc") == 0) ||
             (strcmp(*argv, "-nocopy") == 0)) {
        nocopy = 1;
    }
    else if ((strcmp(*argv, "-i") == 0) ||
             (strcmp(*argv, "-icon") == 0) ||
             (strcmp(*argv, "-iconic") == 0)) {
        icon = 1;
    }
    else if ((strcmp(*argv, "-t") == 0) || (strcmp(*argv, "-title") == 0)) {
        if (argc < 2) { /* + 1 more to be sure arg supplied */
            args_help = 1;
        }
        else {
            argc--; /* count it */
            argv++; /* get the next one */
            title_arg = *argv;
        }
    }
    else if ((strcmp(*argv, "-wmtitle") == 0) ||
             (strcmp(*argv, "-wmt") == 0)) {
        if (argc < 2) { /* + 1 more to be sure arg supplied */
            args_help = 1;
        }
        else {
            argc--; /* count it */
            argv++; /* get the next one */
            wmtitle_arg = *argv;
        }
    }
    else if ((strcmp(*argv, "-m") == 0) ||
         (strcmp(*argv, "-msg") == 0) ||
         (strcmp(*argv, "-mes") == 0) ||
         (strcmp(*argv, "-message") == 0)) {
        if (argc < 2) { /* + 1 more to be sure arg supplied */
            args_help = 1;
        }
        else {
            argc--; /* count it */
            argv++; /* get the next one */
            dialog_type  = XmDIALOG_INFORMATION;
            display_mode = DISPLAY_MESSAGE; 
            text_arg     = *argv;
        }
    }
    else if ((strcmp(*argv, "-e") == 0) ||
         (strcmp(*argv, "-err") == 0) ||
         (strcmp(*argv, "-error") == 0))
        {
        if (argc < 2) { /* + 1 more to be sure arg supplied */
            args_help = 1;
        }
        else
            {
            argc--; /* count it */
            argv++; /* get the next one */
            dialog_type = XmDIALOG_ERROR;
            display_mode = DISPLAY_MESSAGE;
            text_arg = *argv;
            }
    }
    else if ((strcmp(*argv, "-c") == 0) ||
         (strcmp(*argv, "-cau") == 0) ||
         (strcmp(*argv, "-wrn") == 0) ||
         (strcmp(*argv, "-war") == 0) ||
         (strcmp(*argv, "-warn") == 0) ||
         (strcmp(*argv, "-warning") == 0) ||
         (strcmp(*argv, "-caution") == 0)) {
        if (argc < 2) { /* + 1 more to be sure arg supplied */
            args_help = 1;
        }
        else {
            argc--; /* count it */
            argv++; /* get the next one */
            dialog_type = XmDIALOG_WARNING;
            display_mode = DISPLAY_MESSAGE;
            text_arg = *argv;
        }
    }
    else if ((strcmp(*argv, "-f") == 0) ||
             (strcmp(*argv, "-file") == 0))
    {
        if (argc < 2) { /* + 1 more to be sure arg supplied */
            args_help = 1;
        }
        else {
            argc--; /* count it */
            argv++; /* get the next one */
            dialog_type = XmDIALOG_WARNING;
            display_mode = DISPLAY_FILE;
            strcpy(inputFileName, *argv);
        }
    }
    else if ((strcmp(*argv, "-w") == 0) ||
         (strcmp(*argv, "-wrk") == 0) ||
         (strcmp(*argv, "-wor") == 0) ||
         (strcmp(*argv, "-work") == 0)) {
        if (argc < 2) { /* + 1 more to be sure arg supplied */
            args_help = 1;
        }
        else {
            argc--; /* count it */
            argv++; /* get the next one */
            dialog_type = XmDIALOG_WORKING;
            display_mode = DISPLAY_MESSAGE;
            text_arg = *argv;
        }
    }
    *argc_ptr = argc;
    *argv_ptr = argv;
}



static void explain_it(const char *intext, int argc, char **argv)
{
    printf("\n%s: %s\n", ProgName, intext);

    printf("\nGiven command line:\n");
    printf("%s ", *argv++);
    while (--argc)
        printf("%s ", *argv++);
    printf("\n");

    print_help();
}


static void print_help(char *outputText)
{
    if (outputText)
        printf("** %s **\n\n", outputText);
    
    printf("\n\nUsage:\n");
    printf("%s <options>\n", ProgName);
    printf("options can be the followings:\n");
    printf("  -h[elp]           : get help on how to use this tool\n");
    printf("  -v[ersion]        : get the build version of this tool\n");
    printf("  -err <text>       : print an error text message\n");
    printf("  -e[rror] <text>   : same as the -err switch\n");
    printf("  -msg <text>       : print any text message\n");
    printf("  -m[essage] <text> : same as the -msg switch\n");
    printf("  -t[itle] <text>   : specify a title for the message\n");
    printf("  -f[ile] <pathname>: print the content of the file specified\n");
    printf("  -c[aution] <text> : print a caution message\n");
    printf("  -war[ning] <text> : print a warning message\n");
    printf("  -w[ork] <text>    : print a message with a busy clock\n");
    printf("  -wmt[itle] <text> : specify the title for this tool - ");
    printf("the default is LTX Message\n");
    printf("  -i[con]           : option to iconify the message box\n");
    printf("  -nohelp           : don't show the \"help\" button\n");
    printf("  -nh               : same as the -nohelp switch\n");
    printf("  -nodismiss        : don't show the \"dismiss\" button\n");
    printf("  -nd               : same as the -nodismiss switch\n");
    printf("  -nocopy           : don't show the \"copy\" buttion\n");
    printf("  -nc               : same as the -nocopy switch\n");
    printf("  -b[eep]           : associate a sound upon popping up\n");
    printf("  -d[aemon]         : run this process as a daemon\n");
};


static void prepare_to_display_message(void)
{
    strcpy(selection_text, wmtitle_arg);
    strcat(selection_text, "\n");

    if (title_arg)
        {
        strcat(selection_text, title_arg);
        strcat(selection_text, "\n");
        }

    strcat(selection_text, text_arg);
    strcat(selection_text, "\n");

    if (beep)
        XBell(display, 100);

    XtAddCallback(toplevel, XmNdestroyCallback, (XtCallbackProc) byby, NULL);

    load_gui(title_arg, text_arg, dialog_type);

}    


static void prepare_to_display_file(void)
{
    if (beep)
        XBell(display, 100);
    XtAddCallback(toplevel, XmNdestroyCallback, (XtCallbackProc) byby, NULL);
      
    load_gui(title_arg, text_arg, dialog_type);
}



static void convert_file_to_text()
{
    if ( mbox ) // widget is created
    {
       FILE *fp       = NULL;
       char buf[1000] = "" ;
       
       fp = fopen ( inputFileName, "r" );
       if ( fp )
       {
           while ( fgets ( buf, sizeof(buf), fp ) )
               XmTextInsert(mbox, XmTextGetLastPosition(mbox), buf);
           fclose ( fp );
       }
       else 
       {
          snprintf ( buf, sizeof(buf), "Could not locate or open file \n%s\n", inputFileName); 
          XmTextInsert ( mbox, XmTextGetLastPosition(mbox), buf );     
       }
    }
}

int  main(int argc, char **argv)
    {
    char xclass[] = "LTXMessage";
    char default_wmt[] = "LTX Message";
    int my_argc;
    char **my_argv;
    XtAppContext app_context;

    const char * fallbacks[] = {
        "*geometry:+400+174",
        "*helpText.rows:24",
        "*helpText.columns:80",
        "*dismiss_button*fontList:6x12",
        "*fontList:-adobe-courier-medium-r-*--18-*:TAG1,-adobe-courier-bold-r-*--18-*:TAG2,-adobe-courier-bold-o-*--18-*:TAG3",
        NULL
    };

    if (argc > 1)
        if ((strcmp(argv[1], "-v") == 0) ||
            (strcmp(argv[1], "-V") == 0) ||
            (strcmp(argv[1], "-version") == 0) ||
            (strcmp(argv[1], "-Version") == 0))
            {
            printf("%s:      %s\n", argv[0], buildInfo());
            exit(0);
            }

    my_argc = argc;
    my_argv = argv;
    for (my_argv++; --my_argc; my_argv++)
        get_args(&my_argc, &my_argv);

    if (args_help)
        {
        explain_it("Missing parameter", argc, argv);
        exit(0);
        }

    if (display_mode == UNKNOWN_DISPLAY)
        {
        explain_it("Must specify one of -msg, -err, -caution, -work, or -file arguments to display",
                   argc, argv);
        exit(0);
        }

    if (daemon_loc)
        be_a_daemon();
    
    if (!wmtitle_arg)
        wmtitle_arg = default_wmt;

    toplevel = XtVaAppInitialize(&app_context, xclass,
                                 NULL, 0,
                                 &argc, argv,
                                 (char **) fallbacks,
                                 XtNtitle,
                                 wmtitle_arg,
                                 NULL);

    display = XtDisplay(toplevel);

    if (display_mode == DISPLAY_MESSAGE)
        prepare_to_display_message();
    else if (display_mode == DISPLAY_FILE)
        prepare_to_display_file();
    else // should not ever get here
        {
        printf("Error: unknown display mode detected!\n");
        exit(1);
        }

    // Now display the msg tool
    if (icon)
        XtVaSetValues(toplevel, XmNinitialState, IconicState, NULL);
    
    XtRealizeWidget(toplevel);
    XtAppMainLoop(app_context);

    }

