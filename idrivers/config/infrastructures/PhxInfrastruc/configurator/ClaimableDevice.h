#ifndef _PHOENIX_PCI_CLAIMABLEDEVICE_H_
#define _PHOENIX_PCI_CLAIMABLEDEVICE_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "instrument_generic/pci/PciDevice.h"

/*****************************************************************************
 * Claimable device used in the configuration of the Phoenix PciFabric.
 *  Wraps the Phoenix driver PHX_ENUM_PARMS with a structure.
 *****************************************************************************/
struct _PHX_ENUM_PARMS;

namespace LTXC
{
	namespace Phoenix {

		class ClaimablePciDevice : public Core::PciDevice {
			//--------------------------------------------------------------
			class PhxConfig : public Core::PciDevice::ConfigSpace {
				int _fd;
			public:
				PhxConfig(): _fd(-1) {}
				~PhxConfig() {}
				void setFd(int fd) { _fd = fd; }
				void wr8 (unsigned int offs, unsigned char);
				void wr16(unsigned int offs, unsigned short);
				void wr32(unsigned int offs, unsigned int);
				unsigned char  rd8 (unsigned int);
				unsigned short rd16(unsigned int);
				unsigned int   rd32(unsigned int);
			private: // Disallow copying of any type.
				PhxConfig(const PhxConfig&);
				PhxConfig &operator=(const PhxConfig&);
			};
			//--------------------------------------------------------------

			unsigned int _vdId;  // ven/devId;
			unsigned int _busId; // pbus/sbus/bus/slot/func;

			bool _claimed;

			void *_mirrorBase;
			int _type;
			PhxConfig _cfgSpace;
			int _numBars;
			int _fds[6];
			void *_barAddr[6];
			unsigned int _barSize[6];
			unsigned int _mirOffs[6];
			std::string  _devName[6];
			
			int _getFD(unsigned int idx);

			void print(std::ostream&) const;

		public:
			ClaimablePciDevice(struct _PHX_ENUM_PARMS&, void*);
			virtual ~ClaimablePciDevice();

			// map[PciDevice::getDevId()] = dev*;
			typedef std::map<int, ClaimablePciDevice*> PciMap;

			bool isClaimed() const;
			ClaimablePciDevice *claim();
			virtual void clearClaim();

			typedef enum {
				NoopDev   =0,    CPInDevice=0x01, CPIdDevice=0x02, CPIxDevice=0x04,
				CpiDevice =0x07, BridgeDev =0x08, GenSwitch =0x10, 
				SwitchDev =0x270, ImaSwitch =0x20, SlotSwitch=0x40, Ima2Switch =0x60,
				DiamInstr =0x80, UsbDev=0x100,
				VtapSwitch = 0x200,
				StepBus3CPI =0x404,
                                Slot2Switch = 0x800,
				MiscDev   =0x8000
			} DeviceType;
			bool       isValid() const { return _type != NoopDev; }
			DeviceType getType() const { return (DeviceType) _type; }
			const char *typeName() const;
			bool         isCPI() const { return (_type & CpiDevice) != 0; }
			bool      isSwitch() const { return (_type & SwitchDev) != 0; }
			bool      isBridge() const { return _type == BridgeDev; }
			bool      isVtap() const { return _type == VtapSwitch; }

			unsigned int  getBus() const;
			unsigned int getSlot() const;
			unsigned int getFunc() const;
			unsigned int getPBus() const;
			unsigned int getSBus() const;

			unsigned int getVendorID() const;
			unsigned int getDeviceID() const;
			unsigned int getNumBars()  const;

			bool reloadPwrOnState(Core::HWContext&);

			void updateId(unsigned int ven, unsigned int dev);

			Core::PciDevice::ConfigSpace &getConfigSpace();

			int getBarSize(unsigned int idx);
			void *getBar(unsigned int idx);
			int devIoctl(int ioCmd, unsigned int segId, void *ioArgs);
			Cosmos::ulong64 *getMirroredAddr(unsigned int segId) const;

			// Interface to trigger kernel driver to reload PCI settings after a TestHead power cycle.
			static const std::string &getDriverDevName();
		    static void refreshDriver();

			// Used for sim mode
			static void fillParms(struct _PHX_ENUM_PARMS*, DeviceType, int pciId=0, bool abar=false, int nativeId=0);
			void setBarSize(unsigned int idx, unsigned int size); // For sim to set size.

			ClaimablePciDevice(const ClaimablePciDevice&) = delete; // No copies
			ClaimablePciDevice &operator=(const ClaimablePciDevice&) = delete; // No assignment
		};
	}
}
#endif // _PHOENIX_PCI_CLAIMABLEDEVICE_H_
