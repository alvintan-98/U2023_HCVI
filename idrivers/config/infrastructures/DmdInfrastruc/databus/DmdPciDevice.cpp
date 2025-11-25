/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/process/ProcessInfo.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "DmdIdTranslator.h"
#include <iomanip>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <errno.h>

#include "windrvr.h" // PLX9656 registers and PCI Access driver.

using namespace LTXC;
using Diamond::DmdPciDevice;

namespace {
	enum { PAGE_SHIFT = 12,
		   PAGE_SIZE  = (1 << PAGE_SHIFT),
		   PAGE_MASK  = (~(PAGE_SIZE-1)),

		   HWADDR_MASK   = 0xffff0000,
		   KERNEL_BUFF_SIZE = 0x10000     // 9656 DMA buffer fixed to 64k bytes.
	};

	class RecoveryInfo {
		typedef std::map<unsigned int, unsigned int> RegData;
		RegData _cfgData;
		RegData _plxData;

	public:
		RecoveryInfo()  { }
		~RecoveryInfo() { }
		
		void reloadState(Core::PciDevice &dev) {
			Core::PciDevice::ConfigSpace &cfg(dev.getConfigSpace());
			for(RegData::const_iterator itr(_cfgData.begin()), etr(_cfgData.end()); itr != etr; ++itr)
				cfg.wr32(itr->first, itr->second);

			if (!_plxData.empty()) {
				Core::PciDevice::BarSpace bar0(dev, dev.getBar(0), dev.getBarSize(0));
				for(RegData::const_iterator itr(_plxData.begin()), etr(_plxData.end()); itr != etr; ++itr)
					bar0.wr32(itr->first, itr->second);
			}
		}

		void reloadState(Core::HWContext &hwc, const Core::InstrumentInfo &iInfo) {
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(iInfo.getInstr().getBus().getRegisterBus("DmdCfgBus"));
			for(RegData::const_iterator itr(_cfgData.begin()), etr(_cfgData.end()); itr != etr; ++itr)
				reg.write(itr->first, itr->second);

			if (!_plxData.empty()) {
				reg.setRegisterBus(iInfo.getInstr().getBus().getRegisterBus("Plx9656"));
				for(RegData::const_iterator itr(_plxData.begin()), etr(_plxData.end()); itr != etr; ++itr)
					reg.write(itr->first, itr->second);
			}
		}

		bool parseData(const char *buf) {
			if (!buf[0]) return true; // Read next line.
			int rTyp;
			unsigned int rAddr, rVal;
			if (sscanf(buf, "%d: %x %x", &rTyp, &rAddr, &rVal) != 3) 
				return false;		// Let outer loop pick it up.

			if (rTyp == 0) _cfgData[rAddr] = rVal;
			else           _plxData[rAddr] = rVal;
			return true;
		}

		void _saveData(Core::Register &reg, int id, int addr, unsigned int mask, RegData &rDat, std::ofstream &fsav) {
			unsigned int rval(0);
			rval = reg.read(addr);
			rval &= mask;
			rDat[addr] = rval;
			if (fsav.good()) 
				fsav<<id<<": "<<std::hex<<addr<<" "<<rval<<std::dec<<std::endl;
		}

		void saveState(Core::HWContext &hwc, const Core::InstrumentInfo &iInfo, std::ofstream &fsav) {
			_cfgData.clear();
			_plxData.clear(); // Clear any existing data.
			Core::Register &reg(hwc.getRegister());

			reg.setRegisterBus(iInfo.getInstr().getBus().getRegisterBus("DmdCfgBus"));
			_saveData(reg, 0, 0x04, 0x0000ffff, _cfgData, fsav); //  4 : PCI-Command
			_saveData(reg, 0, 0x0C, 0x0000ffff, _cfgData, fsav); //  C : PCI-Cache/BusLatency
			_saveData(reg, 0, 0x3C, 0xffffffff, _cfgData, fsav); // 3C : Latency/Interupt info.
			_saveData(reg, 0, 0x44, 0x00009f03, _cfgData, fsav); // 44 : PMI control.
			_saveData(reg, 0, 0x48, 0x00ca0000, _cfgData, fsav); // 48 : Hot Swap control.

			reg.setRegisterBus(iInfo.getInstr().getBus().getRegisterBus("Plx9656"));
			_saveData(reg, 1, 0x08, 0xffffffff, _plxData, fsav); //  8 : Local latency.
			_saveData(reg, 1, 0x18, 0xffffffff, _plxData, fsav); // 18 : Local space descriptor
		}

