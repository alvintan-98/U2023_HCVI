/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Base class for a generic PCI device.
 *
*/

#pragma once  // does not to work with 3rd party for nighthawk because include paths are on two different disk inode numbers (in build and in vobs) - need #ifndef header guard
#ifndef PCIDEVICE_H
#define PCIDEVICE_H

#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/instrument/InstrumentInfo.h"

namespace LTXC
{
	namespace Core {
		class HWContext;

		class PciDevice {
			friend std::ostream &operator<<(std::ostream&, const PciDevice&);
		public:
			typedef enum { 
				PCI_NoError         = 0x0000,
				PCI_InfoMessage     = 0x0001 | TesterBus::ErrorStatus::InfoMsg,
				PCI_WarnMessage     = 0x000a | TesterBus::ErrorStatus::WarnErr,
				PCI_FatalMessage    = 0x0004 | TesterBus::ErrorStatus::FatalErr,
				PCIE_CorrectableErr = 0x0001 | TesterBus::ErrorStatus::InfoMsg,
				PCIE_NonFatalErr    = 0x0002 | TesterBus::ErrorStatus::WarnErr,
				PCIE_FatalErr       = 0x0004 | TesterBus::ErrorStatus::FatalErr,
				PCIE_NonSupported   = 0x0008 | TesterBus::ErrorStatus::WarnErr,

                // Bits must be a shifted into position of TesterBus::ErrorStatus::CommErrMsk
				AssignedErrorBits   = 0x000f

			} ErrorMask;
			//--------------------------------------------------------------
			// Basic Pci Configuration space helper class
			//  Expected to be sub-classed for OS/Device driver 
			//   specific access to the device Config Space 
			class ConfigSpace {
				PciDevice *_parent;
				int _pcieOffs;
			public:
				ConfigSpace(PciDevice *p=0);
				virtual ~ConfigSpace();
				
				unsigned int getPcieOffset(); // Returns location of PCI-PCIe configuration data. 0 = NA.

				void setParent(PciDevice &dev) { _parent = &dev; }
				PciDevice &getDevice() const { return *_parent; }

				// Print Generic Config header info.
				virtual void displayConfig(std::ostream&, bool detail=false, const std::string &offs=""); 

				// Print Pcie specific info, on end of given line.
				virtual bool printPcie(std::ostream&, const std::string &offs="");

				// Check Bus error related status, clear if possible when requested.
				virtual ErrorMask hasError(std::string *msg=0, bool clear=false);
				virtual std::string &createMsg(std::string &msg, ErrorMask, bool isPCIe) const; // Returns updated, passed in string 
				virtual std::string &createPciStatMsg(std::string &msg, unsigned int rStat) const;

				// ConfigSpace access is validated upon access by the system.
				//  Exceptions are issued upon error.
				//  Addr of r/w16 is masked to be even.
				//  Addr of r/w32 is masked to be mod4.
				virtual void wr8 (unsigned int offs, unsigned char value) =0;
				virtual void wr16(unsigned int offs, unsigned short value) =0;
				virtual void wr32(unsigned int offs, unsigned int value) =0;
				virtual unsigned char  rd8 (unsigned int offs) =0;
				virtual unsigned short rd16(unsigned int offs) =0;
				virtual unsigned int   rd32(unsigned int offs) =0;

			private: // Disallow copying of any type.
				ConfigSpace(const ConfigSpace&);
				ConfigSpace &operator=(const ConfigSpace&);
			};

			//-------------------------------------------------
			// Simple wrapper of a BarSpace mapped config area.
			class MappedConfig : public ConfigSpace {
				void *_baseAddr;
			public:
				MappedConfig(PciDevice&, void*);
				virtual ~MappedConfig();

				void wr8 (unsigned int offs, unsigned char value);
				void wr16(unsigned int offs, unsigned short value);
				void wr32(unsigned int offs, unsigned int value);
				unsigned char  rd8 (unsigned int offs);
				unsigned short rd16(unsigned int offs);
				unsigned int   rd32(unsigned int offs);

			private: // Disallow copying of any type.
				MappedConfig(const MappedConfig&);
				MappedConfig &operator=(const MappedConfig&);
			};

			//--------------------------------------------------------------
			//--------------------------------------------------------------
			// Helper class to invoke special access to testerbus components via a subclass
			class TokenAccess {
			public:
			        TokenAccess() {};
				virtual ~TokenAccess() {};
				virtual unsigned int push(Core::HWContext &hwc) = 0;
				virtual void pop(Core::HWContext &hwc, unsigned int) = 0;

			private: // Disallow copying of any type.
				TokenAccess(const TokenAccess&);
				TokenAccess &operator=(const TokenAccess&);
			};
			//--------------------------------------------------------------
			//--------------------------------------------------------------
			// Class to actually invoke a testerbus component via base PciDevice object using automatic variable
			class InvokeToken {
			        TokenAccess *_token;
				Core::HWContext &_hwc;
			        unsigned int _saveVal;
			public:
				InvokeToken(Core::HWContext&, const PciDevice&, const std::string &name);
				~InvokeToken();

			private: // Disallow copying of any type.
				InvokeToken(const InvokeToken&);
				InvokeToken &operator=(const InvokeToken&);
			};

			typedef std::map<const std::string, TokenAccess*> TokenAccessMap;

