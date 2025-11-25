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

#include "stdafx.h"

#include "TimeRange.h"

StiTimeRange::StiTimeRange ()
{
//---------------------------------------------------------------------------
// Constructor.
//---------------------------------------------------------------------------
    SetActive (FALSE);
}

StiTimeRange::StiTimeRange (const StiTimeRange& source)
{
//---------------------------------------------------------------------------
// Copy constructor.
//---------------------------------------------------------------------------
    *this = source;
}

StiTimeRange& StiTimeRange::operator = (const StiTimeRange& source)    // Doble time assignment.
{
//---------------------------------------------------------------------------
// Doble time range assignment operator.
//---------------------------------------------------------------------------
    SetActive   (source.GetActive   ());
    SetEarliest (source.GetEarliest ());
    SetLatest   (source.GetLatest   ());
    return *this;
}

BOOL StiTimeRange::operator == (const StiTimeRange& source) const    // Doble time assignment.
{
//---------------------------------------------------------------------------
// Doble time range comparison operator.
//
// If both are inactive, then they are equal even if the times are different.
// Otherwise, normal comparision.
//---------------------------------------------------------------------------
    if (GetActive() == FALSE && source.GetActive() == FALSE)
        return TRUE;
    else 
        return (GetActive() == source.GetActive() &&
                GetEarliest() == source.GetEarliest() &&
                GetLatest() == source.GetLatest());
}
CString StiTimeRange::GetSQLWhereClause () const
{
//---------------------------------------------------------------------------
// Generate an SQL clause that would be part of a larger where clause.
// If this is the only part of the where clause then remove the first 5
// characters.
//---------------------------------------------------------------------------
    CString sql;
    sql.Format (" AND %s > '%s' AND %s < '%s'", GetColumnName(), 
                     GetEarliest().asIsoString(true), 
                     GetColumnName(), 
                     GetLatest().asIsoString(true));
    return sql;
}