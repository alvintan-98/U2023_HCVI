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

#ifndef __SECEDITCONTROLLER_H__
#define __SECEDITCONTROLLER_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditController.h: interface for the SECEditController class.
//
//////////////////////////////////////////////////////////////////////

#include "SECEditAll.h"
#include "SECEditLineCol.h"	// Added by ClassView

////////////////////////////////////////////////////////////////////////////////
// AutoDuck tag block block for _SEC_FIND_REPLACE_STATE 
//@doc _SEC_FIND_REPLACE_STATE
//@mdata SECEditFindReplaceDlg*  | _SEC_FIND_REPLACE_STATE | m_pFindReplaceDlg | 
// Points to the find/replace dialog, if present.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata BOOL  | _SEC_FIND_REPLACE_STATE | m_bFindOnly |
// Indicates a find or find/replace dialog.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata CString  | _SEC_FIND_REPLACE_STATE | m_strFind |
// The last search string.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata CString  | _SEC_FIND_REPLACE_STATE | m_strReplace |
// The last replace string.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata CStringList  | _SEC_FIND_REPLACE_STATE | m_FindList |
// The list of search strings.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata CStringList  | _SEC_FIND_REPLACE_STATE | m_ReplaceList |
// The list of replace strings.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata BOOL  | _SEC_FIND_REPLACE_STATE | m_bMatchCase |
// Indicates searches should match the case of the search string.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata BOOL  | _SEC_FIND_REPLACE_STATE | m_bSearchDown |
// Indicates the search direction.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata BOOL  | _SEC_FIND_REPLACE_STATE | m_bMatchWholeWord |
// Indicates searches should be for whole words.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata BOOL  | _SEC_FIND_REPLACE_STATE | m_bReplaceInSelection |
// Indicates find/replaces should occur in the current selection.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata BOOL  | _SEC_FIND_REPLACE_STATE | m_bRegExp |
// Indicates regular expressions should be used.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata BOOL  | _SEC_FIND_REPLACE_STATE | m_bRegExpSupported |
// Indicates regular expressions are supported.
//@xref <c _SEC_FIND_REPLACE_STATE>

//@doc _SEC_FIND_REPLACE_STATE
//@mdata MvcViewport*  | _SEC_FIND_REPLACE_STATE | m_pFRVp |
// Points to the viewport the dialog is over.
//@xref <c _SEC_FIND_REPLACE_STATE>

// adinsert AutoDuck insertion point for _SEC_FIND_REPLACE_STATE 
//@doc _SEC_FIND_REPLACE_STATE 
//@class This class represents the global find/replace state for 
// the editor.  It consists only of public data members.
//@base public | CNoTrackObject
//@xref <c SECEditController>
class _SEC_FIND_REPLACE_STATE : public CNoTrackObject
{
public:
	_SEC_FIND_REPLACE_STATE();
	virtual ~_SEC_FIND_REPLACE_STATE();

	//@cmember
	/* Points to the find/replace dialog, if present. */
	SECEditFindReplaceDlg* m_pFindReplaceDlg; 

	//@cmember
	/* Indicates a find or find/replace dialog.  */
	BOOL m_bFindOnly;

	// last find string
	//@cmember
	/* The last search string. */
	CString m_strFind;
	
	// last replace string
	//@cmember
	/* The last replace string. */
	CString m_strReplace;

	//@cmember
	/* The list of search strings. */
	CStringList m_FindList;
	
	//@cmember
	/* The list of replace strings. */
	CStringList m_ReplaceList;

	//@cmember
	/* Indicates searches should match the case of the search string. */
	BOOL m_bMatchCase;

	//@cmember
	/* Indicates the search direction. */
	BOOL m_bSearchDown;

	//@cmember
	/* Indicates searches should be for whole words. */
	BOOL m_bMatchWholeWord;

	//@cmember
	/* Indicates find/replaces should occur in the current selection. */
	BOOL m_bReplaceInSelection;

	//@cmember
	/* Indicates regular expressions should be used. */
	BOOL m_bRegExp;

	//@cmember
	/* Indicates regular expressions are supported. */
	BOOL m_bRegExpSupported;

	//@cmember
	/* Points to the viewport the dialog is over. */
	sfl::MvcViewport* m_pFRVp;
};


