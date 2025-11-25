///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//


#ifndef __PROPLIST_H_
#define __PROPLIST_H_

#include <afxtempl.h>

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

#ifndef SECA_OBJTYPE_DEF
#define SECA_OBJTYPE_DEF
typedef enum {
    TYPE_FUNCTION = 0,
    TYPE_PROPERTY = 1,
    TYPE_CONSTANT = 2,
    TYPE_PARAMETER = 3
} SECA_OBJTYPE;
#endif

struct SECA_EnumType
{
	CString		strItemName;
	long		lValue;
};

#define SECA_ENUMARRAY CArray < SECA_EnumType, SECA_EnumType& > 

class SECABrowseProp
{
public:

	SECABrowseProp() {}
	SECABrowseProp & operator= (const SECABrowseProp &src);
	SECABrowseProp(const SECABrowseProp &copy);

	CString strName;

	VARTYPE vartype; //paramater's type

	SECA_OBJTYPE	objType; //either property or method

	MEMBERID memid;

	//for user defined values
	CString		strUserDefined;
	SECA_ENUMARRAY	enumArray; //array of possible values
};

#define PROPARRAY CArray < SECABrowseProp, SECABrowseProp& > 

struct  ISCollection;

HRESULT EnumProperties   (LPDISPATCH pItemDisp, 
						  ISCollection *pCollection,   
						  PROPARRAY &props);

HRESULT EnumMethods	     (LPDISPATCH pItemDisp, 
						  ISCollection *pCollection,   
						  PROPARRAY &props);

HRESULT BuildPropertyList(LPDISPATCH pDisp,  
						  PROPARRAY &props,
						  ITypeInfo	*pObjTypeInfo = NULL);

HRESULT LoadConstants	 (LPDISPATCH pDisp,  
						  const CString &strUserConstName,
						  SECA_ENUMARRAY &enumArray );

//eliminat dupes
BOOL NotIn( const PROPARRAY &props, const SECABrowseProp &bp );

//supported types

enum { 	st_NotSupported,		//not displayed in the browser
		st_Supported, 
		st_StockProperty, 
		st_StockPropertySimple, //can be handled the same way as st_Supported
		st_NoSts };

int     IsSupportedPropertyType( const CString &strName, VARTYPE vartype );

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif	// __PROPLIST_H_
