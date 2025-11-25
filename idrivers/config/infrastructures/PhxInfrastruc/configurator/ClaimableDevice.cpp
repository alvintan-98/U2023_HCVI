/*************************************************************************\
* (c) Copyright 2020-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "ClaimableDevice.h" // Assure can compile standalone.
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/pci/PlxSwitch.h"
#include "phoenixItf_ioctl.h"
#include <linux/ioctl.h>

#include <iomanip>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <errno.h>

using namespace LTXC;
using Phoenix::ClaimablePciDevice;

namespace {
	// Name of the Phoenix kernel device driver.
	const std::string _phxDevName("/dev/phoenixItf");
        unsigned int parSwitch(0);
	enum { 
		PAGE_SIZE  = 0x1000, // 4K byte pages

		PCIBAR0_CFGADDR = 0x10,

		LTXC_VenID = 0x1830,
		PLX_VenID  = 0x10b5,
		BROADCOM_VenID  = 0x1000,
		TI_VenID = 0x104c,

		CPIn_DevID = 0x8000,
		CPId_DevID = 0x8001,
		CPIx_DevID = 0x8002,
		CPIq_DevID = 0x8003,
		CPIv_DevID = 0x8004,
		SB3_DevID  = 0x8005,		
		LTXC_DFA_Base = 0x9034,  // DFA (Data Fast Access device. Do not claim

		Ti7320_DevID  = 0x8241, // TI USB device
		Plx9656_DevID  = 0x9656, // DiamInstr
		Plx8112_DevID  = 0x8112, // BridgeDev type
		Plx8664_DevID  = 0x8664, // Switch, link width read to determine type
		Plx8664I_SimID = 0x8666, // Sim mode ImaSwitch type
		Plx8664S_SimID = 0x8665, //      "   SlotSwitch type
		PlxG2Switch_ID = 0x8600, // Gen2Switch type
		PlxG3Switch_ID = 0x8700,  // Gen3Switch type
		Plx8734_SimID  = 0x8734, //      "   SlotSwitch type
		Plx8724_DevID  = 0x8724,
		BcomG4Switch_DevID = 0xC010, // Broadcom non-secure G4 Switch
		BcomG5Switch_DevID = 0xC030, // Broadcom non-secure G5 Switch
        BcomG4_48ChipID = 0xa048, // Gen4/5 Lane count shows up in SubSystem ID
        BcomG4_96ChipID = 0xa096
	};
	//--------------------------------------------------------------
	Cosmos::ulong64 _emptyStatus;

	unsigned int _getPhysicalBar(Core::PciDevice::ConfigSpace &cfg, int barId) {
		if ((barId < 0) || (barId > 5)) return 0;
		return cfg.rd32(PCIBAR0_CFGADDR + barId * 4);
	}
}

//----------------------------------------------------------------------------------- 
const std::string &ClaimablePciDevice::getDriverDevName() 
{
	return _phxDevName;
}

// Simply open the driver which will force it to check if the PCIe fabric needs to be re-initialized due to power cycle
void ClaimablePciDevice::refreshDriver() 
{
	int tmpFD = open(getDriverDevName().c_str(), O_RDWR);
	if (tmpFD >= 0)
		close(tmpFD);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
ClaimablePciDevice::ClaimablePciDevice(struct _PHX_ENUM_PARMS &p, void *b):
	PciDevice(Core::InstrumentInfo::getNullInfo(), "NullClaimablePciDevice"),
	_vdId(((p.vendorID & 0xffff) << 16) | (p.deviceID & 0xffff)),
	_busId(((p.pbus&0xff)<<24) | ((p.sbus&0xff)<<16) | ((p.bus&0xff)<<8) | ((p.slot&0x1f)<<3) | (p.function&0x7)),
	_claimed(false), _mirrorBase(b), _type(MiscDev),
	_numBars(0) // Do not set numBars until data filled in.
{
	for(int i(0); i < 6; ++i) {
		_barAddr[i] = 0;		// 0 indicates mapping was not tried.
		_barSize[i] = p.barSize[i];
		_mirOffs[i] = p.statusIndex[i];
		_devName[i] = p.devName[i];
		_fds[i]     = _devName[i].empty() ? -2 : -3; // -2 == No Device, -3 == Real-NotOpened yet
	}
	_numBars = p.numBars;

	if (p.vendorID == LTXC_VenID) {
		if      (p.deviceID == CPId_DevID) _type = CPIdDevice;
		else if (p.deviceID == CPIx_DevID) _type = CPIxDevice;
		else if (p.deviceID == SB3_DevID)  _type = StepBus3CPI;
		else if (p.deviceID >= LTXC_DFA_Base) _type = NoopDev;
		else if (p.deviceID >= CPIq_DevID) _type = CPInDevice; // Assume CPIq and later are seg0 compatible with CPIn
		else if (p.deviceID <  CPIn_DevID) _type = DiamInstr;
		else if (((p.deviceID ^ CPIn_DevID) & 0xfff0) == 0) _type = CPInDevice; // Generic native type.
	}
    else if (p.vendorID == BROADCOM_VenID) {
        if (p.deviceID == BcomG4Switch_DevID) {
            if (_numBars == 1) {
                _type =  Ima2Switch; // Top level 96 lane switch
                parSwitch = p.sbus; // Record so we can find the internal intermediate switches
            }
            else if (p.bus == parSwitch) { // Internal intermediate downstream port
                _type = NoopDev;
                return;
            }
            else if (p.pbus == parSwitch) // Internal intermediate upstream port
                _type = Slot2Switch;
            else {
                _type = NoopDev;
                return;
            }
        }
    }
	else if (p.vendorID == PLX_VenID) {
        if (_numBars == 0) { // NoopDevice if no bar definition.
            _type = NoopDev; // NoopDev is not a valid device.
            return;
        }
		if      (p.deviceID == Plx8112_DevID)  _type = BridgeDev;
		else if (p.deviceID == Plx9656_DevID)  _type = DiamInstr;
		else if (p.deviceID == Plx8664I_SimID) _type = ImaSwitch;
		else if (p.deviceID == Plx8734_SimID) _type = VtapSwitch;
		else if (p.deviceID == Plx8664S_SimID) _type = SlotSwitch;
		else if (((p.deviceID & 0xff00) == PlxG2Switch_ID) ||
				 ((p.deviceID & 0xff00) == PlxG3Switch_ID)) {
			_type = GenSwitch; // Some kind of switch device.
			if (!((p.deviceID ^ Plx8664_DevID) & 0xff)) { // Gen2/3 64 lane device.
				Core::HWContext hwc;
				Core::PlxSwitch tmpSw(this); // Need to read hard-wired lane width.
				int p00(tmpSw.getPortLinkCap(hwc,  0));
				int p04(tmpSw.getPortLinkCap(hwc,  4));
				int p16(tmpSw.getPortLinkCap(hwc, 16));
				int p20(tmpSw.getPortLinkCap(hwc, 20));
				if (p20 == 16) {
					if ((p00 == 4) && (p04 == 4) && (p16 == 4)) _type = SlotSwitch; //  4, 4, 4,16
					else if (p16 == 16)                         _type =  ImaSwitch; // xx,xx,16,16
				}
			}
		}
		else if (p.deviceID == Plx8724_DevID) _type = BridgeDev;
	}
	else if (p.vendorID == TI_VenID) {
        if (_numBars == 0) { // NoopDevice if no bar definition.
            _type = NoopDev; // NoopDev is not a valid device.
            return;
        }
		if      (p.deviceID == Ti7320_DevID)  _type = UsbDev;
	}
    _cfgSpace.setParent(*this);
}

ClaimablePciDevice::~ClaimablePciDevice()
{
	ConfigSpace *cfgSpc(0);

	for(int i(0); i < 6; ++i) { // First unmap / unalloc barSpace
		unsigned char *mapAddr(static_cast<unsigned char*>(_barAddr[i]));
		if (mapAddr > reinterpret_cast<void*>(0)) {
            if (_fds[i] == -2) delete [] mapAddr; // SimMode
			else if (_fds[i] >= 0) {
				unsigned int mapSize(getBarSize(i));
				if (mapSize < PAGE_SIZE) {
					if (!cfgSpc) cfgSpc = &getConfigSpace();
					mapSize  = PAGE_SIZE; 
					mapAddr -= ((PAGE_SIZE-1) && _getPhysicalBar(*cfgSpc, i));
				}
				munmap(mapAddr, mapSize); // Unmap the BAR mapping
			}
		}
	}
	cfgSpc = 0;			// Done with munmap and cfgSpc, now close FDs.
	for(int i(0); i < 6; ++i)
		if (_fds[i] >= 0) 
			close(_fds[i]); // Close the file descriptor
}

bool ClaimablePciDevice::isClaimed() const
{
	return _claimed;
}

ClaimablePciDevice *ClaimablePciDevice::claim()
{
	_claimed = true;
	return this;
}

void ClaimablePciDevice::clearClaim()
{
	_claimed = false;
}

//---------------------------------------------------------------------------
namespace {
	void stuffCpiInfo(struct _PHX_ENUM_PARMS *parms, int pciId, int devId) {
		parms->vendorID= LTXC_VenID;
		parms->deviceID= devId;
		parms->bus  = (pciId >> 5) & 0xff;
		parms->slot =  pciId       & 0x1f;
		parms->numBars = 2; 
		parms->barSize[0] = 0x8000;
        if (devId == SB3_DevID) {
            parms->barSize[1] = 0x4000000;
        } else {
			parms->barSize[1] = 0x8000;
		}
		if (devId == CPIn_DevID || devId == CPIv_DevID) {
			parms->numBars = 3; 
			parms->barSize[2] = 0x8000;
		}
		else if (devId == CPIq_DevID) {
			parms->numBars = 5; 
			parms->barSize[2] = 0x8000;
			parms->barSize[3] = 0x8000;
			parms->barSize[4] = 0x8000;
		}
		else if (devId == 0x8005) { // Dummy type used for CPI Id-code handling check-out.  Replace with real 
			parms->numBars = 6; 
			parms->barSize[2] = 0x8000;
			parms->barSize[3] = 0x8000;
			parms->barSize[4] = 0x8000;
			parms->barSize[5] = 0x8000;
		}
		else if (devId == 0x8006) { // Dummy type used for CPI Id-code handling check-out.  Replace with real 
			parms->numBars = 4; 
			parms->barSize[2] = 0x8000;
			parms->barSize[3] = 0x8000;
		}
	}
	void stuffPlxInfo(struct _PHX_ENUM_PARMS *parms, int pciId, int devId, int bar0) {
            if (devId == BcomG4Switch_DevID || devId == BcomG5Switch_DevID)
		parms->vendorID= BROADCOM_VenID; // GEN4 and GEN5 switches now use the Broadcomm VendorID, not PLX
            else
		parms->vendorID= PLX_VenID;
            parms->deviceID= devId;
            parms->bus  = (pciId >> 5) & 0xff;
            parms->slot =  pciId       & 0x1f;
            if (bar0) {
                parms->numBars = 1; 
                parms->barSize[0] = bar0;
            }
            if (devId == Plx9656_DevID) {
                parms->numBars = 3; 
                parms->barSize[2] = 0x1000000;
            }
	}
	void stuffTiInfo(struct _PHX_ENUM_PARMS *parms, int pciId, int devId) {
		parms->vendorID= TI_VenID;
		parms->deviceID= devId;
		parms->bus  = (pciId >> 5) & 0xff;
		parms->slot =  pciId       & 0x1f;
		parms->numBars = 2; 
		parms->barSize[0] = 0x10000;
		parms->barSize[1] = 0x2000;
	}
}

// Static method used to fill sim table with device info.
void ClaimablePciDevice::fillParms(struct _PHX_ENUM_PARMS *parms, DeviceType dtype, int pciId, bool abar, int nativeId)
{
	if (!parms) return;
	switch(dtype) {
 	case CPInDevice: stuffCpiInfo(parms, pciId, (((nativeId ^ CPIn_DevID) & 0xfff0) ? CPIn_DevID : nativeId));  return;
	case CPIdDevice: stuffCpiInfo(parms, pciId, CPId_DevID);  return;
	case CPIxDevice: stuffCpiInfo(parms, pciId, CPIx_DevID);  return;
	case BridgeDev : stuffPlxInfo(parms, pciId, Plx8112_DevID,   0x20000);        return;
	case GenSwitch : stuffPlxInfo(parms, pciId, PlxG2Switch_ID,  abar?0x40000:0); return;
	case Ima2Switch: stuffPlxInfo(parms, pciId, BcomG4Switch_DevID,  abar?0x1000000:0); return;
	case ImaSwitch : stuffPlxInfo(parms, pciId, Plx8664I_SimID,  abar?0x40000:0); return;
	case SlotSwitch: stuffPlxInfo(parms, pciId, Plx8664S_SimID,  abar?0x40000:0); return;
	case Slot2Switch: stuffPlxInfo(parms, pciId, BcomG4Switch_DevID,  0); return;
	case VtapSwitch: stuffPlxInfo(parms, pciId, Plx8734_SimID,  abar?0x20000:0); return;
	case DiamInstr : stuffPlxInfo(parms, pciId, Plx9656_DevID,   0x200);  return;
	case UsbDev    : stuffTiInfo(parms, pciId, Ti7320_DevID);  return;
	case StepBus3CPI : stuffCpiInfo(parms, pciId, SB3_DevID); return;
	default: return;
	}
}

//---------------------------------------------------------------------------
const char *ClaimablePciDevice::typeName() const
{
	switch(_type) {
	case NoopDev:  return "NoopDev";
	case MiscDev:  return "MiscDev";
	case CPInDevice: 
		{
			if (getDeviceID() == CPIn_DevID) return "CPIn";
			if (getDeviceID() == CPIv_DevID) return "CPIv";
			if (getDeviceID() == CPIq_DevID) return "CPIq";
			std::stringstream cName;
			cName<<std::hex<<"CPI(0x"<<getDeviceID()<<")"<<std::dec;
			Cosmos::PooledString pstr(cName.str().c_str()); // Convert to a pooled string.
			return pstr.cString();
		}
	case CPIdDevice: return "CPId";
	case CPIxDevice: return "CPIx";
	case BridgeDev:  return "Plx8112";
	case GenSwitch:  return "Plx86xx";
	case ImaSwitch:  return "Ima8664";
	case Ima2Switch:  return "Bcom88096";
	case VtapSwitch: return "Vtap8734";
	case SlotSwitch: return "Slt8664";
	case Slot2Switch: return "IntBcom88096";
	case DiamInstr:  return "Plx9656";
	case UsbDev:     return "TIUSB7320";
	case StepBus3CPI: return "SB3CPI";
	default:         return "*Unexpected*";
	}
}

void ClaimablePciDevice::updateId(unsigned int venId, unsigned int devId)
{
	_vdId = ((venId & 0xffff) << 16) | (devId & 0xffff);
}

//---------------------------------------------------------------------------
bool ClaimablePciDevice::reloadPwrOnState(Core::HWContext &hwc)
{
	if (!isValid()) return false;
	devIoctl(PHX_IOCTL_SEG_INIT, 0, 0); // Have driver reload device info.

	if (_type == DiamInstr) {
		Core::Register &reg(hwc.getRegister());
		reg.setRegisterBus(getInstrInfo().getInstr().getBus().getRegisterBus("Plx9656"));
		enum { P9656_CNTRL = 0x6c, RELOAD_EE_CONFIG = 0x20000000 }; 
		unsigned int rval(reg.read(P9656_CNTRL));
		reg.write(P9656_CNTRL, rval & ~RELOAD_EE_CONFIG); // The important step is a 0 to 1 transition of the load bit
		reg.read (P9656_CNTRL);
		Cosmos::MicroSecDelay::wait(10); // 10us delay to hold load flag low.
		reg.write(P9656_CNTRL, rval |  RELOAD_EE_CONFIG); // Trigger 9656 to load config from eeprom.
		reg.read (P9656_CNTRL);
		Cosmos::MicroSecDelay::wait(10000); // 10ms delay to hold load flag hi.
		reg.write(P9656_CNTRL, rval & ~RELOAD_EE_CONFIG);
		reg.read (P9656_CNTRL);
	}
	return true;
}

//---------------------------------------------------------------------------
unsigned int ClaimablePciDevice::getPBus() const    { return (_busId >> 24) & 0xff; }
unsigned int ClaimablePciDevice::getSBus() const    { return (_busId >> 16) & 0xff; }
unsigned int ClaimablePciDevice::getBus()  const    { return (_busId >>  8) & 0xff; }
unsigned int ClaimablePciDevice::getSlot() const    { return (_busId >>  3) & 0x1f; }
unsigned int ClaimablePciDevice::getFunc() const    { return  _busId        & 0x07; }

unsigned int ClaimablePciDevice::getVendorID() const { return (_vdId >> 16) & 0xffff; }
unsigned int ClaimablePciDevice::getDeviceID() const { return  _vdId        & 0xffff; }
unsigned int ClaimablePciDevice::getNumBars()  const { return _numBars; }

int ClaimablePciDevice::getBarSize(unsigned int i) { 
	return i<6 ? _barSize[i] : 0; 
}

void ClaimablePciDevice::setBarSize(unsigned int i, unsigned int size) {
	if (i < 6) _barSize[i] = size;
}

//---------------------------------------------------------------------------
int ClaimablePciDevice::_getFD(unsigned int idx)
{
	if (!getBarSize(idx)) return -1;
	if (_fds[idx] >= -2) return _fds[idx];
	// We don't have the device open, then try to open it.
	_fds[idx] = open(_devName[idx].c_str(), O_RDWR);

	if (_fds[idx] < 0) { // Failed to open the device.
		printf("Could not open %s, errno = %d\n",_devName[idx].c_str(), errno);
		_fds[idx] = -1;			// Set to not retry again.
	}
	return _fds[idx];
}

Core::PciDevice::ConfigSpace &ClaimablePciDevice::getConfigSpace() 
{
	_cfgSpace.setFd(_getFD(0));	// Use the base driver for configspace access.
	return _cfgSpace;
}

void *ClaimablePciDevice::getBar(unsigned int idx)
{
	if (!getBarSize(idx)) return NULL;

	// If we have tried to get the address, just return it
	if (_barAddr[idx] != 0)
		return (_barAddr[idx] == MAP_FAILED) ? NULL : _barAddr[idx];

	int fd(_getFD(idx));
	if (fd == -2) {// SimMode;
		_barAddr[idx] = new unsigned char [getBarSize(idx)];
		memset(_barAddr[idx], 0, getBarSize(idx));
	}
	else {
		if (fd < 0) return NULL;

		unsigned int mapSize(getBarSize(idx));
		unsigned int offset(0);
		if (mapSize < PAGE_SIZE) {
			mapSize = PAGE_SIZE; 
			offset  = PAGE_SIZE-1;
			offset &= _getPhysicalBar(getConfigSpace(), idx);
		}
		_barAddr[idx] = mmap(0, mapSize, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
		if (_barAddr[idx] == MAP_FAILED) {
			printf("Could not perform BAR mmap, errno = %d.\n", errno);
			return NULL;
		}
		if (offset) {
			unsigned char *bptr(static_cast<unsigned char*>(_barAddr[idx]));
			_barAddr[idx] = &bptr[offset]; // Offset into the mapped page to match the physical offset.
		}
	}
	return _barAddr[idx];
}

int ClaimablePciDevice::devIoctl(int ioCmd, unsigned int idx, void *ioArgs)
{
	int fd(_getFD(idx));
	if (fd >= 0)
		return ioctl(_fds[idx], ioCmd, ioArgs);
	else if (fd == -2) return 0; // Sim Mode, no driver to access.

	Cosmos::BitMask validBars;
	for(int i(0); i<6; ++i)
		if (_barSize[i] > 0) validBars += i;
	std::stringstream detail;
	detail <<"Index= "<<idx<<", Valid= "<<validBars;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrInfo().getName()+":InstrPci:"+getName()+
				  ":ClaimableSpace:devIoctl() Illegal segId"), detail.str());
}

Cosmos::ulong64 *ClaimablePciDevice::getMirroredAddr(unsigned int idx) const
{
	if (!_mirrorBase || (idx >= (unsigned int) _numBars)) return &_emptyStatus;
	return ((Cosmos::ulong64 *)(((unsigned char *)_mirrorBase) + _mirOffs[idx]));
}

//---------------------------------------------------------------------------
void ClaimablePciDevice::PhxConfig::wr8(unsigned int offs, unsigned char value)
{
	if (_fd < 0) return; // Sim Mode / open error, no driver to access.
	PHX_IOCTL_CFG cfgBuf; // Setup the buffer fo the Ioctl
	cfgBuf.offset = offs; // byte offset into the config space
	cfgBuf.size = _byte; // Type of transfer
	cfgBuf.value.Byte = value; // value to write
	if (ioctl(_fd, PHX_IOCTL_WR_CONFIG, &cfgBuf) < 0)
	{
		char errBuf[256] = "Unknown";
#ifdef _GNU_SOURCE
		char *errCode = strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:wr8 devIoctl() returned non-zero status", errCode);
#else
		strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:wr8 devIoctl() returned non-zero status", errBuf);
#endif
	}
}

void ClaimablePciDevice::PhxConfig::wr16(unsigned int offs, unsigned short value)
{
	if (_fd < 0) return; // Sim Mode / open error, no driver to access.
	PHX_IOCTL_CFG cfgBuf; // Setup the buffer fo the Ioctl
	cfgBuf.offset = offs; // byte offset into the config space
	cfgBuf.size = _word; // Type of transfer
	cfgBuf.value.Word = value; // value to write
	if (ioctl(_fd, PHX_IOCTL_WR_CONFIG, &cfgBuf) < 0)
	{
		char errBuf[256] = "Unknown";
#ifdef _GNU_SOURCE
		char *errCode = strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:wr8 devIoctl() returned non-zero status", errCode);
#else
		strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:wr16 devIoctl() returned non-zero status", errBuf);
#endif
	}
}

void ClaimablePciDevice::PhxConfig::wr32(unsigned int offs, unsigned int value)
{
	if (_fd < 0) return; // Sim Mode / open error, no driver to access.
	PHX_IOCTL_CFG cfgBuf;
	cfgBuf.offset = offs;
	cfgBuf.size = _dword;
	cfgBuf.value.Dword = value;
	if (ioctl(_fd, PHX_IOCTL_WR_CONFIG, &cfgBuf) < 0)
	{
		char errBuf[256] = "Unknown";
#ifdef _GNU_SOURCE
		char *errCode = strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:wr16 devIoctl() returned non-zero status", errCode);
#else
		strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:wr32 devIoctl() returned non-zero status", errBuf);
#endif
	}
}

unsigned char ClaimablePciDevice::PhxConfig::rd8(unsigned int offs)
{
	if (_fd < 0) return 0; // Sim Mode / open error, no driver to access.
	PHX_IOCTL_CFG cfgBuf;
	cfgBuf.offset = offs;
	cfgBuf.size = _byte;
	if (ioctl(_fd, PHX_IOCTL_RD_CONFIG, &cfgBuf) < 0)
	{
		char errBuf[256] = "Unknown";
#ifdef _GNU_SOURCE
		char *errCode = strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:rd8 devIoctl() returned non-zero status", errCode);
#else
		strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:rd8 devIoctl() returned non-zero status", errBuf);
#endif
	}
	return cfgBuf.value.Byte;
}

unsigned short ClaimablePciDevice::PhxConfig::rd16(unsigned int offs)
{
	if (_fd < 0) return 0; // Sim Mode / open error, no driver to access.
	PHX_IOCTL_CFG cfgBuf;
	cfgBuf.offset = offs;
	cfgBuf.size = _word;
	if (ioctl(_fd, PHX_IOCTL_RD_CONFIG, &cfgBuf) < 0)
	{
		char errBuf[256] = "Unknown";
#ifdef _GNU_SOURCE
		char *errCode = strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:rd16 devIoctl() returned non-zero status", errCode);
#else
		strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:rd16 devIoctl() returned non-zero status", errBuf);
#endif
	}
	return cfgBuf.value.Word;
}

unsigned int ClaimablePciDevice::PhxConfig::rd32(unsigned int offs)
{
	if (_fd < 0) return 0; // Sim Mode / open error, no driver to access.
	PHX_IOCTL_CFG cfgBuf;
	cfgBuf.offset = offs;
	cfgBuf.size = _dword;
	if (ioctl(_fd, PHX_IOCTL_RD_CONFIG, &cfgBuf) < 0)
	{
		char errBuf[256] = "Unknown";
#ifdef _GNU_SOURCE
		char *errCode = strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:rd32 devIoctl() returned non-zero status", errCode);
#else
		strerror_r(errno, errBuf, sizeof(errBuf));
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "PhoenixConfig:rd32 devIoctl() returned non-zero status", errBuf);
#endif
	}
	return cfgBuf.value.Dword;
}

//---------------------------------------------------------------------------
void ClaimablePciDevice::print(std::ostream &str) const
{
	PciDevice::print(str);
	if (getName() != typeName()) 
		str<<" = "<<typeName();
	if (!isClaimed()) str<< " NotClaimed";
}

//---------------------------------------------------------------------------
