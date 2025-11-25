/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * JTagDeviceBase class information.
 *
 * Providing a common base class method for the JTagDevice object and
 * load-access JTagDevChain object.
 *
 *   
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include <ostream>

namespace LTXC {
	namespace Core {
		class HWContext;
		class JTagPort;
		class JTagMaster;
		class JTagDevice;

		class JTagDevBase {
			friend std::ostream &operator<<(std::ostream&, const JTagDevBase&);
		public:
			JTagDevBase() {}
			virtual ~JTagDevBase() {}

			virtual void updateInfo(HWContext&) = 0;
			virtual bool isValid()      const = 0;
			virtual bool isProgrammed() const = 0;
			virtual bool isCompatible(const JTagDevBase*) const = 0;

			virtual JTagMaster        &master()  const = 0;
			virtual JTagPort          &port()    const = 0;
			virtual std::string const &getName() const = 0;
			virtual unsigned int devId()         const = 0;
			virtual unsigned int userCode()      const = 0;
			virtual unsigned int getInstLen()    const = 0;
			virtual unsigned int getPadHir()     const = 0;
			virtual unsigned int getPadHdr()     const = 0;
			virtual unsigned int getPadTir()     const = 0;
			virtual unsigned int getPadTdr()     const = 0;
			virtual int          getChainIndex() const = 0;
			virtual bool         isDangling()    const = 0;
			virtual unsigned int iStatus()       const = 0;
			virtual unsigned int getNumDev()     const = 0;
			virtual JTagDevice  *getDevN(unsigned int) = 0;

			virtual void setPadHir(unsigned int) = 0;
			virtual void setPadHdr(unsigned int) = 0;
			virtual void setPadTir(unsigned int) = 0;
			virtual void setPadTdr(unsigned int) = 0;

		protected:
			virtual void print(std::ostream    &str) const = 0;

		private: // Disallow copies of any kind.
			JTagDevBase(const JTagDevBase&);
			JTagDevBase &operator=(const JTagDevBase&);
		};
	}
}

