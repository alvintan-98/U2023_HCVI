#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "instrument_generic/pci/PciDevice.h"
#include "cosmlib/thread_support/Mutex.h"

/*****************************************************************************
 * Claimable device used in the configuration of the Diamond PciFabric.
 * ONLY USED ON THE DIAMOND System:
 *  This is instantiated by the DmdConfigurator.cpp
 *  It is passed into the created instrument as the PciDevice.
 *  This object needs to manage whatever is needed for the 
 *   PciDevice that would by handled in the PciDevice / kernel 
 *   driver on other (DMDx) system types.
 *****************************************************************************/
namespace LTXC
{
	namespace Core { class RegisterBus; class HWContext; }
	namespace Diamond {

		class DmdPciDevice : public Core::PciDevice {
		public:
			typedef struct {
				int imaSlot;
				int parseIdx;
				struct {
					int bus;
					int slot;
					int func;
				} pci;
				struct {
					int ven;
					int dev;
				} id;
				struct {
					unsigned int addr;
					unsigned int size;
				} bar[6];
			} PciInfo;

			//---------------------------------------------------------------
			// Methods to refresh PCI programming after reset / powerOn.
			static void initPowerOnState(std::ofstream *fsav=0); // File given to open & truncate for save
			bool reloadPwrOnState(Core::HWContext&);
			void savePwrOnState(Core::HWContext&, std::ofstream&); // Trigger save of poweron conditions.

			//--------------------------------------------------------------
			DmdPciDevice(PciInfo &);
			virtual ~DmdPciDevice();

			bool isValid() const; // A valid Dmd instrument.

			unsigned int  getBus() const; // PCI BSF info.
			unsigned int getSlot() const;
			unsigned int getFunc() const;

			unsigned int getImaSlot() const; // TestHead / IMA slot #.

			unsigned int getVendorID() const;
			unsigned int getDeviceID() const;

			void updateId(unsigned int ven, unsigned int dev);

			Core::PciDevice::ConfigSpace &getConfigSpace();

			int   getBarSize(unsigned int idx);
			void *getBar(unsigned int idx);
			int   devIoctl(int ioCmd, unsigned int barId, void *ioArgs);

			//-----------------------------------------------------------
			// Stack based object to allocate/lock the DMA buffer.
			class DmaControl {
				DmdPciDevice &_dev;
				Core::RegisterBus &_bus;
				Cosmos::Mutex::Lock _lock;
				unsigned int _bufSize;
				unsigned int _mode;
				void *_dmaBuff; // User-space DMA buffer address.
			public:
				enum { DmaWr=1, DmaRd=2, BlkWr=5, BlkRd=6 };
				DmaControl(int mode, unsigned int reqSize,
							  DmdPciDevice&, Core::RegisterBus&);
				DmaControl(DmdPciDevice&, Core::RegisterBus&,
							  unsigned int lbusWindowAddr, unsigned int reqSize);
				~DmaControl();

				void        *dmaBuffAddr() { return _dmaBuff; }
				unsigned int dmaBuffSize() { return _bufSize; }

				void doMove(unsigned int size, unsigned int hwaddr);

			private: // 
				DmaControl(const DmaControl&);
				DmaControl &operator=(const DmaControl&);
			};

		private:
			//--------------------------------------------------------------
			class ConfigAccess : public Core::PciDevice::ConfigSpace {
				DmdPciDevice *_par;
				Cosmos::Mutex _mutex;
			public:
				ConfigAccess();
				~ConfigAccess();
				void setParent(DmdPciDevice&);
				void wr8 (unsigned int offs, unsigned char);
				void wr16(unsigned int offs, unsigned short);
				void wr32(unsigned int offs, unsigned int);
				unsigned char  rd8 (unsigned int);
				unsigned short rd16(unsigned int);
				unsigned int   rd32(unsigned int);
			private: // Disallow copying of any type.
				ConfigAccess(const ConfigAccess&);
				ConfigAccess &operator=(const ConfigAccess&);
			};
			//--------------------------------------------------------------

			PciInfo &_parms;
			bool _valid;

			ConfigAccess _cfgSpace;
			int   _fds[6];
			void *_barAddr[6];
			
			Cosmos::Mutex _dmaMutex;
			int _dmaFd;			// Handle for Dma buffer.
			void *_wdDma;

			int _getFD(unsigned int idx);
 			void *_initDmaBuff(unsigned int);
			void print(std::ostream&) const;

		private: // Disallow copies of any kind.
			DmdPciDevice(DmdPciDevice const &);
			DmdPciDevice &operator=(DmdPciDevice const &);
		};
	}
}