		void _setFixedParams(DmdPciDevice::PciInfo &parms) {
			//                                  Fixed ConfigSpace info.
			_cfgData[0x10] = parms.bar[0].addr; // BAR0 = 9656 mapped space from Kernel.
			_cfgData[0x14] = 0;                 // BAR1 = IO disabled;
			_cfgData[0x18] = parms.bar[2].addr; // BAR2 = board mapped space from Kernel.
			_cfgData[0x1C] = 0;                 // BAR3 = disabled;
			_cfgData[0x20] = 0;                 // BAR4 = disabled;
			_cfgData[0x24] = 0;                 // BAR5 = disabled;
			_cfgData[0x30] = 0;                 // ROM Space disabled;

			_plxData[0x00] = 0xffffffff ^ (parms.bar[2].size-1); // 00 : LocalSpace0 map size.
			_plxData[0x04] = 0x00000001;        // 04 : LocalSpace0 enable + address offset(0).
			_plxData[0x1C] = 0xffff0000;        // 1C : MasterPci range to min setting.
			_plxData[0xF0] = 0x00000000;        // F0 : Local space1= disabled.
			_plxData[0xF4] = 0x00000000;        // F4 : Local space1= disabled.
		}
		
		static int key(Diamond::DmdPciDevice::PciInfo &parms) {
			int id((parms.id.dev&0xffff)<<16);
			id |= (parms.pci.bus &0xff)<<8;
			id |= (parms.pci.slot&0x1f)<<3;
			id |= (parms.pci.func&0x07);
			return id;
		}

	private:
		RecoveryInfo(const RecoveryInfo&);
		RecoveryInfo &operator=(const RecoveryInfo&);
	};
	Cosmos::Mutex _myMutex;

	std::string _recoveryFName;
        struct RecoveryTable {
            RecoveryTable() {}
            ~RecoveryTable() {
                for (std::map<int, RecoveryInfo*>::iterator itr = infoMap.begin(); itr!=infoMap.end(); itr++)
                    delete itr->second;
                infoMap.clear();
            }
            std::map<int, RecoveryInfo*> infoMap;
        };
	RecoveryTable _recoveryTable;
}

//-------------------------------------------------------------------------
//-------------------------------------------------------------------------
// Power/reset recovery:
void DmdPciDevice::initPowerOnState(std::ofstream *outFile)
{
	Cosmos::Mutex::Lock lock(_myMutex);
	if (_recoveryFName.empty()) {

		_recoveryFName = "/tmp/" + Cosmos::ProcessInfo::getHostName() + "_testhead_cfg.txt";

		std::ifstream fReader(_recoveryFName.c_str());
		if (!fReader) return; // No reader, nothing to load.

		char buf[256];
		buf[0] = 0;
		while(true) { // Scan thCfg file for last saved info.
			if (!buf[0]) // Read next line.
				if (!fReader.getline(buf, sizeof(buf)))
					break;			// Done with input.

			DmdPciDevice::PciInfo savedPci;
			memset(&savedPci,0,sizeof(savedPci));
			if (sscanf(buf, "%d) %02x:%02x.%x %04x:%04x",
					   &savedPci.imaSlot,
					   reinterpret_cast<unsigned*>(&savedPci.pci.bus),
					   reinterpret_cast<unsigned*>(&savedPci.pci.slot),
					   reinterpret_cast<unsigned*>(&savedPci.pci.func),
					   reinterpret_cast<unsigned*>(&savedPci.id.ven),
					   reinterpret_cast<unsigned*>(&savedPci.id.dev)) == 6) {

				RecoveryInfo *info(0);
				int key(RecoveryInfo::key(savedPci));
				std::map<int, RecoveryInfo*>::const_iterator itr(_recoveryTable.infoMap.find(key));
				if (itr != _recoveryTable.infoMap.end()) info = itr->second;
				else _recoveryTable.infoMap[key] = info = new RecoveryInfo;

				while(fReader.getline(buf, sizeof(buf)) && info->parseData(buf));
			}
			else buf[0] = 0; // Skip to next line.
		}
	}
	if (outFile)   // Open file to write, truncating current contents.
		outFile->open(_recoveryFName.c_str(), std::ios_base::out | std::ios_base::trunc);
}

