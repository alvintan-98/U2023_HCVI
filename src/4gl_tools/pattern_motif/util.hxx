////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Miscelaneous common utility functions not specific to the pattern tool
// (see util.cxx file for descriptions of functions and data presented here).
//

#ifndef _util_hxx_
#define _util_hxx_

#include <stdarg.h>
#include <sys/param.h>

#include <Xm/Xm.h>

#include <char_list.hxx>
#include <stdlib.h>
#include <string.h>
#include <spreadsheet.hxx>

// Maximum allowable length for an error message processed via the
// DisplayError method. This corresponds to the maximum length allowed by
// tr_error_handler, defined in /vobs/src/primitives/tr_error_handler.cxx,
// line 135 as: #define BODY_TXT_SIZE 0x2000.
const int MAX_ERR_LEN = 0x2000;



// Display error messages in error tool, including file and line number.
// Example:
//
//    ADVISORY_ERR("something died: %s", deadThing);
//
#define INTERNAL_ERR SetFileAndLine(__FILE__, __LINE__), InternalError
#define ADVISORY_ERR SetFileAndLine(__FILE__, __LINE__), AdvisoryError
#define CONTINUE_ERR SetFileAndLine(__FILE__, __LINE__), ContinueError

// Return Values from XmText value reading functions
enum textValueResults {TEXT_READ_OK, TEXT_IS_BLANK, TEXT_NOT_NUMBER};

// Maximum number of buttons allowed in modal dialogs
const int MAX_DIALOG_BUTTONS = 6;

// Maximum allowable length (after expansion of printf args) of message
// to be displayed in modal dialogs
const int DIALOG_MAX_MSG_LENGTH = 2047;

// Maximum length of text string that PromptDialog will accept and store
// in the text string passed to it.
const int DIALOG_MAX_PROMPT_LENGTH = 1023; //255;-99182

// Return values from modal dialog functions (zero-based index of which
// button in the dialog was pressed, or abort indicator).
enum dialogResults {DIALOG_ABORT=-1, DIALOG_FIRST_BUTTON=0,
	DIALOG_SECOND_BUTTON, DIALOG_THIRD_BUTTON, DIALOG_FOURTH_BUTTON,
	DIALOG_FIFTH_BUTTON, DIALOG_SIXTH_BUTTON};

class DialogContext {
    Widget m_parent;
    Widget m_dialog;
    Widget m_objDialog;
    Widget m_fileDialog;
    Widget m_promptWidget;
    Widget m_objPromptWidget;
    Widget m_filePromptWidget;
    Widget m_patSelDialog;
    Widget m_mainSelForm;
    Widget m_patSelText;
    Widget m_dmsdFilterToggle;
    Widget m_vlsiFilterToggle;
    Widget m_segmentList;
    Widget m_patternList;
    Widget m_subsetList; // UIG
    Widget m_buttons[MAX_DIALOG_BUTTONS-1];
    Widget m_objBtns[MAX_DIALOG_BUTTONS-1];
    char *m_promptedString;
    char_list *m_charlist; // for multiple item selection, LTXun25415, 1-30-02 VG
    int m_cancelIndex;
    int m_returnValue;
    int m_doneFlag;
    Boolean m_single_segment;
    int genericDialog(unsigned dialogType, const char *message,
	    int nButtons, va_list var, char *promptedString=NULL);
    int genericNestableDialog(unsigned dialogType, const char *message, // 118642 02-01-2008 AE
	    int nButtons, va_list var, char *promptedString=NULL);

public:
    DialogContext(Widget parent=NULL);
    void SetParent(Widget parent);
    int QuestionDialog(const char *message, int nButtons, ...);
    int ErrorDialog(const char *message, int nButtons, ...);
    int InfoDialog(const char *message, int nButtons, ...);
    int MessageDialog(const char *message, int nButtons, ...);
    int WarningDialog(const char *message, int nButtons, ...);
    int PromptDialog(const char *message, char *promptedString,
	    int nButtons, ...);
     int SubsetDialog( char_list *strs, bool isUSeq, int nButtons=0, ...);  // UDIG  //SPR160444 Add isUSeq parameter for pattern type
     void AbortDialog();

// The functions below should be used only by X callbacks within util.cxx
// (which can't call private methods) and should be considered private
    void complete(int returnValue);
    void subsetComplete(int returnValue);

};

// Add a callback to a shell widget to be called when the user selects
// "Close" from the window title-bar menu, replacing the default Motif
// behavior of killing the application.
void AddMotifCloseCallback(Widget shell, XtCallbackProc closeCB, void *arg);
void ManageDialogCenteredOnPointer(Widget dialogChild);

// Pop up a dialog centered on the mouse pointer
typedef void (*menuCallbackProc)(const Widget,  XtPointer, XtPointer);


// Menu creation convenience functions
Widget CreateMenu(const Widget parent, const char *name, const char *label,
	const char mnemonic, Widget *cascadeBtn=NULL);
Widget CreateMenuItem(const Widget parent, const char *name, const char *label,
	const char mnemonic, const menuCallbackProc callback, void *cbArg,
	XtArgVal userData=0);
Widget CreateMenuToggle(const Widget parent, const char *name,
	const char *label, const char mnemonic, const menuCallbackProc callback,
	void *cbArg, int set, XtArgVal userData=0);
Widget CreateMenuSeparator(const Widget parent, const char *name);

// Safe, focusing, versions of XMapRaised
void RaiseShellWindow(Widget shell);
void RaiseWindow(Display *display, Window w);



// Integer minimum and maximum functions
inline int Max(int i1, int i2) {return i1 >= i2 ? i1 : i2;}
inline int Max(int i1, int i2, int i3)
	{return i1 >= i2 ? (i1 >= i3 ? i1 : i3) : (i2 >= i3 ? i2 : i3);}
inline int Min(int i1, int i2) {return i1 <= i2 ? i1 : i2;}
inline int Min(int i1, int i2, int i3)
	{return i1 <= i2 ? (i1 <= i3 ? i1 : i3) : (i2 <= i3 ? i2 : i3);}

#endif
