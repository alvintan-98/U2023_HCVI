/* This source file is the Property of LTX Corporation    */
/*    Copyright 1990 LTX Corporation, Westwood, MA        */
/*               All rights reserved                      */

/*  Revision History
 *
 *  28-Nov-94   sherryl Small changes so would compile with R5.
 *  91-Oct-06	judd	Updating to X11R4/Motif1.1.
 *  91-Jun-24   judd    Changed to new EXEC interface.
 *  ??-???-??   ruth    Created.
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>

#include <Xm/Xm.h>
#include <Xm/PushB.h>
#include <Xm/PanedW.h>
#include <Xm/RowColumn.h>
#include <Xm/Text.h>

static EXEC   * child_process;
static Widget display; 

/*-h-   
 */
static void insert_string(Widget id, char *buffer)
    { 
    XmTextPosition pos = XmTextGetInsertionPosition(id);
    XmTextReplace (id, pos, pos, buffer);
    }  

/*-h-   
 */
static void get_from_bc (caddr_t, int *, XtInputId *)
    {  
    static TEXT buf[BUFSIZ];
    int nbytes = child_process->read_from_child(buf);
    if (nbytes && buf[0] != '\n')
        {
        for (int i = 0; i < nbytes; i++) 
            if (buf[i] == '\n')
                buf[i] = '\0';   
        buf[nbytes] = '\0';
        insert_string(display, buf);
        }
    }

/*-h-   
 */
static void reset_display (void)
    {
    XmTextSetString (display, "");
    XmTextSetInsertionPosition (display, 0);
    }

/*-h-   
 */
static void send_to_bc (Widget, char * buffer, XmAnyCallbackStruct *)
    {  
    static int start_new_entry = TRUE;  
    if (start_new_entry)
        {
        reset_display();
        start_new_entry = FALSE;
        } 
    char * cur_string = XmTextGetString(display);
    switch (buffer[0])
        {
        case '=': 
            child_process->printf ("%s\n", cur_string);
            reset_display();
            start_new_entry = TRUE;
            break;
        case '-':
        case '+':
        case '/':
        case '*':
            child_process->write_to_child(cur_string);
            child_process->write_to_child(buffer);
            reset_display();
            break;
        default:
            insert_string(display, buffer);
        }
    }                         

/*-h-   
 */
static void quit_bc (Widget, int *, caddr_t)
    { 
    child_process->write_to_child("quit\n");
    exit (0);
    }

/*-h-   
 */
static void create_button (char *buffer, Widget parent)
    {
    Widget button = XtCreateManagedWidget (buffer, xmPushButtonWidgetClass, parent, NULL, 0);
    XtAddCallback (button, XmNactivateCallback, (XtCallbackProc)send_to_bc, (XtPointer)buffer);
    }

/*-h-   
 */
static void create_quit_button (Widget parent) 
    {
    Widget w = XtCreateManagedWidget ("quit", xmPushButtonWidgetClass, parent, NULL, 0);
    XtAddCallback (w, XmNactivateCallback, (XtCallbackProc)quit_bc, NULL);
    }

/*-h-   
 */
int main (INT argc, char *argv[])
    {
    Arg wargs[10];
    int n;
    
    XtToolkitInitialize ();
    const XtAppContext applicationContext = XtCreateApplicationContext ();
    Display * dsply = XtOpenDisplay (applicationContext, NULL, argv[0], "Xbc", NULL, 0, &argc, argv);
    const Widget top_level = 
	XtAppCreateShell (argv[0], "Xbc", applicationShellWidgetClass, dsply, NULL, 0);


    const Widget panel = XmCreatePanedWindow (top_level, "panel", NULL, 0);
    XtManageChild (panel);
//    const Widget panel = XtCreateManagedWidget ("panel", xmPanedWindowWidgetClass, top_level, NULL, 0);
    display = XtCreateManagedWidget ("display", xmTextWidgetClass, panel, NULL, 0);
    
    n = 0;
    XtSetArg (wargs[n], XmNorientation, XmHORIZONTAL); n++;
    XtSetArg (wargs[n], XmNnumColumns, 5); n++;
    XtSetArg (wargs[n], XmNadjustLast, FALSE); n++;
    XtSetArg (wargs[n], XmNpacking, XmPACK_COLUMN); n++;
    const Widget keyboard = XtCreateManagedWidget ("keyboard", xmRowColumnWidgetClass, panel, wargs, n);

    static char *button_names[] = 
        {"1", "2", "3", "+", "4", "5", "6", "-", "7", "8", "9", "*", "0", ".", "=", "/"};
    for (int count = 0; count < (signed)XtNumber (button_names); count++)
        create_button (button_names[count], keyboard);                               

    create_quit_button (keyboard);

    STS sts;
    child_process = new EXEC ("bc", sts);

    XtAppAddInput (applicationContext, child_process->fid(),  (XtPointer)XtInputReadMask, 
        (XtInputCallbackProc)get_from_bc, NULL);

    XtRealizeWidget (top_level);

    XtAppMainLoop (applicationContext);
    }
