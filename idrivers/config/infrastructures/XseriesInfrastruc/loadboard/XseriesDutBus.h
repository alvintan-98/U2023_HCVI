#pragma once

/*************************************************************************\    
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  SSBA Loadboard databus 8bit Address/Data interface 
 * 
*/
#include "testerbus/hwaccess/RegisterBus.h"

namespace LTXC {
namespace Xseries {

		class XseriesDutBus : public Core::RegisterBus {
			Core::RegisterBus &_backplaneBigBus;
			const Core::ResourceId *_rsrcId; // Loadboard handler assigned RsrcId.

			// All interfaces accessed via baseclass interface.
			std::string getName(bool) const;
			int getBaseRsrc() const;
			const Core::ResourceId &getRsrcId() const;
			void assignRsrcId(const Core::ResourceId&);

			void setResource(const Core::Resource&, Core::Register&);
			void write(unsigned int hwaddr, unsigned int);
			unsigned int read(unsigned int hwaddr);
			Core::HwStatus::TagPtr getTag(unsigned int usDly);

			void tracerMark(const std::string&);
			Core::DataSequencer* createDataSequencer();
			int getDataSeqUid();

		public:
			XseriesDutBus(Core::RegisterBus&);
			~XseriesDutBus();

		private: // Disallow copying of any type.
			XseriesDutBus(const XseriesDutBus&);
			XseriesDutBus &operator=(const XseriesDutBus&);
		};

} // end namespace Xseries {
} // end namespace LTXC {
