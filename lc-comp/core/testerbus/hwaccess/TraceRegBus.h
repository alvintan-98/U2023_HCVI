#ifndef _CORE_TESTERBUS_REGBUSTRACER_H_
#define _CORE_TESTERBUS_REGBUSTRACER_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * RegBusTracer for tracing TesterBus activity.
 *  The tracer implements all the virtual methods of the baseClass, 
 *  logging information to the lib/AutoLod when each method is called
 *  and then passes the information on to the implemention RegisterBus.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "RegisterBus.h"
#include "cosmlib/string_util/PooledString.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus {

			class RegBusTracer : public RegisterBus {
				Cosmos::PooledString _busTag;
				RegisterBus &_regBus; // The real implementer.
				bool _traceOn;

				void traceCheck(Register&);

				// All access is via baseclass so all methods are private.
				bool isSimMode(); // SimMode handled since RegBus uses system default.
				std::string getName(bool) const;

				// Base-class handles wrapped pass-thru, except HW access which we trace.
				const RegisterBus &wrappedBus() const { return _regBus; }
				RegisterBus       &wrappedBus()       { return _regBus; }

				// Tracing methods:
				void setResource(const Resource&, Register&);
				void write(unsigned int hwaddr, unsigned int value);
				unsigned int read(unsigned int hwaddr);
				void write64(unsigned int hwaddr, Cosmos::ulong64);
				Cosmos::ulong64 read64(unsigned int hwaddr);

				HwStatus::TagPtr getTag(unsigned int usDly);
				HwStatus::ItemPtr getStatusItem(const std::string&);

				void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
				void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
				void dmaScatter(const ConstDmaScatterArray&);
				void dmaAccess (const DmaAccessBuffer&, Cosmos::ArrayOfInt&);
				void memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt&);
				void memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt&);

				DataSequencer* createDataSequencer();

				void tracerMark(const std::string&);
				unsigned int mapToHw(unsigned int funcC, RegException&, Register&, bool vflg);

			protected:
				// The TesterBus::BusManager can create / delete the RegBusTracer object.
				friend class BusManager;
				RegBusTracer(RegisterBus &regBus);
				virtual ~RegBusTracer() {}

				const Cosmos::PooledString &busTag() const { return _busTag; }

			private:			// disallow copies of any kind.
				RegBusTracer(const RegBusTracer&);
				RegBusTracer &operator=(const RegBusTracer&);
			};
		}
	}
}
#endif // _CORE_TESTERBUS_REGBUSTRACER_H_