// Open the driver which will force it to check if the PCI 
//  needs to be re-initialized due to power cycle
bool DmdPciDevice::reloadPwrOnState(Core::HWContext &hwc)
{
	Cosmos::Mutex::Lock lock(_myMutex);
	std::map<int, RecoveryInfo*>::const_iterator itr(_recoveryTable.infoMap.find(RecoveryInfo::key(_parms)));
	if (itr == _recoveryTable.infoMap.end()) 
		return false;

	itr->second->_setFixedParams(_parms);
	if (&getInstrInfo() == &Core::InstrumentInfo::getNullInfo())
		itr->second->reloadState(*this);
	else 
		itr->second->reloadState(hwc, getInstrInfo());

	return true;
}

void DmdPciDevice::savePwrOnState(Core::HWContext &hwc, std::ofstream &fout)
{
	Cosmos::Mutex::Lock lock(_myMutex);

	std::map<int, RecoveryInfo*>::iterator itr(_recoveryTable.infoMap.insert(std::map<int, RecoveryInfo*>::value_type(RecoveryInfo::key(_parms),static_cast<RecoveryInfo*>(NULL))).first);
	if (!itr->second) itr->second = new RecoveryInfo;

	if (fout.good())
		fout<<_parms.imaSlot<<") "<<std::hex
			<<_parms.pci.bus<<":"<<_parms.pci.slot<<"."<<_parms.pci.func
			<<" "<<_parms.id.ven<<":"<<_parms.id.dev
			<<std::dec<<std::endl;
	itr->second->saveState(hwc, getInstrInfo(), fout); // Read values and save to file.
	if (fout.good()) fout<<std::endl;
}

//------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------
DmdPciDevice::DmdPciDevice(DmdPciDevice::PciInfo &parms):
	PciDevice(Core::InstrumentInfo::getNullInfo(), "NullDmdPciDevice"),
	_parms(parms), _valid(false), _dmaMutex(__FILE__), _dmaFd(-1), _wdDma(0)
{
	int dfltFd(Core::TesterBusIf().isSimMode()?-2:-3);
	for(int i(0); i < 6; ++i) {	// -2 == Sim Mode, -3 == Real-NotOpened.
		_fds[i]     = dfltFd;	// Indicate open has not been tried.
		_barAddr[i] = 0;		// 0 indicates mapping was not tried.
	}
	_cfgSpace.setParent(*this);

	// Assure valid setup.
	if (_parms.bar[0].size != 512) return; // Bar0 == 9656 space: 512 bytes fixed.
	if (_parms.bar[2].size == 0)   return; // Bar2 == Instrument space.
	if (!DmdIdTranslator::validPciId(_parms.id.ven,_parms.id.dev)) return;
	_valid = true;
}

DmdPciDevice::~DmdPciDevice()
{
	{
		Cosmos::Mutex::Lock lock(_dmaMutex);
		if (_wdDma != 0) {
			WD_DMA *wdDma(static_cast<WD_DMA*>(_wdDma));
			_wdDma = 0;
			munmap((void *)wdDma->pUserAddr, wdDma->dwBytes);
			WD_IOCTL_HEADER wdIoHdr;
			memset(&wdIoHdr,0,sizeof(WD_IOCTL_HEADER));
			wdIoHdr.pData = wdDma;
			wdIoHdr.dwSize= sizeof(WD_DMA);
			ioctl(_dmaFd, IOCTL_WD_DMA_UNLOCK, &wdIoHdr);
			delete wdDma;
			close(_dmaFd);
		}
	}

	for(int i(0); i < 6; ++i)
		if (_fds[i] >= 0) {
			if(_barAddr[i] > reinterpret_cast<void*>(0)) { // Unmap the BAR mapping
				if (getBarSize(i) >= PAGE_SIZE) 
					munmap(_barAddr[i], getBarSize(i));
				else {
					char *baddr((char*)_barAddr[i]);
					baddr -= _parms.bar[i].addr & ~PAGE_MASK;
					munmap(baddr, PAGE_SIZE);
				}
			}
			close(_fds[i]); // Close the file descriptor
		}
}

