#ifndef CSCAPGCOUNTERGROUPBASE_H_HEADER_INCLUDED
#define CSCAPGCOUNTERGROUPBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGCounterGroupBase.h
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

#include <string>
#include <vector>
#include "CSCBasicTypes.h"
//#include "cscmndef.h"

const csc::UINT32 APGCounterSegmentNull  = 0xffffffff;
const csc::UINT32 APGCounterSegmentIsVar = 0x00010000; // bit 16 set => ptr to var

// Each counter group member has three segments,
// X (16-bits), Y (16-bits), and Z (8-bits).
//
struct CSCAPGCounterSegmentsBase
{
	csc::UINT32 m_x;
	csc::UINT32 m_y;
	csc::UINT32 m_z;


	bool isEmpty();
};

struct CSCAPGCounterGroupSetBase
{
	enum CounterGroupIDs
	{
		CounterGroupA,
		CounterGroupB,
		CounterGroupC,
		CounterGroupD,
		CounterGroupE,
		CounterGroupF,
		NumCounterGroups
	};

	csc::UINT32 m_ID;

	CSCAPGCounterSegmentsBase m_counter;
	CSCAPGCounterSegmentsBase m_preset;
	CSCAPGCounterSegmentsBase m_compare;
	CSCAPGCounterSegmentsBase m_enable;
	CSCAPGCounterSegmentsBase m_index;

	bool isEmpty();
};

struct CSCAPGCounterGroupBlockBase
{
	csc::UINT32 m_omni;
	std::string m_patternName;

	std::vector<CSCAPGCounterGroupSetBase> m_CGSets;

	bool isEmpty();
};

#endif // CSCAPGCOUNTERGROUPBASE_H_HEADER_INCLUDED
