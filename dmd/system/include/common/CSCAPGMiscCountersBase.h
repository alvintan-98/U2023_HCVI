#ifndef CSCAPGMISCCOUNTERSBASE_H_HEADER_INCLUDED
#define CSCAPGMISCCOUNTERSBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGMiscCountersBase.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.0
//
//  Date:        04/08/06
//
//  Author:      Monte Waite
//
//  Description: Miscellaneous APG Counters Base Data Def'n
//
//--------------------------------------------------------------

#include "CSCAPGMiscCountersPBI.h"

struct CSCAPGMiscCountersGroupBase
{
	PG_MISC_COUNTERS_BLOCK m_block;
	PG_MISC_COUNTERS_SET   m_set;
};

struct CSCAPGMiscCountersSectionBase
{
	int fileOffset;

	CSCAPGMiscCountersGroupBase *m_miscCountersGroupBase;
};

#endif // CSCAPGMISCCOUNTERSBASE_H_HEADER_INCLUDED
