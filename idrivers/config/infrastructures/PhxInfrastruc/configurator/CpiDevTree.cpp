/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "CpiDevTree.h" // 1st include to assure can compile standalone.
#include "cosmlib/autolog/AutoLog.h"
#include <iomanip>

#include <linux/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <errno.h>

using namespace LTXC;
using Phoenix::CpiDevTree;

namespace {
	const std::string sysDevName("/dev/phoenixItf");
	const std::string indDevName("/dev/ltxcCpi");

	CpiDevTree _singletonSelf;

}

//-----------------------------------------------------------------------------
CpiDevTree::CpiDevTree():
	_initialized(false), _isSysDriver(false), _driverFD(-1), _mirrorBase(0)
{
	if (this != &_singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::PhxConfigurator multiple copies not allowed", "");

	// This device interface is only for verifying existence and getting the PCI device list
	_driverFD = open(sysDevName.c_str(), O_RDWR);
	if (_driverFD >= 0)
		_isSysDriver = true; // Diamondx (phoenixItf) system.
	else
		_driverFD = open(indDevName.c_str(), O_RDWR);
}

CpiDevTree::~CpiDevTree()
{
	for(ClaimablePciDevice::PciMap::iterator itr(_sysMap.begin()), etr(_sysMap.end()); itr != etr; ++itr)
		delete itr->second;
	for(ClaimablePciDevice::PciMap::iterator itr(_indMap.begin()), etr(_indMap.end()); itr != etr; ++itr)
		delete itr->second;

	if (_driverFD >= 0) {
		if (_mirrorBase)
			munmap(_mirrorBase, 8192); // Unmap the mirror status
		close(_driverFD);
	}
}

CpiDevTree &CpiDevTree::Reference()
{
	return _singletonSelf;
}

void CpiDevTree::dumpPciInfo(PHX_ENUM_LIST &info, std::ostream &log, const std::string &name) {
  log<<"CpiDevTree::PciParmTable["<<info.numInst<<"]: driver:"<<name<<std::endl;
  PHX_ENUM_PARMS *parms(info.instList);
  for(int num(info.numInst); --num >= 0; ++parms) {
    log<<"   DevID:"<<std::hex<<std::setfill('0')
       <<std::setw(4)<<parms->vendorID<<"/"
       <<std::setw(4)<<parms->deviceID<<", Addr="
       <<std::setw(4)<<parms->bus<<"."
       <<std::setw(2)<<parms->slot<<"."
       <<std::setw(2)<<parms->function<<", P/SBus="
       <<std::setw(3)<<parms->pbus<<"/"
       <<std::setw(3)<<parms->sbus;
    if (parms->numBars == 0) log<<", ** Numbars=0";
    for(unsigned int b(0); b < parms->numBars; ++b)
      log<<", Bar["<<b<<"]:"<<parms->barSize[b];
    log<<std::dec<<std::setfill(' ')<<std::endl;
  }
}

const std::string &CpiDevTree::getDriverBaseName() const 
{
	return _isSysDriver ? sysDevName : indDevName;
}

const Phoenix::ClaimablePciDevice::PciMap &CpiDevTree::getSystemMap()
{
	if (!_initialized) _init();
	return _sysMap;
}

const Phoenix::ClaimablePciDevice::PciMap &CpiDevTree::getIndependentMap()
{
	if (!_initialized) _init();
	return _indMap;
}

const Phoenix::ClaimablePciDevice::PciMap &CpiDevTree::getStepBus3Map()
{
        if (!_initialized) _init();
        return _sb3Map;
}

//----------------------------------------------------------------------------------- 
void CpiDevTree::_init()
{
	_initialized = true;
	if (_driverFD < 0)
		return;					// No driver, done with init.

	PHX_ENUM_LIST rawPci;
	memset(reinterpret_cast<void*>(&rawPci), 0, sizeof(PHX_ENUM_LIST));
	if (ioctl(_driverFD, PHX_IOCTL_ENUMERATE_INST, &rawPci) < 0) {
		std::cout << "***CpiDevTree::init - Could not perform instrument list ioctl to get list size, errno="<<errno
				  <<", "<<Cosmos::ErrorData::getSysErrNumString(errno)<<std::endl;
		return;
	}
	if (rawPci.numInst == 0)
		return;					// No devices, nothing to do.

	rawPci.instList = new PHX_ENUM_PARMS[rawPci.numInst];
	memset(reinterpret_cast<void*>(rawPci.instList), 0, rawPci.numInst * sizeof(PHX_ENUM_PARMS));
	if (ioctl(_driverFD, PHX_IOCTL_ENUMERATE_INST, &rawPci) < 0) {
		std::cout << "***CpiDevTree::init - Could not perform instrument list ioctl, errno="<<errno
				  <<", "<<Cosmos::ErrorData::getSysErrNumString(errno)<<std::endl;
		delete [] rawPci.instList;
		return;
	}
	_mirrorBase = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_SHARED, _driverFD, 0); // Map the mirror status segment.
	if (_mirrorBase == MAP_FAILED) {
		delete [] rawPci.instList;
		_mirrorBase = NULL;
		std::stringstream detail;
		detail<<"Errno="<<errno<<", "<<Cosmos::ErrorData::getSysErrNumString(errno);
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phoenix::CpiDevTree : Unable to mmap status mirror", detail.str());
	}
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		dumpPciInfo(rawPci, log, getDriverBaseName());
	}

	ClaimablePciDevice::PciMap &pMap(_isSysDriver ? _sysMap : _indMap); // Fill the mapTable from the rawPci info.
	for(unsigned int i = 0; i < rawPci.numInst; i++) {
            ClaimablePciDevice *dev(new ClaimablePciDevice(rawPci.instList[i], _mirrorBase));
            pMap[dev->getPciId()] = dev;
	}
	delete [] rawPci.instList; // Done with raw info.

	if (_isSysDriver) { // System driver, move non-Ima devices into independentMap.

		// Sort by looking at Bus#.  Pci bus order assures that we see
		//  parent (low bus#) before any children (higher bus#).
		Cosmos::BitMask imaBuss;

		// First find slotSwitch and parent imaSwitch this assures we have 
		//  identified a true Phoenix THCTL ima structure.  
		ClaimablePciDevice::PciMap parMap; // [bus#] = parentDevice.
		for(ClaimablePciDevice::PciMap::iterator itr(_sysMap.begin()), etr(_sysMap.end()); itr != etr; ++itr) {
			ClaimablePciDevice *dev(itr->second);
			if (dev->getSBus()) { // Switch / bridge / port
                            if (dev->getType() == ClaimablePciDevice::VtapSwitch /*|| dev->getType() == ClaimablePciDevice::Ima2Switch*/)
				  parMap[dev->getBus()] = dev;
				else
				parMap[dev->getSBus()] = dev;

                            if ((dev->getType() == ClaimablePciDevice::VtapSwitch) || (dev->getType() == ClaimablePciDevice::Slot2Switch) || ((dev->getType() == ClaimablePciDevice::SlotSwitch) && 
											   (parMap.count(dev->getBus())))) { // Validate an Ima fabric switch.
					ClaimablePciDevice *par(parMap[dev->getBus()]);
					if (dev->getType() != ClaimablePciDevice::VtapSwitch/* && dev->getType() != ClaimablePciDevice::Ima2Switch*/) {
					while (!par->getNumBars())
						if (parMap.count(par->getBus()))
							par = parMap[par->getBus()];
						else { 
							par = 0;
							break;
						}
					}
					if ((par != 0) && (par->getType() == ClaimablePciDevice::ImaSwitch || par->getType() == ClaimablePciDevice::VtapSwitch || par->getType() == ClaimablePciDevice::Ima2Switch)) {
						imaBuss += dev->getBus(); // Valid, add buss of Slot&Ima Switch.
						imaBuss += dev->getSBus();
						imaBuss += par->getBus();
						imaBuss += par->getSBus();
					}
				}
			}
		}
		// Rescan looking for other buss tied to the identified Ima structure.
		for(ClaimablePciDevice::PciMap::iterator itr(_sysMap.begin()), etr(_sysMap.end()); itr != etr; ++itr) 
			if (itr->second->getSBus() &&
				imaBuss[itr->second->getBus()])
				imaBuss += itr->second->getSBus(); // Include all buss within Ima tree.

		// Rescan adding all non-ima devices to the independent map.
		for(ClaimablePciDevice::PciMap::iterator itr(_sysMap.begin()), etr(_sysMap.end()); itr != etr; ++itr)
			if (!imaBuss[itr->second->getBus()])
				_indMap[itr->second->getPciId()] = itr->second;

		// Delete non-ImaDevices from systemMap.
		for(ClaimablePciDevice::PciMap::iterator itr(_indMap.begin()), etr(_indMap.end()); itr != etr; ++itr)
			_sysMap.erase(itr->second->getPciId());
	} else { // Look for StepBus3 devices in independent map
		// Only put the SB3 in the sb3Map.  Keep the switches in the independent map.  
		//  Internally the SB3 looks to the independentMap for it's parent switch device.
		//  This way the Independent map provides a recovery mode when the SB3 is non-responsive.
		for(ClaimablePciDevice::PciMap::iterator itr(_indMap.begin()), etr(_indMap.end()); itr != etr; ++itr) {
			if (itr->second->getType() == ClaimablePciDevice::StepBus3CPI) 
				_sb3Map[itr->second->getPciId()] = itr->second;
		}
		if (!_sb3Map.empty()) { 
			// Delete all sb3devices from the independentMap.
			for(ClaimablePciDevice::PciMap::iterator itr(_sb3Map.begin()), etr(_sb3Map.end()); itr != etr; ++itr) 
				_indMap.erase(itr->second->getPciId());
		}
	}
}

void CpiDevTree::stuffSimPciInfo(PHX_ENUM_LIST &simPci, enum CpiDevTree::MapType mtype) 
{
    ClaimablePciDevice::PciMap &pciMap(mtype == IndMap ? _indMap :
                                       mtype == SB3Map ? _sb3Map :
                                       _sysMap);

	if ((_driverFD >= 0) || !pciMap.empty() || !simPci.numInst)
		return; // Cannot overwrite real mode or sim data once set.

	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		dumpPciInfo(simPci, log, std::string(mtype == IndMap ? "SimIndependentInfo" :
                                              mtype == SB3Map ? "SimStepBus3Info" : "SimDmdXSysMap"));
	}

	for(unsigned int i = 0; i < simPci.numInst; i++) { // Fill the indMap from the simPci info.
		ClaimablePciDevice *dev(new ClaimablePciDevice(simPci.instList[i], _mirrorBase));
        if (!pciMap.insert(ClaimablePciDevice::PciMap::value_type(dev->getPciId(), dev)).second) {
            std::cout<<" **** Sim setup collision on PciId, ignoring dev:"<<*dev<<std::endl;
            delete dev;
        }
	}
}

//----------------------------------------------------------------------------------- 
