/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * @class Sapphire::hw::driver::config::JTagDev[ice]Chain
 *
 * JTagDeviceChain information.
 *
 *   A JTag device chain, looks like a JTagDevice to the the outside 
 *   world.  It's main purpose is to allow JTag programming of multiple
 *   devices from a single JTag SVF file.  This is used for THIF and CPUIF
 *   Fpga's that are EEprom loaded at power-on time.
 *
 *   NOTE:: All devices given in chain must be on the same port, 
 *          in consequtive HW chain order.  Also, there must be more
 *          that 1 JTagDevice in chain.
 *       Otherwise raise exception.
 *
 *   This device itself should not be given to the JTagMaster as the
 *   master needs to know each individual device.  The JTagMaster will
 *   issue an exception if it is given or see's a JTagDevChain, where
 *   it expects to see a true JTagDevice.
 *
 *   All other objects that accept a JTagDevice can accept this object.
 *
 * ** Like the other JTag device objects, this JTag access is not thread
 *    safe and must only be used from one thread at any point in time.
 * ** NOT thread safe for modification across threads.
 *
 *   
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "JTagDevice.h"
#include <vector>

namespace LTXC
{
	namespace Core { 

		class JTagDevChain : public JTagDevBase {
		public:
			//---------------------------------------------------------------
			// General purpose runtime creation.  JTag devices are simply
			//  referenced and not destroyed on JTagDevChain destruction.
			JTagDevChain(const JTagChain&);
			~JTagDevChain();

			void updateInfo(HWContext&);
			bool isValid() const;
			bool isProgrammed() const;
			bool isCompatible(const JTagDevBase*) const;

			JTagMaster        &master()  const { return _chain[0]->master();   }
			JTagPort          &port()    const { return _chain[0]->port();     }
			const std::string &getName() const { return _name;                 }
			unsigned int devId()         const { return _chain[0]->devId();    }
			unsigned int userCode()      const { return _chain[0]->userCode(); }
			unsigned int getInstLen()    const;
			unsigned int getPadHir()     const;
			unsigned int getPadHdr()     const;
			unsigned int getPadTir()     const;
			unsigned int getPadTdr()     const;
			int          getChainIndex() const { return _chain[0]->getChainIndex(); }
			bool         isDangling()    const;
			unsigned int iStatus()       const;
			unsigned int getNumDev()     const { return _chain.size(); }
			JTagDevice *getDevN(unsigned int);

			void setPadHir(unsigned int n) { _padHir = n; }
			void setPadHdr(unsigned int n) { _padHdr = n; }
			void setPadTir(unsigned int n) { _padTir = n; }
			void setPadTdr(unsigned int n) { _padTdr = n; }

		private:
			void print(std::ostream &str)    const;

			void _validateList();
			void _setChainInfo();

			std::string _name;
			JTagChain   _chain;

			unsigned int _padHir;
			unsigned int _padHdr;
			unsigned int _padTir;
			unsigned int _padTdr;

			//----Disallow copies of any kind
			JTagDevChain(const JTagDevChain&);
			JTagDevChain &operator=(const JTagDevChain&);
		};
	}
}

