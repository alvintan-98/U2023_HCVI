//////////////////////////////////////////////////////////////////////
//             Copyright 2000-2002, LTX Corporation, Westwood, MA
//
// reportCrashTool.c  -- This Tool is to be used to report crashes or
//                       hangs to the system.  It can be run in one of
//                       four ways.
//                         1) Command Line: $LTXHOME/com/reportCrashTool
//                         2) Launcher: Click on the 'Report Crash' button
//                         3) Optool: Click on 'Edit->Report Crash...'
//                         4) Optool: Click on 'Report Crash' from the
//                              restart tester dialog box.
//                        When ran, the user has an option to save the data
//                        to a given directory, FTP it to LTX or use their
//                        own script to handle the data. Data collection is
//                        done by the system-scan script.
//
// Revision History:
// ~~~~~~~~~~~~~~~~~
//   2010-06-21 rep     SPR129908 - Change SubmitCB to properly allocate/free
//                      memory used for temporary directory/file paths so it
//                      doesn't crash.
//   2002-06-28 daj     SPR LTXun21777 - Added error checking on exit code
//                      of system-scan.  Added Message().  Flushed the X
//                      events before looping on the call to system-scan
//                      so the 'busy' hourglass displays properly.
//   00-07-24   pal     SPR LTXun12248 - Removed the font defaults.
//   00-05-02   pal     Moved function prototypes into reportCrashTools.h
//   00-05-02   pal     Renamed to reportCrashTool. This no longer mails
//                      LTX by default, but rather FTPes the information
//                      back to LTX.  Removed refrences to mailing.
//   96-10-14   lembo   SPR 9396 - Check /ltx/testers/<tester> accessibility  
//                      before processing. 
//   96-10-10   lembo   SPR 9396 - Append the username to the report name. 
//   96-10-10   lembo   SPR 9396 - If a report file already exists, remove 
//                      it before creating a new one. 
//   96-10-09   lembo   SPR 9334 - Modified process_file() to use 
//                      get_username() instead of relying on the env var.
//   96-05-30   lembo   Modified bottom button order to be; Save, Mail,
//                      Clear, Quit, Help.
//   96-05-28   lembo   SPR 8857 - Added get_username() function to get name 
//                      from password file if the environment vars aren't set.
//   96-05-14   lembo   Added a selection box for tester selection. 
//   96-05-14   lembo   SPR 8590 - Added ability to enter in a directory name
//                      where the reports should be stored. Modified file
//                      creation protections so they can be overwritten.
//   96-04-18   lembo   SPR 8584,8339 - Added callback to tester name string 
//                      so user cannot enter white space for tester names.
//   96-04-17   lembo   SPR 8584,8339 - Changed "OK" button to be "Mail" and
//                      "Cancel" to be "Done". Added buttons "Save", 
//                      "Clear",  and "Help" and a bunch of functions,
//                      including Error, GetSimpleInput., etc.
//   96-01-12   sherryl Added instructions to provide input to stdin.
//   95-12-04   dano    Created.

#include "config/reportCrashTool.h"   // All prototypes were moved here.

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>
#include <ctype.h>
#include <fcntl.h>
#include <pwd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <dirent.h>

#include <Xm/RowColumn.h>
#include <Xm/ToggleB.h>
#include <Xm/TextF.h>
#include <Xm/Text.h>
#include <Xm/Frame.h>
#include <Xm/Form.h>
#include <Xm/PushBG.h>
#include <Xm/Separator.h>
#include <Xm/List.h>
#include <Xm/DialogS.h>
#include <Xm/LabelG.h>
#include <Xm/MessageB.h>
#include <Xm/SelectioB.h>
#include <Xm/PushB.h>

#include "include/util.h"
#include "include/hourglass_cursor.hxx"

char *simpleTextFields[] = {
    "Company:",
    "Name:",
    "Phone:",
    "",
};

#define default_file      "report"
#define ftp_default_dir   "/tmp/ftp_report"
#define save_default_dir  "/tmp/ltx_report"

#define system_scan_path  (char *)ltx_transform_path("/opt/ltx/ltx_os/scripts/system-scan")
#define ReportProblemHelpFile ltx_transform_path("/opt/ltx/ltx_os/help/reportCrash/reportCrash.hlp")

#define TESTER      0
#define COMPANY     0     // Added this to make sure company name is there
#define SIMULATOR   1
#define TESTERENTRY 3     // number of tester name entry.
#define STFN        4.0   // Could use XtNumber, but this is faster.
#define NUMOPTIONS  2     // Number of option menus

char *problems[] = {
    "Crash",
    "Hang",
};

char *testbeds[] = {
    "Tester",
    "Simulator",
};

//extern "C" {
//    extern int gethostname (char *, int);
//}

Widget top;
Widget text;
Widget problemOption, testbedOption;
Widget stf[XtNumber(simpleTextFields)];
Widget info[XtNumber(simpleTextFields)];
static Widget vformtext, vform, msg_area, toggle_button;  //LTXun12643 -phu
static Widget quit, save, send, clear, help, viewreport;


XtAppContext app;

int tester_count           = 0;
int serial_number          = 0;
int problemIndex           = 0;
int testbedIndex           = 0;
int FTP                    = 0;
static bool display_report = true; 

char **tester_list         = NULL;
char hn[256]               = "";
char starter_dir[1024]     = "";
char *FileName;

Boolean submitted_report = False;

static void info_msg(const char *msg = NULL);
static void toggle_callback(Widget, XtPointer, XtPointer);
void display_report_dialog();
void busy_signal(bool display = false);


/*-h-   void process_file(char *dir, int ftp)
 *
 *      char           *dir       - directory to save report to
 *      int             ftp       - ftp switch
 *
 *      Start writing log file. Call up the system-scan
 *      script to finish.
 */
 
