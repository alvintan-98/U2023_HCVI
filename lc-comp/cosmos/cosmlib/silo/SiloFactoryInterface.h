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
 *  Base class that factories are derived from. A silo contains these factories.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "cosmlib/string_util/PooledString.h"

namespace LTXC
{
	namespace Cosmos {
		class Silo;

		class SiloFactoryInterface {
			PooledString  _name;
			PooledString _pluginPath;
			Silo &_parent;

		protected: // Only instantiable by sub-class objects.
			SiloFactoryInterface(const PooledString&, Silo&);

		public:
			virtual ~SiloFactoryInterface();
			virtual PooledString pluginPath() { return _pluginPath; }

			PooledString    getName() const { return _name; }
			Silo        &parentSilo() const { return _parent; }

		private: // Disallow copies of any kind.
			SiloFactoryInterface(const SiloFactoryInterface&);
			SiloFactoryInterface &operator=(const SiloFactoryInterface&);
		};
	}
}

