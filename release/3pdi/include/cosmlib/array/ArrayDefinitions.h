/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once


/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <string>
#include "cosmlib/numeric/AutoValues.h"
#include "ConstBitArray.h"
#include "ConstBasicArray.h"

namespace LTXC
{
	namespace Cosmos {

		typedef BasicArray<int> ArrayOfInt;
		typedef BasicArray<Cosmos::long64> ArrayOfLongLong;
		typedef BasicArray<double> ArrayOfDouble;
		typedef BasicArray<bool> ArrayOfBool;
		typedef BasicArray<unsigned char> ArrayOfOctet;
		typedef BasicArray<std::string> ArrayOfString;
		typedef BasicArray<BitArray> ArrayOfBitArray;

		typedef ConstBasicArray<int> ConstArrayOfInt;
		typedef ConstBasicArray<Cosmos::long64> ConstArrayOfLongLong;
		typedef ConstBasicArray<double> ConstArrayOfDouble;
		typedef ConstBasicArray<bool> ConstArrayOfBool;
		typedef ConstBasicArray<unsigned char> ConstArrayOfOctet;
		typedef ConstBasicArray<std::string> ConstArrayOfString;
		typedef ConstBasicArray<ConstBitArray> ConstArrayOfBitArray;
	}
}