void process_file(char *dir, int ftp)
    {
    int  ii;
    FILE *fp = NULL;
    mode_t cur_umask;
    char file[1024] = "";
    char *p, *c, buffer[1024];

    /* create full pathname */
    sprintf(file, "%s/%s.%s", dir, default_file, get_username());
    FileName = strdup(file);

    info_msg("Processing file ...");
    
    /* if report file exists - remove it */
    if (ltx_access(file, F_OK) == 0) 
        ltx_unlink(file);

    if ((fp = ltxhome_fopen(file, "w")) != NULL) 
        {
        fprintf(fp, "Transcript generated by user [%s] on workstation [%s]\n\n", get_username(), hn);
        for (ii = 0; ii < STFN; ii++) 
            {
            fprintf(fp, "%s [%s]\n", simpleTextFields[ii], p = XmTextGetString(stf[ii]));
            XtFree(p);
            }

        fprintf(fp, "\nProblem: [%s]\nTestbed: [%s]\n",
                problems[problemIndex], testbeds[testbedIndex]);

        fprintf(fp, "\nText:\n%s\n", p = XmTextGetString(text));
        XtFree(p);

	// We need the tester serial number if it is there.
	if ( strcmp (testbeds[testbedIndex], "Tester" ) == 0 )
            check_for_serial_number();

        if (ftp)
            {
	    sprintf(buffer, "%s %s %s dir %s company %s serial %d",
		    system_scan_path, 
		    testbeds[testbedIndex],
		    p = XmTextGetString(stf[TESTERENTRY]),
		    dir,  c = XmTextGetString(stf[COMPANY]),
                    serial_number);
	    XtFree(p);
	    XtFree(c);
            }
        else
            {
	    sprintf(buffer, "%s %s %s dir %s serial %d -noftp",
		    system_scan_path,
		    testbeds[testbedIndex],
		    p = XmTextGetString(stf[TESTERENTRY]), dir,
		    serial_number);
	    XtFree(p);
            }             

        fprintf(fp, "Spawning [%s]\n", buffer);
        fclose(fp);

		/* make sure file is wide open */ 
        cur_umask = umask(0);
        ltx_chmod(file, (S_IRWXU | S_IRWXG | S_IRWXO));
        umask(cur_umask);
	
        // Flush the put_hourglass events before we hang on the loop that
        //  reads the output of the popen().
        Display *disp = XtDisplay(top);
        XFlush(disp);

	FILE * output = popen(buffer, "r");

	if (output != NULL)
            {
            if (display_report)
                display_report_dialog();

	    char buf[BUFSIZ];
	    if (vform)
		    {
                    XmTextPosition last = XmTextGetLastPosition(vformtext);
                    XtVaSetValues(vformtext, XmNcursorPosition, last, NULL);    
		    XmTextInsert(vformtext, last, "\n\n**************************************************\n");
		    last = XmTextGetLastPosition(vformtext);
		    XmTextInsert(vformtext, last, "** New report file at ");
		    last = XmTextGetLastPosition(vformtext);
		    XmTextInsert(vformtext, last, file);
		    last = XmTextGetLastPosition(vformtext);
		    XmTextInsert(vformtext, last, "\n**************************************************\n\n");
		    }
	    while (fgets(buf, BUFSIZ, output) != NULL)
                {
		if (vform)
		    {
                    XmTextPosition last = XmTextGetLastPosition(vformtext);
                    XmTextInsert(vformtext, last, buf);
		    }
		}

            int status = pclose(output);
            int exit_code = WEXITSTATUS(status);
	    char output_message[BUFSIZ];

            if (exit_code == 0)
                {
                    if (ftp) {
                        strcpy(output_message, "FTP transfer successful.  Thank you for reporting the problem!");
                    } else {
                        strcpy(output_message, "File saved successful.");
                    }
                    Message("Success", output_message);
                }
            else
                {
                    if (ftp) {
                        strcpy(output_message, "Error during FTP transfer - ");
                        switch (exit_code) {
                        case 2:
                            strcat(output_message, "Problems with command line arguments to rcrash_default.");
                            break;
                        case 3:
                            strcat(output_message, "Unable to connect to the LTX FTP server.");
                            break;
                        case 4:
                            strcat(output_message, "Upload directory on LTX FTP server is not accessible.");
                            break;
                        case 5:
                            strcat(output_message, "Permission problems prevent writing files to the LTX FTP server.");
                            break;
                        case 6:
                            strcat(output_message, "File transfer failed because a file with the same name as the report file already exists on the LTX FTP server.");
                            break;
                        case 1:
                        default:
                            strcpy(output_message, "Unknown error.");
                        }
                    } else {
                        strcpy(output_message, "Error during file save - ");
                        switch (exit_code) {
                        default:
                            strcpy(output_message, "Unknown error.");
                        }
                    }
                    strcat(output_message, "\n\nView report for details.");
                    Error("%s", output_message);
                }
                info_msg("Saving completed successfully");
            }
	else
	    {
            XmTextSetString(vformtext, "\n\n\tCould not open output for display.\n");
            XtManageChild(vform);
            info_msg("Saving failed!  Error in opening the requested file");
	    }
	}
    else
       {
        Error("Can't open report file '%s'\n\n - check directory and file permissions", file);
        info_msg("Saving failed!  File access error");
       }
    }


/*-h-   void process_dir(char *dir)
 *
 *      char           *dir         - directory name
 *
 *      Either create or check the directory specification
 *      entered by the user.
 */

void process_dir(char *dir)
   {
   mode_t cur_mask;
   DIR *dirp = NULL;
   Boolean process = False;
   char username[256] = "";
   Boolean report_present = False;
   struct dirent *direntp;

   if (!dir)
       {
       Error("Error - no directory specified!");
       return;
       }
   
   /* begin LTXun12643 -phu */
   busy_signal(true);
   info_msg("Processing directory...");
   /* end LTXun12643 -phu */
    
   /* see if dir exists */
   if (ltx_access(dir, F_OK) == -1) 
       {
       /* do not have dir - make it */
           if (Prompt("Directory '%s' does not exist...\n\n"
                      "Would you like to create it for this report ?"
                      , dir) == YES) 
           {
           /* create directory */
           cur_mask = umask(0);
           if (mkdir(dir, 0777) != 0) 
               { 
               /* could not mkdir */
               Error("Error - creating directory '%s' - check permissions", dir);
               } 
           else
               process = True;
           umask(cur_mask);
           }
       }
    else 
       {
       /* try opening dir for read */
       if (!(dirp = opendir(dir)))
           Error("Error - opening directory '%s' - check name and permissions", dir);
       else 
           {
           /* opened dir - check access */
           if (ltx_access(dir, W_OK) == -1)
               Error("Error - do not have write permission for directory '%s'", dir);
           else 
              {
              /* got access, check for reports */                                    
              strcpy(username, get_username());
              struct dirent entry_;
              while (true) 
                  {
                  errno = readdir_r(dirp, &entry_, &direntp);
                  if (direntp == NULL || errno != 0)
                      break;
                  if ((strstr((const char *) &direntp->d_name, default_file)) &&
                      (strstr((const char *) &direntp->d_name, username))) 
                      {
                      report_present = True;
                      break;
                      }
                  }
/*                  if (errno != 0)
                  {
                       char szError[1024];
                       strerror_r(errno, szError, 1024);
                       fprintf(stderr, "process_dir() : readdir_r error: errno #%d, %s\n", errno, szError);
                  }
 */
              if (report_present) 
                  {
                  if (Prompt("A Report file already exists in this directory...\n\n%s\n\n"
			     "Would you like to overwrite this report?\n"
                             "Note : This will overwrite all previously gathered data.\n",
                             dir) == YES) 
                      process = True;
                  } 
              else
                  process = True;
              }
           closedir(dirp);
           }
       }
   
       if (process) 
       {
           submitted_report = True;
           process_file(dir, FTP);
       }

       // remove the busy signal
       busy_signal(false);
       info_msg("Report Crash Tool Ready");
   }


/*-h-   void    ascii_check_callback(cbs)
 *
 *      XmTextVerifyPtr  cbs    - callback structure pointer
 *
 *      Ascii input verify callback procedure.
 */

void ascii_check_callback(Widget, XtPointer, XmTextVerifyPtr cbs)
    {
    int i;

    if (cbs->text->ptr) 
        {
        for (i = 0; i < cbs->text->length; ++i) 
            {
            if (iscntrl(cbs->text->ptr[i]) || 
               !isascii(cbs->text->ptr[i]) || isspace(cbs->text->ptr[i])) 
               {
               cbs->doit = False;
               return;
               }
            }
        }
    }


/*-h-   void save_dir_callback(w,textw)
 *
 *      Widget           w           - widget pointer 
 *      Widget           textw       - text input widget pointer
 *
 *      Function to read users's input for the directory filename
 *      when saving report to a directory.
 */

void save_dir_callback(Widget w, Widget textw, XtPointer)
    {
    char  *dir;

    if (textw) 
        {     
        /* get text widget's value */
        XtVaGetValues((Widget) textw, XmNvalue, &dir, NULL);

        if (*dir) 
            {
            strcpy(starter_dir, dir);
            process_dir(dir);
            }
        XtFree(dir);
        }
    else
        info_msg("Report Crash Tool Ready");
    XtUnmanageChild(w);
    }


