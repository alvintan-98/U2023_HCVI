#ifndef _PHOENIX_XSYS_HUGE_RESOURCEITER_H_
#define _PHOENIX_XSYS_HUGE_RESOURCEITER_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  A Resource iterator by XSys-HugeBus format type: FMT0 to FMT2048
 *
*/
#include "testerbus/resource/ResourceIter.h" 

namespace LTXC
{
 	namespace Phoenix {

		class XSysHugeRsrcIter : public Core::ResourceIter {
		public:
			XSysHugeRsrcIter(const Core::Resource&, int cpixReg);
			XSysHugeRsrcIter(const XSysHugeRsrcIter&);
			~XSysHugeRsrcIter();

			// Copy assignment operator.
			XSysHugeRsrcIter &operator=(const XSysHugeRsrcIter&);

			// The RsrcId for the current iteration.
			const Core::ResourceId &getRsrcId() const;

			// Get full set of RsrcId's that are selected by resource / format
			void getIterRsrcIds(RsrcIdTbl&) const;

			XSysHugeRsrcIter operator+(int x) const { 
				XSysHugeRsrcIter tmp(*this); tmp+=x; return tmp; }
			bool atEnd() const { 
				return _firstRsrc < 0; }

			unsigned int numItems() const; // Return num items.
			
			// Fast access method.
			Core::RegisterBus *currRegisterBus() const;

			static void initialize(const Core::ResourceId&);
			typedef std::pair<const Core::ResourceItem*, Cosmos::BitMask> FormatIterElem;
			typedef std::vector<FormatIterElem> FormatIterTable;

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			const Core::Resource &_getResource();

			int _fmtSize;
			FormatIterTable::const_iterator _currInst;
			Cosmos::BitMask::iterator       _currRsrc;
		};
	}
}
#endif // _PHOENIX_XSYS_HUGE_RESOURCEITER_H_
