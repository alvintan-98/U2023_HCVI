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
 *  SiteHelper is a runtime dynamic stack object.
 *   The object will NOT function correctly if created in a heap object.
 *   The object captures the siteMask in place at the point of creation
 *    and will restore this whenever the object is destructed (and the site 
 *    mask was changed by this object.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "testerbus/manager/TesterItf.h"

namespace LTXC
{
	namespace Core {
		class Resource;

		class SiteHelper : public TesterBus::TesterItf {

			Cosmos::BitMask _initialSites;
			bool _changed;

		public:
			SiteHelper();
			SiteHelper(const Cosmos::BitMask &newMask, bool doRestore=true);
			~SiteHelper();

			void restoreInitialSites();
			void changeSites(const Cosmos::BitMask &newMask);
			void enableAllSelectedHwStateSites(const Resource &rsrc);
			void enableAllLoadedSites();

		private: // Disallow copies of any.
			SiteHelper (const SiteHelper&);
			SiteHelper &operator=(const SiteHelper&);
		};
    }
}