/*-h-   void prompt_callback(Widget, int * answer, XmAnyCallbackStruct * cbs)
 *
 *      Widget               - not used
 *      int                  *answer            - pointer to answer
 *      XmAnyCallbackStruct  *cbs               - call back struct pointer
 *
 *      Prompt routine callback function
 */

void prompt_callback(Widget, int * answer, XmAnyCallbackStruct * cbs)
    {
    switch (cbs->reason) 
       {
       case XmCR_OK:
	   *answer = YES;	    
	   break;

       case XmCR_CANCEL:
           *answer = NO;
           break;
       }  
    }  


/*-h-   int Prompt(char * strfmt, ...)
 *
 *      char           *strfmt        - string format
 *
 *      Prompt user for a Yes/No answer
 */

int Prompt(char * strfmt, ...)
   {
   va_list ap;
   XmString string;
   XmString yes, no;
   char msg[1024] = "";
   static int answer;
   static Widget dbox;

   answer = -1;  //LTXun12643 -phu
   va_start(ap, strfmt);
   vsprintf(msg, strfmt, ap);
   va_end(ap);

   if (!dbox) 
       {
       dbox = XmCreateQuestionDialog(top, "prompt", NULL, 0);
       yes = XmStringCreateLocalized("Yes");
       no = XmStringCreateLocalized("No");
       XtVaSetValues(dbox,
              XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL,
              XmNokLabelString, yes,
              XmNcancelLabelString, no,
              NULL);

       XtVaSetValues(XtParent(dbox), XmNtitle, "ReportCrashTool", NULL);

       XtUnmanageChild(XmMessageBoxGetChild(dbox, XmDIALOG_HELP_BUTTON));
       XtAddCallback(dbox, XmNokCallback, (XtCallbackProc) prompt_callback, &answer);
       XtAddCallback(dbox, XmNcancelCallback, (XtCallbackProc) prompt_callback, &answer);
       XmStringFree(yes);
       XmStringFree(no);
       }

   string = XmStringCreateLtoR(msg, XmFONTLIST_DEFAULT_TAG); 
   XtVaSetValues(dbox,
          XmNmessageString, string,
          NULL);
   XmStringFree(string);
   XtManageChild(dbox);
   XtPopup(XtParent(dbox), XtGrabNone);

   while(answer == -1)
      XtAppProcessEvent(app, XtIMAll);

   XtPopdown(XtParent(dbox));
   XSync(XtDisplay(dbox), 0);
   XmUpdateDisplay(top);
   
   return (answer); 
   }


/*-h-   void Error(char *msg)
 *
 *      char            *msg           - error message
 *
 *      Function to display some kind of error message
 *      to the user.
 */
