#ifndef _PHOENIX_XSYSTEM_HUGE_REGISTER_H_
#define _PHOENIX_XSYSTEM_HUGE_REGISTER_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  LTXC::Phoenix::XSysHugeReg:
 *
 *   Static interface to emulate the global nature of the 
 *    XSystem Huge Register space on the Phoenix system.
 *
 *   Interface relys on Core::Resource from the Core::HWContext for the pin(s) selection.
 *
 *   Register address is given in CPIx format to maintain runtime efficiency. It is 
 *   expected that this will be supported thru a new entry in the statically built RegTable.
 *      3322222222221111111111
 *      10987654321098765432109876543210
 *      0000000000000000FFFF1rrrrrrrrr00
 *         F = Format coded as: 0= format0, 1= format1, 2= format2, ... 0xc= format2048
 *         R = 9bit Register code (Xseries HugeBus Bits 23-15).
 *
 *   Provides a complete set of matching Core::Register interfaces.
 *   Iterates thru all instruments for the selected resource.
 *   Works in conjunction with the Core::DataSequence mechanism.
 *
*/
#include "testerbus/hwaccess/RegisterBus.h"

namespace LTXC
{
 	namespace Phoenix {

		// System defined global resourceId names for the HugeBus support.
		//   XseriesHugeSpace represents all the HugeBus resources.
		//   XseriesHugeInstr contains the 1st resource for all instruments in the XseriesHugeSpace.
		//     This is used with the CBALL setting for broadcast write to the board.
		const static char * const XseriesHugeSpace = "XseriesHugeSpace";
		const static char * const XseriesHugeInstr = "XseriesHugeInstr";

		class XSysHugeReg {
		public:
			// triggers update of ResourceId's.
			static void updateRsrcIds(const Core::ResourceId &newId);
			static void initRsrcTbls();

			//----------------------------------------------------------------------
			// The Following HW access routines trigger per-thread context handling.
			// ** Define the system wide resource we are using.
			static void setResource(const Core::Resource&);
			static void setResourceId(const Core::ResourceId&);

			// **HW Access. 
			// **-Writes are iterated to all resourced instruments.
			static void write(unsigned int, unsigned int);
			static void dmaWrite  (unsigned int, const Cosmos::ConstArrayOfInt&);
			static void dmaScatter(const Core::ConstDmaScatterArray&);
			// **-Reads  are wire'or from all resourced instruments.
			static unsigned int      read(unsigned int);
			static void dmaRead(unsigned int, Cosmos::ArrayOfInt&);

			// ** Return a dataflow tag encompassing all resourced instruments.
			static Core::HwStatus::TagPtr getTag(unsigned int usDly);

		private: // Disallow creation / copying of any type.
			XSysHugeReg();
			~XSysHugeReg();
			XSysHugeReg(const XSysHugeReg&);
			XSysHugeReg &operator=(const XSysHugeReg&);
		};
    }
}
#endif //_PHOENIX_XSYSTEM_HUGE_REGISTER_H_
