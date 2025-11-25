////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Author:   Mylene Marquez (MEM)
// Module:   evm_messagebox.hxx (EV_MessageBox.hxx)
// Created:  5 10, 2002
//   -Also includes refactored DialogContext class from patternTool


#ifndef EVM_MESSAGEBOX_HXX
#define EVM_MESSAGEBOX_HXX

#include <stdio.h>
#include <stdarg.h>

// X Includes
#include <X11/Xatom.h>
#include <Xm/Xm.h>
#include <Xm/Protocols.h>
#include <Xm/DialogS.h>
#include <Xm/MessageB.h>
#include <Xm/PushB.h>
#include <Xm/TextF.h>

#include <char_list.hxx>
#include <stdlib.h>
#include <string.h>


enum EV_MESSAGE_TYPE {
    EV_MB_DONT_SHOW,
    EV_MB_ERROR = XmDIALOG_ERROR, 
    EV_MB_MESSAGE = XmDIALOG_MESSAGE,
    EV_MB_INFORMATION = XmDIALOG_INFORMATION,
    EV_MB_WARNING = XmDIALOG_WARNING,
    EV_MB_QUESTION = XmDIALOG_QUESTION
};

enum EV_MESSAGE_STYLE {
    EV_MB_OK_STYLE,
    EV_MB_OK_CANCEL_STYLE,
    EV_MB_YES_NO_STYLE
};
 
void EV_MessageBox(Widget parent, 
                   EV_MESSAGE_TYPE mb_type, 
                   EV_MESSAGE_STYLE mb_style,
                   const char *mb_title, 
                   const char *mb_message,
                   XtCallbackProc ok_yes_callback,
                   XtCallbackProc cancel_no_callback);




// Return Values from XmText value reading functions
enum evm_textValueResults {TEXT_READ_OK, TEXT_IS_BLANK, TEXT_NOT_NUMBER};

// Maximum number of buttons allowed in modal dialogs
const int EVM_MAX_DIALOG_BUTTONS = 6;

// Maximum allowable length (after expansion of printf args) of message
// to be displayed in modal dialogs
const int EVM_DIALOG_MAX_MSG_LENGTH = 2047;

// Maximum length of text string that PromptDialog will accept and store
// in the text string passed to it.
const int EVM_DIALOG_MAX_PROMPT_LENGTH = 255;
	
// Return values from modal dialog functions (zero-based index of which
// button in the dialog was pressed, or abort indicator).
enum evm_dialogResults {DIALOG_ABORT=-1, DIALOG_FIRST_BUTTON=0,
	DIALOG_SECOND_BUTTON, DIALOG_THIRD_BUTTON, DIALOG_FOURTH_BUTTON,
	DIALOG_FIFTH_BUTTON, DIALOG_SIXTH_BUTTON};

// Maximum allowable length for an error message processed via the error
// convenience functions.  This corresponds to the maximum length allowed by
// tr_error_handler, defined in /vobs/src/primitives/tr_error_handler.cxx,
// line 135 as: #define BODY_TXT_SIZE 0x2000.
const int EVM_MAX_ERR_LEN = 0x2000;

// Indicator for DialogContext::complete that return value should be
// transformed to the index of the cancel button.  Must not conflict
// with valid return values from dialog methods
const int EVM_CANCEL_BTN = -2;


// an "inline" dialog box
class EV_DialogContext
{
  Widget m_parent;
  Widget m_dialog;
  Widget m_objDialog;
  Widget m_fileDialog;
  Widget m_promptWidget;
  Widget m_objPromptWidget;
  Widget m_filePromptWidget;
  Widget m_buttons[EVM_MAX_DIALOG_BUTTONS-1];
  Widget m_objBtns[EVM_MAX_DIALOG_BUTTONS-1];
  char *m_promptedString;
  int m_cancelIndex;
  int m_returnValue;
  int m_doneFlag;
  char_list *m_charlist; // for multiple item selection, LTXun25415, 1-30-02 VG

  int genericDialog(unsigned dialogType, const char *message,
		    int nButtons, va_list var, char *promptedString=NULL);
  
public:
  EV_DialogContext(Widget parent=NULL);
  virtual ~EV_DialogContext();
  int QuestionDialog(const char *message, int nButtons, ...);
  int ErrorDialog(const char *message, int nButtons, ...);
  int WarningDialog(const char *message, int nButtons, ...);
  // The functions below should be used only by X callbacks within util.cxx
  // (which can't call private methods) and should be considered private
  void complete(int returnValue);
};

#endif
