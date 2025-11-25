// *****************************************************************************
//
//  Revision History
//  ~~~~~~~~~~~~~~~~
//  99-01-21    jhj    LTXun02214:
//                       time_prefix (FILE*):
//                         Corrected printing of year to be 4 digits,
//                         not years since 1900.
//
// *****************************************************************************
#include <sys/time.h>
#include <errno.h>
#include <stdio.h>
#include <stdarg.h>
#include <time.h>

#include <Xm/Form.h>
#include <Xm/Frame.h>
#include <Xm/Label.h>
#include <Xm/TextF.h>
#include <Xm/DrawnB.h>

#include "include/util.h"
#include "xclasslib/logo_label.hxx"

#include <info.hxx>
#include <optool.hxx>
#include <SwTestObject.hxx>


Widget tester_status_area;
Widget progress_bar;

static Widget info_area;
static FILE* time_file;
static Boolean doing_time;

static XtIntervalId infoMessageTO;
static char last_progress_format[65] = "%d%% complete";

// Table of Contents
static void time_prefix(FILE* fp);
static void info_message_timeout_cb(void);

// Utility functions for progress bar
static void evm_draw_progress ( Widget, const char * );
static void evm_progress_expose ( Widget, XtPointer, XtPointer );
static void evm_set_progress_value ( Widget myprogress, int value );


void info_message(const char* format, ...)
{
    va_list args;
    char msg[256];

    // if there's a previous message waiting to time out, kill the timer...
    if (infoMessageTO && infoMessageTO != swto_InputId)
    {
        XtRemoveTimeOut(infoMessageTO);
        infoMessageTO = (XtIntervalId)0;
    }

    va_start(args, format);
    vsprintf(msg, format, args);
    va_end(args);

    XmTextFieldSetString(info_area, msg);
    XSync(XtDisplay(info_area), False);
}

//-h- void info_message_timeout(int timeout, const char * format, ...)
// Display the given info message until the timeout value (in seconds) has
// elapsed or until another info_message needs to be displayed.
void info_message_timeout(int timeout, const char * format, ...)
{
    va_list args;
    char msg[256];

    // Display the message.  If there's already a message timer running,
    // info_message will kill it...
    va_start(args, format);
    vsprintf(msg, format, args);
    va_end(args);

    info_message(msg);

    // Now set up the X timer for the new message...
    infoMessageTO
        = XtAppAddTimeOut (app_context,
                           timeout*1000,
                           (XtTimerCallbackProc)info_message_timeout_cb,
                           NULL);
}

//-h- static void info_message_timeout_cb(void)
// Clear the info message when the message timer expires.
static void info_message_timeout_cb(void)
{
    // if info message timer times out before a new message is displayed,
    // clear the info message...
    info_message("");
    infoMessageTO = (XtIntervalId)0;
}

