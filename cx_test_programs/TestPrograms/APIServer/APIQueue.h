// APIQueue.h: interface for the CAPIQueue class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_APIQUEUE_H__CBDDB616_653B_4AC8_A8C1_36E8D91BD4AB__INCLUDED_)
#define AFX_APIQUEUE_H__CBDDB616_653B_4AC8_A8C1_36E8D91BD4AB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "APIMap.h"

class CAPIQueueItem
{
	FuncPointer m_pAPI;
	CStr		m_strParams;

public:
	CAPIQueueItem();
	CAPIQueueItem( FuncPointer fp, const char *par );
	virtual ~CAPIQueueItem();

	bool Run( CAPIServer &APIServer ) const;
};


#include <list>
using std::list;

class CAPIQueue : public list<CAPIQueueItem>
{
public:
	CAPIQueue();
	virtual ~CAPIQueue();

	bool Add( char *str, const CAPIMap &apimap );
	bool Run( CAPIServer &APIServer ) const;
};


#include <map>
using std::map;

class CAPIQueueMap : public map<CStr, CAPIQueue>
{
public:
	CAPIQueueMap();
	virtual ~CAPIQueueMap();

	bool Add( char *str, const CAPIMap &apimap );
	bool Run( char *str, CAPIServer &APIServer ) const;
	bool Clr( char *str );
};

#endif // !defined(AFX_APIQUEUE_H__CBDDB616_653B_4AC8_A8C1_36E8D91BD4AB__INCLUDED_)
