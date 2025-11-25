/////////////////////////////////////////////////////////////////////////////
//@doc CODPropertyCache
//@module OdPropertyCache.h | Interface of the <c CODPropertyCache> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODPROPERTYCACHE_H__
#define __ODPROPERTYCACHE_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////

//@type CODPropPtr | A smart pointer to a CODProperty object.
typedef SmartPtr<CODProperty> CODPropPtr;

/////////////////////////////////////////////////////////////////////////////
// CODPropertyCache

//@class A description of the CODPropertyCache class.
class CODPropertyCache
{
// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODPropertyCache();
	//@cmember
	/* Destructor. */
	virtual ~CODPropertyCache();

// Attributes
protected:
	//@cmember
	/* A pointer to the one instance of the property cache. */
	static CODPropertyCache* m_psPropertyCache;
	//@cmember
	/* The list of properties in the property cache. */
	CList<CODPropPtr,CODPropPtr> m_listProperties;
	//@cmember
	/* The unique flag */
	BOOL m_bUniqueProperty;

public:
	//@cmember
	/* Returns a pointer to the one instance of the property cache. */
	static CODPropertyCache* Instance();
	//@cmember
	/* Sets the instance pointer. */
	void SetInstance(CODPropertyCache* pPropertyCache);
	//@cmember
	/* Sets the proerties to be unique */
	void SetUniqueProperty(BOOL bUnique);

// Operations
public:
	//@cmember
	/* Clears the properties from the cache that are not being used anymore. */
	void Purge();
	//@cmember
	/* Finds a particular property in the cache. If it is not found, it is added to the cache. */
	CODPropPtr FindProperty(CODProperty* pProp);
};

/////////////////////////////////////////////////////////////////////////////
// CODPropertyCache inline methods

//@mfunc Gets the one instance of the property cache.
//@rdesc A pointer to the static pointer of this class.
inline CODPropertyCache* CODPropertyCache::Instance()
{
	return m_psPropertyCache;
}

//@mfunc Sets the instance pointer.
//@rdesc void
inline void CODPropertyCache::SetInstance(CODPropertyCache* pPropertyCache)
{
	m_psPropertyCache = pPropertyCache;
}

//@mfunc Sets the unique property flag.
//@rdesc void
inline void CODPropertyCache::SetUniqueProperty(BOOL bUnique)
{
	m_bUniqueProperty = bUnique;
}

/////////////////////////////////////////////////////////////////////////////
// CODPropertyCache member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPROPERTYCACHE_H__

/////////////////////////////////////////////////////////////////////////////
