/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagMaster.h" // Assure can build standalone.
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "testerbus/hwaccess/HWContext.h"
#include <iomanip>

using namespace LTXC;
using Core::JTagMaster;

//---------------------------------------------------
JTagMaster::JTagMaster(const Core::InstrumentInfo &iInfo, const std::string &name, Cosmos::Mutex &mtx) :
	_iInfo(iInfo), _segId(-1), _name(name), _validated(false), _maxInstLength(0),
	_numPorts(0), _numDevices(0), _hiddenDevices(0), _masterMutex(mtx),
	_simDbgMode(false), _maxSpeed(1)
{
}

JTagMaster::~JTagMaster()
{
}

//---------------------------------------------------
void JTagMaster::registerPort(Core::JTagPort *port)
{
	if (!port) return;
	if (_portTbl.count(port))
		COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Port already registered",
					 ("Port:"+port->name()));

	_portTbl.insert(PortChainMap::value_type(port, ChainInfo()));
}

void JTagMaster::registerDevice(Core::JTagDevice *dev)
{
	if (!dev) return;
	JTagPort *port(&dev->_port);
	PortChainMap::iterator portItr(_portTbl.find(port));
	if (portItr == _portTbl.end())
		COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Port not registered for device.",
					 ("Device:"+dev->getName()));

	portItr->second.addDevice(dev);
}

//---------------------------------------------------
bool JTagMaster::isValid(Core::JTagPort *port) const
{
	if (!port) return false;
	PortChainMap::const_iterator pItr(_portTbl.find(port));
	if (pItr == _portTbl.end())
		COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Port not defined.",
					 ("Port:"+port->name()));

	return pItr->second.isValidated();
}

const Core::JTagChain &JTagMaster::getChain(Core::JTagPort &port) const
{
	PortChainMap::const_iterator pItr(_portTbl.find(&port));
	if (pItr == _portTbl.end())
		COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Port not defined.",
					 ("Port:"+port.name()));

	return pItr->second.getChain();
}

int JTagMaster::getMaxSpeed(Core::JTagPort &port) const
{
	PortChainMap::const_iterator pItr(_portTbl.find(&port));
	if (pItr == _portTbl.end())
		COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Port not defined.",
					 ("Port:"+port.name()));

    int spd(pItr->second.getIndepSpeed());
    return (spd > 0) ? spd : _maxSpeed;
}

void JTagMaster::setPortIndependentMaxSpeed(JTagPort &port, int ispd)
{
	PortChainMap::iterator pItr(_portTbl.find(&port));
	if (pItr == _portTbl.end())
		COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Port not defined.",
					 ("Port:"+port.name()));

    const ChainInfo &cInfo(pItr->second);
    for(JTagChain::const_iterator dItr(cInfo.getChain().begin()),
            dItrEnd(cInfo.getChain().end()); dItr != dItrEnd; ++dItr) {
        JTagDevice *device(*dItr);
        if (!device->_isDangling) { 
            // Do not let independent speed to be GT than device speed.
            int devSpeed(device->getDevControl().devSpeed());
            if (ispd > devSpeed) ispd = devSpeed;
        }
    }
    pItr->second.setIndependentSpeed(ispd);
}

//---------------------------------------------------
void JTagMaster::configure()
{
	_numPorts      = 0;
	_numDevices    = 0;
	_hiddenDevices = 0;
	for(PortChainMap::iterator pItr(_portTbl.begin()), pitrEnd(_portTbl.end()); pItr != pitrEnd; ++pItr) {
		ChainInfo &chainInfo(pItr->second);
		chainInfo.countDevices();
		_numDevices    += chainInfo.getNumDevices();
		_hiddenDevices += chainInfo.getHiddenDevs();
		_numPorts      += 1;
	}
	// Init all devices to 10Mhz initially.
	_maxSpeed = 1;
}

