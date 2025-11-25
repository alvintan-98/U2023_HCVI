#ifndef CSCAPGSCRAMTOPOOUTMUXBASE_H_HEADER_INCLUDED
#define CSCAPGSCRAMTOPOOUTMUXBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGScramTopoOutMuxBase.h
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
//  Description: Objects that describe the OMNI I output muxes
//               for the scramble and topo-invert RAMs.  These
//               objects can be pased to the Services layer.
//
//--------------------------------------------------------------

#include <vector>
#include "CSCAPGScramTopoOutMuxPBI.h"

struct CSCAPGScramTopoOutMuxGroupBase
{
	            PG_SCRAM_TOPO_OUTPUT_MUX_BLOCK  m_block;
	std::vector<PG_SCRAM_TOPO_OUTPUT_MUX_SET  > m_sets;

	~CSCAPGScramTopoOutMuxGroupBase();
};

struct CSCAPGScramTopoOutMuxSectionBase
{
	int m_fileOffset;

	CSCAPGScramTopoOutMuxGroupBase* m_STOutMuxGroupBase;

	 CSCAPGScramTopoOutMuxSectionBase();
	~CSCAPGScramTopoOutMuxSectionBase();
};

#endif // CSCAPGSCRAMTOPOOUTMUXBASE_H_HEADER_INCLUDED
