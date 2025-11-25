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

#ifndef __SECEDITLINECOL_H__
#define __SECEDITLINECOL_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditLineCol.h: interface for the SECEditLineCol class.
//
//////////////////////////////////////////////////////////////////////

#include "SECEditAll.h"

//@doc SECEditLineCol
//@mdata int | SECEditLineCol | line | The line element of the SECEditLineCol structure
//@comm This represents the line portion of a line/column in Objective Edit. In Objective
// Edit, lines and columns are zero based.
//@xref <c SECEditLineCol> <c SECEditLineColPair> <md SECEditLineCol::col>
//@end

//@doc SECEditLineCol
//@mdata int | SECEditLineCol | col | The column element of the SECEditLineCol structure
//@comm This represents the column portion of a line/column in Objective Edit. In Objective
// Edit, lines and columns are zero based.
//@xref <c SECEditLineCol> <c SECEditLineColPair> <md SECEditLineCol::line>
//@end

//@doc SECEditLineCol
//@class SECEditLineCol defines a line and column offset into a text buffer.
//@end
class SECEditLineCol
{
public:
	//@access Construction
	
	//@cmember
	/* Default constructor. */
	SECEditLineCol();

	//@cmember
	/* Initializing constructor. */
	SECEditLineCol(int nLine, int nCol);

	virtual ~SECEditLineCol();

	//@access Operations

	//@cmember
	/* Adjust this line/col based on the SECEditLineColPair operation. */
	BOOL Adjust(const SECEditLineColPair& lcp, BOOL bAdding);

	//@cmember
	/*  */
	BOOL operator< (const SECEditLineCol& rhs) const;

	//@cmember
	/* */
	BOOL operator> (const SECEditLineCol& rhs) const;

	//@cmember
	/* */
	BOOL operator>= (const SECEditLineCol& rhs) const;

	//@cmember
	/* */
	BOOL operator<= (const SECEditLineCol& rhs) const;
	
	//@cmember
	/* */
	BOOL operator== (const SECEditLineCol& rhs) const;
		
	//@cmember
	/* */
	BOOL operator!= (const SECEditLineCol& rhs) const;

		
	//@cmember
	/* */
	BOOL operator< (const SECEditLineColPair& rhs) const;
		
	//@cmember
	/* */
	BOOL operator> (const SECEditLineColPair& rhs) const;
		
	//@cmember
	/* */
	BOOL operator>= (const SECEditLineColPair& rhs) const;
		
	//@cmember
	/* */
	BOOL operator<= (const SECEditLineColPair& rhs) const;
		
	//@cmember
	/* */
	BOOL operator== (const SECEditLineColPair& rhs) const;
		
	//@cmember
	/* */
	BOOL operator!= (const SECEditLineColPair& rhs) const;

	//@access Public data members

	//@cmember
	/* The line element of the SECEditLineCol structure */
	int line;

	//@cmember
	/* The column element of the SECEditLineCol structire */
	int col;

};

//@doc SECEditLineColPair
//@mdata SECEditLineCol | SECEditLineColPair | start | The starting line/col of this line/col pair.
//@xref <c SECEditLineColPair> <c SECEditLineCol>
//@end

//@doc SECEditLineColPair
//@mdata SECEditLineCol | SECEditLineColPair | end | The ending line/col of this line/col pair.
//@xref <c SECEditLineColPair> <c SECEditLineCol>
//@end

//@doc SECEditLineColPair
//@class SECEditLineColPair defines a line/column pair
//@end
class SECEditLineColPair
{
public:
	//@access Construction
	
	//@cmember
	/* Default constructor. */
	SECEditLineColPair();

	//@cmember
	/* Initializing constructor. */
	SECEditLineColPair(SECEditLineCol lcStart, SECEditLineCol lcEnd);

	//@cmember
	/* Initializing constructor */
	SECEditLineColPair(int nStartLine, int nStartCol, int nEndLine = 0, int nEndCol = 0);

	virtual ~SECEditLineColPair();

	//@access Attributes

	//@cmember
	/* Returns a copy of this object sorted by line. */
	SECEditLineColPair GetNormalizedLCP() const;

	//@cmember
	/* Is this Line/Col pair sorted by line and then column? */
	BOOL IsNormalized() const;

	//@cmember
	/* Sets the ending line/col of this line/col pair. */
	void SetEndLineCol(int nEndLine, int nEndCol);

	//@cmember
	/* Gets the starting line/col of this line/col pair. */
	void SetStartLineCol(int nStartLine, int nStartCol);

	//@access Operations

