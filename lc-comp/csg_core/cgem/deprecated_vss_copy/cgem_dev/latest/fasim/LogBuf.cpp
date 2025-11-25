// LogBuf.cpp: implementation of the CLogBuf class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
/////#include "fahost.h"
#include "LogBuf.h"

#ifdef DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLogBuf::CLogBuf(DWORD	dwMaxItems)
{
	m_dwMaxItems = dwMaxItems;
}

CLogBuf::~CLogBuf()
{
	Clear();
}

void	CLogBuf::Clear()
{
	POSITION pos = m_listItems.GetHeadPosition();
	while (pos)
		delete m_listItems.GetNext(pos);
	m_listItems.RemoveAll();
}

POSITION	CLogBuf::AddLog(CLogItem* pItem)
{
	POSITION pos = m_listItems.AddTail(pItem);
	if (m_dwMaxItems && (DWORD)m_listItems.GetCount() > m_dwMaxItems)
	{
		delete m_listItems.GetHead();
		m_listItems.RemoveHead();
	}
		
	return pos;
}
