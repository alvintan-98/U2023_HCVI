// Revision History
// ~~~~~~~~~~~~~~~~
// 96-10-02    sgorin   Created
//

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "classlib/hstring.hxx"
#include "include/error_handler.hxx"
#include <Xm/Text.h>



static Display* dpy;
static HString app_name;
static Widget transcript_pad;
static XErrorOutputMode xerror_mode = PRINT_XMSG;

extern "C" {
static int xErrorHandler(Display* display, XErrorEvent* ev)
    {
    HString title = app_name;
    title += " Xlib Error";

    HString error = app_name;
    error += ": Error received form X Server:\n  Error of failed request:  ";

    char msg[1024];
    XGetErrorText(display, ev->error_code, msg, 1023);
    error += msg;

    error += "\n  Major opcode of failed request:  ";
    char code[16];
    sprintf(code, "%d", ev->request_code);
    error += code;

    error += " (in Xproto.h)\n  Resource id in failed request:  0x";
    char id[16];
    sprintf(id, "%lx", ev->resourceid);
    error += id;

    error += "\n  Serial number of failed request:  ";
    char serial[16];
    sprintf(serial, "%ld", ev->serial);
    error += serial;

    //decide how to output the error
    if (!dpy)
        dpy = display; //setup display pointer
    if (xerror_mode == PRINT_XMSG && !dpy)
        xerror_mode = PRINT_STDERR;
    if (xerror_mode == PRINT_TRANSPAD && !transcript_pad)
        xerror_mode = PRINT_STDERR;

    if (xerror_mode == PRINT_STDERR)
        fprintf (stderr, "%s %s\n", (const char*)title, (const char*)error);
    else if (xerror_mode == PRINT_TRANSPAD)
        {
        //the transcript pad has to be a widget of XmText or similar
        XmTextInsert(transcript_pad, XmTextGetLastPosition(transcript_pad), (char *)(const char *)error); //add the message
        //and scroll it
        XmTextShowPosition(transcript_pad, XmTextGetLastPosition(transcript_pad));
        }
    else
        {
        if (fork() == 0) //child process
            {
            char xmsg[PATH_MAX] = "";
            const char *ltxhome = getenv("LTXHOME");
            snprintf(xmsg, PATH_MAX,  "%s/com/xmsg", ltxhome ? ltxhome : "/ltx");
            execl(xmsg,
                  "xmsg",
                  "-daemon",
                  "-display", XDisplayString(dpy),
                  "-wmt", "LTX Error Message",
                  "-title", (const char*)title,
                  "-e", (const char*)error,
                  (char *)NULL);

            // execl() returns only when there is an error.
            fprintf (stderr, "%s %s\n", (const char*)title, (const char*)error);
            perror(app_name);

            exit(1);
            }
        }

    return 0; // parent
    }
           } //end extern "C"

//for fatal Xt errors, just issue error and terminate
static void HandleXtErrors(String msg)
    {
    HString title = app_name;
    title += " Exited";

    HString error = "X Toolkit Error - ";
    error += msg;

    char xmsg[PATH_MAX] = "";
    const char *ltxhome = getenv("LTXHOME");
    snprintf(xmsg, PATH_MAX, "%s/com/xmsg", ltxhome ? ltxhome : "/ltx");

    //try to replace the current process directly with xmsg
    execl(xmsg,
          "xmsg"
          "-daemon",
          "-display", XDisplayString(dpy),
          "-wmt", "LTX Fatal Error Message",
          "-title", (const char*)title,
          "-e", (const char*)error,
          (char *)NULL);
    
    // execl() returns only when there is an error. if fail, print message and terminate
    fprintf (stderr, "%s %s\n", (const char*)title, (const char*)error);
    perror(app_name);

    exit(1);
    }


//-h- void SetErrorHandler (Widget any_widget, char *AppName)
//
//       any_widget - The Widget ID of any existing widget.
//       *AppName   - The public name of the application.
//
// The X Toolkit provides a default error handler that prints
// a message and exits.  Because some applications redirect their output,
// this routine sets an error handler, so that the message will not be lost.

void SetErrorHandler (Widget any_widget, const char *AppName)
    {
    dpy = XtDisplay(any_widget);
    app_name = AppName;

    XtAppSetErrorHandler(XtWidgetToApplicationContext (any_widget),
                         HandleXtErrors);
    XSetErrorHandler(xErrorHandler);
    }