//---------------------------------------------------
int JTagMaster::findFirstZero(unsigned char *data, int numBits)
{
	int cnt(0);
	for(int i(0); i < numBits; i += 8) {
	        int val(*data++);
	        if (val == 0xFF) {
		  cnt += 8;
		  continue; // Can't be a zero in it
		}
		for (int j(8); --j >= 0; val >>= 1, ++cnt)
			 if (!(val & 1)) {
			   return cnt;
			 }
	}
	return -1;
}

JTagMaster::ChainSize JTagMaster::scanVisible(Core::HWContext &hwc, Core::JTagPort &port)
{
	unsigned char irData[64], drData[64];
	unsigned char wData[64];	
	for (int i = 0; (i < 64); ++i) wData[i] = 0xff;
	wData[32] = 0xfe;			// Put a 0 in middle of array.

	Cosmos::Mutex::Lock myLock(getMutex());
	port.init (hwc);
	port.state(hwc, JTagAccess::Reset, JTagAccess::Reset);
	port.state(hwc, JTagAccess::Reset, JTagAccess::IRShift);
	port.scan (hwc, 0, 0, 512 /* 64 * 8 */, wData, irData);
	port.state(hwc, JTagAccess::IRExit1, JTagAccess::DRShift);
	port.scan (hwc, 0, 0, 512 /* 64 * 8 */, wData, drData);
	port.state(hwc, JTagAccess::DRExit1, JTagAccess::Reset);
	port.disable(hwc); // Always disable after done, tri-states JTag for Pod usage.

	ChainSize chain;
	chain.instLen = findFirstZero(&irData[32], 256 /* 32 * 8 */);
	chain.numDevs = findFirstZero(&drData[32], 256 /* 32 * 8 */);

	std::string dbgMode;
	Cosmos::EnvAccess::getStr(dbgMode,"PHX_JTAG_DBG");
	if (dbgMode == "ON") {
		hwc.getCOut()<<"JTagDeviceScan:"<<_iInfo.getIndexName()<<":"<<_iInfo.getName()<<":"<<port.name()
					 <<" ILen="<<chain.instLen<<", Devs= "<<chain.numDevs
					 <<"\n IR == ";
		int ibytes = (chain.instLen / 8) +2;
		if (ibytes < 6) ibytes = 6;
		int dbytes = (chain.numDevs / 8) +2;
		if (dbytes < 4) ibytes = 4;
		for(int j(ibytes); --j>=0; )
			for(int d(irData[j]), b(0x80); b!=0; b>>=1)
				hwc.getCOut()<<((b&d)?'1':'0');
		hwc.getCOut()<<"\n IO :: ";
		for(int j(ibytes); --j>=0; )
			for(int d(irData[j+32]), b(0x80); b!=0; b>>=1)
				hwc.getCOut()<<((b&d)?'1':'0');
		hwc.getCOut()<<"\n DI    ";
		for(int j(dbytes); --j>=0; )
			for(int d(wData[j+32]), b(0x80); b!=0; b>>=1)
				hwc.getCOut()<<((b&d)?'1':'0');
		hwc.getCOut()<<"\n DO == ";
		for(int j(dbytes); --j>=0; )
			for(int d(drData[j+32]), b(0x80); b!=0; b>>=1)
				hwc.getCOut()<<((b&d)?'1':'0');
		hwc.getCOut()<<std::endl;
	}
	return chain;
}

//---------------------------------------------------
int JTagMaster::determineDeviceTypes(Core::HWContext &hwc, Core::JTagPort &port, JTagMaster::ChainInfo &cInfo)
{
	// First determine actual chain length.
	ChainSize cSize(scanVisible(hwc, port));

	Cosmos::Mutex::Lock myLock(getMutex());
	JTagChain const &chain(cInfo.getChain());
	int iLen = 0, hLen = 0;
	for(JTagChain::const_iterator itr(chain.begin()), itrEnd(chain.end()); itr != itrEnd; ++itr) {
		if ((*itr)->_isDangling) hLen += (*itr)->getInstLen();
		iLen += (*itr)->getInstLen();
	}
	if (_simDbgMode) {
		cSize.instLen = iLen - hLen;
		cSize.numDevs = cInfo.getNumDevices() - cInfo.getHiddenDevs();
	}

	if ((hLen > 0) && (cSize.instLen == iLen) && (cSize.numDevs == cInfo.getNumDevices())) {
		// The hidden devices are visible, the HW was fixed!! Yea!		
		//  NOTE:: Only support the whole chain becoming visible.  It
		//   is not failsafe to determine the partial change condition.

		// Eliminate the dangling devices in the chain.
		for(JTagChain::const_iterator itr(chain.begin()), itrEnd(chain.end()); itr != itrEnd; ++itr)
			(*itr)->_isDangling = false;
		cInfo.clearHiddenDevs();
		hLen = 0;
	}
	cInfo.setInstrLen(iLen, hLen, cSize.instLen, cSize.numDevs);

	return iLen;
}