//////////////////////////////////////////////////////////////////////////
// AutoDuck tag block block for SECEditController 
//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bModalFindDlg | 
// If TRUE, the find/replace dialog is modal, if FALSE it is modeless.
// By default it is TRUE.
//@devnote Set this variable in your derived Controller's contructor
// to change the default behavior of a modal find/replace dialog.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bTempVirtualWhitespace |
// Set to true for transient operations that require virtual whitespace to be enabled.
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bShowSelAlways |
// Internal variable used to help determine the value to return
// from <mf SECEditController::GetShowSelAlways>
//@xref <mf SECEditController::GetShowSelAlways> <mf SECEditController:SetShowSelAlways>
// <md SECEditController::m_bLostFocusToSplitter>
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bLostFocusToSplitter |
// Set to TRUE if this controller's window has lost focus to a splitter window
// that contains this window. Int his case, <mf SECEditController::GetShowSelAlways>
// will return TRUE, so that the selection does not flicker as a window is sized via the
// splitter bars
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata SECEditCommand*  | SECEditController | m_pLastCmd |
// Holds a pointer to the last command that was generated by the last typing command.
// Used when a character is typed in the OnChar handler. When possible, Objective Edit
// groups the characters together into a single command that may be undone with a
// single undo operation. For example, the following line:
//
// this is a test
//
// would be undone as 7 operations; one for each of the 4 words, and the three spaces.
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata unsigned int  | SECEditController | m_n1stChar |
// Contains the 1st part of a multibyte character that is sent to the OnChar handler.
// OnChar caches this and combines with the second part, which will be the next character
// sent to the handler by the system.
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata UINT  | SECEditController | m_nScrollTimer | 
// Timer ID for Drag/Scrolling. When the mouse button is pressed, this timer is created.
// Everytime the OnTimer routine is called, the caret is scrolled into view.
//@devnote If you have an OnTimer routine in your CView derived class it will still be called
// after this OnTimer is called.
//
// This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bCaretHidden |
// Visible status of the caret
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bInUpdateCaretPosMsg |
// TRUE if the current message being handled in a custom caret message. Recursion
// guards for <mf SECEditController::UpdateCaretPosMsg>
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata int  | SECEditController | m_nPreviousLine |
// Caches the previous line location of the caret when the caret switches lines
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata HACCEL  | SECEditController | m_hAccelTable |
// The handle the accelerator table that maps keystrokes to edit commands
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata HCURSOR  | SECEditController | m_hGutterCursor |
// Handle to the cursor that is displayed when the mouse is over the gutter.
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata int  | SECEditController | m_nGutterWidth |
// The width of the gutter area
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bCanDrop |
// During a Drag/Drop operation, signals if the view will accept a drop of the data
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bDropCaretCanShow |
// During a Drag/Drop oepration, singals if the view should show a caret 
// indicating the location for the drop
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bMouseDown |
// Tracks whether the primary mouse button is down
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bMakeCaretVisible |
// Flag indicating if the caret should be scrolled into view if it moves outside the window
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata int  | SECEditController | m_nMakeCaretVisible |
// A count used when setting the status of the caret visibility
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata SECEditLineCol  | SECEditController | m_lcCaret |
// The location of the caret in this controller's viewport
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata CPoint  | SECEditController | m_ptCaretPos |
// The position of the caret in logical units
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata CPoint  | SECEditController | m_ptCaretPrev |
// The previous position of the caret in logicial units
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata CPoint  | SECEditController | m_ptSelAnchor |
// The anchor position of a column selection
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata int  | SECEditController | m_nLastScreenCol |
// Caches the previous caret offset into the line in device units. 
// Used when navigating up or down through lines
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bUseLastCol |
// TRUE if caret column position caching is enabled
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bHaveCaret |
// TRUE if this controller's window has the caret
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bCaretVirtual |
// TRUE if the caret is currently in virtual whitespace
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata SECEditSelection  | SECEditController | m_sel |
// The object that holds the selection, if any.
//@devnote <c SECEditSelection> is basically a <c SECEditLineColPair> with a few
// helper functions relating to selection. Use the selection functions of SECEditController
// when possible instead of directly accessing this member.
//
// This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bLastMatch |
// Internal flag used when determining the last match in a search operation
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata CString  | SECEditController | m_strLastMatch |
// Internal variable used when determining the last match in a search operation
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata int  | SECEditController | m_nIndicatorOffset |
// Offset added to the zero based line and column indicators.
//@devnote Lines and columns are zero based internally. When the current
// line and column is displayed in the app's status bar, by adding: 
// ID_SECEDIT_INDICATOR_CARET to the status bar indicators, the value
// of m_nIndicatorOffset will be added to these zero based offsets. By default,
// this value is 1.
//
// This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController
//@mdata BOOL  | SECEditController | m_bIgnoreGutter |
// Flag that tells the line conversion routines to ignore the gutter when converting
//@devnote This member is an internal implementation detail of SECEditController and
// may be subject to change in future versions.

