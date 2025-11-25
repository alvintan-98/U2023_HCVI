/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * JTag(bus)Master is a manager mechanism for a hardware interface instance. 
 *   Supports multiple ports, with each port support a multi-device chains.
 *   Each master contains a Mutex to assure the interface can be 
 *    locked by the JTagAccess object for each usage session.
 *   
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "testerbus/instrument/InstrumentInfo.h"
#include "JTagDevice.h"

namespace LTXC
{
	namespace Core {
		namespace JTagFlags {	// Properties types used by JTag control.
			const static char * const DebugEnable = "JTagMasterDebugEnableFlag";
		}

		class JTagMaster {
			friend std::ostream &operator<<(std::ostream&, const JTagMaster&);
		public:
			JTagMaster(const InstrumentInfo &iInfo, const std::string &name, Cosmos::Mutex&);
			virtual ~JTagMaster();

			void registerPort  (JTagPort*); 
			void registerDevice(JTagDevice*);

			const std::string         &getName() const { return _name; }
			const InstrumentInfo &getInstrInfo() const { return _iInfo; }
			int                getSegmentId() const { return _segId; }
			bool                    isValid() const { return _validated; }
			Cosmos::Mutex         &getMutex()       { return _masterMutex; }

			bool              isValid(JTagPort*) const;
			const JTagChain &getChain(JTagPort&) const;

			int           getMaxSpeed(JTagPort&) const;
			void setPortIndependentMaxSpeed(JTagPort&, int);

			// All objects created/registered, configure tables with no HW interaction.
			void configure();

			// HW access available, validate config-info matches hardware setup.
			virtual void validatePorts(HWContext&);

			void updateDevInfo(HWContext&, JTagDevice&);
			void scanDevIStat (HWContext&, JTagDeviceList&);

			virtual void displayConfig(HWContext&, std::ostream&, 
									   ConfigDisplay::Flags flags = ConfigDisplay::Normal,
									   std::string offs = "") const;

			bool runChainDiag(Core::HWContext&, JTagPort*);

			typedef struct _cSize {
				int numDevs; // Number of devices in chain.
				int instLen; // Number of bits in Instruction words.
			_cSize(int n=0, int l=0): numDevs(n), instLen(l) {}
			} ChainSize;
			ChainSize scanVisible(HWContext&, JTagPort&);

		protected:
			class ChainInfo {
			public:
				ChainInfo();
				ChainInfo(const ChainInfo &);
				ChainInfo &operator=(const ChainInfo &);
				~ChainInfo() {}

				const JTagChain &getChain() const { return _chain; }
				int  getInstrLen()   const { return _iLen;   }
				int  getHiddenLen()  const { return _hLen;  }
				int  getNumDevices() const { return _nDevs; }
				int  getHiddenDevs() const { return _hDevs; }
				int  getIndepSpeed() const { return _iSpeed; }
				bool isValidated()   const { return _valid;  }

				void addDevice(JTagDevice *dev);
				void countDevices();
				void clearHiddenDevs();
				void setIndependentSpeed(int speed);
				void setInstrLen(int iLen, int hLen, int measLen, int measDev);

				void output(std::ostream &str, bool pValid, const std::string &offs) const;

			private:
				JTagChain _chain;
				short     _iLen;
				short     _nDevs;
				short     _hLen;
				short     _hDevs;
				short     _mLen;
				short     _mDevs;
                int      _iSpeed; // 0 indicates speed is common to master.
				bool      _valid;
			};
			typedef std::map <JTagPort*, ChainInfo> PortChainMap;

			int findFirstZero(unsigned char *data, int numBits);
			virtual int  determineDeviceTypes(HWContext&, JTagPort&, ChainInfo&);

			const InstrumentInfo &_iInfo; // Parent instrument slot register info.
			int             _segId;
			std::string     _name;
			bool            _validated;
			short           _maxInstLength;
			PortChainMap    _portTbl;
			int             _numPorts;
			int             _numDevices;
			int             _hiddenDevices;
			Cosmos::Mutex  &_masterMutex;

			// Special mode to ignore JTag status and assume chains are OK
			//  and devices are programmed correctly.  Used for HW debug of
			//  a configured system with the JTag cable connected to a board
			//  for running chip-scope or some other external JTag debug tools.
			bool         _simDbgMode;

			// Transfer speed, must account for slowest device on master.
			int _maxSpeed; // Includes state transitions also.

		private: // Disallow copies of any kind.
			JTagMaster(const JTagMaster&);
			JTagMaster &operator=(const JTagMaster&);
		};
	}
}