//---------------------------------------------------
void JTagMaster::validatePorts(Core::HWContext &hwc)
{
	_simDbgMode = hwc.getRegister().isSimMode();
	//if (Cosmos::Environment(JTagFlags::DebugEnable).getString() == "On")
	//_simDbgMode = true;

	int maxLen = 0, hidDevs = 0;
	for(PortChainMap::iterator pItr(_portTbl.begin()), pItrEnd(_portTbl.end()); pItr != pItrEnd; ++pItr) {
		int iLen = determineDeviceTypes(hwc, *pItr->first, pItr->second);
		if (iLen > maxLen) maxLen = iLen;
		hidDevs += pItr->second.getHiddenDevs();
	}
	_maxInstLength = maxLen;	// Max length includes hidden length.
	_hiddenDevices = hidDevs;	//  Update hidden count incase some Hw was fixed.

	// Done determining device types and max length per port.  
	//  Now go back thru and update device Hir/Tir/Hdr/Tdr data.
	//  Hir == Header Instruction Register bits, this must include max length of all chains on
	//         the master, including hidden devices, since TClk and TMS are driven to all master.
	//         This is used to put all devices except self into ByPass mode (IReg = all 1's).
	//  Tir == Trailing Instruction Register bits, this includes all prior devices.
	//   Result :: Hir + Tir + dev->_instrLen == maxLen;
	//
	//  Hdr == Header Data Register bits, this only includes visible devices in chain, 
	//         with the assumption all devices but self are in bypass mode. 
	//         Devices in bypass mode add 1 bit shift for data to pass thru.
	//  Tir == Trailing Data Register bits, this includes all prior devices.
	//   Result :: Hdr + Tdr + 1(self) == numVisibleDevices in chain.
	for(PortChainMap::iterator pItr(_portTbl.begin()), pItrEnd(_portTbl.end()); pItr != pItrEnd; ++pItr) {
		ChainInfo &cInfo = pItr->second;
		const JTagChain &chain = cInfo.getChain();
		int dIdx = 0, iLen = 0, nDevs = cInfo.getNumDevices() - cInfo.getHiddenDevs();
		for(JTagChain::const_iterator dItr(chain.begin()), dItrEnd(chain.end()); dItr != dItrEnd; ++dItr) {
			JTagDevice *device(*dItr);
			device->_padTir = iLen;
			iLen += device->getInstLen();
			device->_padHir = maxLen - iLen;
			device->_padTdr = dIdx++;
			device->_padHdr = nDevs - dIdx;
		}

		int tLen = 0; // Fill-in Trailing Instruction bit length for all devices, walking in reverse order.
		for(JTagChain::const_reverse_iterator rItr(chain.rbegin()), rEnd(chain.rend()); rItr != rEnd; ++rItr) {
			JTagDevice *device(*rItr);
			device->_trailILen = tLen;
			if (!device->_isDangling) tLen += device->getInstLen();
		}
	}

	int mSpeed = 30;
	for(PortChainMap::iterator pItr(_portTbl.begin()), pItrEnd(_portTbl.end()); pItr != pItrEnd; ++pItr) {
		ChainInfo &cInfo = pItr->second;
		for(JTagChain::const_iterator dItr(cInfo.getChain().begin()),
		      dItrEnd(cInfo.getChain().end()); dItr != dItrEnd; ++dItr) {
		        JTagDevice *device(*dItr);
			if (!device->_isDangling) {
			        if (cInfo.isValidated())
				        device->_validated = true; // Only updated the valid flag based on chain integrity

				// Update DeviceID and validates data, including setting actual device speeds.
				updateDevInfo(hwc, *device); // Always update the maximum speed.
				// This is important for Diamond devices with 2 ports off one master since they chare
				// the clock. Failure to do so may result in a valid chain on one port running the
				// clock too fast for the other chain which may have an issue
				int devSpeed(device->getDevControl().devSpeed());
				if (mSpeed > devSpeed) mSpeed = devSpeed;
			}
		}
	}
	_validated = true;
	_maxSpeed  = mSpeed;
}