void DmdPciDevice::updateId(unsigned int venId, unsigned int devId)
{
	_parms.id.ven = venId;
	_parms.id.dev = devId;
}

//------------------------------------------------------------------------------------
bool DmdPciDevice::isValid()         const    { return _valid; }

unsigned int DmdPciDevice::getBus()  const    { return _parms.pci.bus; }
unsigned int DmdPciDevice::getSlot() const    { return _parms.pci.slot; }
unsigned int DmdPciDevice::getFunc() const    { return _parms.pci.func; }

unsigned int DmdPciDevice::getImaSlot() const { return _parms.imaSlot; }

unsigned int DmdPciDevice::getVendorID() const { return _parms.id.ven; }
unsigned int DmdPciDevice::getDeviceID() const { return _parms.id.dev; }

int DmdPciDevice::getBarSize(unsigned int i) { 
	return i<6 ? _parms.bar[i].size : 0; 
}

//---------------------------------------------------------------------------
int DmdPciDevice::_getFD(unsigned int idx)
{
	if (!getBarSize(idx)) return -1;
	if (_fds[idx] >= -2) return _fds[idx];

	// We don't have the device open, then try to open it.
	char devName[100];
	sprintf(devName, "/dev/pci_access%02x:%02x.%01x.%01x",
			_parms.pci.bus, _parms.pci.slot, _parms.pci.func, idx);
	_fds[idx] = open(devName, O_RDWR);
	if (_fds[idx] < 0) { // Failed to open the device.
		std::cout<<"Could not open "<<devName
				 <<Cosmos::ErrorData::getSysErrNumString(errno)
				 <<std::endl;
		_fds[idx] = -1;			// Set to not retry again.
	}
	return _fds[idx];
}

Core::PciDevice::ConfigSpace &DmdPciDevice::getConfigSpace() 
{
	_cfgSpace.setParent(*this);	// Use the base driver for configspace access.
	return _cfgSpace;
}

void *DmdPciDevice::getBar(unsigned int idx)
{
	if (!getBarSize(idx)) return NULL;

	// If we have tried to get the address, just return it
	if (_barAddr[idx] != 0)
		return (_barAddr[idx] == MAP_FAILED) ? NULL : _barAddr[idx];

	int fd(_getFD(idx));
	if (fd < 0) return NULL; 		// SimMode / error condition.
	int poffs(0), psize(getBarSize(idx));
	if (psize < PAGE_SIZE) {
		psize = PAGE_SIZE;
		poffs = _parms.bar[idx].addr & ~PAGE_MASK;
	}
	_barAddr[idx] = mmap(0, psize, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (_barAddr[idx] == MAP_FAILED) {
		std::cout<<"Could not perform BAR mmap:"
				 <<Cosmos::ErrorData::getSysErrNumString(errno)
				 <<std::endl;
		return NULL;
	}
	if (poffs) {
		char *baddr((char*)_barAddr[idx]);
		baddr += poffs;
		_barAddr[idx] = baddr;
	}
	return _barAddr[idx];
}

int DmdPciDevice::devIoctl(int ioCmd, unsigned int idx, void *ioArgs)
{
	int fd(_getFD(idx));
	if (fd >= 0)
		return ioctl(fd, ioCmd, ioArgs);
	else if (fd == -2) return 0; // Sim Mode, no driver to access.

	Cosmos::BitMask validBars;
	for(int i(0); i<6; ++i)
		if (_parms.bar[i].size > 0) validBars += i;
	std::stringstream detail;
	detail <<"Index= "<<idx<<", Valid= "<<validBars;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrInfo().getName()+":InstrPci:"+getName()+
				  ":DmdPciDevice:devIoctl() Illegal barspace"), detail.str());
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
DmdPciDevice::ConfigAccess::ConfigAccess():
	_par(0)
{
}

DmdPciDevice::ConfigAccess::~ConfigAccess()
{
}

void DmdPciDevice::ConfigAccess::setParent(DmdPciDevice &par)
{ 
	_par = &par;
}