void Error(char *msgfmt, ...)
    {
    int n = 0;
    va_list ap;
    Arg arg[5];
    XmString string;
    char msg[1024] = "";
    static int answer;
    static Widget dbox;

    answer = -1;   //LTXun12643 -phu
    va_start(ap, msgfmt);
    vsprintf(msg, msgfmt, ap);
    va_end(ap);

    if (!dbox) 
        {
        string = XmStringCreateLocalized("Error");
        XtSetArg (arg[n], XmNdialogTitle, string);
        n++;
        dbox = XmCreateMessageDialog(top, "_error", arg, n);
        XtUnmanageChild(XmMessageBoxGetChild(dbox, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild(XmMessageBoxGetChild(dbox, XmDIALOG_CANCEL_BUTTON));
	XtAddCallback(dbox, XmNokCallback, (XtCallbackProc) prompt_callback, &answer);
        XmStringFree(string); 
        }
    string = XmStringCreateLocalized(msg);
    XtVaSetValues(dbox, XmNmessageString, string, NULL);
    XmStringFree(string); 
    XtManageChild(dbox);

    while(answer == -1)
      XtAppProcessEvent(app, XtIMAll);
    
    }


/*-h-   void Message(char *title, char *msg)
 *
 *      char            *title         - title for the message dialog window
 *      char            *msg           - message
 *
 *      Function to display a message to the user.
 */
void Message(char *title, char *msgfmt, ...)
    {
    int n = 0;
    va_list ap;
    Arg arg[5];
    XmString string;
    char msg[1024] = "";
    static int answer;
    static Widget dbox;

    answer = 0;
    va_start(ap, msgfmt);
    vsprintf(msg, msgfmt, ap);
    va_end(ap);

    if (!dbox) 
        {
        string = XmStringCreateLocalized(title);
        XtSetArg (arg[n], XmNdialogTitle, string);
        n++;
        dbox = XmCreateMessageDialog(top, "_msg", arg, n);
        XtUnmanageChild(XmMessageBoxGetChild(dbox, XmDIALOG_HELP_BUTTON));
        XtUnmanageChild(XmMessageBoxGetChild(dbox, XmDIALOG_CANCEL_BUTTON));
	XtAddCallback(dbox, XmNokCallback, (XtCallbackProc) prompt_callback, &answer);
        XmStringFree(string); 
        }
    string = XmStringCreateLocalized(msg);
    XtVaSetValues(dbox, XmNmessageString, string, NULL);
    XmStringFree(string); 
    XtManageChild(dbox);

    while(answer == 0)
      XtAppProcessEvent(app, XtIMAll);
    
    }


/*-h-   void GetSimpleInput(title, prompt, starter, verify_callback, return_proc)
 *
 *      char            *title             - dialog title string
 *      char            *prompt            - dialog prompt string
 *      char            *starter           - starting string in text widget
 *      XtCallbackProc   verify_callback   - verify callback function name
 *      XtCallbackProc   return_proc       - activate callback function name
 *
 *      Function to display a simple dialog to get a one line string
 *      input from the user.
 */

void GetSimpleInput(char * title,
                    char * prompt, 
                    char * starter,
            XtCallbackProc verify_callback,
            XtCallbackProc return_proc)
    {
    int n = 0;
    Arg arg[5];
    XmString string;
    static Widget dbox, text;

    if (!dbox) 
        {
        string = XmStringCreateLocalized(title);
        XtSetArg (arg[n], XmNautoUnmanage, True); 
        n++;
        XtSetArg (arg[n], XmNdialogTitle, string); 
        n++;
        dbox = XmCreatePromptDialog(top, "_prompt", arg, n);
        text = XmSelectionBoxGetChild(dbox, XmDIALOG_TEXT);
        XtUnmanageChild(XmSelectionBoxGetChild(dbox, XmDIALOG_HELP_BUTTON));

        XtAddCallback(dbox, XmNokCallback, (XtCallbackProc) return_proc, (XtPointer) text);
        XtAddCallback(dbox, XmNcancelCallback, (XtCallbackProc) return_proc, NULL);
        XtAddCallback(text, XmNmodifyVerifyCallback, (XtCallbackProc) verify_callback, NULL);
        XmStringFree(string);   
        }
    string = XmStringCreateLocalized(title);
    XtVaSetValues(dbox, XmNdialogTitle, string, NULL);
    string = XmStringCreateLocalized(prompt);
    XtVaSetValues(dbox, XmNselectionLabelString, string, NULL);
    XtVaSetValues(text, XmNvalue, starter, NULL); 
    XmStringFree(string); 
    XtManageChild(dbox);
    }


/*-h-   void tester_name_callback(Widget, XtPointer, XmSelectionBoxCallbackStruct)
 *
 *      Widget                        w    - Selection box widget
 *      XtPointer                          - not used
 *      XmSelectionBoxCallbackStruct *cbs  - callback pointer
 *
 *      Callback function from selection box widget.
 */

void tester_name_callback(Widget w, XtPointer, XmAnyCallbackStruct)
    {
    int idx;
    Widget text;
    char  *tester;

    /* Get selected item */
    text = XmSelectionBoxGetChild(w, XmDIALOG_TEXT);
    XtVaGetValues(text, XmNvalue, &tester, NULL);
    if (*tester) 
        {
        /* see if its in our list */
        for (idx = 0; idx < tester_count; idx++) 
            {
            if (strcmp(tester, tester_list[idx]) == 0) 
                {
                XtVaSetValues(stf[TESTERENTRY], XmNvalue, tester, NULL);
                break;
                }
            }
        }
    XtFree(tester);
    }


/*-h-   void void ShowListBox(char **, int, void, char *)
 *
 *      char             **list           - pointer to list pointer
 *      int                ItemCount      - item count
 *      void              *SelCallback    - callback function pointer
 *      char              *BoxTitle       - slection title       
 *
 *      Function to build a selection dialog widget.
 */

void ShowListBox(char ** list, 
                     int ItemCount, 
          XtCallbackProc SelCallback, 
          XtCallbackProc verify_callback,
                  char * BoxTitle)
    {
    int ii, jj;
    int true_count;
    Widget popup;
    XmString * Items;
    XmString TitleString;
    static Widget SelectionBox, text, listw;

	if (!SelectionBox) 
        {
		/* create shell */
		popup = XtVaCreatePopupShell("Tester List", 
                          xmDialogShellWidgetClass, top,
					      XmNallowShellResize, True,
					      NULL);

		TitleString = XmStringCreateLocalized(BoxTitle);
		SelectionBox = XtVaCreateWidget("SelectionBox",
					   xmSelectionBoxWidgetClass, popup,
					     XmNlistLabelString, TitleString,
						 XmNmustMatch, False,
					    XmNdialogType, XmDIALOG_SELECTION,
						 NULL);
		XmStringFree(TitleString);

        text = XmSelectionBoxGetChild(SelectionBox, XmDIALOG_TEXT);             
        listw = XmSelectionBoxGetChild(SelectionBox, XmDIALOG_LIST);
		XtUnmanageChild(XmSelectionBoxGetChild(SelectionBox, XmDIALOG_HELP_BUTTON));
		XtUnmanageChild(XmSelectionBoxGetChild(SelectionBox, XmDIALOG_APPLY_BUTTON));
	
        XtAddCallback(SelectionBox, XmNokCallback,
		             (XtCallbackProc) SelCallback, (XtPointer) NULL);
        XtAddCallback(text, XmNmodifyVerifyCallback, 
                     (XtCallbackProc) verify_callback, (XtPointer) NULL);
        }

    /* de-select all items */
    XmListDeselectAllItems(listw);
    
	/* create the list */
    true_count = 0;
	for (ii = 0; ii < ItemCount; ii++)
        {
        if (list[ii][0])
            true_count++;
        }

    jj = 0;
	Items = (XmString *) XtMalloc(true_count * sizeof(XmString));
	for (ii = 0; ii < ItemCount; ii++)
        {
        if (list[ii][0])
            Items[jj++] = XmStringCreateLocalized(list[ii]);
        }

	XtVaSetValues(SelectionBox,
		      XmNlistItems, Items,
		      XmNlistItemCount, true_count,
		      NULL);

    for (ii = 0; ii < true_count; ii++)
        XmStringFree(Items[ii]);
	XtFree((char *)Items);

    XtManageChild(SelectionBox);
    }


/*-h-   void TesterNameCB(Widget, XtPointer, XtPointer)
 *
 *      Widget           - not used
 *      XtPointer        - not used
 *      XtPointer        - not used
 *
 *      Callback function for Tester/Simulator name to get
 *      a list of tester/simulator names from /ltx/testers.
 */

void TesterNameCB(Widget, XtPointer, XtPointer)
    {
    int ii;
    char *msg;

    if (tester_list) 
        {
        free(tester_list);
        tester_count = 0;
        tester_list = NULL;
        }
    
    //put_hourglass(top);
    XFlush(XtDisplay(top));

    if (testbedIndex == TESTER)
        tester_count = testerList(YES, &tester_list, &msg);
    else
        tester_count = testerList(NO, &tester_list, &msg);
    if (msg)
        {
        Error(msg);
        //take_hourglass(top);	
        return;
        }
    
    if (testbedIndex == SIMULATOR)
        {
        for (ii = 0; ii < tester_count; ii++)
            {
            if (!strstr(tester_list[ii], "_sim"))
                tester_list[ii][0] = '\0';
            }
        }
    
    ShowListBox(tester_list,
                tester_count, 
                (XtCallbackProc) tester_name_callback,     
                (XtCallbackProc) ascii_check_callback,
                "Tester/Simulator Name");
    
    //take_hourglass(top);
    }


/*-h-   void SubmitCB(Widget, Boolean, XtPointer)
 *
 *      Widget           - not used
 *      Boolean          - saving        Saving report ?
 *      XtPointer        - not used
 *
 *      Callback function for Saving/Sending report.
 */

void SubmitCB(Widget, Boolean saving, XtPointer)
    {
    char *p = NULL;
    char *c = NULL;
    static char *synchroSimPath = "%s/synchro_sim/%s";
    static char *testerPath = "%stesters/%s";
    char *tester_dir = NULL;
    char *simpath = NULL;
    static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os/");

    // To get the user dir for synchro_sim
    p = XmTextGetString(stf[TESTERENTRY]);
    if (*p) 
	{
	  int pathLen;
      char buf_passw[1024];
      int rc;
      struct passwd password;
      struct passwd *pass_wd;

      rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pass_wd);

      if (pass_wd == NULL)
      {
          if (rc != 0)
              errno = rc;
      }

  if (pass_wd) {
    pathLen = strlen(pass_wd->pw_dir) + strlen(synchroSimPath) + strlen(p) + 4;
    simpath = (char *)malloc(pathLen);
    sprintf(simpath, synchroSimPath, pass_wd->pw_dir, p);
  }
	pathLen = strlen(ltx_path) + strlen(testerPath) + strlen(p) + 4;
	tester_dir = (char *)malloc(pathLen);
	sprintf(tester_dir, testerPath, ltx_path, p);
	
	if (ltx_access(tester_dir, F_OK) == -1)
	    {
	    if (testbedIndex == SIMULATOR)
		{
		if (ltx_access(simpath, F_OK) == -1)
		    {
		    Error("Tester %s and\nSimulator %s does not exist", tester_dir, simpath);
		    XtFree(p);
		    return;
		    }
		else
		    {
                    static char string[512];
		    char str1[] = " does not exist.";
		    char str2[] = "Okay to use simulator directory ";

		    sprintf(string, "%s%s\n\n%s%s?    ", tester_dir, str1, str2, simpath);
		    
		    if (Prompt(string) == NO)
                        exit(0);
		    }
		}
	    else
		{
		Error("Tester %s does not exist", tester_dir);
		XtFree(p);
                return;
		}
	    }
	}
    else
	{
	Error("A tester or simulator name must be entered.\n\
For a list of names, click on the 'Simulator/Tester Name:' button.\n");
	XtFree(p);
	return;
	}

    info_msg("This process might take a while to complete. Please be patient!");
    if (saving)
        {
        GetSimpleInput("Save",
                       "Save Report In Directory:  ",
		       save_default_dir,
                       (XtCallbackProc) ascii_check_callback,
                       (XtCallbackProc) save_dir_callback);
        }
    else
        {
	c = XmTextGetString(stf[COMPANY]);
	if (*c)
	    {
	    FTP = 1;	    
	    submitted_report = True;
	    GetSimpleInput("Send",
                           "Gather Report In Directory:\nNOTE: This is where the files will be compressed",
			   ftp_default_dir,
                           (XtCallbackProc) ascii_check_callback,
                           (XtCallbackProc) save_dir_callback);
	    }
	else
	    {
	    Error("Your company name must be given to help with the FTP process.\n");
	    XtFree(c);
            info_msg("missing company name");
	    return;
	    }	
        }
    if (tester_dir)
      free(tester_dir);
    if (simpath)
      free(simpath);
    }


/*-h-   void ClearCB(Widget, XtPointer, XtPointer)
 *
 *      Widget           - not used
 *      XtPointer        - not used
 *      XtPointer        - not used
 *
 *      Callback function for Clear button to clear input fields.
 */

void ClearCB(Widget, XtPointer, XtPointer)
    {      
    int ii;

    for (ii = 0; ii < STFN; ii++)
        XmTextSetString(stf[ii], "");

    XmTextSetString(text, "\
What tool were you using when the problem occured?\n\n\
What were you doing with the tool?\n\n\
Exactly what did the tool do when the problem occured?\n\n\
Has this problem happened to you before?  If so, under what circumstances?\n\n\
If the program expects input on standard input, list all answers here:\n\n\
Is there any additional information that you feel would help us solve this problem?\n");

    info_msg("Report Crash Tool Ready");
    }


/*-h-   void QuitCB(Widget, XtPointer, XtPointer)
 *
 *      Widget           - not used
 *      XtPointer        - not used
 *      XtPointer        - not used
 *
 *      Callback function for Quit button to exit.
 */

void QuitCB(Widget, XtPointer, XtPointer)
    {
    static char string[512];
    char str1[] = "No report was Saved or Sent.";
    char str2[] = "Are you sure you want to exit ?";

    if (submitted_report)
       sprintf(string, "%s", str2);
    else
       sprintf(string, "%s\n\n%s", str1, str2);

    if (Prompt(string) == YES)
       exit(0);  
    }


/*-h-   void dismiss_help_callback(helpw)
 *
 *      XtPointer        helpw           - help dialog widget
 *
 *      Function to dismiss the help window.
 */

void dismiss_help_callback(Widget, Widget helpw, XtPointer)
    {
    XtUnmanageChild(helpw);
    }


/*-h-   void HelpCB(Widget, XtPointer, XtPointer)
 *
 *      Widget           - not used
 *      XtPointer        - not used
 *      XtPointer        - not used
 *
 *      Callback function for Help button to display a help file.
 */

void HelpCB(Widget, XtPointer, XtPointer)
{
    off_t fsize;
    Arg args[20];
    ssize_t rsize;
    int fn, n = 0;
    FILE *fp = NULL;
    char *help_string = NULL;
    static Widget text, form;
    Widget popup, bform, label, w;
    
    if (!form) 
        {
        popup = XtVaCreatePopupShell("Report Crash", 
                  xmDialogShellWidgetClass, top,
                       XmNallowShellResize, True,
                       NULL);

        form = XtVaCreateWidget("_form",
                 xmFormWidgetClass, popup,
                   XmNautoUnmanage, True,
                   NULL);

        label = XtVaCreateManagedWidget("Help",
                  xmLabelGadgetClass, form,
                    XmNtopAttachment, XmATTACH_FORM,
                        XmNtopOffset, 5,
                   XmNleftAttachment, XmATTACH_FORM,
                       XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_FORM,
                      XmNrightOffset, 5,
                      NULL);

        bform = XtVaCreateManagedWidget("_bform",
                  xmFormWidgetClass, form,
                    XmNfractionBase, 7,
                  XmNleftAttachment, XmATTACH_FORM,
                 XmNrightAttachment, XmATTACH_FORM,
                XmNbottomAttachment, XmATTACH_FORM,
                    XmNbottomOffset, 5,
                    NULL);

        XtSetArg(args[n], XmNrows, 30);
        n++;
        XtSetArg(args[n], XmNcolumns, 80);
        n++;
        XtSetArg(args[n], XmNeditable, False); 
        n++;
        XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT); 
        n++;
        XtSetArg(args[n], XmNcursorPositionVisible, False); 
        n++;
        XtSetArg(args[n], XmNtopAttachment, XmATTACH_WIDGET); 
        n++;
        XtSetArg(args[n], XmNtopWidget, label); 
        n++;
        XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM); 
        n++;
        XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM); 
        n++;
        XtSetArg(args[n], XmNbottomAttachment, XmATTACH_WIDGET); 
        n++;
        XtSetArg(args[n], XmNbottomWidget, bform); 
        n++;
        XtSetArg(args[n], XmNbottomOffset, 5); 
        n++;
        text = XmCreateScrolledText(form, "_help", args, n);

        /* read help file */
        if ((fp = ltxhome_fopen(ReportProblemHelpFile, "r"))) 
            {
            fn = fileno(fp);
            fsize = lseek(fn, 0L, SEEK_END);
            if (fsize) 
                {
                help_string = XtMalloc((unsigned) fsize + 1);
                if (help_string) 
                    {
                    lseek(fn, 0L, SEEK_SET);
                    rsize = read(fn, help_string, (int) fsize);
                    help_string[rsize] = '\0';
                    if (*help_string)
                        XmTextSetString(text, help_string);
                    XtFree(help_string);
                    }
                }
            fclose(fp);
            }
        XtManageChild(text);

        w = XtVaCreateManagedWidget("Dismiss",
              xmPushButtonGadgetClass, bform,
                     XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_FORM,
                    XmNleftAttachment, XmATTACH_POSITION,
                      XmNleftPosition, 3,
                   XmNrightAttachment, XmATTACH_POSITION,
                     XmNrightPosition, 4,
                     NULL);

        XtAddCallback(w, XmNactivateCallback, 
                     (XtCallbackProc) dismiss_help_callback, (XtPointer) form);
        }
    XtManageChild(form);
    }

