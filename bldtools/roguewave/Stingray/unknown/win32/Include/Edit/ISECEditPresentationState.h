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

#ifndef __ISECEDITPRESENTATIONSTATE_H__
#define __ISECEDITPRESENTATIONSTATE_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

#include "SECEditAll.h"

using stingray::foundation::ISubject;

/////////////////////////////
// AutoDuck tag block block for ISECEditPresentationState
//@doc ISECEditPresentationState
//@mfunc BOOL  | ISECEditPresentationState | GetColumnSelect | Queries whether the current 
// selection, if any, is a column selection.
//@rdesc Returns non-zero if the current selection is a column selection.  If
// there is no current selection, or if the current selection is a line selection,
// returns 0.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetSelection> 
// <mf ISECEditPresentationState::IsSelecting>


//@doc ISECEditPresentationState
//@mfunc BOOL  | ISECEditPresentationState | GetSelection | Retrieves the positions that 
// specifies the current selection.  The position information returned is that which would
// be needed to call <mf ISECEditBuffer::GetTextBuffer>.  This method adjusts for the presence
// of virtual space and for line ends when in full line select mode.
//@syntax virtual BOOL GetSelection(SECEditLineColPair& lcpSel) const = 0;
//@syntax virtual BOOL GetSelection(int& nStartLine, int& nStartCol, int& nEndLine, int& nEndCol) const = 0;
//@parm SECEditLineColPair&  | lcpSel | Output parameter.  The selection starting and ending positions. 
//@parm int&  | nStartLine | Output parameter.  The selection starting line index.
//@parm int&  | nStartCol | Output parameter.  The selection starting column index.
//@parm int&  | nEndCol | Output parameter.  The selection ending column index.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetColumnSelect> 
// <mf ISECEditPresentationState::GetSelectionType> <mf ISECEditPresentationState::IsSelecting>

//@doc ISECEditPresentationState
//@mfunc SECEditSelectionType  | ISECEditPresentationState | GetSelectionType | 
// Returns the current selection type.
//@rdesc Returns one of the enumerated values of <t SECEditSelectionType>:<nl>
//<tab>secST_NoSelect,<nl>
//<tab>secST_StreamSelect,<nl>
//<tab>secST_LineSelect,<nl>
//<tab>secST_ColumnSelect,<nl>
//<tab>secST_ColumnSelectInProgress
//@xref class <c ISECEditPresentationState> <t SECEditSelectionType> <mf ISECEditPresentationState::GetSelection> 
// <mf ISECEditPresentationState::GetColumnSelect> <mf ISECEditPresentationState::IsSelecting>

//@doc ISECEditPresentationState
//@mfunc BOOL  | ISECEditPresentationState | IsSelecting | Queries whether text is currently selected.
//@rdesc Returns non-zero if text is currently selected; otherwise 0.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetSelection> <mf ISECEditPresentationState::GetSelectionType>

//@doc ISECEditPresentationState
//@mfunc BOOL  | ISECEditPresentationState | GetShowSelAlways | Queries whether selection should always be shown or only when the window has the focus
//@rdesc Returns TRUE if the selection should always be shown, FALSE if only when the window has the focus.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetSelection> <mf ISECEditPresentationState::GetSelectionType>

//@doc ISECEditPresentationState
//@mfunc BOOL  | ISECEditPresentationState | GetSelectColumns | Retrieves the starting and ending 
// columns of the current column selection for the given line.
//@rdesc Returns TRUE if there is any selection on this line, False otherwise.
//@parm int  | nLine     | The line for which to retrieve the columns
//@parm int& | nStartCol | recieves the starting column of selection for the given line
//@parm int& | nEndCol   | recieves the ending column of selection for the given line
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetSelection> <mf ISECEditPresentationState::GetSelectionType>

//@doc ISECEditPresentationState
//@mfunc BOOL  | ISECEditPresentationState | GetColumnSelectInProgress | 
// Returns the rectangle in logical points containing the area of the selection.
//@rdesc Returns TRUE if a column select is in progress, FALSE if not.
//@parm CRect&  | rcSelect | The rectangle of the selection.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetColumnSelect> 

//@doc ISECEditPresentationState
//@mfunc _SEC_FIND_REPLACE_STATE*  | ISECEditPresentationState | GetFindReplaceState | 
// Retrieves the global find/replace state information.
//@rdesc Retrieves a pointer to the global _SEC_FIND_REPLACE_STATE structure.
//@xref <c ISECEditPresentationState> 

//@doc ISECEditPresentationState
//@mfunc int  | ISECEditPresentationState | GetGutterWidth | Retrieves the width of the gutter in
// logical units.
//@rdesc Returns the width in pixels of the gutter.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetGutterBrush>

//@doc ISECEditPresentationState
//@mfunc CBrush* | ISECEditPresentationState | GetGutterBrush | 
// Retrieves the brush used to paint the gutter. 
//@rdesc Returns a pointer to the CBrush object used to paint the gutter.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::GetGutterWidth>

