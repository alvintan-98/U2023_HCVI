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

#ifndef __ISECEDITREGEXP_H__
#define __ISECEDITREGEXP_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

// Interface for accessing regular expressions from OE
/////////////////////////////
// AutoDuck tag block block for ISECEditRegExp

//@doc ISECEditRegExp
//@mfunc BOOL  | ISECEditRegExp | Create | 
// Creates and initializes the regular expression engine. Call this method 
// to perform any necessary initializations.
//@xref <c ISECEditRegExp>


//@doc ISECEditRegExp
//@mfunc CString  | ISECEditRegExp | GetPattern | 
// Retrieves the regular expression pattern string used in search operations.
//@xref <c ISECEditRegExp> <mf ISECEditRegExp::SetPattern>

//@doc ISECEditRegExp
//@mfunc void  | ISECEditRegExp | SetPattern | 
// Sets the regular expression pattern string used in search operations.
//@xref <c ISECEditRegExp> <mf ISECEditRegExp::GetPattern>

//@doc ISECEditRegExp
//@mfunc BOOL  | ISECEditRegExp | GetIgnoreCase |  
// Tests for the ignore case condition. 
//@rdesc Returns non-zero if case is ignored in searches; otherwise returns 0.
//@xref <c ISECEditRegExp> <mf ISECEditRegExp::SetIgnoreCase>


//@doc ISECEditRegExp
//@mfunc void | ISECEditRegExp | SetIgnoreCase | 
// Sets or clears the ignore case condition.
//@parm BOOL  | bIgnoreCase | If non-zero, sets the search to ignore case; if 0, sets the search
// to match case exactly.

//@doc ISECEditRegExp
//@mfunc BOOL  | ISECEditRegExp | CanIgnoreCase | 
// Tests for ignore case ability.
//@rdesc If a 'case ignore' search makes sense, returns non-zero; otherwise returns 0.
//@xref <c ISECEditRegExp> <mf ISECEditRegExp::GetIgnoreCase> <mf ISECEditRegExp::SetIgnoreCase>


//@doc ISECEditRegExp
//@mfunc BOOL  | ISECEditRegExp | Replace | 
// Replaces one or all occurrances of a  match of the pattern string.
//@parm CString&  | strSource | parm comment 
//@parm  LPCTSTR  | lpszReplaceWith | parm comment 
//@parm  BOOL  | bReplaceAll | parm comment 

//@doc ISECEditRegExp
//@mfunc BOOL | ISECEditRegExp | GetMatch | 
// Searches for a match of the pattern string.
//@syntax BOOL GetMatch(LPCTSTR lpszSearch, int& nStart, int& nLength) = 0;
//@syntax BOOL GetMatch(LPCTSTR lpszSearch, int& nStart, int& nLength, CString& strMatch) = 0;
//@parm LPCTSTR  | lpszSearch | Points to the string to search for.
//@parm CString& | strSearch | Reference to string to search for.
//@parm  int&  | nStart | Starting index of search.
//@parm  int&  | nLength | Length of search.
//@parm CString& | strMatch | Reference to string match.
//@xref <c ISECEditRegExp> <mf ISECEditRegExp::SetPattern>
//@end


// adinsert AutoDuck insertion point for ISECEditRegExp
//@doc ISECEditRegExp
//@class ISECEditRegExp acts a an interface to the regular
// expression engine.  This interface guarantees that the model
// will be able to interact with whatever class implements this
// interface, regardless of its implementation.
//
// The current implementation of the this interface is
// in the <c SECEditRegExp> class, which implements the methods
// by calling the regular expression engine in Visual Basic<cp>.
// If the Visual Basic dlls are not installed, the <mf SECEditRegExp::Create>
// method fails.
//@xref <c SECEditRegExp>
class ISECEditRegExp
{
public:
//@access Creation / initialization
	
	//@cmember
	/* Initializes the regular expression engine. */
	virtual BOOL Create() = 0;

//@access Attributes
	
	//@cmember
	/* Retrieves the regular expression pattern string. */
	virtual CString GetPattern() const = 0;
	
	//@cmember
	/* Sets the regular expression patter string. */
	virtual void SetPattern(LPCTSTR lpszPattern) = 0;

	//@cmember
	/* Tests for the ignore case condition. */
	virtual BOOL GetIgnoreCase() const = 0;
	
	//@cmember
	/* Sets or clears the ignore case condition. */
	virtual void SetIgnoreCase(BOOL bIgnoreCase) = 0;
	
	//@cmember
	/* Tests for ignore case ability.  */
	virtual BOOL CanIgnoreCase() const = 0;

//@ Operations
	
	//@cmember
	/* Searches for a match of the pattern string. */
	virtual BOOL GetMatch(LPCTSTR lpszSearch, int& nStart, int& nLength) = 0;
	
	//@cmember
	/* Searches for a match of the pattern string. */
	virtual BOOL GetMatch(LPCTSTR lpszSearch, int& nStart, int& nLength, CString& strMatch) = 0;
	
	//@cmember
	/* Replaces one or all occurrances of a match of the pattern string. */
	virtual BOOL Replace(CString& strSource, LPCTSTR lpszReplaceWith, BOOL bReplaceAll) = 0;

	// Necessary because objects implementing this interface are being destroyed
	// through this interface.
	virtual ~ISECEditRegExp(){};
};

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__ISECEDITREGEXP_H__