//@doc SECEditController 
//@class The SECEditController class manages the <c SECEdit> data model,
// and also communicates with the <c SECEditViewport>-derived viewport.
// The controller class listens for user driven events, and manipulates
// the model and viewport accordingly.  All user events are processed
// through handlers in the controller, which is plugged into the viewport
// window.
//@base public | MvcController
//@base public | ISECEditPresentationState
//@base public | ISECEditFindReplaceNotify
class SECEditController : public sfl::MvcController , 
						  public ISECEditPresentationState,
						  public ISECEditFindReplaceNotify
{
public:

/////////////////////////////////////////////////
//@access Creation / Initialization

	//@cmember
	/* Constructs an SECEditController object. */
	SECEditController();
	
	//@cmember
	/* Creates the controller on the specified visual component.  */
	virtual BOOL Create(CWnd* pWnd, sfl::MvcVisualComponent* pComp);
	
	//@cmember
	/* Initializes the controller object. */
	virtual void Init();
	
	//@cmember
	/* Default Destructor */
	virtual ~SECEditController();

//////////////////////////////////////////////////
//@access ISECEditPresentationState Implementation

	//@cmember
	/* Queries whether the current selection, if any, is a column selection. */
	virtual BOOL GetColumnSelect() const;

	//@cmember
	/* Retrieves the line/column coordinates for the current selection. */
	virtual BOOL GetSelection(SECEditLineColPair& lcpSel, BOOL bAllowVWS = FALSE) const;

	//@cmember
	/* Retrieves the starting and ending positions of the current selection. */
	virtual BOOL GetSelection(int& nStartLine, int& nStartCol, int& nEndLine, int& nEndCol, BOOL bAllowVWS = FALSE) const;

	//@cmember
	/* Returns the type of the current selection.  */
	virtual SECEditSelectionType GetSelectionType() const;

	//@cmember
	/* Queries whether text is currently selected. */
	virtual BOOL IsSelecting() const;

	//@cmember
	/* Returns the rect in logical coordinates of the column select in progress */
	virtual BOOL GetColumnSelectInProgress(CRect& rcSelect) const;

	//@cmember
	/* Does this view show selection always instead of only when its view has focus*/
	virtual BOOL GetShowSelAlways() const;

	//@cmember
	/* Retrieves the starting and ending columns of the current selection. */
	virtual BOOL GetSelectColumns(int nLine, int& nStartCol, int &nEndCol) const;

	//@cmember
	/* Retrieves the global find/replace state information. */
	virtual _SEC_FIND_REPLACE_STATE* GetFindReplaceState() const;

	//@cmember
	/* Returns the width of the gutter on the left side of the viewport.  */
	virtual int GetGutterWidth() const;
	//@cmember
	/* Sets the Width for Gutter (only the mark section) */
	virtual void SetGutterWidth(int nWidth);

	//@cmember 
	/* Returns the Width of the Index Section */
	virtual int GetGutterIndexWidth() const;

	//@cmember
	/* Sets the Width of the Index Section, -1 forces it to be calculated
		automaticlly */
	virtual void SetGutterIndexWidth(int nWidth = -1);

	//@cmember 
	/* Returns the Alignment for Gutter area*/
	virtual UINT GetGutterAlignment() const;

	//@cmember
	/* Sets the Alignment for Gutter area*/
	virtual void SetGutterAlignment(UINT nAlign);

	//@cmember
	/* Returns the Width for Mark Area*/
	virtual int GetGutterMarkWidth() const;

	//@cmember
	/* Returns amount of index digits to be displayed*/
	virtual int GetGutterIndexDigits() const;

	//@cmember
	/* Sets amount of index digits, -1 cause it to be calculated automaticlly */
	virtual void SetGutterIndexDigits(int nDigits = -1);

	//@cmember
	/* Returns the color used in Index */
	virtual COLORREF GetGutterIndexColor() {return m_rgbGutterIndexColor;};

	//@cmember
	/* Sets the Color for Gutter Index */
	virtual void SetGutterIndexColor(COLORREF rgb) {m_rgbGutterIndexColor = rgb;};

	//@cmember
	/* Returns the font info for Index text */
	virtual SECEditFontInfo* GetGutterIndexFont() const {return m_pGutterIndexFont;};

	//@cmember
	/* Called after m_pGutterIndexFont is modified */
	virtual void UpdateGutterIndexFont();

	//@cmember
	/* Returns the string to be displayed as index */
	virtual CString GetGutterIndexText(int nLine) const;
	
	


	//@cmember
	/* Converts the given line and column coordinates into a logical point. */
	virtual CPoint LineColToPoint(SECEditLineCol& lc, CDC* pDC) const;

	//@cmember
	/* Converts the given line and column coordinates into a logical point. */
	virtual CPoint LineColToPoint(SECEditLineCol& lc) const;

	//@cmember
	/* Converts a logical point to a line and column coordinate. */
	virtual SECEditLineCol PointToLineCol(CPoint& pt, CDC* pDC, BOOL bPreceedTab = TRUE) const;

	//@cmember
	/* Converts a logical point to a line and column coordinate. */
	virtual SECEditLineCol PointToLineCol(CPoint& pt, BOOL bPreceedTab = TRUE) const;

	// cmember
	/* Notification of viewport updates. */
	virtual void OnUpdate(sfl::IMvcSubject* pSubject, sfl::IMvcMessage* pMsg);

	//cmember
	/* Scroll Animation Enable/Disable*/
	BOOL m_bScrollAnimation;
	void SetScrollAnimation(BOOL bAnimate) {m_bScrollAnimation = bAnimate;};
	BOOL GetScrollAnimation() {return m_bScrollAnimation;};
/////////////////////////////////////////////////////////////////////////
//@access Caret Navigation Operations

	//@cmember
	/* Moves the caret back one tab. */
	BOOL BackTab();
	
	//@cmember
	/* Moves the cursor one character to the left. */
	void CharLeft();

	//@cmember
	/* Extends the selection one character to the left. */
	void CharLeftExtend();

	//@cmember
	/* Moves the cursor one character to the right. */
	void CharRight();

	//@cmember
	/* Extends the selection one character to the right. */
	void CharRightExtend();

	//@cmember
	/* Moves to the beginning of the document. */
	void DocumentStart();

	//@cmember
	/* Extends the selection to the beginning of the document. */
	void DocumentStartExtend();

	//@cmember
	/* Moves to the end of the document. */
	void DocumentEnd();

	//@cmember
	/* Extends the selection to the end of the document. */
	void DocumentEndExtend();

	//@cmember
	/* Moves to the start of the line, or to the first character on the line. */
	void Home();

	//@cmember
	/* Extends the selection to the start of the line, or the first character on the line. */
	void HomeExtend();

	//@cmember
	/* Moves back one word. */
	void WordLeft();

	//@cmember
	/* Extends the selection back one word. */
	void WordLeftExtend();

	//@cmember
	/* Moves forward one word.*/
	void WordRight();

	//@cmember
	/* Extends the selection forward one word. */
	void WordRightExtend();

	//@cmember
	/* Moves down one line. */
	void LineDown();

	//@cmember
	/* Extends the selection down one line. */
	void LineDownExtend();

	//@cmember
	/* Moves to the end of the current line. */
	void LineEnd();

	//@cmember
	/* Extends the selection to the end of the current line. */
	void LineEndExtend();

	//@cmember
	/* Moves up one line. */
	void LineUp();

	//@cmember
	/* Extends the selection up one line. */
	void LineUpExtend();

	//@cmember
	/* Moves down one page. */
	void PageDown();

	//@cmember
	/* Extends the selection down one page. */
	void PageDownExtend();

	//@cmember
	/* Moves up one page. */
	void PageUp();

	//@cmember
	/* Extends the selection up one page. */
	void PageUpExtend();

///////////////////////////////////////////////////////////
//@access Internal Caret Navigation
	
	//@cmember
	/* Returns the character coordinates above lc */
	SECEditLineCol GetLCLineUp(const SECEditLineCol& lc) const;

	//@cmember
	/* Returns the character coordinates below lc */
	SECEditLineCol GetLCLineDown(const SECEditLineCol& lc) const;

	//@cmember
	/* Returns the coordinates of the character immediately left of lc */
	SECEditLineCol GetLCCharLeft(const SECEditLineCol& lc) const;

	//@cmember
	/* Returns the coordinates of the character immediately right of lc */
	SECEditLineCol GetLCCharRight(const SECEditLineCol& lc) const;

	//@cmember
	/* Returns the coordinates of the start of the word immediately left of lc */
	SECEditLineCol GetLCWordLeft(const SECEditLineCol& lc, BOOL bExtraSpace = FALSE) const;

	//@cmember
	/* Returns the coordinates of the start of the word immediately right of lc */
	SECEditLineCol GetLCWordRight(const SECEditLineCol& lc, BOOL bExtraSpace = FALSE) const;

	//@cmember
	/* Moves the caret up one line. */
	void CaretUp();

	//@cmember
	/* Moves the caret down one line. */
	void CaretDown();

	//@cmember
	/* Moves the caret one character to the left. */
	void CaretLeft();

	//@cmember
	/* Moves the caret one character to the right. */
	void CaretRight();

	//@cmember
	/* Moves the caret to the start of the current line or to the first character on that line. */
	void CaretHome();

	//@cmember
	/* Moves the caret to either the end of the current line. */
	void CaretEnd();

	//@cmember
	/* Moves the caret one page up. */
	void CaretPageUp();

	//@cmember
	/* Moves the caret one page down. */
	void CaretPageDown();

	//@cmember
	/* Moves the caret to the beginning of the document. */
	void CaretDocHome();

	//@cmember
	/* Moves the caret to the end of the document. */
	void CaretDocEnd();

	//@cmember
	/* Creates a caret for the viewport */
	virtual void InvokeCaret(BOOL bSolid = TRUE);

	//@cmember
	/* Destroys the caret. */
	virtual void RevokeCaret();

	//@cmember
	/*  Moves the caret to a logical screen point. */
	virtual void MoveCaret(int nLine, int nCol, BOOL bVirtual = FALSE);

	//@cmember
	/* Moves the caret to the line and column position given. */
	virtual void MoveCaret(CPoint pt, BOOL bVirtual = FALSE);

	//@cmember
	/* Helper method for making the caret visible. */
	virtual void MakeCaretVisible();

	virtual void MakeCaretVisible(BOOL bShow);

	//@cmember
	/* Updates the current caret position based on the given command. */
	virtual BOOL UpdateCaretPosFromCmd(SECEditCommand* pCmd);

//////////////////////////////////////////////////////////////////////
//@access Text Searching

	//@cmember
	/* Finds the next occurance of the selected text. */
	void FindNextWord();

	//@cmember
	/* Finds the next occurance of the specified text. */
	void FindNext();

	//@cmember
	/* Finds the previous occurrance of the selected text. */
	void FindPrevWord();

	//@cmember
	/* Finds the previous occurrance of the specified text. */
	void FindPrev();

//////////////////////////////////////////////////////////////////////
//@access Find/Replace

	//@cmember
	/* Queries whether a find opeation needs to take place before a  
       replace operation can occur. */
	virtual BOOL NeedFindForReplace(_SEC_FIND_REPLACE_STATE* pState);

	virtual BOOL OnFindNext(_SEC_FIND_REPLACE_STATE* pState);
	virtual BOOL OnMarkAll(_SEC_FIND_REPLACE_STATE* pState);
	virtual BOOL OnReplaceAll(_SEC_FIND_REPLACE_STATE* pState);
	virtual BOOL OnReplaceCurrent(_SEC_FIND_REPLACE_STATE* pState);

	//@cmember
	/* Called to communicate that an action needs to be peformed. */
	virtual BOOL SECEditFindReplaceNotifyMsg(SECEditFindReplaceDlg* pFindReplaceDlg);

	//@cmember
	/* Displays the find/replace dialog. */
	virtual void ShowFindReplaceDlg(BOOL bFindDialogOnly);

//////////////////////////////////////////////////////////////////////
//@access Drag/Drop methods

	//@cmember
	/* Performs a drag drop operation. */
	virtual DROPEFFECT DoDragDrop();

	//@cmember
	/* Called when the cursor first enters the window. */
	virtual DROPEFFECT OnDragEnter(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);

	//@cmember
	/* Called when the cursor is dragged out of the window. */
	virtual void OnDragLeave();

	//@cmember
	/* Called repeatedly when the cursor is dragged over the window. */
	virtual DROPEFFECT OnDragOver(COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);

	//@cmember
	/* Called when data is dropped into the window. */
	virtual BOOL OnDrop(COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);

	//@cmember
	/* Retrieves the text from an OLE data source object. */
	virtual BOOL GetOleText(COleDataObject* pDataObject, CString& strText, BOOL& bColumnar);

	//@cmember
	/* Creates a new COleDataSource object. */
	virtual COleDataSource* GetNewCOleDataSource();
	
//////////////////////////////////////////////////////////////
//@access CEdit Compatibility Methods

	//@cmember
	/* Determines whether an operation can be undone. */
	BOOL CanUndo() const;

	//@cmember
	/* Retrieves the line and character indices for the character closest to a specified position. */
	int CharFromPos(CPoint pt) const;

	//@cmember
	/* Determines the top visible line number. */
	int GetFirstVisibleLine() const;

	//@cmember
	/* Determines the bottom visible line number. */
	int GetLastVisibleLine() const;

	//@cmember
	/* Determines if a line is visible */
	BOOL IsLineVisible(int nLine) const;

	//@cmember
	/* Retrieves a line of text. */
	int GetLine(int nIndex, LPTSTR lpszBuffer, int nMaxLength) const;

	//@cmember
	/* Retrieves the number of text lines. */
	int GetLineCount() const;

	//@cmember
	/* Determines whether the contents have been modified. */
	BOOL GetModify() const;

	//@cmember
	/* Sets or clears the modification flag. */
	void SetModify(BOOL bModified = TRUE);

	//@cmember
	/* Gets the starting and ending character positions of the current selection. */
	void GetSel(int& nStartChar, int& nEndChar) const;

	//@cmember
	/* Gets the starting and ending character positions of the current selection. */
	DWORD GetSel() const;

	//@cmember
	/* Returns the window text. */
	int GetWindowText(LPTSTR lpszStringBuf, int nMaxCount) const;

	//@cmember
	/* Returns the window text. */
	void GetWindowText(CString& rString) const;

	//@cmember
	/* Retrieves the coordinates of the upper-left corner of a specified character index. */
	CPoint PosFromChar(UINT nChar) const;

//////////////////////////////////////////////////
//@access CEdit Compatibility Methods: Operations

	//@cmember
	/* Resets (clears) the undo flag. */
	void EmptyUndoBuffer();

	//@cmember
	/* Retrieves the line number of the line that contains the specified character index. */
	int LineFromChar(int nIndex = -1, int* pCol = NULL) const;

	//@cmember
	/* Retrieves the character index of a line. */
	int LineIndex(int nLine = -1, int nCol = 0) const;

	//@cmember
	/* Retrieves the length of a line. */
	int LineLength(int nCharIndex = -1) const;

	//@cmember
	/* Scrolls the text. */
	void LineScroll(int nLines, int nChars = 0);

	//@cmember
	/* Sets nLine as the top visible line.*/
	void MoveToLine(int nLine);

	//@cmember
	/* Replaces the current selection with the specified text. */
	void ReplaceSel(LPCTSTR lpszNewText, BOOL bCanUndo = FALSE);

	//@cmember
	/* Selects a range of characters. */
	void SetSel(int nStartChar, int nEndChar, BOOL bNoScroll = FALSE);

	//@cmember
	/* Selects a range of characters. */
	void SetSel(DWORD dwSelection, BOOL bNoScroll = FALSE);

	//@cmember
	/* Sets the read-only state. */
	BOOL SetReadOnly(BOOL bReadOnly = TRUE);

	//@cmember
	/* Sets the window text. */
	void SetWindowText(LPCTSTR lpszString);

//////////////////////////////////////////////////////////////////
//@access CEdit compatibility methods: Clipboard operations

	//@cmember
	/* Deletes (clears) the current selection (if any). */
	void Clear();

	//@cmember
	/* Copies the current selection (if any) to the clipboard. */
	void Copy();

	//@cmember
	/* Deletes (cuts) the current selection (if any) and copies to the clipboard. */
	void Cut();
	
	//@cmember
	/* Inserts the data from the clipboard at the current cursor position. */
	void Paste();

	//@cmember
	/* Reverses the last operation. */
	BOOL Undo();

//////////////////////////////////////////////////////
// End CEdit compatibility methods
//////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
//@access Accessors

	//@cmember
	/* Returns the caret location */
	SECEditLineCol GetCaretPos() const;

	//@cmember
	/* Does this controller's viewport want syntax coloring */
	virtual BOOL GetSyntaxColoring() const;

	//@cmember
	/* Gets the Font and Coloring information for this viewport to use */
	virtual SECEditFontInfo* GetFontInfo() const;

	//@cmember
	/* Retrieves a pointer to a configuration manager object. */
	virtual ISECEditLangConfig* GetLangPtr() const;

	//@cmember
	/* Gets a pointer to the data model. */
	virtual SECEdit* GetEditModel() const;
	
	//@cmember
	/* Gets a pointer to the viewport. */
	virtual SECEditViewport* GetSECEditViewport() const;

	//@cmember
	/*  Retrieves a line of text from the edit buffer. */
	void GetLine(int nLine, int nCol, LPCTSTR& lpszLine, CString& strLine);

	//@cmember
	/* Retrieves the next or previous word from the given position. */
	virtual BOOL GetWordBound(CString& strWord, int nLine = -1, int nCol = -1, BOOL bForward = TRUE, int* pLine = NULL, int* pCol = NULL) const;

	//@cmember
	/* Retrieves the word at current caret position. */
	virtual CString GetCurrentWord(int* pStartCol = NULL, int* pEndCol = NULL) const;

	//@cmember
	/* Retrieves the word at the given position. */
	virtual CString GetWord(int nLine, int nCol, int* pStartCol = NULL, int* pEndCol = NULL) const;
	
	//@cmember
	/* Retrieves the beginning portion of a word and its starting position. */
	virtual BOOL GetWordStart(CString& strLeft, int& nLine, int& nCol) const;

	//@cmember
	/* Retrieves the ending portion of a word and its ending position. */
	virtual BOOL GetWordEnd(CString& strRight, int& nLine, int& nCol) const;

	//@cmember
	/* Queries the status of the mouse button. */
	virtual BOOL MouseDown() const;

	//@cmember
	/* Queries the read-only status of the data model.  */
	virtual BOOL IsReadOnly() const;

	//@cmember
	/* Queries whether the caret is currently positioned in virtual white space. */
	BOOL CaretVirtual() const;

/////////////////////////////////////////////////////////////////////////////
//@access General Operations

	//@cmember
	/* Moves the given line as close to the center of the viewport as possible */
	void CenterLine(int nLine = -1);

	//@cmember
	/* Inserts text at a specific position. */
	virtual BOOL Insert(SECEditLineColPair& lcpInsertBlock, LPCTSTR lpszText, int nLength = -1);

	//@cmember
	/* Inserts text at a specific position. */
	virtual BOOL Insert(int nLine, int nCol, LPCTSTR lpszText, int nLength = -1);

	//@cmember
	/* Cuts the selected or current line to the clipboard. */
	void LineCut();

	//@cmember
	/* Deletes the selected or current line to the clipboard. */
	void LineDelete();

	//@cmember
	/* Deletes the selection or the character to the right of the cursor. */
	BOOL Delete();

	//@cmember
	/* Deletes the selection or the character to the left of the cursor. */
	BOOL DeleteBack();

	//@cmember
	/* Cuts the selected text to the clipboard. */
	void EditCut();

	//@cmember
	/* Copies the selected text to the clipboard. */
	void EditCopy();

	//@cmember
	/* Pastes the text from the clipboard. */
	BOOL EditPaste();

	//@cmember
	/* Performs a redo operation of the last undo command. */
	BOOL EditRedo();

	//@cmember
	/* Performs an undo of the last executed command. */
	BOOL EditUndo();

	//@cmember
	/* Inserts one tab. */
	void Tab();
	
	//@cmember
	/* Converts the current selection to lowercase. */
	void SelectionLowercase();

	//@cmember
	/* Converts the current selection to uppercase. */
	void SelectionUppercase();

	//@cmember
	/* Toggles the visibility of white space in the text. */
	BOOL ToggleViewWhitespace();

	//@cmember
	/* Scrolls the window vertically and/or horizontally. */
	void WindowScroll(int nLines, int nChars = 0);

	//@cmember
	/* Scrolls the window down one line. */
	void WindowScrollDown();

	//@cmember
	/* Scrolls the window up one line. */
	void WindowScrollUp();

	//@cmember
	/* Deletes a word to the right. */
	void WordDeleteToEnd();

	//@cmember
	/* Deletes a word to the left. */
	void WordDeleteToStart();

////////////////////////////////
//@access Overridables
	//@cmember
	/* Builds the default context menu */
	virtual BOOL ExtendContextMenu(CMenu& top, CMenu& popup);

	//@cmember
	/* Calls the Update Handlers for items ont he context menu */
	virtual void UpdateContextMenu(CMenu& popup);

	//@cmember
	/* Called when the caret changes lines. */
	virtual BOOL OnCaretLineChanged(int nPreviousLine, BOOL bLineChanged);

/////////////////////////////////////////////////////////////////
//@access Selection Methods

	//@cmember
	/* Clears the current selection. */
	BOOL ClearSelection(BOOL bInvalidate = TRUE);

	//@cmember
	/* Retrieves the selected text. */
	CString GetSelText() const;

	//@cmember
	/* Queries the selection state. */
	BOOL HasSelection() const;

	//@cmember
	/* Queries the presence of modifiable selected text. */
	BOOL HasWritableSelection() const;

	//@cmember
	/* Determines if the given coordinates are within a selected text region. */
	BOOL IsLineColInSel(const SECEditLineCol& lc) const;

	//@cmember
	/* Replaces the text currently selected. */
	void ReplaceSelection(LPCTSTR lpszNewText = NULL, BOOL bColumnar = FALSE);

	//@cmember
	/* Selects all text in the document. */
	void SelectAll();

	//@cmember
	/* Selects a range of lines.  */
	void SelectLineRange();

	//@cmember
	/* Selects a range of lines.  */
	void SelectLineRange(int nStartLine, int nEndLine = -1);

	//@cmember
	/* Updates the current selection based on the given command. */
	BOOL UpdateSelectionFromCmd(SECEditCommand* pCmd);

	//@cmember
	/* Invalidates the selectiond */
	void InvalidateSelection() const;

	//@cmember
	/* Invalidates the given range of lines */
	void InvalidateLines(int nStartLine, int nEndLine = -1) const;

	//@cmember
	/* Extends the selection from the caret to the given point */
	void ExtendSelection(const SECEditLineCol& lc, BOOL bInvalidate = TRUE);

	//@cmember
	/* Extends the selection from the caret to the given point */
	void ExtendSelection(int nLine, int nCol, BOOL bInvalidate = TRUE);

	//@cmember
	/* Sets the value for shoing the selection always */
	void SetShowSelAlways(BOOL bShowSel);

	//@cmember
	/* Sets the selection */
	void SetSelection(int nStartLine, int nStartCol, int nEndLine, int nEndCol, SECEditSelectionType seltype = secST_StreamSelect);

	//@cmember
	/* Sets the selection */
	void SetSelection(const SECEditLineColPair& lcpSel, SECEditSelectionType seltype = secST_StreamSelect);
	

	// Helper for PointToLineCol
	int OffsetFromWidth(LPCTSTR lpszText, int nLength, 
						int& x, CDC* pDC, SECEditFontInfo* pFontInfo, 
						BOOL bPreceedTab, int nMaxWidth = -1) const;

	virtual void UpdateCaretPos();




	//@cmember
	/* Toggle highlight at current line */
	void OnHighlight();

	//@cmember
	/* Toggle highlight at a specified line */
	virtual void ToggleHighlight(int nLine);

	//@cmember
	/* Check if the nLine is highlighted */
	BOOL GetHighlight(int nLine) const;

	


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECEditController)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
	//}}AFX_VIRTUAL

	virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult);

	
