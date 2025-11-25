/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "JTagAccess.h"

namespace LTXC
{
	namespace Core {
		class HWContext;
		class JTagMaster;
		class JTagDevice;

		class JTagPort {
			friend std::ostream &operator<<(std::ostream&, const JTagPort&);
		public:
			JTagPort(JTagMaster &jTagMaster, int id, const std::string &name);
			virtual ~JTagPort();

			Cosmos::Mutex &getMutex();

			void registerDevice(JTagDevice*);
			bool isValid();

			void scan (HWContext&, int headBits, int tailBits, 
					   int numBits, const unsigned char *wData, unsigned char *rData);
			bool state(HWContext&, JTagAccess::State from, JTagAccess::State to);

			const std::string &name()   const { return _name;     }
			JTagMaster        &master() const { return _myMaster; }
			int                id()     const { return _id; }

			// The following two methods are for parallel load support from a single write.
			//  Default is no parallel.  Init will issue an exception if more than 1 device is in list.
			virtual bool isCompatible(JTagPort *other) const { return false; } // Default is no parallel support.
			virtual bool init(HWContext&, JTagDeviceList&); // For <=1 device do: init(hwc); otherwise exception.

			virtual int init(HWContext&) = 0; // Returns MHz speed capability.
			virtual void disable(HWContext&) {}
			virtual bool hasError(HWContext&, std::string *str=0) { return false; }

			virtual void write(HWContext&, unsigned int data, bool fastFlg=false) = 0;
			virtual unsigned int read(HWContext&, int numBits) const = 0;
			virtual void blockWrite(HWContext&, const Cosmos::ConstArrayOfInt&);
			virtual int setSpeed(HWContext&, int speedMhz) { return 0; }

		protected:
			void registerPort();

			const std::string _name;
			const int         _id;
			JTagMaster       &_myMaster;

		private: // Disallow copies of any kind
			JTagPort(const JTagPort&);
			JTagPort &operator=(const JTagPort&);
		};
	}
}

