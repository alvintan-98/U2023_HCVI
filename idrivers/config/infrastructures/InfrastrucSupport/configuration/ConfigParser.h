#pragma once
/*************************************************************************\    
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  System config file parser: 
 *    creates simulation / system expected instrument type - IdMap
 *
*/
#include "cosmlib/string_util/PooledString.h"
#include "testerbus/instrument/InstrumentId.h"
#include <string>

namespace LTXC
{
	namespace CommonSys {

		class ConfigParser {
		    Cosmos::PooledString _fname; 
			Core::InstrumentIDMap _instrIDs;

		public:
			ConfigParser();
			~ConfigParser();

            // Looks at fpath and finds BuildId version of configFile or return given path.
            //  Callers then can give this to the setConfigFile/parseConfig API's
			static std::string findBuildConfigFile(const std::string &fpath);

            // Returns last file configParser file used by process, 
            //  useful for access to configBased info in sim or real mode.
			static const Cosmos::PooledString &getConfigFile();
			static void setConfigFile(const std::string&);

			const Core::InstrumentIDMap &getInstrIDs() const { return _instrIDs; }
			const Cosmos::PooledString  &getFileName() const { return _fname; }

			// parse user/simulation/system configfile and fill in list of instruments
			void parseConfig(const std::string &configFilename, bool init=true);
			void insertId(int slot, const Core::InstrumentId&); // Direct insert capability.
			void clear(); // Clear table. 

		private: //< Disallowed copies of any type.
			ConfigParser(const ConfigParser&);
			ConfigParser &operator=(const ConfigParser&);
		};
	}
}
