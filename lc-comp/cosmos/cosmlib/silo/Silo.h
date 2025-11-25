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
 *  SILO mechanism, used to obtain access to dynamically loaded Factory objects.
 *
 *  The mechanism is structured around dynamically loaded DLL objects.
 *   When a dynamic Dll is loaded, library static data / objects are 
 *   constructed and initialized.  By defining a static factory creation
 *   object the object can register itself to a globally defined object.
 *  This Silo mechanism is defined as a structure supporting this.
 * 
		* Loads silo plug'n'play libriaries.
		*
		* The term Silo has been chosen to identify the key mechanism used
		* for plug and play capabilities of the software. The Silo mechanism
		* uses the dynamic loading of shared libraries (provided by Unix)
		* to detect, load, create and store objects. \par
		* When a Silo is requested to install objects, it searches the directory 
		* path for the dynamic libraries and they are opened to be loaded
		* into the system. This process invokes a static initializer in the library.
		* During that instantiation the object is inserted into the appropriate Silo.
 *
 *  Constructed from objects:
 *
 *    Silo::    = contains the Map of statically registered factory objects.
 *      Plugin  = provides a handle to the loaded plugin library.
 *      Manager = loads the 'named' libraries as 'Silo:Plugin's
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "cosmlib/file/DirectoryTree.h"
#include "SiloFactoryInterface.h"
#include <map>
#include <string>
#include <vector>


namespace LTXC
{
	namespace Cosmos {

		class Silo {
		public:
			//------------------------------------------------------------------
			class Plugin {
				void *_handle;

			public:
				~Plugin();

				explicit Plugin(const std::string &file, bool gblSyms);
				Plugin(const Plugin&);
				Plugin &operator=(const Plugin&);

				void *getProcedureAddr(const std::string &procedureName);
			};

			//------------------------------------------------------------------
			class Manager {
			public:
				// Returns the default Plugins dir path (used internally when fullPath == false).
				static std::string getPluginsRootPath();

				//! Get the plugin libraries directory tree from the specified plugin directory
				static DirectoryTree getPluginsDir(std::string const &directory, bool fullPath=false, bool goDeep=false);

				//! Loads all the plugin libraries from the specified plugin directory  
				static std::vector<Plugin> loadAllPlugins(const std::string &directory, bool fullpath=false, bool goDeep=false);

				//! Load a particular plugin library
				static Plugin loadOnePlugin(const std::string &file, bool fullpath, bool globSyms);
				static Plugin loadOnePlugin(const std::string &file, bool fullpath=false);

				static bool pluginExists(const std::string &file, bool fullpath=false);

				//! Get the list of known Silos.
				static std::vector<PooledString> knownSilos();
				//! Print out the contents of the silos
				static void display(std::ostream&);

				//! Get a Silo, always returns a silo.  May be empty.
				static Silo &getSilo(const PooledString &area);

                                //! Set paths to load in loadAllPlugins
                                static void setPluginPaths(const std::string &directory, const std::vector<std::string> &paths);

			private: // Silo::Manager has no existence. It has static methods only.
				Manager();	//< Disallowed, not implemented.
				~Manager();	//< Disallowed, not implemented.
				Manager(const Manager&);	/// Disallowed, not implemented.
				Manager &operator=(const Manager&);	/// Disallowed, not implemented.
			};

			//------------------------------------------------------------------
			typedef std::map<PooledString, SiloFactoryInterface *> Map;
			//------------------------------------------------------------------
		private:
			const PooledString _name;
			Map _dir;			//! Actual storage for the silo's factories.

			Silo(const PooledString&); // A Silo is only create-able by the Manager.
			~Silo();

		public:
			//! Silo management: Insert/Remove and Find.
			void insert(const PooledString &key, SiloFactoryInterface *object);
			void remove(const PooledString &key);
			SiloFactoryInterface *find(const PooledString &key);

			const PooledString &name() const { return _name; }

			int                  size() const { return _dir.size();  }
			Map::const_iterator begin() const { return _dir.begin(); }
			Map::const_iterator   end() const { return _dir.end();   }
			Map::iterator       begin()       { return _dir.begin(); }
			Map::iterator         end()       { return _dir.end();   }

		private: // Disallow copies of any kind.
			Silo(const Silo&);
			Silo &operator=(const Silo&);
		};
	}
}
