#ifndef CSCAPGSCRAMBLERAMBASE_H_HEADER_INCLUDED
#define CSCAPGSCRAMBLERAMBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGScrambleRamBase.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.0
//
//  Date:        04/10/06
//
//  Author:      Monte Waite
//
//  Description: Objects that describe the OMNI I data
//               generator RAM that is 64-entries deep,
//               that can be passed to the Services layer.
//
//--------------------------------------------------------------

#include <vector>
#include "CSCAPGScrambleRamPBI.h"

struct CSCAPGScrambleRamGroupBase
{
	            PG_SCRAMBLE_RAM_BLOCK  m_block;
	std::vector<PG_SCRAMBLE_RAM_SET  > m_sets;

	~CSCAPGScrambleRamGroupBase();

	bool isEmpty();
	void clear();
};

struct CSCAPGScrambleRamSectionBase
{
	int m_fileOffset;

	CSCAPGScrambleRamGroupBase* m_scrambleRamGroupBase;

	 CSCAPGScrambleRamSectionBase();
	~CSCAPGScrambleRamSectionBase();
};

#endif // CSCAPGSCRAMBLERAMBASE_H_HEADER_INCLUDED