/*-h-   void dismiss_view_callback(vieww)
 *
 *      XtPointer        vieww           - view dialog widget
 *
 *      Function to dismiss the view report window.
 */

void dismiss_view_callback(Widget, Widget vieww, XtPointer)
    {
    XtUnmanageChild(vieww);
    }

/*-h-   void dismiss_view_callback(vieww)
 *
 *      Widget       - Not used
 *      XtPointer    - Not used     
 *
 *      Function to clear the report file window.
 */

void clear_view_callback(Widget, Widget, XtPointer)
    {
    XmTextSetString(vformtext, "");
    XtManageChild(vformtext);
    }


/*-h-   void ViewCB(Widget, XtPointer, XtPointer)
 *
 *      Widget           - not used
 *      XtPointer        - not used
 *      XtPointer        - not used
 *
 *      Callback function for View Report button to display the report file.
 *      Displays if a file has been made this session, if not, it says so.
 *      If this window is open and the program is run, the output should be
 *      sent to this window.
 */

void ViewCB(Widget, XtPointer, XtPointer)
    {
    display_report_dialog();
    }

void display_report_dialog()
    {
    off_t fsize;
    Arg args[20];
    ssize_t rsize;
    int fn, n = 0;
    FILE *fp = NULL;
    char *view_string = NULL;
    Widget popup, bform, label, w;

    if (!vform) 
        {
        popup = XtVaCreatePopupShell("Report Crash", 
                  xmDialogShellWidgetClass, top,
                       XmNallowShellResize, True,
                       NULL);

        vform = XtVaCreateWidget("_vform",
                 xmFormWidgetClass, popup,
                   XmNautoUnmanage, True,
                   NULL);

        label = XtVaCreateManagedWidget("View Report",
                  xmLabelGadgetClass, vform,
                    XmNtopAttachment, XmATTACH_FORM,
                        XmNtopOffset, 5,
                   XmNleftAttachment, XmATTACH_FORM,
                       XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_FORM,
                      XmNrightOffset, 5,
                      NULL);

        bform = XtVaCreateManagedWidget("_bform",
                  xmFormWidgetClass, vform,
                    XmNfractionBase, 7,
                  XmNleftAttachment, XmATTACH_FORM,
                 XmNrightAttachment, XmATTACH_FORM,
                XmNbottomAttachment, XmATTACH_FORM,
                    XmNbottomOffset, 5,
                    NULL);

        XtSetArg(args[n], XmNrows, 30);
        n++;
        XtSetArg(args[n], XmNcolumns, 80);
        n++;
        XtSetArg(args[n], XmNeditable, False); 
        n++;
        XtSetArg(args[n], XmNeditMode, XmMULTI_LINE_EDIT); 
        n++;
        XtSetArg(args[n], XmNcursorPositionVisible, False);
        n++; 
        XtSetArg(args[n], XmNautoShowCursorPosition, True); 
        n++;
        XtSetArg(args[n], XmNtopAttachment, XmATTACH_WIDGET); 
        n++;
        XtSetArg(args[n], XmNtopWidget, label); 
        n++;
        XtSetArg(args[n], XmNleftAttachment, XmATTACH_FORM); 
        n++;
        XtSetArg(args[n], XmNrightAttachment, XmATTACH_FORM); 
        n++;
        XtSetArg(args[n], XmNbottomAttachment, XmATTACH_WIDGET); 
        n++;
        XtSetArg(args[n], XmNbottomWidget, bform); 
        n++;
        XtSetArg(args[n], XmNbottomOffset, 5); 
        n++;
	XtSetArg(args[n], XmNscrollingPolicy, XmAUTOMATIC);
	n++;
        vformtext = XmCreateScrolledText(vform, "_view", args, n);

	w = XtVaCreateManagedWidget("Dismiss",
              xmPushButtonGadgetClass, bform,
                     XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_FORM,
                    XmNleftAttachment, XmATTACH_POSITION,
                      XmNleftPosition, 2,
                   XmNrightAttachment, XmATTACH_POSITION,
                     XmNrightPosition, 3,
                     NULL);

        XtAddCallback(w, XmNactivateCallback, 
                     (XtCallbackProc) dismiss_view_callback, (XtPointer) vform);

	w = XtVaCreateManagedWidget("Clear",
              xmPushButtonGadgetClass, bform,
                     XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_FORM,
                    XmNleftAttachment, XmATTACH_POSITION,
                      XmNleftPosition, 4,
                   XmNrightAttachment, XmATTACH_POSITION,
                     XmNrightPosition, 5,
                     NULL);
	
	XtAddCallback(w, XmNactivateCallback, 
                     (XtCallbackProc) clear_view_callback, (XtPointer) vform);
	
	
	}

        // read report file
	if (FileName == NULL)
	    XmTextSetString(vformtext, "");
	else if ((fp = ltxhome_fopen(FileName, "r"))) 
		{
		fn = fileno(fp);
		fsize = lseek(fn, 0L, SEEK_END);
		if (fsize) 
		    {
		    view_string = XtMalloc((unsigned) fsize + 1);
		    if (view_string) 
			{
			lseek(fn, 0L, SEEK_SET);
			rsize = read(fn, view_string, (int) fsize);
			view_string[rsize] = '\0';
			if (*view_string)
			    XmTextSetString(vformtext, view_string);
			XtFree(view_string);
			}
		    }
		fclose(fp);
		}
	else
	    XmTextSetString(vformtext, "");
	    
        XtManageChild(vformtext);
	XtManageChild(vform);
    }


