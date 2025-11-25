#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Helper class for the 16 bit module controlled LFSR test definition.
 *
*/
#include "instrument_generic/testsupport/TestHydrant.h"

namespace LTXC
{
	namespace Phoenix {
		namespace TestSupport {

			// Lfsr control register for 16 bit module LFSR support.
			class ModLfsr16HydCtrlReg : public Core::TestSupport::BaseHydControlReg {
				~ModLfsr16HydCtrlReg(); // Only deletable by destroy method.
			public:
				ModLfsr16HydCtrlReg(const Core::TestSupport::RegisterObj &dreg, 
								  const Core::TestSupport::RegisterObj &creg, unsigned int statMsk);
				bool isLfsr() const { return true; }
				unsigned int nextValue(unsigned int currVal) const;
				void initForTest(Core::Register&, unsigned int addr, bool) const;
				bool getErrorStatus(Core::Register&) const;
				unsigned int maxMemSize() const { return 0xffff; }
			private:
				const Core::TestSupport::RegisterObj _lfsrDat;
				const Core::TestSupport::RegisterObj _lfsrCsr;
				unsigned int _statusMsk;
				// Disallow copies of any kind.
				ModLfsr16HydCtrlReg(const ModLfsr16HydCtrlReg&);
				ModLfsr16HydCtrlReg &operator=(const ModLfsr16HydCtrlReg&);
			};
		}
	}
}
