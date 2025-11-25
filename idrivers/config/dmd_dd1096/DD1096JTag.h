#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  DD1096 BI implementation of the JTag Master / Port. 
 *
*/
#include "instrument_generic/jtag/JTagMaster.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Diamond {

		class DD1096_JTag {
			class BiPort : public Core::JTagPort {
				Core::RegisterBus &_regBus;
				unsigned int _readData;

			public:
				BiPort(Core::JTagMaster &jTagMaster, Core::RegisterBus&);
				virtual ~BiPort();

				int init(Core::HWContext&); // Returns MHz speed capability.
				void disable(Core::HWContext&);

				void write(Core::HWContext&, unsigned int, bool);
				unsigned int read(Core::HWContext&, int) const;

			private: // Disallow copies of any kind
				BiPort(const BiPort&);
				BiPort &operator=(const BiPort&);
			};

			Cosmos::Mutex    _mutex;
			Core::JTagMaster _master; 
			BiPort           _biPort;

		public:
			DD1096_JTag(const Core::InstrumentInfo&, Core::RegisterBus&);
			~DD1096_JTag();

			void finalizeConstruction();
			void displayConfig(Core::HWContext&, std::ostream&, Core::ConfigDisplay::Flags, const std::string&) const;

			Core::JTagMaster &master() { return _master; }
			Core::JTagPort   &biPort() { return _biPort; }

		private: // Disallow copies of any kind.
			DD1096_JTag(const DD1096_JTag&);
			DD1096_JTag &operator=(const DD1096_JTag&);
		};
	}
}
