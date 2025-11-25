/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __ISECEDITFINDREPLACENOTIFY_H__
#define __ISECEDITFINDREPLACENOTIFY_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// ISECEditFindReplaceNotify.h: interface for the ISECEditFindReplaceDlg class.
//
//////////////////////////////////////////////////////////////////////


// forward declaration for the find/replace dialog class
class SECEditFindReplaceDlg;

/////////////////////////////
// AutoDuck tag block block for ISECEditFindReplaceNotify

//@doc ISECEditFindReplaceNotify
//@mfunc BOOL  | ISECEditFindReplaceNotify | SECEditFindReplaceNotifyMsg | 
// Called to indicate that an action needs to be peformed (e.g., find next, 
// find previous, replace, replace all, etc.).  The action to be performed can be
// queried from the find/replace dialog.
//@parm SECEditFindReplaceDlg*  | pFindReplaceDlg | Points to the dialog sending
// the notification.
//@xref <c ISECEditFindReplaceNotify> <c SECEditFindReplaceDlg>

//@doc ISECEditFindReplaceNotify
//@mfunc BOOL  | ISECEditFindReplaceNotify | HasSelection | Retrieves the
// current selection state.  The controller implements this method, and it is 
// called by the file/replace dialog to determine whether the "replace in selection"
// button should be enabled.  This method is included in this interface to 
// account for modeless find/replace dialogs, where the state of the current
// selected text can change while the dialog is present.
//@rdesc Returns non-zero if there is currently text selected; otherwise 0.
//@xref <c ISECEditFindReplaceNotify>

// adinsert AutoDuck insertion point for ISECEditFindReplaceNotify
//@doc ISECEditFindReplaceNotify
//@class This interface is used by the <c SECEditFindReplaceDlg> class
// to communicate back to the controller class <c SECEditController>, which 
// implements this interface.  The find/replace dialog communicates back to 
// the controller through this interface to notify the controller that an 
// action needs to be performed.
class ISECEditFindReplaceNotify
{
public:
	//@cmember
	/* Called to indicate that an action needs to be peformed. */
	virtual BOOL SECEditFindReplaceNotifyMsg(SECEditFindReplaceDlg* pFindReplaceDlg) = 0;

	//@cmember
	/* Retrieves the current selection state. */
	virtual BOOL HasSelection() const = 0;
};


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__ISECEDITFINDREPLACENOTIFY_H__