//---------------------------------------------------
void JTagMaster::scanDevIStat(Core::HWContext &hwc, Core::JTagDeviceList &devList)
{
	JTagDevBase *baseDev = devList[0];
	bool first = true;
	for(int idx(baseDev->getNumDev() - 1); idx >= 0; --idx) {
		JTagDevice *fdev = baseDev->getDevN(idx);
		if (first) {
			for(int i(fdev->_trailILen); i > 0; i -= 8) 
				fdev->port().write(hwc, (((i<8) ? i : 8) << 16) | 0x00ff);
			first = false;
		}

		for(int bLen = fdev->getInstLen(), shft = 0; bLen > 0; bLen -= 8, shft += 8) {
			int wInc = ((bLen < 8) ? bLen : 8); 
			fdev->port().write(hwc, ((wInc << 16) | 0x00ff));

			for(JTagDeviceList::iterator itr(devList.begin()), itrEnd(devList.end()); itr != itrEnd; ++itr) {
				JTagDevice *dev = (*itr)->getDevN(idx);
				if (_simDbgMode) dev->_iStatus = dev->getDevControl().iStatProgExp();
				else if (shft == 0) dev->_iStatus = dev->port().read(hwc, wInc);
				else dev->_iStatus |= (dev->port().read(hwc, wInc) << shft);
			}
		}
		for(JTagDeviceList::iterator itr(devList.begin()), itrEnd(devList.end()); itr != itrEnd; ++itr)
			JTagDevice *dev = (*itr)->getDevN(idx);
		Cosmos::MicroSecDelay::wait(1000); // SPR 168128. HSIO needs this to be stable
	}
}

//---------------------------------------------------
void JTagMaster::updateDevInfo(Core::HWContext &hwc, Core::JTagDevice &dev)
{
	union {
		unsigned int  w32;
		unsigned char bTbl[4];
	} iData, rData;
	JTagPort &port = dev.port();
	JTagDeviceList devList;
	devList.push_back(&dev);

	Cosmos::Mutex::Lock myLock(getMutex());
	port.init (hwc);
	port.state(hwc, JTagAccess::Reset, JTagAccess::Reset);

	iData.w32 = dev.getDevControl().iCodeDevId();
	port.state(hwc, JTagAccess::Reset, JTagAccess::IRShift);
	scanDevIStat(hwc, devList);
	port.scan (hwc, dev._padHir, dev._padTir, dev.getDevControl().instLen(), iData.bTbl, 0);
	port.state(hwc, JTagAccess::IRExit1, JTagAccess::DRShift);
	port.scan (hwc, dev._padHdr, dev._padTdr,            32, 0, rData.bTbl);
	port.state(hwc, JTagAccess::DRExit1, JTagAccess::Idle);
	dev._devId = rData.w32;

	if (dev.getDevControl().iCodeUserCode() != dev.getDevControl().iCodeDevId()) {
		iData.w32 = dev.getDevControl().iCodeUserCode(); // Device has userCode, read it.
		port.state(hwc, JTagAccess::Reset, JTagAccess::IRShift);
		port.scan (hwc, dev._padHir, dev._padTir, dev.getDevControl().instLen(), iData.bTbl, 0);
		port.state(hwc, JTagAccess::IRExit1, JTagAccess::DRShift);
		port.scan (hwc, dev._padHdr, dev._padTdr,            32, 0, rData.bTbl);
		port.state(hwc, JTagAccess::DRExit1, JTagAccess::Reset);
		dev._userCode = rData.w32;
	}
	port.disable(hwc); // Always disable after done, tri-states JTag for Pod usage.
}

