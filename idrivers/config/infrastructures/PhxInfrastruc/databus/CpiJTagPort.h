#ifndef _PHOENIX_CPI_JTAGPORT_H_
#define _PHOENIX_CPI_JTAGPORT_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Cpi implementation of the JTagPort. 
 *
*/
#include "instrument_generic/jtag/JTagPort.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiJTagPort : public Core::JTagPort {
		protected:
			Core::RegisterBus &_regBus;

			// The CPI JTag module is re-used on multiple FPGAs with various offsets.
			//  The _calcFunc method allows for this common class to be used with all.
			virtual unsigned int _calcFunc(unsigned int func) const { return func; }

		public:
			CpiJTagPort(Core::JTagMaster &jTagMaster, int portId, 
				    const std::string &name, Core::RegisterBus&);
			virtual ~CpiJTagPort();

			// Parallel support not implemented, use baseclass defaults.
			//bool isCompatible(Core::JTagPort*) const;
			//int init(Core::HWContext&, Core::JTagDeviceList&);

			int init(Core::HWContext&); // Returns MHz speed capability.
			void disable(Core::HWContext&);
			bool hasError(Core::HWContext&, std::string *str);

			void write(Core::HWContext&, unsigned int, bool);
			unsigned int read(Core::HWContext&, int) const;
			void blockWrite(Core::HWContext&, const Cosmos::ConstArrayOfInt&);
			int setSpeed(Core::HWContext&, int speedMhz);

		private: // Disallow copies of any kind
			int _speedMhz;
			CpiJTagPort(const CpiJTagPort&);
			CpiJTagPort &operator=(const CpiJTagPort&);
		};
	}
}
#endif //_PHOENIX_CPI_JTAGPORT_H_
