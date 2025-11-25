#ifndef   _XseriesHugeBus_h_
#define   _XseriesHugeBus_h_
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
//
// Notes:
//  
//   Xseries System-wide Huge RegisterBus.
//    Writes are seen by all Huge space instruments.  The format / pin type determine who listens.
//    On all pin writes, all instruments that handle the address do the action.
//
/*! @file
 *
 *  XseriesHugeBus
 *
*/
#include "testerbus/hwaccess/RegisterBus.h"

namespace LTXC
{
	namespace Xseries {

        // XSeries hugeBus is a global bus for all instruments.
		class XseriesHugeBus : public Core::RegisterBus {

			const Core::ResourceId     *_rsrcId; // All HugeBus resources.
            Core::RegisterBus          &_rawHss;

            // Register info: Table of known HugeBus registers, 
            //  derived from the RDB reg_info table in tpa_primitive/FX1/FX1_hwp.cpp
			const XDB::RegisterTable   *_regTbl;
			XDB::RegisterTable         *_mergeTbl;

		public:
			//---------------------------------------------------------------
			XseriesHugeBus();
			~XseriesHugeBus();

			enum { FuncMask = 0x00FFFFFC }; // Addresses increment by 4 for Huge bus.
			std::string getName(bool fullPath=true) const;

			int getBaseRsrc() const ;
			const Core::ResourceId &getRsrcId() const ;
			void assignRsrcId(const Core::ResourceId &rid) { _rsrcId = &rid; }

			// Main functional runtime methods that must be implemented.
			virtual void write(unsigned int regAddr1, unsigned int value) ;
			virtual unsigned int read(unsigned int regAddr1) ;
			virtual Core::HwStatus::TagPtr getTag(unsigned int usDly) ;

			void setResource(const Core::Resource&, Core::Register&);
			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

			// Register Table methods needed.
            virtual void updateRegTable(const XDB::RegisterTable &);
			const XDB::RegisterTable &getRegisterTable();
			std::string determineRegisterName(unsigned int hwaddr);

		private: // Disallow copying of any type.
			XseriesHugeBus(const XseriesHugeBus&);
			XseriesHugeBus &operator=(const XseriesHugeBus&);
		};   // class XseriesHugeBus
	}
}
#endif  // _XseriesHugeBus_h_
