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

#ifndef __SECEDITSELECTION_H__
#define __SECEDITSELECTION_H__

// Objective Edit Extension DLL
// Initialize declaration context
#include "SECEditLineCol.h"	// Added by ClassView
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


/////////////////////////////
// AutoDuck tag block block for SECEditSelection 

//@doc SECEditSelection
//@mdata SECEditSelectionType | SECEditSelection | m_SelectionType | The selection type.
//@xref <c SECEditSelection> <mf SECEditSelection::SetSelectionType> <mf SECEditSelection::GetSelectionType>

// adinsert AutoDuck insertion point for SECEditSelection 

//@doc SECEditSelection 
//@class This class is used to represent a section of selected text.  The text
// selection is maintained as starting and ending line/column positions within
// the text.
//@base public | SECEditLineColPair
class SECEditSelection : public SECEditLineColPair
{
public:
//@access Construction / initialization
	
	//@cmember
	/* Constructor. */
	SECEditSelection();
	~SECEditSelection();
	
	//@cmember
	/* Initializes the selection. */
	void InitSel(int nLine, int nCol, SECEditSelectionType type = secST_StreamSelect);

	//@cmember
	/* Initializes the selection. */
	void InitSel(SECEditLineCol lc, SECEditSelectionType type = secST_StreamSelect);

//@access Operations
	
	//@cmember
	/* Clears the selection positions. */
	void ClearSel();

	//@cmember
	/* Extends the selection to the given position. */
	BOOL ExtendSel(int nLine, int nCol, int* pStartLine = NULL, int* pEndLine = NULL);

	//@cmember
	/* Extends the selection to the given position. */
	BOOL ExtendSel(SECEditLineCol lc, int* pStartLine = NULL, int* pEndLine = NULL);

	//@cmember
	/* Returns the anchor position of the selection. */
	void GetAnchor(int& nAnchorLine, int& nAnchorCol) const;

	//@cmember
	/* Returns the anchor position of the selection. */
	SECEditLineCol GetAnchor() const;

	//@cmember
	/* Returns the positions of the selection. */
	SECEditLineColPair GetSelection() const;

	//@cmember
	/* Returns the selection type. */
	SECEditSelectionType GetSelectionType() const;

	//@cmember
	/* Retrieves the ending position of the selection. */
	void GetSelEnd(int& nEndLine, int& nEndCol) const;

	//@cmember
	/* Retrieves the ending position of the selection. */
	SECEditLineCol GetSelEnd() const;

	//@cmember
	/* Returns the starting position of the selection. */
	void GetSelStart(int& nStartLine, int& nStartCol) const;

	//@cmember
	/* Returns the starting position of the selection. */
	SECEditLineCol GetSelStart() const;

	//@cmember
	/* Returns the tail position of the selection. */
	void GetTail(int& nTailLine, int& nTailCol) const;

	//@cmember
	/* Returns the tail position of the selection. */
	SECEditLineCol GetTail() const;

	//@cmember
	/* Queries the selection state. */
	BOOL IsTextSelected() const;

	//@cmember
	/* Sets the selection positions. */
	void SetSelection(SECEditLineCol lcSelStart, SECEditLineCol lcSelEnd, SECEditSelectionType type = secST_StreamSelect);

	//@cmember
	/* Sets the selection positions. */
	void SetSelection(int nStartLine, int nStartCol, int nEndLine, int nEndCol, SECEditSelectionType type = secST_StreamSelect);

	//@cmember
	/* Sets the selection type. */
	void SetSelectionType(SECEditSelectionType type);


//@access Public data members
	
	//@cmember
	/* The selection type. */
	SECEditSelectionType m_SelectionType;
	
};


// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITSELECTION_H__