void DmdPciDevice::ConfigAccess::wr8(unsigned int offs, unsigned char val)
{
	if (!_par) return;
	int fd = _par->_getFD(0);
	if (fd < 0) return;  // Sim Mode / open error, no driver to access.

	Cosmos::Mutex::Lock lock(_mutex);
	if ((lseek(fd, offs, SEEK_SET) < 0) ||
		(write(fd, &val, 1) < 0)) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_par->getName()+".DmdConfig:wr8 returned errno status"), 
					 Cosmos::ErrorData::getSysErrNumString(errno));
}

void DmdPciDevice::ConfigAccess::wr16(unsigned int offs, unsigned short val)
{
	if (!_par) return;
	int fd = _par->_getFD(0);
	if (fd < 0) return;  // Sim Mode / open error, no driver to access.

	Cosmos::Mutex::Lock lock(_mutex);
	if ((lseek(fd, offs, SEEK_SET) < 0) ||
		(write(fd, &val, 2) < 0)) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_par->getName()+".DmdConfig:wr16 returned errno status"),
					 Cosmos::ErrorData::getSysErrNumString(errno));
}

void DmdPciDevice::ConfigAccess::wr32(unsigned int offs, unsigned int val)
{
	if (!_par) return;
	int fd = _par->_getFD(0);
	if (fd < 0) return;  // Sim Mode / open error, no driver to access.

	Cosmos::Mutex::Lock lock(_mutex);
	if ((lseek(fd, offs, SEEK_SET) < 0) ||
		(write(fd, &val, 4) < 0)) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_par->getName()+".DmdConfig:wr32 returned errno status"), 
					 Cosmos::ErrorData::getSysErrNumString(errno));
}

unsigned char DmdPciDevice::ConfigAccess::rd8(unsigned int offs)
{
	if (!_par) return 0;
	int fd = _par->_getFD(0);
	if (fd < 0) return 0;  // Sim Mode / open error, no driver to access.

	unsigned char val(0);
	Cosmos::Mutex::Lock lock(_mutex);
	if ((lseek(fd, offs, SEEK_SET) < 0) ||
		(read (fd, &val, 1) < 0)) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_par->getName()+".DmdConfig:rd8 returned errno status"), 
					 Cosmos::ErrorData::getSysErrNumString(errno));
	return val;
}

unsigned short DmdPciDevice::ConfigAccess::rd16(unsigned int offs)
{
	if (!_par) return 0;
	int fd = _par->_getFD(0);
	if (fd < 0) return 0;  // Sim Mode / open error, no driver to access.

	unsigned short val(0);
	Cosmos::Mutex::Lock lock(_mutex);
	if ((lseek(fd, offs, SEEK_SET) < 0) ||
		(read (fd, &val, 2) < 0)) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_par->getName()+".DmdConfig:rd16 returned errno status"), 
					 Cosmos::ErrorData::getSysErrNumString(errno));
	return val;
}

unsigned int DmdPciDevice::ConfigAccess::rd32(unsigned int offs)
{
	if (!_par) return 0;
	int fd = _par->_getFD(0);
	if (fd < 0) return 0;  // Sim Mode / open error, no driver to access.

	unsigned int val(0);
	int skval(0);
	Cosmos::Mutex::Lock lock(_mutex);
	if (((skval=lseek(fd, offs, SEEK_SET)) < 0) ||
	    (read (fd, &val, 4) < 0)) {
	  skval = read (fd, &val, 4);
	  std::cout << "Error in DmdPciDevice::ConfigAccess::rd32, offs = " << offs << ", val = " << val << ", errno = " << errno << std::endl;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_par->getName()+".DmdConfig:rd32 returned errno status"), 
					 Cosmos::ErrorData::getSysErrNumString(errno));
	}
	return val;
}

//---------------------------------------------------------------------------
void DmdPciDevice::print(std::ostream &str) const
{
	PciDevice::print(str);
	if (!_valid) str<<" = UNDEFINED";
	else {
		const std::string &tname(DmdIdTranslator::dmdTypeName(_parms.id.ven, _parms.id.dev, "partNum unknown"));
		if (getName() != tname)
			str<<" = "<<tname;
	}
}

