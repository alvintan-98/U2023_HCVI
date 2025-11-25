#pragma once
#ifndef _COMMON_BASE_PLUGINFINDER_H_
#define _COMMON_BASE_PLUGINFINDER_H_
/*************************************************************************\    
* (c) Copyright 2012-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Common Configurator helper to find Plugin drivers.
*/
#include "cosmlib/string_util/PooledString.h"

namespace LTXC
{
	namespace CommonSys {

		class PluginFinder {
			Cosmos::PooledString _name; 

		public:
			PluginFinder(Cosmos::PooledString);
			~PluginFinder();

			void loadAll();
			bool find(Cosmos::PooledString drvName, bool loadit);

			static void add3rdPartyPath(Cosmos::PooledString);
			static Cosmos::PooledString getInstallDir(Cosmos::PooledString pluginPath);
			static void loadIDriver(std::string const &testerTypeName, std::string const &driverName, std::string const &driverInstallDir); // Loads 1 IDriver for the instrument.

		private: //< Disallowed copies of any type.
			PluginFinder(PluginFinder const &) = delete;
			PluginFinder &operator=(PluginFinder const &) = delete;
		};
	}
}

#endif // _COMMON_BASE_PLUGINFINDER_H_
