//**************************************************************
//
//  File: CSCAPGScrambleRamBase.cpp
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.0
//
//  Date:        03/23/06
//
//  Author:      Monte Waite
//
//  Description: Implementation of CSCAPGScrambleRam, the OMNI's
//               address scrambl RAMs.  Each of the two address
//               generators has a set of three address scramble RAMs.
//               This object can be passed to the Services layer.
//
//--------------------------------------------------------------

#include "CSCAPGScrambleRamBase.h"

#include <cstdlib>

using namespace std;

CSCAPGScrambleRamGroupBase::~CSCAPGScrambleRamGroupBase()
{
	vector<PG_SCRAMBLE_RAM_SET>::iterator iter, iterEnd = m_sets.end();

	for (iter = m_sets.begin(); iter != iterEnd; iter++)
	{
		PG_SCRAMBLE_RAM_SET& set = *iter;

		free(set.datalist);
	}
}

CSCAPGScrambleRamSectionBase::CSCAPGScrambleRamSectionBase() :
	m_fileOffset          (-1),
	m_scrambleRamGroupBase( 0)
{}

CSCAPGScrambleRamSectionBase::~CSCAPGScrambleRamSectionBase()
{
	delete m_scrambleRamGroupBase;
}