	//@cmember
	/* Adjust this line/col pair based on the SECEditLineColPair operation */
	BOOL Adjust(const SECEditLineColPair& lcp, BOOL bAdding);

	BOOL IntersectLineColPair(const SECEditLineColPair& lcpThat) const;
	
	//@cmember
	/* */
	BOOL LineColInPair(const SECEditLineCol& lc) const;
	
	//@cmember
	/* */
	BOOL operator< (const SECEditLineColPair& rhs) const;
	
	//@cmember
	/* */
	BOOL operator> (const SECEditLineColPair& rhs) const;
	
	//@cmember
	/* */
	BOOL operator>= (const SECEditLineColPair& rhs) const;
	
	//@cmember
	/* */
	BOOL operator<= (const SECEditLineColPair& rhs) const;
	
	//@cmember
	/* */
	BOOL operator== (const SECEditLineColPair& rhs) const;
	
	//@cmember
	/* */
	BOOL operator!= (const SECEditLineColPair& rhs) const;

	//@cmember
	/* */
	BOOL operator< (const SECEditLineCol& rhs) const;
	
	//@cmember
	/* */
	BOOL operator> (const SECEditLineCol& rhs) const;
	
	//@cmember
	/* */
	BOOL operator>= (const SECEditLineCol& rhs) const;
	
	//@cmember
	/* */
	BOOL operator<= (const SECEditLineCol& rhs) const;
	
	//@cmember
	/* */
	BOOL operator== (const SECEditLineCol& rhs) const;
	
	//@cmember
	/* */
	BOOL operator!= (const SECEditLineCol& rhs) const;

	//@access Public data members.
	
	//@cmember
	/* The starting line/col of this line/col pair. */
	SECEditLineCol start;

	//@cmember
	/* The ending line/col of this line/col pair. */
	SECEditLineCol end;

};

/////////////////////////////
// AutoDuck tag block block for SECEditMLComment 


//@doc SECEditMLComment
//@mdata int  | SECEditMLComment | m_nCommentType | Identifies the type of comment.
//@xref <c SECEditMLComment>

// adinsert AutoDuck insertion point for SECEditMLComment 
//@doc SECEditMLComment 
//@class This class encapsulates the text positions for multiline comments.
//@base public | SECEditLineColPair
class SECEditMLComment : public SECEditLineColPair
{
public:

	//@access Construction
	
	//@cmember
	/* Constructor. */
	SECEditMLComment();
	virtual ~SECEditMLComment();

	//@cmember
	/* Initializing Constructor. */
	SECEditMLComment(int nCommentType);

	//@cmember
	/* Initializing constructor. */
	SECEditMLComment(SECEditLineCol lcStart, SECEditLineCol lcEnd, int nCommentType);

	//@cmember
	/* Initializing constructor. */
	SECEditMLComment(int nStartLine, int nStartCol, int nEndLine, int nEndCol, int nCommentType);

	//@access Public data members
	
	//@cmember
	/* Identifies the type of comment. */
	int m_nCommentType;
};

// Need a sorted array (sorted only on the initial entry of data to start with)
// to hold an array os SECEditMLComment

/////////////////////////////
// AutoDuck tag block block for SECEditMLCommentArray 


// adinsert AutoDuck insertion point for SECEditMLCommentArray 
//@doc SECEditMLCommentArray 
//@class This class holds an array of SECEditMLComment objects.
//@base public | CArray\<SECEditMLComment, SECEditMLComment\>
class SECEditMLCommentArray : public CArray<SECEditMLComment, SECEditMLComment>
{
public:

	//@access Construction
	
	//@cmember
	/* Constructor. */
	SECEditMLCommentArray();

	virtual ~SECEditMLCommentArray();

	//@access Operations
	
	//@cmember
	/* Searches the array for a comment contained on the given line. */
	int CommentStartEnd(int nLine) const;

	//@cmember
	/* Searches the array for a comment that contains the given position.   */
	int ContainsLineCol(const SECEditLineCol& lc) const;

	//@cmember
	/* Inserts multiline comment info to the array. */
	void Insert(const SECEditMLComment& mlc);

	//@cmember
	/* Inserts multiline comment info to the array. */
	void InsertAt(int, SECEditMLComment, int);

	//@cmember
	/* Searches for elements that span the given line column positions. */
	void SpanComments(const SECEditLineColPair& lcp, int& nStartIndex, int& nEndIndex) const;

	//@cmember
	/* Adjusts values for inserted or deleted text. */
	void UpdateComments(const SECEditLineColPair& lcp, BOOL bAdding);
};


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITLINECOL_H__
