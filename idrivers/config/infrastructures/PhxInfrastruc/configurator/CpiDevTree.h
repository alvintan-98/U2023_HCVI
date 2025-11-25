/*************************************************************************\
* (c) Copyright 2011-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  <Singleton> CPI (Common Phoenix Interface) Pci Device Tree.
 *
 *   Provides first-contact point to the CPI device driver interface.
 *   Provides a common spot to maintain sorted CPI device trees for:
 *     1. DMDx-System CPI Devices within the THCTL PCIe fabric.
 *     2. Independent CPI devices connected to the CPU.
 *
 *   Internally the interface handles the two types of Linux CPI drivers.
 *     /dev/phoenixItf = DmdX (Phoenix) system usage, CPI type 1/2 from above.
 *     /dev/ltxcCpi = non-Phoenix system usage, CPI type 2 only (for Xseries / Dmd system usage)
 *
 *   This object is lives on all systems types, via its access in the configuration process.
 *
*/
#pragma once
#include "phoenixItf_ioctl.h"
#include "ClaimableDevice.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiDevTree {
		public:
		    CpiDevTree();  // A singleton object, throws exception if created otherwise.
		    ~CpiDevTree();

		    static CpiDevTree &Reference(); // Access to singleton object.
		    static void dumpPciInfo(PHX_ENUM_LIST &info, std::ostream &log, const std::string &name);

		    bool hasDriver() const { return _driverFD >= 0; }
		    bool isSystemDriver() const { return _isSysDriver; }
			const std::string &getDriverBaseName() const;

			const ClaimablePciDevice::PciMap &getSystemMap();
			const ClaimablePciDevice::PciMap &getIndependentMap();
			const ClaimablePciDevice::PciMap &getStepBus3Map();

			typedef std::map<int, const Core::InstrumentId*> SimIDTable; // Helper table for simSetup.

            enum MapType { SysMap, IndMap, SB3Map };
			void stuffSimPciInfo(PHX_ENUM_LIST&, enum MapType); // Stuff info for sim mode.

		    void *getUserMappedMirrorBaseAddr() const { return _mirrorBase; }

		private:
			void _init();

			bool _initialized;
			bool _isSysDriver; // True if phoenixItf (PhxSystem) driver exists.
		    int  _driverFD;    // File descriptor for generic Phoenix kernel driver.
		    void *_mirrorBase; // The mirrored data space all instruments are tied to by the kernel driver.
			ClaimablePciDevice::PciMap _sysMap;
			ClaimablePciDevice::PciMap _indMap;
			ClaimablePciDevice::PciMap _sb3Map;

		private: //< Disallowed copies of any type.
		    CpiDevTree(const CpiDevTree&);
		    CpiDevTree &operator=(const CpiDevTree&);
		};
	}
}
