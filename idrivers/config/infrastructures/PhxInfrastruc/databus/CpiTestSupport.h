#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Helper class for the CPI controlled Register/MemHydrant test definition.
 *
*/
#include "instrument_generic/testsupport/TestHydrant.h"

namespace LTXC
{
	namespace Phoenix {
		namespace TestSupport {

			//-------------------------------------------------------------------
			// Basic per-instrument / per-segment RegRsrcIter providing the common 
			//  register resource iteration across non-resource based segBus's of 
			//  the instrument, using the given SegBus indexes.
			class SegBusRegRsrcIter : public Core::TestSupport::BaseRegRsrcIter {
				~SegBusRegRsrcIter() {}; // Only deletable by destroy method.
			public:				// Given list of applicable segments indexs (0,1,2,3,4,5).
				SegBusRegRsrcIter(const Core::InstrumentTypeInfo&, 
								  int a=0, int b=-1, int c=-1, int d=-1, int e=-1,int f=-1);
				const Core::ResourceItem &getNextItem(const Core::Resource&, const Core::ResourceItem&) const;
			private:
				const Core::InstrumentTypeInfo &_tInfo;
				std::vector<int> _segIds;

				// Disallow copies of any kind.
				SegBusRegRsrcIter(const SegBusRegRsrcIter&);
				SegBusRegRsrcIter &operator=(const SegBusRegRsrcIter&);
			};

			// Lfsr control register for CPIn LFSR support.
			class CpiLfsrHydCtrlReg : public Core::TestSupport::BaseHydControlReg {
				~CpiLfsrHydCtrlReg(); // Only deletable by destroy method.
			public:
				CpiLfsrHydCtrlReg(const Core::TestSupport::RegisterObj &dreg, 
								  const Core::TestSupport::RegisterObj &creg, unsigned int statMsk);
				bool isLfsr() const { return true; }
				unsigned int nextValue(unsigned int currVal) const;
				void initForTest(Core::Register&, unsigned int addr, bool) const;
				bool getErrorStatus(Core::Register&) const;
				unsigned int maxMemSize() const { return 0xffffffff; }
			private:
				const Core::TestSupport::RegisterObj _lfsrDat;
				const Core::TestSupport::RegisterObj _lfsrCsr;
				unsigned int _statusMsk;
				// Disallow copies of any kind.
				CpiLfsrHydCtrlReg(const CpiLfsrHydCtrlReg&);
				CpiLfsrHydCtrlReg &operator=(const CpiLfsrHydCtrlReg&);
			};
		}
	}
}