/*-h-   void problemOptionCB(cli_data)
 *
 *      XtPointer        cli_data          - client data
 *
 *      Callback function from crash/hang option menu
 */

void problemOptionCB(Widget, XtPointer cli_data, XtPointer)
    {
    problemIndex=(int) cli_data;
    }

/*-h-   void testbedOptionCB(cli_data)
 *
 *      XtPointer        cli_data          - client data (?)
 *
 *      Callback function from testbed option menu (?)
 */

void testbedOptionCB(Widget, XtPointer cli_data, XtPointer)
    {
    char *cval;
    XmString str;
    char temp[255];
    int n = (int) cli_data;

    switch(n)
        {
        case TESTER:
        case SIMULATOR:
            cval = XmTextFieldGetString(stf[TESTERENTRY]);
            if ((n == TESTER && strstr(cval, "_sim")) ||
                (n == SIMULATOR && (!strstr(cval, "_sim"))))
                XmTextFieldSetString(stf[TESTERENTRY], NULL);
            XtFree(cval);

            XtVaSetValues(info[TESTERENTRY],
                          XmNsensitive, True,
                          NULL);
        
            XtVaSetValues(stf[TESTERENTRY],
                          XmNsensitive, True,
                          NULL);
        
            sprintf(temp, "%s Name:", testbeds[n]);

            if (simpleTextFields[TESTERENTRY])
                delete [] simpleTextFields[TESTERENTRY];
            
            simpleTextFields[TESTERENTRY] = new char[strlen(temp)+2];
            strcpy(simpleTextFields[TESTERENTRY], temp);
            str = XmStringCreateLocalized(temp);
    
            XtVaSetValues(info[TESTERENTRY], 
                          XmNlabelString, str,
                          NULL);
            XmStringFree(str);
            break;
        }
    testbedIndex = n;
    }
    
/*-h-   void configure(Widget shell, XtPointer, XEvent *event, char *)
 *
 *      Widget                shell            - shell pointer (?)
 *      XEvent               *event            - structure notify event (?)
 *
 *      Event handler function. (?)
 */

void configure(Widget shell, XtPointer, XEvent *event, char *)
    {
    XConfigureEvent *cevent = (XConfigureEvent *)event;

    if (cevent->type != ConfigureNotify)
        return;

     XtVaSetValues(shell,
                   XmNminWidth, cevent->width,
                   XmNmaxWidth, cevent->width,
                   XmNminHeight, cevent->height,
                   XmNmaxHeight, cevent->height,
                   NULL);
     
    XtRemoveEventHandler(shell, StructureNotifyMask, False, configure, NULL);
    }

/*-h-   check_for_serial_number()
 *
 *      This checks to find the serial number in the archive.cfg file.
 *      if the number is not there, archive is set up wrong, so lets
 *      pop up a box so they notice.
 */