			//--------------------------------------------------------------
			//--------------------------------------------------------------
			// Basic BarSpace helper class
			//  Base class should support generic W/R access to Mem-mapped Bar space.
			class BarSpace {
				PciDevice &_parent;
				void *_baseAddr;
				unsigned int _size;

			public:
				BarSpace(PciDevice &par, void *barAddr, unsigned int memSize);
				virtual ~BarSpace();

				PciDevice &getDevice() const { return _parent; }

				bool isValid() { return (_size > 0); }
				// Addr of r/w16 is masked to be even.
				// Addr of r/w32 is masked to be mod4.
				virtual void wr8 (unsigned int offs, unsigned char  value);
				virtual void wr16(unsigned int offs, unsigned short value);
				virtual void wr32(unsigned int offs, unsigned int   value);
				virtual unsigned char  rd8 (unsigned int offs);
				virtual unsigned short rd16(unsigned int offs);
				virtual unsigned int   rd32(unsigned int offs);

			private: // Disallow copying of any type.
				BarSpace(const BarSpace&);
				BarSpace &operator=(const BarSpace&);
			};

			//--------------------------------------------------------------
			PciDevice(const InstrumentInfo&, const std::string&);
			virtual ~PciDevice();

			static PciDevice   &getNullDevice();
			static ConfigSpace &getNullConfig();

			virtual void updateInstrInfo(const Core::InstrumentInfo&, const std::string &name="");

			const InstrumentInfo &getInstrInfo() const;
			bool                  hasInstrInfo() const;
			const std::string         &getName() const { return _name; }
			bool isPcieDevice();

			// Flag to signal softErrs to be treated as warnings.
			static bool softErrIsWarning();

			virtual ErrorMask hasError(std::string *msg=0, bool clear=false);
			virtual void displayConfig(std::ostream&, bool detail=false, const std::string &offs=""); 

			virtual unsigned int getPciId() const { 
				return (getBus()<<12) + (getSlot()<<4) + getFunc(); }

			virtual unsigned int  getBus() const { return 0; }
			virtual unsigned int getSlot() const { return 0; }
			virtual unsigned int getFunc() const { return 0; }
			virtual unsigned int getSBus() const { return 0; }

			virtual unsigned int getVendorID() const { return 0; }
			virtual unsigned int getDeviceID() const { return 0; }

			virtual ConfigSpace &getConfigSpace() =0;

			virtual void          *getBar(unsigned int idx) = 0;
			virtual int        getBarSize(unsigned int idx) = 0;
			virtual BarSpace &getBarSpace(unsigned int idx=0);
			virtual int devIoctl(int ioCmd, unsigned int idx, void *ioArgs) = 0;

			// Update ID info for sim mode (optionally provided).
			virtual void updateId(unsigned int venId, unsigned int devId) {}

			virtual bool reloadPwrOnState(HWContext&) { return false; } // Return true if restored. 

			void registerAccessToken(const std::string, TokenAccess*); // Register special access token with generic PciDevice
			TokenAccess *findAccessToken(const std::string&) const; // Find the special access object by its name

		protected:
			virtual void print(std::ostream&) const;

		private:
			const Core::InstrumentInfo *_iInfo;
			std::string _name;
			std::vector<BarSpace*> _bars;
			TokenAccessMap _tokenAccess; // Container for registered tokens

			// Disallow copying of any type.
			PciDevice(const PciDevice&);
			PciDevice &operator=(const PciDevice&);
		};

		//-----------------------------------------------------------
		// Standalone RegisterBus wrapper of a PciDevice::ConfigSpace
		class PciConfigBus : public RegisterBus {
			PciDevice &_pciDev;
			const std::string _name;
		public:
			PciConfigBus(PciDevice&, const std::string&);
			~PciConfigBus();

			std::string getName(bool fullPath=true) const;
			int getBaseRsrc() const;

			void setResource(const Resource&, Register&);
			void write  (unsigned int hwaddr, unsigned int value);
			unsigned int read(unsigned int hwaddr);

			HwStatus::TagPtr getTag(unsigned int usDly);
			unsigned int mapToHw(unsigned int, RegisterBus::RegException&, Register&, bool);

		private: // Disallow copying of any type.
			PciConfigBus(const PciConfigBus&);
			PciConfigBus &operator=(const PciConfigBus&);
		};
		//-----------------------------------------------------------
		// Standalone RegisterBus wrapper of a PciDevice::BarSpace
		class PciRegBusWrapper : public Core::RegisterBus {
			Core::PciDevice &_pciDev;
			const std::string _name;
			void *_memMap;
			int _addrMask;

		public:
			PciRegBusWrapper(Core::PciDevice&, int barId, const std::string &n="");
			~PciRegBusWrapper();

			std::string getName(bool fullPath=true) const;
			int getBaseRsrc() const;

			void setResource(const Core::Resource&, Core::Register&);
			void write  (unsigned int hwaddr, unsigned int value);
			unsigned int read(unsigned int hwaddr);

			Core::HwStatus::TagPtr getTag(unsigned int usDly);
			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

		private: // Disallow copying of any type.
			PciRegBusWrapper(const PciRegBusWrapper&);
			PciRegBusWrapper &operator=(const PciRegBusWrapper&);
		};
		//-----------------------------------------------------------
	}
}

#endif //PCIDEVICE_H
