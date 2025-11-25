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

/*! @file
 *
 * This file contains the basic array definitions for the Cosmos CAP interface.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

namespace LTXC
{
	namespace Cosmos {
		//! Default traits for unknown types (e.x: user defined classes)

		template <class T> struct TypeTraits
		{
			//! Can this type T be copied using a bit copy operation such as memcpy?
            enum {
                useBitCopy = false,
            };
            
		};

		// Specialized traits for known built-in types.

		template <> struct TypeTraits<bool>
		{
            enum {
                useBitCopy = true,
            };
		};

		template <>  struct TypeTraits<char>
		{
            enum {
                useBitCopy = true,
            };
		};

		template <>  struct  TypeTraits<unsigned char>
		{
            enum {
                useBitCopy = true,
            };
		};

		template <>  struct  TypeTraits<int>
		{
            enum {
                useBitCopy = true,
            };
		};

		template <>  struct  TypeTraits<long>
		{
            enum {
                useBitCopy = true,
            };
		};

		template <>  struct  TypeTraits<double>
		{
            enum {
                useBitCopy = true,
            };
		};

		template <>  struct  TypeTraits<long long>
		{
            enum {
                useBitCopy = true,
            };
		};
	}
}

