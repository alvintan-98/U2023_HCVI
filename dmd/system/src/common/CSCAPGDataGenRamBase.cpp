//**************************************************************
//
//  File: CSCAPG_DataGenRamBase.cpp
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.1
//
//  Date:        05/16/06
//
//  Author:      Monte Waite
//
//  Description: Implementation of CSCAPGDataGenRamBase, the Data
//               Generator RAM entries, that can be passed to
//               the Services layer.
//
//--------------------------------------------------------------

#include "CSCAPGDataGenRamBase.h"

#include <cstring>


CSCAPGDataGenRamBlockBase::~CSCAPGDataGenRamBlockBase()
{
	delete [] m_transpose;
}

