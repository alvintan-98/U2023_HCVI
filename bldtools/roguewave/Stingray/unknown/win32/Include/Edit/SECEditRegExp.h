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

#ifndef __SECEDITREGEXP_H__
#define __SECEDITREGEXP_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

#include "SECEditAll.h"

// Specific to this implementation
// Forward declarations
class IMatch;
class IMatchCollection;
class IRegExp;

// SECEditRegExp.h
class SECEditRegExp : public ISECEditRegExp
{
public:
	SECEditRegExp();
	virtual ~SECEditRegExp();

	// ISECEditRegExp methods
	// Creation/ Initialization
	virtual BOOL Create();

	// Attributes
	virtual CString GetPattern() const;
	virtual void SetPattern(LPCTSTR lpszPattern);

	virtual BOOL GetIgnoreCase() const;
	virtual void SetIgnoreCase(BOOL bIgnoreCase);
	virtual BOOL CanIgnoreCase() const;

	// Operations
	virtual BOOL GetMatch(LPCTSTR lpszSearch, int& nStart, int& nLength);
	virtual BOOL GetMatch(LPCTSTR lpszSearch, int& nStart, int& nLength, CString& strMatch);
	virtual BOOL Replace(CString& strSource, LPCTSTR lpszReplaceWith, BOOL bReplaceAll);

protected:
	IRegExp* m_pRegExp;
};

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITREGEXP_H__
