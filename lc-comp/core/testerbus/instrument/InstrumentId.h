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
 * Instrument Id object containing the instrument configuration Id information.
 *  This information is read from the instrument Eeprom and is used to 
 *  determine instrument driver to load.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <iostream>
#include <map>

namespace LTXC
{
	namespace Core {

		class InstrumentId {
			friend std::ostream &operator<<(std::ostream &str, const InstrumentId &rhs);
		public:
			InstrumentId();
			~InstrumentId();

			InstrumentId(const InstrumentId &rhs);
			InstrumentId &operator=(const InstrumentId &rhs);

			const std::string &getName()     const { return _part;     }
			const std::string &getFullName() const { return _fullName; }
			const std::string &getFullVRev() const { return _fullVRev;  }

			const std::string &getSystemDriverName() const { 
				return _swDriver.empty() ? _fullName : _swDriver; }

			const std::string &parentName()  const { return _parent; }
			const std::string &partName()    const { return _part;   }
			const std::string &variationId() const { return _var;    }
			const std::string &revisionId()  const { return _rev;    }
			const std::string &partNum()     const { return _pNum;   }
			const std::string &serialNum()   const { return _sNum;   }
			const std::string &comment()     const { return _info;   }
			const std::string &swDriver()    const { return _swDriver; }

			// Hardcoded config capability for initial config.
			//  Only intended for CpuIf / Thif till IdEeproms are available.
			InstrumentId(const std::string &vendor, const std::string &name, 
						 const std::string &variation = "", 
						 const std::string &partNum = "", 
						 const std::string &serialNum = "",
						 const std::string &revision = "");

			//--------------------------------
			class Updater { // Helper class to update an InstrumentId.
				InstrumentId &_id;
				bool _changed;
			public:
				Updater(InstrumentId&); 
				virtual ~Updater(); // Runs initNames on destruction if changed.
				void setDefault();
				void setParent   (const std::string&);
				void setPartName (const std::string&);
				void setVarId    (const std::string&);
				void setRevId    (const std::string&);
				void setPartNum  (const std::string&);
				void setSerialNum(const std::string&);
				void setComment  (const std::string&);
				void setSwDriver (const std::string&);
				void initNames();
			private:
				Updater(const Updater&);
				Updater &operator=(const Updater&);
			};
			//--------------------------------
		private:

			void setDefault();
			void initNames();

			// Common built-up names.
			//  FullName used for Fpga directory name relative to release.
			//   Var/Rev is optionally used for further directory hierarchy.
			std::string  _fullName;   //  [_parent + "_" + **if parent non-nil] _part
			std::string  _fullVRev;   //  _var + _rev

			// values read from Id Eeprom.
			std::string  _parent;
			std::string  _part;
			std::string  _var;
			std::string  _rev;
			std::string  _sNum;
			std::string  _pNum;
			std::string  _swDriver;

			std::string  _info; // Misc info, comment, description. NOTE::
			// Arbitrary info can be put in this field, but if non-textual, 
			//  it must be place after a c-String style Null terminator (0). 
			//  So that it will not be printed.
		};

		// map of instrumentIDs
		typedef std::map<int, InstrumentId> InstrumentIDMap;
	}
}
