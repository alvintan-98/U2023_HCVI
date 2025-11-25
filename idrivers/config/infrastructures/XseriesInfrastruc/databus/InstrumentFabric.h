#ifndef   _XSERIES_INSTRUMENT_FABRIC_H_
#define   _XSERIES_INSTRUMENT_FABRIC_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Xseries::InstrumentFabric 
 *   The InstrumentFabric encapsulates the devices that make up an
 *   Xseries instrument.
 *
 *   The object is used to help the system configuration identification 
 *   process and carry nessesary data to the instrument itself.
 *
 *   The fabric contains:
 *     The BigBus
 *     The HugeBus
 *   ... and ???
 *     The SlotInterfaceDevice.
 *     The InstrumentDevice.
 * 
*/
#include "testerbus/hwaccess/RegisterBus.h"

// Copied from /vobs/idrivers/config/phx_system/databus/InstrumentPciFabric.h@@/main/UOP_integration/5
//   gvimdiff /vobs/idrivers/config/phx_system/databus/InstrumentPciFabric.h InstrumentFabric.h


namespace LTXC
{
	namespace Xseries
	{

		//----------------------------------------------------------------
		class InstrumentFabric {
			friend std::ostream &operator<<(std::ostream&, const InstrumentFabric&);
		public:
			InstrumentFabric() {}
			virtual ~InstrumentFabric() {}

		private:

			// Disallow copying of any type.
			InstrumentPciFabric(const InstrumentPciFabric&);
			InstrumentPciFabric &operator=(const InstrumentPciFabric&);
		};
	}
}

#endif /* _XSERIES_INSTRUMENT_FABRIC_H_ */