public:
	

	//{{AFX_MSG(SECEditController)
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnEditDeleteBack();
	afx_msg void OnEditLineDown();
	afx_msg void OnEditCharLeft();
	afx_msg void OnEditCharRight();
	afx_msg void OnEditLineUp();
	afx_msg void OnEditDelete();
	afx_msg void OnEditNewline();
	afx_msg void OnEditTab();
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSelectWord();
	afx_msg void OnUpdateIndicatorCaret(CCmdUI* pCmdUI);
	afx_msg void OnEditCopy();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnEditCut();
	afx_msg void OnUpdateNeedWritableSelection(CCmdUI* pCmdUI);
	afx_msg void OnUpdateNeedSelection(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnEditPaste();
	afx_msg void OnEditSelectAll();
	afx_msg void OnEditUndo();
	afx_msg void OnUpdateEditUndo(CCmdUI* pCmdUI);
	afx_msg void OnEditRedo();
	afx_msg void OnUpdateEditRedo(CCmdUI* pCmdUI);
	afx_msg void OnEditWordDeleteToStart();
	afx_msg void OnEditWordLeftExtend();
	afx_msg void OnEditWordLeft();
	afx_msg void OnEditWordRight();
	afx_msg void OnEditWordDeleteToEnd();
	afx_msg void OnEditWordRightExtend();
	afx_msg void OnEditDocumentEndExtend();
	afx_msg void OnEditDocumentStartExtend();
	afx_msg void OnEditCharLeftExtend();
	afx_msg void OnEditCharRightExtend();
	afx_msg void OnEditLineDownExtend();
	afx_msg void OnEditLineEndExtend();
	afx_msg void OnEditHomeExtend();
	afx_msg void OnEditLineUpExtend();
	afx_msg void OnEditLineEnd();
	afx_msg void OnEditHome();
	afx_msg void OnEditPageDown();
	afx_msg void OnEditPageUp();
	afx_msg void OnEditDocumentStart();
	afx_msg void OnEditDocumentEnd();
	afx_msg void OnEditToggleViewWhitespace();
	afx_msg void OnUpdateEditToggleViewWhitespace(CCmdUI* pCmdUI);
	afx_msg void OnEditFind();
	afx_msg void OnConfigure();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg LRESULT OnImeStartComposition(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnImeEndComposition(WPARAM wPAram, LPARAM lParam);
	afx_msg void OnEditReplace();
	afx_msg void OnEditPageDownExtend();
	afx_msg void OnEditPageUpExtend();
	afx_msg void UpdateCaretPosMsg();
	afx_msg void OnEditBackTab();
	afx_msg void OnEditClearSelection();
	afx_msg void OnEditWindowScrollDown();
	afx_msg void OnEditWindowScrollUp();
	afx_msg void OnTimer(SEC_UINT nIDEvent);
	afx_msg void OnIndicatorOvr();
	afx_msg void OnUpdateIndicatorOvr(CCmdUI* pCmdUI);
	afx_msg void OnEditFindNext();
	afx_msg void OnEditFindNextWord();
	afx_msg void OnEditFindPrev();
	afx_msg void OnEditFindPrevWord();
	afx_msg void OnEditLineCut();
	afx_msg void OnEditLineDelete();
	afx_msg void OnEditSelectionLowercase();
	afx_msg void OnEditSelectionUppercase();
	//}}AFX_MSG
	afx_msg void OnUpdateToggleItemDataFlag(CCmdUI* pCmdUI);
	afx_msg void OnUpdateNextItemDataFlag(CCmdUI* pCmdUI);
	afx_msg void OnUpdatePreviousItemDataFlag(CCmdUI* pCmdUI);
	afx_msg void OnUpdateDeleteAllItemDataFlag(CCmdUI* pCmdUI);
	afx_msg void OnEditToggleItemDataFlag(UINT nID);
	afx_msg void OnEditNextItemDataFlag(UINT nID);
	afx_msg void OnEditPreviousItemDataFlag(UINT nID);
	afx_msg void OnEditDeleteAllItemDataFlag(UINT nID);
	DECLARE_MESSAGE_MAP()



//@access Protected methods
	
protected:

	//@cmember
	/* Converts the logical point location of the caret to line and column coordinates. */
	void AdjustCaretFromPoint();

	//@cmember
	/* Adjusts the caret after vertical caret movement. */
	void AdjustCaretLastCol();

	//@cmember
	/* Stores the horizontal caret logical point ordinate as the last known screen column. */
	void AdjustLastCol();

	//@cmember
	/* Converts the current line and column caret location to a logical point. */
	void AdjustPointFromCaret();

	//@cmember
	/* Creates a new COleDataSource with the selected text. */
	virtual COleDataSource* CacheSelText(BOOL bClipboard = TRUE);

	//@cmember
	/* Deletes any selected text. */
	SECEditLineCol DeleteSelection();

	//@cmember
	/* Executes a command. */
	virtual BOOL DoCmd(sfl::MvcCommand* pCmd);
	
	//@cmember
	/* Inserts the given character at the current location. */
	virtual void DoInsertChar(const CString& strChar);

	//@cmember
	/* Retrieves the text in the current selection. */
	CString GetSingleLineSel();

	//@cmember
	/* Queries whether virtual white space is enabled. */
	BOOL GetVirtualWhitespace() const;

	//@cmember
	/* Inserts text as a column of text. */
	BOOL InsertColumnText(SECEditLineCol lcInsert, LPCTSTR lpszText);

	//@cmember
	/* Appends spaces to a line until to pad the line to the currrent caret location. */
	void PadToCaret();

/////////////////////////////////////////////////////////////
//@access Protected Data Members

	//@cmember
	/* Controls whether the find/replace dialog is modal or modeless */
	BOOL m_bModalFindDlg;

	//@cmember
	/* Set to true for transient operations that require virtual whitespace to be enabled */
	BOOL m_bTempVirtualWhitespace;

	//@cmember
	/* Does this controller show selection always? */
	BOOL m_bShowSelAlways;

	//@cmember
	/* TRUE if the view has lost focus to a splitter window containing this view */
	BOOL m_bLostFocusToSplitter;

	//@cmember
	/* Holds a pointer to the last typing command to group undo operations */
	SECEditCommand* m_pLastCmd;

	//@cmember
	/* Contains the first part of a multibyte character entry in OnChar */
	unsigned int m_n1stChar;

	//@cmember
	/* Timer ID for Drag/Scrolling */
	UINT m_nScrollTimer;

	//@cmember
	/* Visible status of the caret */
	BOOL m_bCaretHidden;

	//@cmember
	/* TRUE if the current message being handled in a custom caret message */
	BOOL m_bInUpdateCaretPosMsg;
	
	//@cmember
	/* Caches the previous line location of the caret when the caret switches lines */
	int m_nPreviousLine;

	//@cmember
	/* The handle the accelerator table that maps keystrokes to edit commands */
	HACCEL m_hAccelTable;

	//@cmember
	/* The handle the the cursor used when the mouse is over the gutter area */
	HCURSOR m_hGutterCursor;

	//@cmember
	/* The width of the gutter area in logical units */
	int m_nGutterWidth;

	//@cmember
	/* During a Drag/Drop operation, signals if the view will accept a drop of the data */
	BOOL m_bCanDrop;

	//@cmember
	/* During a Drag/Drop oepration, singals if the view should show a caret 
	   indicating the location for the drop */
	BOOL m_bDropCaretCanShow;

	//@cmember
	/* Tracks whether the primary mouse button is down */
	BOOL m_bMouseDown;

	//@cmember
	/* Flag indicating if the caret should be scrolled into view if it moves outside the window */
	BOOL m_bMakeCaretVisible;

	//@cmember
	/* A count used when setting the status of the caret visibility */
	int m_nMakeCaretVisible;

	//@cmember
	/* The location of the caret in this controller's viewport */
	SECEditLineCol m_lcCaret;

	//@cmember
	/* The position of the caret in logical units */
	CPoint m_ptCaretPos;

	//@cmember
	/* The previous position of the caret in logicial units */
	CPoint m_ptCaretPrev;

	//@cmember
	/* The anchor position of a column selection */
	CPoint m_ptSelAnchor;

	//@cmember
	/* Caches the previous caret offset into the line in device units. 
	   Used when navigating up or down through lines */
	int m_nLastScreenCol;

	//@cmember
	/* TRUE if caret column position caching is enabled */
	BOOL m_bUseLastCol;

	//@cmember
	/* TRUE if this controller's window has the caret */
	BOOL m_bHaveCaret;

	//@cmember
	/* TRUE if the caret is currently in virtual whitespace */
	BOOL m_bCaretVirtual;

	//@cmember
	/* Holds the current selection if any */
	SECEditSelection m_sel;

	//@cmember
	/* Internal flag used when determining the last match in a search operation */
	BOOL m_bLastMatch;

	//@cmember
	/* Internal variable used when determining the last match in a search operation */
	CString m_strLastMatch;

	//@cmember
	/* Offset added to the zero based line and column indicators */
	int m_nIndicatorOffset;

	//@cmember
	/* Flag that tells the line conversion routines to ignore the gutter when converting */
	mutable BOOL m_bIgnoreGutter;
	//@cmember
	/* Format style for gutter area */
	int m_nGutterAlignment;

	//@cmember
	/* Width of the gutter Index area */
	int m_nGutterIndexWidth;

	//@cmember
	/* Amount of digits to be displayed in the gutter */
	int m_nGutterIndexDigits;

	//@cmember
	/* Font Info used in Gutter (Index) Area */
	SECEditFontInfo* m_pGutterIndexFont;

	//@cmember
	/* Color used for Gutter (Index) Font */
	COLORREF m_rgbGutterIndexColor;
};


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITCONTROLLER_H__
