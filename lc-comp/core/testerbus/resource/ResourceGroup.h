/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef _RESOURCE_GROUP_H_
#define _RESOURCE_GROUP_H_

#pragma once

/*! @file
 *
 *  ResourceGroup object is a static-const object created for 
 *   "named" (user / instrument / ...) resource groupings.
 *
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "ResourceId.h"

namespace LTXC
{
	namespace Core {

		class ResourceGroup : public ResourceId {
		public:
			const std::string &getName() const { return _name; }
			virtual unsigned int getUpdCount() const { return _updCount; }

		protected:
			// The resource manager can create / update a Resource contents.
			friend class ResourceManager;

			ResourceGroup(const std::string &name);
			~ResourceGroup() {}

			virtual void print(std::ostream &str) const;

			const std::string _name;
			int _updCount;	// Update counter to determine if _rsrcMask has been changed.

		private: // Disallow copying of any type.
			ResourceGroup(const ResourceGroup &);
			ResourceGroup &operator = (const ResourceGroup &);
		};
	}
}

#endif
