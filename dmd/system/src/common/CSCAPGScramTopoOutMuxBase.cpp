//**************************************************************
//
//  File: CSCAPGScramTopoOutMuxBase.cpp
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
//  Description: Implementation of CSCAPGScramTopoOutMuxBase, the
//               output MUXes for the scramble and topo-invert RAMs.
//
//--------------------------------------------------------------

#include "CSCAPGScramTopoOutMuxBase.h"

using namespace std;

#include <cstdlib>

CSCAPGScramTopoOutMuxGroupBase::~CSCAPGScramTopoOutMuxGroupBase()
{
	vector<PG_SCRAM_TOPO_OUTPUT_MUX_SET>::iterator iter, iterEnd = m_sets.end();

	for (iter = m_sets.begin(); iter != iterEnd; iter++)
	{
		PG_SCRAM_TOPO_OUTPUT_MUX_SET& set = *iter;

		free(set.bitlist);
		free(set.datalist);
	}
}

CSCAPGScramTopoOutMuxSectionBase::CSCAPGScramTopoOutMuxSectionBase() :
	m_fileOffset       (-1),
	m_STOutMuxGroupBase( 0)
{}

CSCAPGScramTopoOutMuxSectionBase::~CSCAPGScramTopoOutMuxSectionBase()
{
	delete m_STOutMuxGroupBase;
}
