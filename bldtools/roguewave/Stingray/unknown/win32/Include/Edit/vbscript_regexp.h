#ifndef __VBSCRIPT_REGEXP_H__
#define __VBSCRIPT_REGEXP_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

// Machine generated IDispatch wrapper class(es) created with ClassWizard
/////////////////////////////////////////////////////////////////////////////
// IRegExp wrapper class

class IRegExp : public COleDispatchDriver
{
public:
	IRegExp() {}		// Calls COleDispatchDriver default constructor
	IRegExp(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	IRegExp(const IRegExp& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

// Attributes
public:

// Operations
public:
	CString GetPattern();
	void SetPattern(LPCTSTR lpszNewValue);
	BOOL GetIgnoreCase();
	void SetIgnoreCase(BOOL bNewValue);
	BOOL GetGlobal();
	void SetGlobal(BOOL bNewValue);
	LPDISPATCH Execute(LPCTSTR sourceString);
	BOOL Test(LPCTSTR sourceString);
	CString Replace(LPCTSTR sourceString, LPCTSTR replaceString);
};
/////////////////////////////////////////////////////////////////////////////
// IMatchCollection wrapper class

class IMatchCollection : public COleDispatchDriver
{
public:
	IMatchCollection() {}		// Calls COleDispatchDriver default constructor
	IMatchCollection(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	IMatchCollection(const IMatchCollection& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

// Attributes
public:

// Operations
public:
	LPDISPATCH GetItem(long index);
	long GetCount();
	LPUNKNOWN Get_NewEnum();
};
/////////////////////////////////////////////////////////////////////////////
// IMatch wrapper class

class IMatch : public COleDispatchDriver
{
public:
	IMatch() {}		// Calls COleDispatchDriver default constructor
	IMatch(LPDISPATCH pDispatch) : COleDispatchDriver(pDispatch) {}
	IMatch(const IMatch& dispatchSrc) : COleDispatchDriver(dispatchSrc) {}

// Attributes
public:

// Operations
public:
	CString GetValue();
	long GetFirstIndex();
	long GetLength();
};

// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__VBSCRIPT_REGEXP_H__