//---------------------------------------------------------------------------
void *DmdPciDevice::_initDmaBuff(unsigned int reqSize)
{
	if (_wdDma != 0) 
		return (void *) static_cast<WD_DMA*>(_wdDma)->pUserAddr;

	if (Core::TesterBusIf().isSimMode())
		return 0;

	WD_IOCTL_HEADER wdIoHdr;
	memset(&wdIoHdr,0,sizeof(WD_IOCTL_HEADER));
	WD_DMA *wdDma(new WD_DMA);
	memset(wdDma,0,sizeof(WD_DMA));		
	wdDma->dwBytes   = KERNEL_BUFF_SIZE; // 9656 DMA buffer fixed to 64k bytes.
	wdDma->dwOptions = DMA_KERNEL_BUFFER_ALLOC;
	wdIoHdr.pData = wdDma;
	wdIoHdr.dwSize= sizeof(WD_DMA);
	int dStat(open("/dev/pci_access", O_RDWR));
	if (dStat >= 0) {
		_dmaFd = dStat; // One Memory block per fd.
		dStat = ioctl(_dmaFd, IOCTL_WD_DMA_LOCK, &wdIoHdr);
	}
	if (dStat >= 0) {
		// 32_to_64_porting
		wdDma->pUserAddr = mmap(0, wdDma->dwBytes, PROT_READ | PROT_WRITE, MAP_SHARED,
								_dmaFd, wdDma->pKernelAddr);
		if ((void *)(wdDma->pUserAddr) != MAP_FAILED) {
			_wdDma = wdDma;		// Good mapping, update pointer.
			return (void *)(wdDma->pUserAddr);
		}
	}
	if (_dmaFd >= 0) close (_dmaFd);
	_dmaFd = -1;
	std::stringstream detail;
	detail<<"Buff size="<<wdDma->dwBytes<<", reqSize="<<reqSize;
	if (dStat >= 0) 
		detail<<", mmap failed for kernel buffer: 0x"<<std::hex<<wdDma->pKernelAddr<<std::dec;
	detail<<", "<<Cosmos::ErrorData::getSysErrNumString(errno);
	delete wdDma;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrInfo().getIndexName()+":DmdPciDevice:_initDmaBuffer: Allocation error"), 
				 detail.str());
}

//---------------------------------------------------------------------------
namespace {
	// Standard PCI Status register address and bit definitions.
	enum { PCISR_ADDR = 0x06,
		   PCISR_MDP=0x0100,
		   PCISR_STA=0x0800,
		   PCISR_RTA=0x1000,
		   PCISR_RMA=0x2000,
		   PCISR_MSE=0x4000,
		   PCISR_DPE=0x8000,
		   PCISR_ALL=(PCISR_MDP | PCISR_STA | PCISR_RTA | PCISR_RMA | PCISR_MSE | PCISR_DPE)
	};
}

DmdPciDevice::DmaControl::DmaControl(DmdPciDevice &dev, Core::RegisterBus &bus,
									 unsigned int lbusAddr, unsigned int reqSz):
	_dev(dev), _bus(bus), _lock(_dev._dmaMutex), _bufSize(0), _mode(0),
	_dmaBuff(0)
{
        _dmaBuff = dev._initDmaBuff(reqSz);
	WD_DMA *wdDma(static_cast<WD_DMA*>(_dev._wdDma));
	_bufSize = wdDma->Page[0].dwBytes;

	if (_bufSize > 0) {
		Core::HwAccess reg;   // LocalBus-MasterMode: setup 9656 pass-thru window.
		reg.setRegisterBus(_bus);
		reg.write(P9656_INTCSR, 0x00000080); // Disable interupts and clear parity error flag.
		reg.write(P9656_DMRR,   HWADDR_MASK); // Limit to needed range only.
		reg.write(P9656_DMLBAM, lbusAddr);    //  CPU address programmed into BI for transfer.
		unsigned int memPtr(wdDma->Page[0].pPhysicalAddr & HWADDR_MASK);
		reg.write(P9656_DMPBAM, memPtr | 1);  // Set CpuMemory pointer and masterMode enable.
	}
}