//@doc ISECEditPresentationState
//@mfunc SECEditLineCol  | ISECEditPresentationState | PointToLineCol | Retrieves the 
// line and column indices for the given logical point in the viewport, and adjusts the point 
// to the upper left corner of the character cell.
//@syntax SECEditLineCol PointToLineCol(CPoint& point, BOOL bPreceedTab = TRUE) const;
//@syntax SECEditLineCol PointToLineCol(CPoint& point, CDC* pDC, BOOL bPreceedTab = TRUE) const;
//@rdesc SECEditLineCol 
//@parm CPoint& | point | Input/output parameter.  Contains the logical point to convert to
// line/column indices.  The point is adjusted to the upper left corner of the characer cell.
//@parm CDC* | pDC | Points to the device context object for the point.
//@parmopt  BOOL | bPreceedTab | TRUE | If non-zero, retrieves the column column index before 
// a tab if the point is located within a tab.  If zero, retrieves the column index after the tab.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::LineColToPoint>

//@doc ISECEditPresentationState
//@mfunc CPoint  | ISECEditPresentationState | LineColToPoint | Converts the given line 
//and column coordinates into a logical point in the viewport.
//@syntax CPoint SECEditController::LineColToPoint(SECEditLineCol& lc) const;
//@syntax CPoint SECEditController::LineColToPoint(SECEditLineCol& lc, CDC* pDC) const;
//@rdesc Returns the logical point.
//@parm SECEditLineCol& | lc | Contains the line/column coordinate information.
//@parm  CDC* | pDC | Points to a device context for which the logical point
// will be determined.
//@xref <c ISECEditPresentationState> <mf ISECEditPresentationState::PointToLineCol>

//@doc ISECEditPresentationState
//@mfunc void  | ISECEditPresentationState | UpdateCaretPos | Updates the caret position.
//@xref <c ISECEditPresentationState>

//@doc ISECEditPresentationState
//@mfunc void  | ISECEditPresentationState | OnUpdate | This method is called by the 
// viewport during its OnUpdate call to give the controller a chance to react to
// command based updates before the viewport finishes its updates.
//@parm ISubject*  | pSubject | The subject sending the update message.
//@parm  IMessage*  | pMsg | The message indicating what type of change occurred.
//@xref <c ISECEditPresentationState>

// adinsert AutoDuck insertion point for ISECEditPresentationState
//@doc ISECEditPresentationState
//@class ISECEditPresentationState is an interface implemented by the
// controller class <c SECEditController> for getting and setting
// attributes of the presentation state.  The presentation state is
// comprised of the following attributes:  the current selection state, 
// the caret position, the find/replace state and the gutter width.
class ISECEditPresentationState
{
public:
//@access Selection state

	//@cmember
	/* Queries whether the current selection, if any, is a column selection. */
	virtual BOOL GetColumnSelect() const = 0;

	//@cmember
	/* Retrieves the coordinates for the current selection. */
	virtual BOOL GetSelection(SECEditLineColPair& lcpSel, BOOL bAllowVWS = FALSE) const = 0;

	//@cmember
	/* Retrieves the coordinates for the current selection. */
	virtual BOOL GetSelection(int& nStartLine, int& nStartCol, int& nEndLine, int& nEndCol, BOOL bAllowVWS = FALSE) const = 0;

	//@cmember
	/* Returns the current selection type. */
	virtual SECEditSelectionType GetSelectionType() const = 0;

	//@cmember
	/* Queries whether text is currently selected. */
	virtual BOOL IsSelecting() const = 0;

	//@cmember
	/* Gets the rectangle in logical coordinates of a column select in progress */
	virtual BOOL GetColumnSelectInProgress(CRect& rcSelect) const = 0;

	//@cmember
	/* Gets if a selection should be shown always or only if the window has focus */
	virtual BOOL GetShowSelAlways() const = 0;

	//@cmember
	/* Retrieves the starting and ending columns of the current column selection for the given line. */
	virtual BOOL GetSelectColumns(int nLine, int& nStartCol, int &nEndCol) const = 0;

//@access Find/replace state

	//@cmember
	/* Retrieves the global find/replace state information. */
	virtual _SEC_FIND_REPLACE_STATE* GetFindReplaceState() const = 0;

//@access Gutter placement

	//@cmember
	/* Retrieves the width of the gutter in logical units. */
	virtual int GetGutterWidth() const = 0;

	//@access Caret position	

	//@cmember
	/* Converts a logical point to line and column indices. */
	virtual SECEditLineCol PointToLineCol(CPoint& pt, CDC* pDC, BOOL bPreceedTab = TRUE) const = 0;

	//@cmember
	/* Converts a logical point to line and column indices. */
	virtual SECEditLineCol PointToLineCol(CPoint& pt, BOOL bPreceedTab = TRUE) const = 0;

	//@cmember
	/* Converts line and column indices to a logical point. */
	virtual CPoint LineColToPoint(SECEditLineCol& lc, CDC* pDC) const = 0;

	//@cmember
	/* Converts line and column indices to a logical point. */
	virtual CPoint LineColToPoint(SECEditLineCol& lc) const = 0;

//@access Update

	//@cmember
	/* Handle notifications of change that may affect the presentation state */
	virtual void OnUpdate(sfl::ISubject* pSubject, sfl::IMessage* pMsg) = 0;
};


// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__ISECEDITPRESENTATIONSTATE_H__
