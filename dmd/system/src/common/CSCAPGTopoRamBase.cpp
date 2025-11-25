//**************************************************************
//
//  File: CSCAPGTopoRamBase.cpp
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
//  Description: Implementation of CSCAPGTopoRamBase, the OMNI's
//               topo-invert RAMs.  Each of the two data
//               generators has a 256x36 RAM for inversion of
//               selected data bits out of the data generators.
//
//--------------------------------------------------------------

#include "CSCAPGTopoRamBase.h"

using namespace std;

#include <cstdlib>

CSCAPGTopoRamGroupBase::~CSCAPGTopoRamGroupBase()
{
	vector<PG_TOPO_RAM_SET>::iterator iter, iterEnd = m_sets.end();

	for (iter = m_sets.begin(); iter != iterEnd; iter++)
	{
		PG_TOPO_RAM_SET& set = *iter;

		free(set.b35_18);
		free(set.b17_0);
	}
}

CSCAPGTopoRamSectionBase::CSCAPGTopoRamSectionBase() :
	m_fileOffset      (-1),
	m_topoRamGroupBase( 0)
{}

CSCAPGTopoRamSectionBase::~CSCAPGTopoRamSectionBase()
{
	delete m_topoRamGroupBase;
}
