//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      1 $
//  $Date:          16.01.04 17:17 $
//  $Author:        Victor Dallakyan $
//
//*****************************************************************************
//
//  $Workfile:      LogBuf.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/01/04
//
//  Author:         Victor Dallakyan
//
//  Description:    Interface of the CLogBuf class
//
//-----------------------------------------------------------------------------
//
// LogBuf.h: interface for the CLogBuf class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_LOGBUF_H__425A4215_22E0_46F6_B195_C484D2739A1E__INCLUDED_)
#define AFX_LOGBUF_H__425A4215_22E0_46F6_B195_C484D2739A1E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>


class CLogItem
{
public:
/**
* Enumeration to represent the log message type.
*/
	enum log_type { log_in_p = 0, log_in_s, log_out_p, log_out_s, log_diagnos };

protected:
	log_type	m_type;
	char*		m_szText;
    bool        m_bSuccess;

public:
/*
* Constructor of a CLogItem object.
*
* @param type type of Log item text as a log_type enumeration member.
*
* @param szText A pointer to the Log item text.
**/
	CLogItem(log_type type, const char* szText)
            { m_type = type; m_szText = strdup(szText); m_bSuccess = true; }
/*
* Destructor of a CLogItem object.	
*/ 
	virtual ~CLogItem() { free(m_szText); }

/*
* Get current type of the Log item text.
*
* @return type of Log item text as a log_type enumeration member.
*/ 
	log_type	GetType()
            { return m_type; }
/*
* Get current Log item text.
*
* @return The pointer to the character buffer of Log item text.
*/
	const char*	GetText()
            { return m_szText; }

/*
* Get the value of the indicator of the successfulness for the current
* Log item text.
*
* return the bollean value of the successfulness indicator of the 
* current Log item text.
*/
    bool GetSuccess()
        { return m_bSuccess; }

/*
* Set the indicator of the successfulness for the current Log item text.
*
* @param bSuccess The indicator of the successfulness for the 
* current Log item text.
*/
    void SetSuccess(bool bSuccess)
        { m_bSuccess = bSuccess; }
};


class CLogBuf  
{
protected:
	DWORD	m_dwMaxItems;
	CList<CLogItem*, CLogItem*> m_listItems;

public:
/*
* Constructor of a CLogBuf object.
*
* @param dwMaxItems The maximum number of items in the Log buffer.
**/
	CLogBuf(DWORD	dwMaxItems = 0);

/*
* Destructor of a CLogBuf object.
**/
	virtual ~CLogBuf();

/*
* This method deletes all Log items from the CLogBuf object.
**/
	void		Clear(void);

/*
* This method adds new Log item to list of the Log items.
* if it is given the maximum number of Log items, then the header Log item 
* is deleted from list.
*
* @param pItem A poiter to the new Log item.
*
* @return The POSITION type position value.of the new Log item in the list
* of Log items.
**/
	POSITION	AddLog(CLogItem* pItem);

/*
* This method gets the first Log item position in the list of the Log items.
*
* @return The POSITION type position value.
**/
	POSITION	GetFirstItemPos(void)
            { return m_listItems.GetHeadPosition(); }

/*
* This method gets the pointer to the next Log item CLogItem object in the .
* list of the Log items.
*
* @return The pointer to the next Log item.
**/
	CLogItem*	GetNextItem(POSITION& pos)
            { return m_listItems.GetNext(pos); }

/*
* This method gets the pointer to the Log item CLogItem object from the .
* list of the Log items by position.
*
* @return The pointer to the Log item CLogItem object.
**/
	CLogItem*	GetAt(POSITION pos)
            { return m_listItems.GetAt(pos); }
};

#endif // !defined(AFX_LOGBUF_H__425A4215_22E0_46F6_B195_C484D2739A1E__INCLUDED_)
