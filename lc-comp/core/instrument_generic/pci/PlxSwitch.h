/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *   PLX switch base class supporting the common interface used 
 *    on the PLX 86xx (and probably 87xx) family of switches.
 * 
*/

#pragma once

#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/jtag/JTagDevice.h"
#include "PlxRegisterBus.h"

namespace LTXC
{
	namespace Core {

		class PlxSwitch {
			friend std::ostream &operator<<(std::ostream&, const PlxSwitch&);
		public:
			//--------------------------------------
			class CfgEeprom : public HwEeprom {
				PlxSwitch &_parent;

				void _init(Register&);
				unsigned int _cmdWait(Register&);
				unsigned int _waitReady(Register&);
				
			protected:
				virtual int eRead (HWContext&, int addr, unsigned char data[], int size);
				virtual int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool,bool);

			public:
				CfgEeprom(const InstrumentInfo&, int size, PlxSwitch&);
				virtual ~CfgEeprom();

				bool hasError(HWContext&, std::string *s=0);

			private: // Disallow copies of any kind.
				CfgEeprom(const CfgEeprom&);
				CfgEeprom &operator=(const CfgEeprom&);
			};

			//--------------------------------------
			PlxSwitch(PciDevice *pci=0);
			virtual ~PlxSwitch();

			virtual void updateDevice(PciDevice &p);
			bool hasDevice() const { return _pci != 0; }

			virtual const std::string &typeName() const;
			virtual const std::string &getName() const;

			PciDevice &getPci() const;
			RegisterBus &getRegisterBus(); // Possibly shadowed bus.
			void setRegisterBusName(const std::string&);
			virtual int getCfgSpaceOffset(PciDevice &pci) const; // >= 0 is offset in RegBus to Pci CfgSpace for device.

			virtual int findConnectedPort(PciDevice &pci); // <0 indicates not directly connected.

			virtual unsigned int  getPortLinkCap(HWContext&, int port);
			virtual unsigned int getPortLinkStat(HWContext&, int port);
			virtual double      getPortLinkSpeed(HWContext&, int port);

			typedef std::map<int,int> PortDataTable; // Table [Port#]  = Width;
            typedef std::map<int,Cosmos::BitMask> PortSpeeds; // Table [GenSpeed] = ports.
			const PortDataTable &getConfigPorts() const;
			virtual void getActivePorts(PortDataTable &active, PortSpeeds &speeds) const;
			virtual PciDevice::ErrorMask hasError(std::string *msg, PortDataTable *pStat, bool clear) const;
			virtual PciDevice::ErrorMask hasError(std::string *msg=0, bool clear=false) const { return hasError(msg, 0, clear); }
			virtual void displayConfig(std::ostream&, bool detail=false, const std::string &offs="") const;

		protected:
			PortDataTable _portConfig;
			Cosmos::Mutex _eepGpioMutex;

			typedef std::map<int, int> PortMap;  // PortMAP [pciBus#] = switch.port#
			PortMap _portMap;

			virtual void _determineConfig();

		private:
			PciDevice *_pci;

			PlxRegisterBus *_plxBus;
			RegisterBus *_regBus; // Possibly shadowed bus.

			// Disallow copying of any type.
			PlxSwitch(const PlxSwitch&);
			PlxSwitch &operator=(const PlxSwitch&);
		};
	}
}