void init_info_area(Widget parent)
{
    Widget form = XtVaCreateManagedWidget("LogForm",
                                          xmFormWidgetClass, parent,
                                          NULL);
    Widget logo = logoLabel(form);
    XtVaSetValues(logo,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  NULL);

    // The tester_status_area text widget shares the same space as the
    // progress bar widget - status_area_form holds both.
    Widget status_area_form
        = XtVaCreateManagedWidget("StatusAreaForm",
                                  xmFormWidgetClass, form,
                                  XmNleftAttachment, XmATTACH_WIDGET,
                                  XmNleftWidget, logo,
                                  XmNleftOffset, 10,
                                  NULL);

    tester_status_area
        = XtVaCreateManagedWidget("TesterStatusArea",
                                  xmTextFieldWidgetClass, status_area_form,
                                  XmNeditable, False,
                                  XmNcursorPositionVisible, False,
                                  XmNhighlightThickness, 0,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_FORM,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNnavigationType, XmNONE,
                                  NULL);

    // Since they share the same area, we want to make the progress bar look
    // similar to the tester status text field...
    Pixel background, foreground;
    Dimension height, width, shadow_width;
    XmFontList fontlist;

    XtVaGetValues(tester_status_area,
                  XmNforeground, &foreground,
                  XmNbackground, &background,
                  XmNheight, &height,
                  XmNwidth, &width,
                  XmNshadowThickness, &shadow_width,
                  XmNfontList, &fontlist,
                  NULL);

    // Initially, we don't manage the progress bar.
    Widget progress_bar_frame
        = XtVaCreateWidget("progress_bar_frame",
                           xmFrameWidgetClass, status_area_form,
                           XmNtopAttachment, XmATTACH_FORM,
                           XmNbottomAttachment, XmATTACH_FORM,
                           XmNleftAttachment, XmATTACH_FORM,
                           XmNrightAttachment, XmATTACH_FORM,
                           XmNshadowThickness, shadow_width,
                           NULL);

    progress_bar
        = XtVaCreateManagedWidget("progress_bar",
                                  xmDrawnButtonWidgetClass, progress_bar_frame,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_FORM,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrecomputeSize, False,
                                  XmNheight, height - (2 * shadow_width),
                                  XmNwidth, width - (2 * shadow_width),
                                  XmNborderWidth, 0,
                                  XmNmarginWidth, 0,
                                  XmNmarginHeight, 0,
                                  XmNshadowThickness, 0,
                                  XmNforeground, foreground,
                                  XmNbackground, background,
                                  /* XmNxrtGearBarColor, foreground, */
                                  XmNfontList, fontlist,
                                  NULL);

    XtAddCallback(progress_bar, XmNexposeCallback, (XtCallbackProc)evm_progress_expose, NULL);
    
    info_area = XtVaCreateManagedWidget("InfoArea",
                                        xmTextFieldWidgetClass, form,
                                        XmNeditable, False,
                                        XmNcursorPositionVisible, False,
                                        XmNhighlightThickness, 0,
                                        XmNnavigationType, XmNONE,
                                        XmNleftAttachment, XmATTACH_WIDGET,
                                        XmNleftWidget, tester_status_area,
                                        XmNleftOffset, 10,
                                        XmNrightAttachment, XmATTACH_FORM,
                                        NULL);

    Dimension logo_height, status_height;
    XtVaGetValues(logo, XmNheight, &logo_height, NULL);
    XtVaGetValues(tester_status_area, XmNheight, &status_height, NULL);
    int offset = (logo_height - status_height) / 2;
    XtVaSetValues(status_area_form,
                  XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
                  XmNtopWidget, logo,
                  XmNtopOffset, offset,
                  NULL);
    XtVaSetValues(info_area,
                  XmNtopAttachment, XmATTACH_OPPOSITE_WIDGET,
                  XmNtopWidget, logo,
                  XmNtopOffset, offset,
                  NULL);
}

// if debug_continue = True, append the debug message to filename, otherwise
// overwrite it
void PrintTimeMessages(const char* filename, Boolean debug_continue)
{
    if (!filename || !*filename || (*filename == '-'))
    {
        filename = "stdout";
        time_file = stdout;
    }
    else
    {
        if( debug_continue )
            time_file = fopen(filename, "a");
        else
            time_file = fopen(filename, "w" );

        if (!time_file)
        {
            char szError[1024];
            printf("%s: Could not open '%s' to write: %s\n",
                   application_name, filename, strerror_r(errno, szError, 1024));
            return;
        }
    }
    doing_time = True;
    PrintTimeMessage("%s: Printing time messages to %s\n",
                     application_name, filename);
}

void PrintTimeMessage(const char *format, ...)
{
    static int first = 1;

    if (!doing_time)
        return;

    if (first && (time_file == stdout))
    {
        fprintf(time_file, "\n");
        first = 0;
    }

    va_list args;
    va_start(args, format);

    if (!((format[0] == '\n') && (format[1] == '\0')))
        time_prefix(time_file);

    vfprintf(time_file, format, args);
    fflush(time_file);
    fsync(fileno(time_file));
}

void show_progress_bar(const char *action_name)
{
    Widget progress_bar_frame = XtParent(progress_bar);

    if(XtIsManaged(progress_bar_frame))
        return;

    XtUnmanageChild(tester_status_area);
    XtManageChild(progress_bar_frame);

    XtVaSetValues( progress_bar, XmNuserData, 0, NULL );
    if (action_name)
        evm_draw_progress( progress_bar, action_name ); 
}