//---------------------------------------------------
void JTagMaster::displayConfig(Core::HWContext &hwc, std::ostream &str, 
							   Core::ConfigDisplay::Flags flgs, std::string offs) const
{
	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<JTagMaster>"
			<< "<NumPorts>" << _numPorts << "</NumPorts>"
			<< "<NumDev>" << _numDevices << "</NumDev>";
		if (_hiddenDevices > 0) str << "<Hidden>"<<_hiddenDevices<<"</Hidden>";
		str << "<IRLen>"<<_maxInstLength<<"</IRLen>"
			<< "<Speed>"<<_maxSpeed<<"</Speed>";
		if (!_validated) str << "<NotValidated/>";
		str << std::endl<<"<PortChainMap>"<<std::endl;
		int pIdx = 0;
		for(PortChainMap::const_iterator pItr(_portTbl.begin()), pItrEnd(_portTbl.end()); 
			pItr != pItrEnd; ++pItr, ++pIdx) {
			str << "<PortChain>"
				<< *(pItr->first)
				<< "<Id>"<<pIdx << "</Id>"<<std::endl;
			pItr->second.output(str, _validated, offs);
			str << "</PortChain>";
		}
		str << "</PortChainMap>"<<std::endl
			<< "</JTagMaster>"<<std::endl;
	}
	else {
		str << offs << *this << std::endl;
		if (!_validated) 
			str << offs << "**** Not validated. *******************************************" << std::endl;
		offs += "  ";
		int pIdx = 0;
		for(PortChainMap::const_iterator pItr(_portTbl.begin()), pItrEnd(_portTbl.end()); pItr != pItrEnd; ++pItr, ++pIdx) {
			str << offs << "Port[" << pIdx << "]:" << *(pItr->first) << ": ";
			pItr->second.output(str, _validated, offs);
		}
	}
}

