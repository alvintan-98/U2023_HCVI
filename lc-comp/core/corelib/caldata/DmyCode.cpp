/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/* 
 This is dummy stub simply to provide something for the Solaris build to
  have in the CoreLib to satisy the nightly build.
*/
#include "cosmlib/numeric/AccumValues.h" 
#include <ostream>

namespace {						// Local (static) private data.
	bool _initialized(false);

	class CoreLibInitializer {
		LTXC::Cosmos::AccumValues _dmyCosmLibRef;
	public:
		CoreLibInitializer():
			_dmyCosmLibRef("Abcdef")
		{
			_initialized = true;
		}

		~CoreLibInitializer() {
		}
	private:
		CoreLibInitializer(const CoreLibInitializer&);
		CoreLibInitializer &operator=(const CoreLibInitializer&);
	};

	CoreLibInitializer _libInit; // Static creation causes execution.  
}
