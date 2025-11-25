// APIMap.h: interface for the CAPIMap class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_APIMAP_H__E6534FA7_19B2_49FA_848C_42599769B123__INCLUDED_)
#define AFX_APIMAP_H__E6534FA7_19B2_49FA_848C_42599769B123__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "String.h"
#include <map>
using std::map;

class CAPIServer;
typedef bool (*FuncPointer)( const char*, CAPIServer &APIServer );
typedef map<CStr, FuncPointer> FuncMap;

class CAPIMap : public virtual FuncMap
{
public:
	CAPIMap();
	virtual ~CAPIMap();

	FuncPointer FindAPI( const char *str ) const;
	bool Execute( char *str, CAPIServer &APIServer ) const;
};

#endif // !defined(AFX_APIMAP_H__E6534FA7_19B2_49FA_848C_42599769B123__INCLUDED_)