// Basic routine to check integrity of JTAG chain by putting all devices in bypass mode and verifying the return data matches what is sent
#define diagLen 5000000
bool JTagMaster::runChainDiag(Core::HWContext &hwc, JTagPort *port) {
  PortChainMap::iterator pItr(_portTbl.find(port));
  if (pItr == _portTbl.end())
    return false;
  ChainInfo &cInfo(pItr -> second);
  unsigned char *irData = new unsigned char[diagLen];
  unsigned char *wData = new unsigned char[diagLen];
  int padLen = cInfo.getNumDevices();
  for (int i = 0;i < diagLen;i++)
    wData[i] = 0;
  port->init (hwc);
  port->state(hwc, JTagAccess::Reset, JTagAccess::Reset); // Reset part and get it started
  port->state(hwc, JTagAccess::Reset, JTagAccess::Idle);
  port->state(hwc, JTagAccess::Idle, JTagAccess::IRShift);
  port -> scan(hwc, cInfo.getInstrLen(), 1, 0, NULL, NULL); // Put all devices in bypass
  port -> state(hwc, JTagAccess::IRExit1, JTagAccess::DRShift); // Shift through DREG
  port -> scan(hwc, 0, padLen, diagLen*8, wData, irData);
  port->state(hwc, JTagAccess::DRExit1, JTagAccess::Reset); // Reset JTAG
  port->disable(hwc); // Always disable after done, tri-states JTag for Pod usage.
  hwc.getCOut() << "JTAG chain diags result: " << std::endl; // Compare results
  for (int i = 0;i < diagLen - 1;i++) {
    irData[i] = (irData[i] >> padLen) | (irData[i+1] << (8-padLen));
  }
  int err = 0;
  for (int i = 0;i < diagLen - 1;i++) {
    if (irData[i] != wData[i]) {
      if (err++ < 32)
		  hwc.getCOut() << "ERROR: Mismatch at " << i << std::hex << ", expected " << (unsigned int)wData[i] 
						<< ", actual " << (unsigned int)(irData[i]) << std::dec << std::endl;
    }
  }
  if (!err)
	  hwc.getCOut() << "No errors" << std::endl;
  delete [] wData;
  delete [] irData;
  return true;
}
//---------------------------------------------------
namespace LTXC { namespace Core { 
	std::ostream &operator<<(std::ostream &str, const JTagMaster &rhs) 
	{
		if(Cosmos::OStreamFlags::isXml(str)) {
			str << "<JTagMaster>"<<rhs.getName()
				<< "<NumPorts>" << rhs._numPorts << "</NumPorts>"
				<< "<NumDev>" << rhs._numDevices << "</NumDev>";
			if (rhs._hiddenDevices > 0) str << "<Hidden>" << rhs._hiddenDevices << "</Hidden>";
			str << "<IrLen>" << rhs._maxInstLength << "</IrLen>"
				<< "<Speed>" <<rhs._maxSpeed<< "</Speed>"
				<< "</JTagMaster>";
		}
		else {
			str << "JTag"<<rhs.getName()<<" configuration:: " << rhs._numPorts 
				<< " ports, " << rhs._numDevices << " devices";
			if (rhs._hiddenDevices > 0) str << " with " << rhs._hiddenDevices << " hidden";
			str << ", " << rhs._maxInstLength << "bit max IR length, " 
				<<rhs._maxSpeed<<"MHz max speed.";
		}
		return str; 
	}
}}
//---------------------------------------------------
JTagMaster::ChainInfo::ChainInfo() :
	_iLen(0), _nDevs(0), _hLen(0), _hDevs(0), _mLen(0), _mDevs(0), _iSpeed(0), _valid(false) 
{
}

JTagMaster::ChainInfo::ChainInfo(JTagMaster::ChainInfo const &rhs) :
	_chain(rhs._chain),
	_iLen (rhs._iLen), 
	_nDevs(rhs._nDevs), 
	_hLen (rhs._hLen), 
	_hDevs(rhs._hDevs),
	_mLen (rhs._mLen), 
	_mDevs(rhs._mDevs),
	_iSpeed(rhs._iSpeed),
	_valid(rhs._valid) 
{
}

JTagMaster::ChainInfo &JTagMaster::ChainInfo::operator=(JTagMaster::ChainInfo const &rhs)
{
	if (this != &rhs) {
		_chain = rhs._chain;
		_iLen  = rhs._iLen;
		_nDevs = rhs._nDevs;
		_hLen  = rhs._hLen;
		_hDevs = rhs._hDevs;
		_mLen  = rhs._mLen;
		_mDevs = rhs._mDevs;
        _iSpeed= rhs._iSpeed;
		_valid = rhs._valid;
	}
	return *this;
}

//---------------------------------------------------
void JTagMaster::ChainInfo::addDevice(Core::JTagDevice *dev)
{
	for(JTagChain::iterator itr(_chain.begin()), itrEnd(_chain.end()); itr != itrEnd; ++itr) {
		JTagDevice *device(*itr);
		if (dev == device)
			COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Device already registered to Port", 
						 ("Device:"+dev->getName()));
		if (dev->getChainIndex() == device->getChainIndex())
		 	COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Device.chainIndex already registered to Port",
						 ("Device:"+dev->getName()));
	}

	if (_chain.empty() ||	// Empty chain, just insert device.
	    dev->getChainIndex() > _chain.back()->getChainIndex()) // Larger than last device.
		_chain.push_back(dev);
	else if (dev->getChainIndex() < (*_chain.begin())->getChainIndex())
		_chain.insert(_chain.begin(), dev);
	else
		for(JTagChain::iterator itr(_chain.begin()), itrEnd(_chain.end()); itr != itrEnd; ++itr)
			if (dev->getChainIndex() < (*itr)->getChainIndex()) {
				_chain.insert(itr, dev);
				break;
			}
    _iSpeed = 0; // Revert to master max speed setting when changed.
}

