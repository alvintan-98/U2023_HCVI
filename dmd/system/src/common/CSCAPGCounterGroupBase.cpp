/**************************************************************/
//
//  File: CSCPT_CounterGroupBase.cpp
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.0
//
//  Date:        02/22/06
//
//  Author:      Monte Waite
//
//  Description: Object containing the data describing an APG
//               counter group, composed of counter segments
//               X, Y, and Z.
//
//--------------------------------------------------------------

#include "CSCAPGCounterGroupBase.h"

using namespace csc;


bool CSCAPGCounterSegmentsBase::isEmpty()
{
	return m_x == APGCounterSegmentNull &&
	       m_y == APGCounterSegmentNull &&
	       m_z == APGCounterSegmentNull ;
}

bool CSCAPGCounterGroupSetBase::isEmpty()
{
	return m_counter.isEmpty() && m_preset.isEmpty() &&
	       m_compare.isEmpty() && m_enable.isEmpty() &&
	       m_index  .isEmpty() ;
}

bool CSCAPGCounterGroupBlockBase::isEmpty()
{
	return m_CGSets.size() == 0;
}

