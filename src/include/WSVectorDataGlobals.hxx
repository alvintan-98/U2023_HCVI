//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: WSVectorDataGlobals.hxx
// Created: Jan 05, 1998
// Description: Contains contants used by the PatternWorkSpace and PatternLoader
//

#ifndef WSVECTORDATAGLOBALS_HXX
#define WSVECTORDATAGLOBALS_HXX


#ifdef WS_DEBUG
#define EV_VECTOR_BLOCK_SIZE 10
#else
#define EV_VECTOR_BLOCK_SIZE 1024
#endif
#define PACKED_BIT_SIZE (((EV_VECTOR_BLOCK_SIZE -1)/8)+1)

#define WS_LEVELS_PINS_PER_BLOCK 8
#define EPF_BLOCK_MULT 8
#define MAX_X2_EXPANSION 4

int GetVectorBlockSize();

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

