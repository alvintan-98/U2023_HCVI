//////////////////////////////////////////////////////////////////////
//             Copyright 2000-2002, LTX Corporation, Westwood, MA
//
// Author: Pat Levoshko
// reportCrashTool.h  -- This is the header file for the reportCrashTool.
//
// Revision History:
// ~~~~~~~~~~~~~~~~~
//    2002-06-28   daj    LTXun21777 - Added Message().
//    2000-05-02   pal    Created
//
// 
//////////////////////////////////////////////////////////////////////

#ifndef REPORTCRASHTOOL_H
#define REPORTCRASHTOOL_H

#include <Xm/Label.h> // Need for Widget, XtPointer, and other X types.

// Process_file() starts writing the log file. It then calls the system-scan
// script to finish.
void process_file(char *dir, int ftp);

// Either creates or check's the directory specification
// entered by the user.
void process_dir(char *dir);

// Function to read users's input for the directory filename when saving
// the report to a directory.
void save_dir_callback(Widget w, Widget textw, XtPointer);

// Callback procedure which verifies Ascii input.
void ascii_check_callback(Widget, XtPointer, XmTextVerifyPtr cbs);

//  Prompt routine callback function
void prompt_callback(Widget, int * answer, XmAnyCallbackStruct * cbs);

// Function to build a selection dialog widget.
void ShowListBox(char ** list, int ItemCount, XtCallbackProc SelCallback, 
          XtCallbackProc verify_callback, char * BoxTitle);

// Function to display a simple dialog to get a one line string input from
// the user.
void GetSimpleInput(char * title, char * prompt, char * starter,
            XtCallbackProc verify_callback, XtCallbackProc return_proc);

// Callback function for Saving/Sending report.
void SubmitCB(Widget, Boolean saving, XtPointer);

// Callback function for Clear button to clear input fields.
void ClearCB(Widget, XtPointer, XtPointer);

// Callback function for Quit button to exit.
void QuitCB(Widget w, XtPointer, XtPointer);

// Callback function for Help button to display a help file.
void HelpCB(Widget, XtPointer, XtPointer);

//  Function to display some kind of error message to the user.
void Error(char *msgfmt, ...);

//  Function to display a message to the user.
void Message(char *title, char *msgfmt, ...);

// Function to dismiss the help window.
void dismiss_help_callback(Widget, Widget helpw, XtPointer);

// Callback function from crash/hang option menu.
void problemOptionCB(Widget, XtPointer cli_data, XtPointer);

// Callback function from testbed option menu.
void testbedOptionCB(Widget, XtPointer cli_data, XtPointer);

// Event handler function.
void configure(Widget shell, XtPointer, XEvent *event, char *);

// Prompt user for a Yes/No answer
int Prompt(char * strfmt, ...);

// Checks to see if there is a serial number in
// $LTXHOME/testers/<tester Name>/archive/Archive.cfg
// If not, pop up a warning box.
void check_for_serial_number();

#endif