void check_for_serial_number()
    {

    FILE        *archive_file;
    char        *p, archivename[512];
    static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os/");
    TEXT        line[256];
    TEXT        *token;
    Boolean     found_sn = False;
    
    //Build the file name for archive.cfg
    p = XmTextGetString(stf[TESTERENTRY]);
    sprintf(archivename,"%stesters/%s/archive/Archive.cfg",ltx_path, p);

    // If the file is there, see if it has the serial number
    if (ltx_access(archivename, F_OK) == 0)
        {
	// Read the Archive.cfg file, see if there is a serial number
	// Open the file file */
	archive_file = fopen ( archivename, "r" );

	// Read first line in the file
	fgets (line, 256, archive_file);

    char* l;
	// Try to find the tester serial number until the end of the archivefile
	while (feof(archive_file) == 0)
	  {
	    //Find first token in the line
	    token = strtok_r(line, " ", &l);

	    //Check if we found the TesterSN
	    if ( strcmp( token, "TesterSN") == 0)
		{
		//Found TesterSN, actual number value is the next token
		token = strtok_r(NULL," ", &l);

		// If there is no second token, then we leave
		// serial_number as default
		if (token != NULL)
		  serial_number = atoi(token);

		found_sn = TRUE;
		}
	    
	    if(found_sn)
		break;

	    //Read next line
	    fgets (line, 256, archive_file);       
	  }

	//Close archive file
	fclose(archive_file);

	// If we did not find the serial number, let them know.
	if(!found_sn)
	    {
	    if (!strstr( p, "_sim" ))
		{
		Error("The testers archive file is not setup correctly.\n \
                      %s \
                      \n\nPlease refer to chapter 14, of the Factory Automation Interfaces. \
                      \nYou must add your tester serial number to your archive.cfg.\n \
	              \nYour crash data will still be sent to LTX.\n", archivename);
		}
	    }
	}
    else  // File is not there, notify the user they need to set up the archive.
	{
	if (!strstr( p, "_sim" ))
	    {
	    Error("The testers archive file is not setup.\n \
                  %s \
	          \n\nPlease refer to chapter 14, of the Factory Automation Interfaces. \
	          \nYou need to have atleast your tester serial number in your archive.cfg.\n \
	          \nYour crash data will still be sent to LTX.\n", archivename);
	    }
	}
    XtFree(p);
    }


void info_msg(const char *msg)
{
    XmTextFieldSetString(msg_area, (char *)msg);              //LTXun12643 -phu
}
    

static void toggle_callback(Widget, XtPointer, XtPointer)
{
    display_report = XmToggleButtonGetState(toggle_button);
}


void busy_signal(bool display)
{
    if (display)  // request to display
        put_hourglass(top);
    else // request to take out the busy signal
        take_hourglass(top);
    
    XtSetSensitive(save, !display);
    XtSetSensitive(send, !display);
    XtSetSensitive(clear, !display);
}

/*-h-   int main(int argc, char *argv[])
 *
 *      int                argc             - argument count
 *      char              *argv             - argument vector
 *
 *      Main line function.
 *        This should be cleaned up - pal
 */