DmdPciDevice::DmaControl::DmaControl(int mode, unsigned int reqSz, DmdPciDevice &dev, Core::RegisterBus &bus):
	_dev(dev), _bus(bus), _lock(_dev._dmaMutex), _bufSize(0), _mode(mode),
	_dmaBuff(0)
{
        _dmaBuff = dev._initDmaBuff(reqSz);
	WD_DMA *wdDma(static_cast<WD_DMA*>(_dev._wdDma));
	_bufSize = wdDma->Page[0].dwBytes;

	if (_bufSize > 0) {
		Core::HwAccess reg;
		reg.setRegisterBus(_bus);
		reg.write(P9656_INTCSR,  0x00000080); // Disable interupts and clear parity error flag.
		//reg.write(P9656_CNTRL,   0x100D767C); // Set to DMA Multi-word mode.
		//reg.write(P9656_DMATHR,  0x00020a02); // DMA tunning
		reg.write(P9656_DMAMODE, 0x00000043 | ((mode&4)?0:0x800)); // DMA mode, fixed addr or block mode.
		reg.write(P9656_DMADPR,  ((mode & 1)?1:9)); // Direction.
	}
}

DmdPciDevice::DmaControl::~DmaControl()
{
	if (_bufSize > 0) {
		Core::HwAccess reg;
		reg.setRegisterBus(_bus);
		reg.write(P9656_DMPBAM,  0); // Disable maserMode access.
		reg.write(P9656_DMACSR,  4); // Abort remaining DMA mode.
		reg.write(P9656_DMAMODE, 0); // Disable DMA mode.
	}
}

void DmdPciDevice::DmaControl::doMove(unsigned int dSize, unsigned int hwAddr)
{
	if (dSize > _bufSize) dSize = _bufSize;
	if (!dSize) return;

	WD_DMA *wdDma(static_cast<WD_DMA*>(_dev._wdDma));
	unsigned int memPtr(wdDma->Page[0].pPhysicalAddr & HWADDR_MASK);

	Core::HwAccess reg;
	reg.setRegisterBus(_bus);
	reg.write(P9656_DMALADR, hwAddr);  // Set localBus address.
	reg.write(P9656_DMAPADR, memPtr);  // Set PCI bus address to CPU buffer.
	reg.write(P9656_DMASIZ,  dSize);   // Set Dma move size.

	_dev.getConfigSpace().wr16(PCISR_ADDR, PCISR_ALL); // Clear PCI status for start of transfer.

	reg.write(P9656_DMACSR, 0x3);   // Trigger DMA to run.
	reg.read(P9656_DMACSR);

	Cosmos::MicroSecDelay::wait(dSize/100); // Initial wait, 100MBs.

	Cosmos::MicroSecDelay timeOut(200000); // Time-out wait.
	unsigned int dstat, tcnt(0);
	while((((dstat = reg.read(P9656_DMACSR)) & 0x10) == 0) && !timeOut.isDone()) {
		Cosmos::MicroSecDelay::wait(50);
		++tcnt;
	}
	if ((dstat & 0x10) == 0)
		dstat = reg.read(P9656_DMACSR);

	reg.write(P9656_DMACSR, 0);   // Clear enable 
	if ((dstat & 0x10) == 0) {
		reg.write(P9656_DMACSR, 0x4); // Trigger an abort.
		reg.read(P9656_DMACSR);
		std::stringstream detail;
		detail<<"DataSize="<<dSize<<", hwAddr=0x"<< std::hex << hwAddr<<", DmaStat=0x"<<dstat << std::dec
			  <<", PciStat="<<reinterpret_cast<void*>(_dev.getConfigSpace().rd16(PCISR_ADDR))
			  <<", tcnt="<<tcnt<<", FinalStat=0x"<< std::hex << reg.read(P9656_DMACSR) << std::dec;
		const char *mname(0);
		switch (_mode) {
		case DmaWr: mname = "DmaWr"; break;
		case DmaRd: mname = "DmaRd"; break;
		case BlkWr: mname = "BlkWr"; break;
		case BlkRd: mname = "BlkRd"; break;
		default:  mname = "Unknown"; break;
		}
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_dev.getInstrInfo().getIndexName()+":"+
					  _dev.getInstrInfo().getName()+":Plx9656 "+mname+" transfer error"), detail.str());
	}
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
