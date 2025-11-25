#ifndef CSCAPGSCRAMTOPOINMUXBASE_H_HEADER_INCLUDED
#define CSCAPGSCRAMTOPOINMUXBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGScramTopoInMuxBase.h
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
//  Description: Objects that describe the OMNI I input muxes
//               for the scramble and topo-invert RAMs.  These
//               objects can be passed to the Services layer.
//
//--------------------------------------------------------------

#include <vector>
#include "CSCAPGScramTopoInMuxPBI.h"

struct CSCAPGScramTopoInMuxGroupBase
{
	            PG_SCRAM_TOPO_INMUX_BLOCK  m_block;
	std::vector<PG_SCRAM_TOPO_INMUX_SET  > m_sets;

	~CSCAPGScramTopoInMuxGroupBase();
};

struct CSCAPGScramTopoInMuxSectionBase
{
	int m_fileOffset;

	CSCAPGScramTopoInMuxGroupBase* m_STInMuxGroup;

	 CSCAPGScramTopoInMuxSectionBase();
	~CSCAPGScramTopoInMuxSectionBase();
};

#endif // CSCAPGSCRAMTOPOINMUXBASE_H_HEADER_INCLUDED