//---------------------------------------------------
void JTagMaster::ChainInfo::countDevices()
{
	int nDev = 0, hDev = 0, dIdx = -1;
	for(JTagChain::iterator dItr(_chain.begin()), dItrEnd(_chain.end()); dItr != dItrEnd; ++dItr) {
		JTagDevice *device(*dItr);
		if (device->getChainIndex() <= dIdx) 
			COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Device index non-sequentual.",
						 ("Device:"+device->getChainIndex()));

		if (device->isDangling()) ++hDev;
		else if (hDev > 0)
			COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Dangling device(s) only allowed on end of chain.",
						 ("Device:"+device->getChainIndex()))
		++nDev;
		dIdx  = device->getChainIndex();
	}
	_nDevs = nDev;
	_hDevs = hDev;
	_valid = false;				// Assure validity is reset, incase rescanned.
}

//---------------------------------------------------
void JTagMaster::ChainInfo::clearHiddenDevs()
{
	_hDevs = 0;
}

void JTagMaster::ChainInfo::setInstrLen(int iLen, int hLen, int measLen, int measDev)
{
	_iLen = iLen; 
	_hLen = hLen;
	int expLen = iLen - hLen;
	_valid = (measLen == expLen);

	int expDev = _nDevs - _hDevs;
	if ((measLen != expLen) && (measDev != expLen)) {
		_mLen  = measLen;
		_mDevs = measDev;
	}
	std::string dbgMode;
	Cosmos::EnvAccess::getStr(dbgMode,"PHX_JTAG_DBG");
	if (dbgMode == "ON")
		HWContext::getCurrentThreadHWContext().getCOut()		
			<< "JTAG instr len MEAS EXP = " << measLen << ":" << expLen << std::endl;
}

void JTagMaster::ChainInfo::setIndependentSpeed(int spd)
{
	_iSpeed = spd;
}

//----------------------------------------------------
void JTagMaster::ChainInfo::output(std::ostream &str, bool pValid, std::string const &offs) const
{
	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<ChainInfo>"
			<< "<NumDev>"<<_nDevs<<"</NumDev>"
			<< "<IRLen>"<<_iLen  <<"</IRLen>";
		if (_iSpeed > 0) str << "<Speed>"<<_iSpeed<<"</Speed>";
		if (_hDevs > 0) 
			str << "<Hidden>"
				<< "<NumDev>"<<_hDevs<<"</NumDev>"
				<< "<IRLen>"<<_hLen<<"</IRLen>"
				<< "</Hidden>";
		if (!_valid) str << ((pValid)?"<NotAvailable/>":"<NotValidated/>");
		str << std::endl;

		int dIdx = 0;
		for(JTagChain::const_iterator dItr(_chain.begin()), dItrEnd(_chain.end()); dItr != dItrEnd; ++dItr, ++dIdx)
			str << "<Link id='"<<dIdx<<"'>"<< *(*dItr) << "</Link>" << std::endl;
		str << "</ChainInfo>";
	}
	else {
		str << _nDevs << " devices, " << _iLen << "bit IR length";
		if (_iSpeed > 0) str << ", independent "<<_iSpeed<<"MHz speed";
		if (_hDevs > 0) 
			str << ", with " << _hDevs << " device and " << _hLen << " IR bits hidden";
		if (_mDevs > 0) 
			str <<", measured "<<_mDevs << " devices, " << _mLen << " IR length";
		if (!_valid && ((_nDevs > 0) || (_mDevs > 0))) 
			str << ", **** Not " << ((pValid) ? "available" : "validated") << " ********";
		str << "." << std::endl;

		int dIdx = 0;
		for(JTagChain::const_iterator dItr(_chain.begin()), dItrEnd(_chain.end()); dItr != dItrEnd; ++dItr, ++dIdx)
			str << offs << "  Dev[" << dIdx << "]:" << *(*dItr) << std::endl;
	}
}

//----------------------------------------------------
