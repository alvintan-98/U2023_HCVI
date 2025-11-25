/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Time Range.
//
// The time range class is used to specify a begining and ending time, or
// time range.  This class can be emmbedded in other classes that implement
// some kind off time limitation on data lists.  It has all the favorite 
// operators for convience.  An Active state can be used to turn on/off 
// the time range functionality for the user.
// 
// If an optional column name is supplied, then a function generates the 
// SQL where clause that can be appended onto a query.
// 
//---------------------------------------------------------------------------

#ifndef TimeCRange_H
#define TimeCRange_H

#include "StiTime.h"

class StiTimeRange
{
    public:
    //--------------inline 'get' or 'set' functions--------------
    const BOOL GetActive   (void) const {return m_active;}
    void  SetActive (const BOOL in) {m_active = in;}
    const StiTime& GetEarliest (void) const {return m_earliest;}
    const StiTime& GetLatest   (void) const {return m_latest  ;}
    void  SetEarliest (const StiTime& intime) {m_earliest = intime;}
    void  SetLatest   (const StiTime& intime) {m_latest   = intime;}
    const CString& GetColumnName (void) const {return m_columnName;}
    void  SetColumnName (const CString& inname) {m_columnName = inname;}
    //-----------------------------------------------------------
    StiTimeRange ();
    StiTimeRange (const StiTimeRange&);
    StiTimeRange& operator = (const StiTimeRange&);
    BOOL operator == (const StiTimeRange&) const;
	CString GetSQLWhereClause (void) const ;
	private:
    BOOL    m_active;
	StiTime m_earliest;
	StiTime m_latest;
    CString m_columnName;
};
#endif