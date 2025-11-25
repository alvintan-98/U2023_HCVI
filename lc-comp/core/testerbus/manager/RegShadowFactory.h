#ifndef _CORE_TESTERBUS_REGSHADOWFACTORY_H_
#define _CORE_TESTERBUS_REGSHADOWFACTORY_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Register Shadow factory interface.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "TesterItf.h"

namespace LTXC
{
	namespace Core {
		class RegisterBus;

		namespace TesterBus {

			class RegShadowFactory : public TesterItf {
			public:
				virtual RegisterBus *newShadow(RegisterBus&) = 0;
				virtual void cleanupShadows(RegisterBus &prim, RegisterBus*) = 0;
				virtual void nest(RegShadowFactory*) = 0;
				virtual void updateConfig() = 0;
			protected: // Only creatable by sub-class methods.

				void installRegShadow();

				RegShadowFactory() {};
				virtual ~RegShadowFactory() {};

			private: // Disallow copying of any type
				RegShadowFactory(const RegShadowFactory&);
				RegShadowFactory &operator=(const RegShadowFactory&);
			};
		}
	}
}
#endif // _CORE_TESTERBUS_REGSHADOWFACTORY_H_
