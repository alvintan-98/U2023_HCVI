/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef _RESOURCE_ITEM_H_
#define _RESOURCE_ITEM_H_

#pragma once

/*! @file
 *
 *  ResourceItem exists for each HW addressable resource / pogo.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "testerbus/instrument/InstrumentInfo.h"
#include "ResourceId.h"
#include <set>
#include <map>

namespace LTXC
{
	namespace Core {
		class RegisterBus;
		class ResourceItem;
		typedef std::vector<ResourceItem *> ResourceItemList;

		class ResourceItem : public ResourceId {
		public:
			const std::string &getName() const { return _name; }
			virtual const InstrumentTypeInfo &getInstrTypeInfo() const { return _iInfo.getTypeInfo(); }
			virtual const InstrumentInfo   &getInstrInfo() const { return _iInfo;  }
			virtual Instrument            &getInstrument() const;
			virtual InstrumentBase   *currInstrumentBase() const;

			virtual int          getRsrcNum() const { return _rsrcNum; }
			virtual int  getInstrRelativeId() const;
			virtual int      getInstrTypeId() const { return _iInfo.getInstrTypeId(); }
			virtual int      getInstrItemId() const { return _iInfo.getInstrItemId(); }
			virtual int           getSlotId() const { return _iInfo.getSlotId(); }
			virtual int           getSiteId() const; // Returns user(TP) assigned siteId.

			// Direct access to the assigned RegisterBus.
			virtual RegisterBus &getRegisterBus() const { return _regBus; }

			virtual const std::set<std::string> &getAttribute(const std::string &token) const;
			virtual bool testAttribute(const std::string &token, const std::string &value) const {
				return (getAttribute(token).count(value) != 0); }

            ResourceItem(int rnum, const InstrumentInfo&, RegisterBus&);
            ResourceItem(int rnum, const InstrumentInfo&, RegisterBus&, AttributeMap&);

                protected:
			// Only the Instrument and sub-classed InstrRsrcItem can create / update.
			friend class Instrument;
			// Only the ResourceManager can set the resource Site and TypeId info.

			friend class ResourceManager;

			virtual ~ResourceItem();

			virtual void print(std::ostream &str) const;

			const int _rsrcNum; // Our assigned RsrcId cannot be changed once set.
			const InstrumentInfo &_iInfo; // InstrumentInfo of parent instrument.
			RegisterBus &_regBus; // Our assigned registerBus.

			// ResourceItem has non-const name since it takes on the user-defined 
			//  signal name at TP install time, controlled by the ResourceManager.
			std::string _name;
			int  _site;

			AttributeMap _atMap;

		private: // Disallow copying of any type.
			ResourceItem();
			ResourceItem(const ResourceItem&);
			ResourceItem &operator=(const ResourceItem&);
		};
	}
}

#endif
