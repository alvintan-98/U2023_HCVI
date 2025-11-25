//**************************************************************
//
//  File: CSCAPGScramTopoInMuxBase.cpp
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
//  Description: Implementation of CSCAPGScramTopoInMux, the input
//               MUXes for the scramble and topo-invert RAMs.
//               Objects of this class can be passed to the
//               Services layer.
//
//--------------------------------------------------------------

#include "CSCAPGScramTopoInMuxBase.h"

#include <cstdlib>

using namespace std;

CSCAPGScramTopoInMuxGroupBase::~CSCAPGScramTopoInMuxGroupBase()
{
	vector<PG_SCRAM_TOPO_INMUX_SET>::iterator iter, iterEnd = m_sets.end();

	for (iter = m_sets.begin(); iter != iterEnd; iter++)
	{
		PG_SCRAM_TOPO_INMUX_SET& set = *iter;

		free(set.bitlist);
		free(set.datalist);
	}
}

CSCAPGScramTopoInMuxSectionBase::CSCAPGScramTopoInMuxSectionBase() :
	m_fileOffset  (-1),
	m_STInMuxGroup( 0)
{}

CSCAPGScramTopoInMuxSectionBase::~CSCAPGScramTopoInMuxSectionBase()
{
	delete m_STInMuxGroup;
}
