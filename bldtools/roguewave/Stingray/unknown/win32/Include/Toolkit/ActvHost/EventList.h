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

#ifndef _EventList_H
#define _EventList_H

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

struct SECA_EventParam
{
	CString		strParamName;
	VARTYPE		vartype; //paramater's type
	long		idlFlags;
};

#define SECA_EventParamArray CArray < SECA_EventParam, SECA_EventParam& > 

class SECABrowsedEvent
{
public:

	SECABrowsedEvent() {}
	SECABrowsedEvent &operator= (const SECABrowsedEvent &src);
	SECABrowsedEvent( const SECABrowsedEvent &copy);

	CString			strEventName;
	SECA_EventParamArray	eventParams;
};

#define SECA_EventArray CArray < SECABrowsedEvent, SECABrowsedEvent& > 

struct  ISCollection;

HRESULT EnumEvents( ISCollection *pCollection, 
				    SECA_EventArray /*out */ &events );

HRESULT LoadParams( LPDISPATCH		pdispElements, 
				    SECA_EventParamArray /*out*/ &ep);

HRESULT BuildEventList( ITypeInfo  /*int*/  *pObjTypeInfo,
					    SECA_EventArray /*out */ &events);

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif
