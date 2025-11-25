#ifndef CSCAPGTOPORAMBASE_H_HEADER_INCLUDED
#define CSCAPGTOPORAMBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGTopoRamBase.h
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
//  Description: Objects that describe the OMNI I data generator's
//               topo-invert RAM.  These objects can be passed to
//               the Services layer.
//
//--------------------------------------------------------------

#include <vector>
#include "CSCAPGTopoRamPBI.h"

struct CSCAPGTopoRamGroupBase
{
	            PG_TOPO_RAM_BLOCK  m_block;
	std::vector<PG_TOPO_RAM_SET  > m_sets;

	~CSCAPGTopoRamGroupBase();
};

struct CSCAPGTopoRamSectionBase
{
	int m_fileOffset;

	CSCAPGTopoRamGroupBase* m_topoRamGroupBase;

	 CSCAPGTopoRamSectionBase();
	~CSCAPGTopoRamSectionBase();
};

#endif // CSCAPGTOPORAMBASE_H_HEADER_INCLUDED
