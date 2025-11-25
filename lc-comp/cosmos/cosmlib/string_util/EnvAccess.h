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
  Environment access interfaces to provide OS (windows/linux) independence.
    Windows has made getenv a depreciated method due to so-called security reasons.
    (Actual due to bad programming practice. IE. memory integrity, not security).
*/
/*
Acknowledgments: BFritzsche 2009, initial creation.
*/

#include <string>
#include "cosmlib/array/ArrayDefinitions.h"

namespace LTXC
{
	namespace Cosmos {

		class EnvAccess {
		public:
			// Basic getenv support for string.
			//  Given string is return value, filled from env.
			static std::string &getStr(std::string &val, const char *envName, const char *dflt=0);
			static int putStr(const std::string &val, const char *envName);
			static std::string getStr(const char *envName, const char *dflt=0);

			// Basic getenv support for int.
			//  env Int value is returned.
			static int getInt(const char *envName, int dflt=0);

			static void getKnownSEnvs(ArrayOfString &envs);
			static void getKnownIEnvs(ArrayOfString &envs);

			// Dll initialization.
			static void initialize();

		private: /// Disallow construction of any type.
			EnvAccess();
			~EnvAccess();
			EnvAccess(const EnvAccess&);
			EnvAccess &operator=(const EnvAccess&);
		};
	}
}