void show_tester_status_area(void)
{
    Widget progress_bar_frame = XtParent(progress_bar);

    if(XtIsManaged(tester_status_area))
        return;

    XtUnmanageChild(progress_bar_frame);
    XtManageChild(tester_status_area);
}

static void time_prefix(FILE* fp)
{
    char str[30];
    fprintf(fp, "%s ", date_time_str(str));
}



/* the function that implements the progress display in the DrawnButton. */
/* Important: the 'format' string must contain "%d" within it. Ex: "Load %d%% complete" */
void evm_draw_progress ( Widget myprogress, const char *format )
{
  if ( myprogress == (Widget)NULL ) return;

  if ( !XtIsRealized(myprogress) )  return;

  Display *dpy = XtDisplay(myprogress);
  if ( dpy == ( Display*)NULL ) return;
  
  Window wid = XtWindow(myprogress);
  if ( wid == 0 ) return;

  GC gcnorm = 0;
  XGCValues gcv; 

  gcv.function = GXcopy; 
  gcnorm = XCreateGC(dpy, wid, GCFunction, &gcv );

  XmFontList fontlist = NULL; /* do not free */ 
  Dimension width=0, height=0, stk = 0;
  float value = 0.0;
  size_t userData = 0;
  Pixel fg = 0, bg = 0; 
  XtVaGetValues ( myprogress,  /* collect widget values to use */
		  XmNwidth, &width, 
		  XmNheight, &height,  
		  XmNshadowThickness, &stk,  
		  XmNforeground, &fg,
		  XmNbackground, &bg,
		  XmNuserData, &userData,
		  XmNfontList, &fontlist,
		  NULL );
 
  if ( userData < 0 ) userData = 0;     /* check input */
  if ( userData> 100 ) userData = 100;
  value = (float) userData * ((float)(width-stk) / 100.0); /* convert to pixel-ish */

  XSetForeground (dpy, gcnorm, bg ); /* clear area because of xor text */
  XFillRectangle( dpy, wid, gcnorm, stk, stk, width-stk, height-stk ); 
  
  XSetForeground (dpy, gcnorm, fg ); /* draw bar */
  XFillRectangle( dpy, wid, gcnorm, stk, stk, (int)value, height-stk ); 

  static char str[128];
  static char dft_format[25] = "%d%% complete"; // default value

  /* translate to the actual text message */
  if (format)
     {
     sprintf ( str, format, userData );
     if (strncmp(format, last_progress_format, 64) != 0) 
         strncpy(last_progress_format, format, 64); /* save for later use */
     }
  else
     sprintf ( str, last_progress_format, userData ); 

  XmString xstr = XmStringCreateSimple ( str ); /* make xmstring */
  
  XSetState ( dpy, gcnorm, fg, bg, GXxor, AllPlanes ); /* change to XOR drawing for text */
  XSetForeground (dpy, gcnorm, bg );
  XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
		 stk, ((height - 21)/2) + stk + 2, /* assumes normal geometry fonts */
		 width-stk,
		 XmALIGNMENT_CENTER,
		 XmSTRING_DIRECTION_L_TO_R,
		 NULL );
		 
  XmStringFree(xstr);        /* clean up */
  XFreeGC( dpy, gcnorm);
  XmUpdateDisplay( myprogress );
}

/* sets a new integer progress value, redraws the progress widget */
/* Require that the show_progress_bar has been invoked before this call */
void evm_set_progress_value ( Widget myprogress, int value )
{
  XtVaSetValues( myprogress, XmNuserData, value, NULL );  
  evm_draw_progress ( myprogress, last_progress_format ); 
}

/* handle expose events to the progress widget */
void evm_progress_expose ( Widget myprogress, XtPointer, XtPointer )
{
  evm_draw_progress (myprogress, last_progress_format); 
}

/* Update value in the progress bar */
void set_progress_value (int value)
{
    evm_set_progress_value(progress_bar, value);
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//
