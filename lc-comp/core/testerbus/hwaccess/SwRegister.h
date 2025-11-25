#ifndef _CORE_TESTERBUS_SWREGISTER_H_
#define _CORE_TESTERBUS_SWREGISTER_H_
/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  SwRegister
 *
*/
/*
Acknowledgments: Concept derived to TesterBus area from Ltx SWR concept.
*/

#include <string>
#include "cosmlib/array/ArrayDefinitions.h"

namespace LTXC
{
	namespace Core {
		class Register;

		class SwRegister {
		public:
			SwRegister();
			virtual ~SwRegister();

			virtual std::string getName() const =0;

			virtual void write(Register&, unsigned int) = 0;
			virtual unsigned int read(Register&) = 0;
			virtual void write64(Register&, Cosmos::ulong64);
			virtual Cosmos::ulong64 read64(Register&);

			// Default is to convert these to Read/Writes.
			virtual void dmaWrite  (Register&, const Cosmos::ConstArrayOfInt&);
			virtual void dmaRead   (Register&,            Cosmos::ArrayOfInt&);

		private: // Disallow copying of any type.
			SwRegister(const SwRegister&);
			SwRegister &operator=(const SwRegister&);
		};
	}
}

#endif // _CORE_TESTERBUS_SWREGISTER_H_