int main(int argc, char *argv[])
    {
    int j;
    char str[1024];
    Widget rc1, rc2, framer, former, formerly;

    XmString ot, o1, o2, o3;
    char testername[200] = "";

    simpleTextFields[TESTERENTRY] = new char[20];
    
    if (argc == 2)
        strcpy(testername, argv[1]);
    
    if (strstr(testername, "_sim"))
	strcpy(simpleTextFields[TESTERENTRY], "Simulator Name:");
    else
	strcpy(simpleTextFields[TESTERENTRY], "    Tester Name:");

    top=XtVaAppInitialize(&app, "ReportCrashTool", NULL, 0, &argc, argv, NULL, NULL);

    XtAddEventHandler(top, StructureNotifyMask, False, configure, NULL);

    framer=XtVaCreateManagedWidget(" fake ",
                                   xmFrameWidgetClass, top,
                                   XmNshadowType, XmSHADOW_OUT,
                                   XmNmarginHeight, 5,
                                   XmNmarginWidth, 5,
                                   NULL);
                                   
    ot=XmStringCreateLocalized("LTX Report Crash/Hang Tool");
    XtVaCreateManagedWidget(" fake ",
                            xmLabelWidgetClass, framer,
                            XmNlabelString, ot,
                            XmNchildType, XmFRAME_TITLE_CHILD,
                            XmNchildHorizontalAlignment, XmALIGNMENT_CENTER,
                            NULL);
    XmStringFree(ot);

    rc1=XtVaCreateWidget("rc1",
                         xmRowColumnWidgetClass, framer,
                         XmNnumColumns, 1,
                         XmNorientation, XmVERTICAL,
                         XmNchildType, XmFRAME_WORKAREA_CHILD,
                         NULL);

    gethostname(hn, 254);
    sprintf(str, "Running for user \"%s\" on \"%s\".", get_username(), hn);
    ot = XmStringCreateLocalized(str);
    XtVaCreateManagedWidget(" fake ",
                            xmLabelWidgetClass, rc1,
                            XmNlabelString, ot,
                            NULL);
    XmStringFree(ot);

    rc2 =XtVaCreateWidget(" fake ", xmFormWidgetClass, rc1,
                            XmNfractionBase, 100,
                            NULL);
    
    for (j=0; j<STFN; j++)
        {
        if (j == 3)
            {
            /* create Tester/Simulator Name button */
            info[j]=XtVaCreateManagedWidget(simpleTextFields[j],
                              xmPushButtonWidgetClass, rc2,
                              XmNtopAttachment, XmATTACH_POSITION,
                              XmNtopPosition, ((int)((j/STFN)*100.0)),
                              XmNtopOffset, 3,
                              XmNbottomAttachment, XmATTACH_POSITION,
                              XmNbottomPosition, ((int)(((j+1.0)/STFN)*100.0)),
                              XmNbottomOffset, 3, 
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 0,
                              XmNleftOffset, 30,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, 30,
                              XmNalignment, XmALIGNMENT_END,
                              NULL);
                
             XtAddCallback(info[j], 
                           XmNactivateCallback, 
                           (XtCallbackProc) TesterNameCB,
                           NULL);

             } 
        else
            { 
            info[j]=XtVaCreateManagedWidget(simpleTextFields[j],
                              xmLabelWidgetClass, rc2,
                              XmNtopAttachment, XmATTACH_POSITION,
                              XmNtopPosition, ((int)((j/STFN)*100.0)),
                              XmNbottomAttachment, XmATTACH_POSITION,
                              XmNbottomPosition, ((int)(((j+1.0)/STFN)*100.0)),
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 0,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, 30,
                              XmNalignment, XmALIGNMENT_END,
                              NULL);
            }        

         stf[j]=XtVaCreateManagedWidget(" fake ",
                              xmTextFieldWidgetClass, rc2,
                              XmNtopAttachment, XmATTACH_POSITION,
                              XmNtopPosition, ((int)((j/STFN)*100.0)),
                              XmNbottomAttachment, XmATTACH_POSITION,
                              XmNbottomPosition, ((int)(((j+1.0)/STFN)*100.0)),
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 30,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, 100,
                                        NULL);
         if (j == 3) 
             XtAddCallback(stf[j], 
                           XmNmodifyVerifyCallback, 
                           (XtCallbackProc) ascii_check_callback,
                           NULL);
        }

    XtManageChild(rc2);

    /// Form containing the option menus:
    formerly =XtVaCreateWidget(" fake ", xmFormWidgetClass, rc1,
                            XmNfractionBase, NUMOPTIONS,
                            NULL);

    // We need to set the "Name:" string if we are given an argument passed in.
    if (testername)
        XmTextSetString(stf[TESTERENTRY], testername);

    // The creation of these option menus should DEFINITELY be done
    // in a function.  Coding like this is crap, but it is fast, and
    // this needed to be done very quickly.
    ot=XmStringCreateLocalized("Problem:");
    o1=XmStringCreateLocalized(problems[0]);
    o2=XmStringCreateLocalized(problems[1]);

    problemOption=XmVaCreateSimpleOptionMenu(formerly, " fake ",
                    ot, 'P', 0, problemOptionCB,
                    XmVaPUSHBUTTON, o1, *problems[0], NULL, NULL,
                    XmVaPUSHBUTTON, o2, *problems[1], NULL, NULL,
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_FORM,
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 0,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, 1,
                    NULL);

    XmStringFree(ot);
    XmStringFree(o1);
    XmStringFree(o2);
    XtManageChild(problemOption);

    ot=XmStringCreateLocalized("Testbed:");
    o1=XmStringCreateLocalized(testbeds[0]);
    o2=XmStringCreateLocalized(testbeds[1]);
    //o3=XmStringCreateLocalized(testbeds[2]);


    // We are starting with the command line argument of sim form
    if (strstr(testername, "_sim"))
	{
	testbedOption=XmVaCreateSimpleOptionMenu(formerly, " fake ",
			 ot, 'T', 1, testbedOptionCB,
			 XmVaPUSHBUTTON, o1, *testbeds[0], NULL, NULL,
                         XmVaPUSHBUTTON, o2, *testbeds[1], NULL, NULL,
		         /* Pal - removed no tester from options list
		         XmVaPUSHBUTTON, o3, *testbeds[2], NULL, NULL, */
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_FORM,
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 1,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, NUMOPTIONS,
                         NULL);
	testbedIndex = 1;
	}
    else  // Any other form of start
	testbedOption=XmVaCreateSimpleOptionMenu(formerly, " fake ",
			 ot, 'T', 0, testbedOptionCB,
			 XmVaPUSHBUTTON, o1, *testbeds[0], NULL, NULL,
                         XmVaPUSHBUTTON, o2, *testbeds[1], NULL, NULL,
		         /* Pal - removed no tester from options list
		         XmVaPUSHBUTTON, o3, *testbeds[2], NULL, NULL, */
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_FORM,
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 1,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, NUMOPTIONS,
                         NULL);

    XmStringFree(ot);
    XmStringFree(o1);
    XmStringFree(o2);
    
    XtManageChild(testbedOption);

    XtManageChild(formerly);

    Arg args[5];
    XtManageChild(XmCreateSeparator(rc1, " fake ", args, 0));
    
    ot=XmStringCreateLocalized("Please enter a description of the problem");
    XtVaCreateManagedWidget(" fake ",
                            xmLabelWidgetClass, rc1,
                            XmNlabelString, ot,
                            NULL);
    XmStringFree(ot);
    
    j=0;
    XtSetArg(args[j], XmNrows, 10); j++;
    XtSetArg(args[j], XmNeditMode, XmMULTI_LINE_EDIT); j++;

    text=XmCreateScrolledText(rc1, " fake ", args, j);

    XmTextSetString(text, "\
What tool were you using when the problem occured?\n\n\
What were you doing with the tool?\n\n\
Exactly what did the tool do when the problem occured?\n\n\
Has this problem happened to you before?  If so, under what circumstances?\n\n\
If the program expects input on standard input, list all answers here:\n\n\
Is there any additional information that you feel would help us solve this problem?\n");
    
    XtManageChild(text);

    XtManageChild(XmCreateSeparator(rc1, " fake ", args, 0));

    // Create the toggle button for automatic pop up option
    toggle_button = XtVaCreateManagedWidget("Display Report While It Is Being Generated ", 
					    xmToggleButtonWidgetClass, rc1,
					    XmNalignment, XmALIGNMENT_BEGINNING,
					    XmNtopAttachment, XmATTACH_FORM,
					    XmNtopOffset, 15,
					    XmNleftAttachment, XmATTACH_FORM,
					    XmNleftOffset, 15,
 					    NULL);
    XtAddCallback(toggle_button, XmNvalueChangedCallback, toggle_callback, NULL);
    XmToggleButtonSetState(toggle_button, True, True);
    
    XtManageChild(XmCreateSeparator(rc1, " fake ", args, 0));
    
    former=XtVaCreateWidget(" fake ", xmFormWidgetClass, rc1,
                            XmNfractionBase, 8,
                            NULL);

    save = XtVaCreateManagedWidget("Save",
                              xmPushButtonGadgetClass, former,
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_FORM,
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 0,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, 1,
                              NULL);

    XtAddCallback(save, XmNactivateCallback, (XtCallbackProc) SubmitCB, (XtPointer) True);

    send = XtVaCreateManagedWidget("Send",
                              xmPushButtonGadgetClass, former,
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_FORM,
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 1,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, 2,
                              NULL);

    XtAddCallback(send, XmNactivateCallback, (XtCallbackProc) SubmitCB, (XtPointer) False);
    
    clear = XtVaCreateManagedWidget("Clear",
                            xmPushButtonGadgetClass, former,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            XmNleftAttachment, XmATTACH_POSITION,
                            XmNleftPosition, 2,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, 3,
                            XmNshowAsDefault, False,
                            NULL);

    XtAddCallback(clear, XmNactivateCallback, ClearCB, NULL);

    viewreport = XtVaCreateManagedWidget("View Report",
                            xmPushButtonGadgetClass, former,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            XmNleftAttachment, XmATTACH_POSITION,
                            XmNleftPosition, 4,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, 5,
                            XmNshowAsDefault, False,
                            NULL);

    XtAddCallback(viewreport, XmNactivateCallback, ViewCB, NULL);

    help = XtVaCreateManagedWidget("Help",
                            xmPushButtonGadgetClass, former,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            XmNleftAttachment, XmATTACH_POSITION,
                            XmNleftPosition, 5,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, 6,
                            XmNshowAsDefault, False,
                            NULL);

    XtAddCallback(help, XmNactivateCallback, HelpCB, NULL);

    quit = XtVaCreateManagedWidget("Quit",
                              xmPushButtonGadgetClass, former,
                              XmNtopAttachment, XmATTACH_FORM,
                              XmNbottomAttachment, XmATTACH_FORM,
                              XmNleftAttachment, XmATTACH_POSITION,
                              XmNleftPosition, 7,
                              XmNrightAttachment, XmATTACH_POSITION,
                              XmNrightPosition, 8,
                              NULL);

    XtAddCallback(quit, XmNactivateCallback, QuitCB, NULL);

    //begin LTXun12643 -phu 
    XtManageChild(XmCreateSeparator(rc1, " fake ", args, 0));
    Widget LogForm = XtVaCreateManagedWidget("LogForm",
                                             xmFormWidgetClass, rc1,
                                             NULL);
    Widget LogLabel = XtVaCreateManagedWidget("Tool's message:",
                                              xmLabelWidgetClass, LogForm,
                                              XmNtopAttachment, XmATTACH_FORM,
                                              XmNbottomAttachment, XmATTACH_FORM,
                                              XmNleftAttachment, XmATTACH_FORM,
                                              NULL);
    msg_area = XtVaCreateManagedWidget("MsgArea",
                                              xmTextFieldWidgetClass, LogForm,
                                              XmNeditable, False,
                                              XmNcursorPositionVisible, False,
                                              XmNhighlightThickness, 0,
                                              XmNnavigationType, XmNONE,
                                              XmNleftAttachment, XmATTACH_WIDGET,
                                              XmNleftWidget, LogLabel,
                                              XmNleftOffset, 10,
                                              XmNrightAttachment, XmATTACH_FORM,
                                              NULL);
    XmTextFieldSetString(msg_area, "Report Crash Tool Ready");
    // end LTXun12643 -phu
    XtManageChild(former);    
    XtManageChild(rc1);

    XtRealizeWidget(top);
    XtAppMainLoop(app);
    }





