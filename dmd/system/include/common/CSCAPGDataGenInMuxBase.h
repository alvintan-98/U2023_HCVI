#ifndef CSCAPGDATAGENINMUXBASE_H_HEADER_INCLUDED
#define CSCAPGDATAGENINMUXBASE_H_HEADER_INCLUDED

//**************************************************************
//
//  File: CSCAPGDataGenInMux.h
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.0
//
//  Date:        03/22/06
//
//  Author:      Monte Waite
//
//  Description: Objects that describe the OMNI I data
//               generator input MUXes to the ALU and shifter.
//
//--------------------------------------------------------------

#include <vector>
#include "CSCAPGDataGenInMuxPBI.h"

struct CSCAPGDataGenInMuxGroupBase
{
	            PG_DGINMUX_BLOCK  m_block;
	std::vector<PG_DGINMUX_SET  > m_sets;

	~CSCAPGDataGenInMuxGroupBase();
};

struct CSCAPGDataGenInMuxSectionBase
{
	int m_fileOffset;

	CSCAPGDataGenInMuxGroupBase* m_DGInMuxGroupBase;

	 CSCAPGDataGenInMuxSectionBase();
	~CSCAPGDataGenInMuxSectionBase();
};

#endif // CSCAPGDATAGENINMUXBase_H_HEADER_INCLUDED
