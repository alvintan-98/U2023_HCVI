//**************************************************************
//
//  File: CSCAPGDataGenInMuxBase.cpp
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.0
//
//  Date:        04/08/06
//
//  Author:      Monte Waite
//
//  Description: Implementation of CSCAPGDataGenInMuxBase, the input
//               MUXes to the data generator's ALU and shifter,
//               without the marshalling code.
//
//--------------------------------------------------------------

#include "CSCAPGDataGenInMuxBase.h"

using namespace std;

CSCAPGDataGenInMuxGroupBase::~CSCAPGDataGenInMuxGroupBase()
{
	vector<PG_DGINMUX_SET>::iterator iter, iterEnd = m_sets.end();

	for (iter = m_sets.begin(); iter != iterEnd; iter++)
	{
		PG_DGINMUX_SET& set = *iter;

		delete set.bitlist;
	}
}

CSCAPGDataGenInMuxSectionBase::CSCAPGDataGenInMuxSectionBase() :
	m_fileOffset      (-1),
	m_DGInMuxGroupBase( 0)
{}

CSCAPGDataGenInMuxSectionBase::~CSCAPGDataGenInMuxSectionBase()
{
	delete m_DGInMuxGroupBase;
}
