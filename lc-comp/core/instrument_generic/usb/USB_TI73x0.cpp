/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "USB_TI73x0.h" // Assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"

#include <sstream>
#include <iomanip>

using namespace LTXC;
using Core::TI_USBHost;

namespace {
	const unsigned int DEV_STAT  = 0x0070;
	const unsigned int DEV_ERRCORRECTABLE = 0x00010000;
	const unsigned int DEV_ERRNONFATAL    = 0x00020000;
	const unsigned int DEV_FATAL          = 0x00040000;
	const unsigned int DEV_UNSUP_REQST    = 0x00080000;

    // I2C eeprom access through PCI config space.
	const unsigned int I2C_DATA    = 0xb0; // I2c write/read data.
	const unsigned int I2C_ADDR    = 0xb1; // I2c write address byte.
	const unsigned int I2C_DEVID   = 0xb2; // I2c dev address.  Bit0 = R/Wn
	const unsigned int I2C_CSR     = 0xb3; // Config space byte 

    // I2C_CSR bit definitions:
	const unsigned int I2C_CSR_IDONLY = 0x80;  // Send devId only.
	const unsigned int I2C_CSR_BUSY   = 0x30;  // Busy bits
	const unsigned int I2C_CSR_EEDET  = 0x08;  // Eeprom detected (enabled).
	const unsigned int I2C_CSR_ERR    = 0x02;  // Access Err (no Ack)
	const unsigned int I2C_CSR_RERR   = 0x30;  // ROM load Err.

	const unsigned int EEP_DEVID      = 0xa0;  // Hard-wired to I2c address 0.
	const unsigned int EEP_MAXADDR    = 0x7ff; // Limit to 2048 bytes.
	const unsigned int EEP_MAXSIZE    = EEP_MAXADDR+1;
}

//-----------------------------------------------------------------------
TI_USBHost::TI_USBHost(const std::string &name, int numPorts, 
                       const std::vector<std::string> &portNames,
                       Core::PciDevice *dev):
    USB_PciHost(name, numPorts, portNames, dev)
{
}

TI_USBHost::TI_USBHost(const std::string &name, int numPorts, 
                       Core::PciDevice *dev, const char *portNames):
    USB_PciHost(name, numPorts, dev, portNames)
{
}

TI_USBHost::~TI_USBHost()
{
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
TI_USBHost::CfgEeprom::CfgEeprom(const Core::InstrumentInfo &iInfo, int memSize, TI_USBHost &par):
	HwEeprom(iInfo, (par.getName()+":Eep"), memSize), _parent(par)
{
}

TI_USBHost::CfgEeprom::~CfgEeprom()
{
}

//-----------------------------------------------------------------------------
unsigned int TI_USBHost::CfgEeprom::_cmdWait(Core::PciDevice::ConfigSpace &reg) // Wait for the last command.
{
	Cosmos::MicroSecDelay tout(1000); // 1ms timeout delay.
	Cosmos::CpuTickTime startTime;
	int checks(0);
    unsigned int rval(0);
	for(int trys(2); (trys > 0); ) {
		rval = reg.rd8(I2C_CSR);
		if (!(rval & I2C_CSR_BUSY)) return rval;
		Cosmos::MicroSecDelay::wait(250); // Wait 50us before rechecking.
		checks++;
		if (tout.isDone()) --trys;
	}
	Cosmos::CpuTickTime stopTime;
	std::stringstream detail;
	detail<<"Wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks<<", CSR=0x"<<std::hex<<rval<<std::dec;
	COSMOS_THROW(Cosmos::HwError, "TI_USBHost::CfgEeprom: Command wait timeout.", detail.str());
}
	
unsigned int TI_USBHost::CfgEeprom::_waitReady(Core::PciDevice::ConfigSpace &reg) // Wait for Eeprom ready.
{
	_cmdWait(reg);					// Assure last command is fully processed.
	Cosmos::MicroSecDelay tout(8000); // 8ms timeout delay.
	Cosmos::CpuTickTime startTime;
	int checks(0);
    unsigned int rval(0);
    reg.wr8(I2C_CSR, I2C_CSR_IDONLY | I2C_CSR_EEDET);  // Clear I2c state so only the DevId is sent.
	for(int trys(2); (trys > 0); ) {
        reg.wr8(I2C_DEVID, EEP_DEVID);
		rval = _cmdWait(reg); // Do not check status until command is fully processed.
		if (!(rval & I2C_CSR_ERR)) return rval;
		checks++;
		if (tout.isDone()) --trys;
	}
	Cosmos::CpuTickTime stopTime;
	std::stringstream detail;
	detail<<"Wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks<<", CSR=0x"<<std::hex<<rval<<std::dec;
	COSMOS_THROW(Cosmos::HwError, "TI_USBHost::CfgEeprom: TimeOut detected on access.", detail.str());
}

bool TI_USBHost::CfgEeprom::hasError(Core::HWContext &hwc, std::string *str)
{
    Core::PciDevice::ConfigSpace &reg(_parent.getPci().getConfigSpace());
	Cosmos::Mutex::Lock lock(_parent._eepMutex);
	unsigned int hwval(_waitReady(reg));
	bool err(false);
	if ((hwval & I2C_CSR_BUSY) != 0) {
		if (str) *str+= "stuck Busy";
		err = true;
	}
	if (!hwval & I2C_CSR_ERR) {
		if (str) {
			if (err) *str += ", ";
			*str+= "access error";
		}
		err = true;
	}
	if (!hwval & I2C_CSR_RERR) {
		if (str) {
			if (err) *str += ", ";
			*str+= "ROM Read error";
		}
		err = true;
	}
	return err;
}

// For read and write, don't bother with page mode access. We don't need blinding speed here.

int TI_USBHost::CfgEeprom::eWrite(Core::HWContext &hwc, int addr, const unsigned char data[], int sz, bool,bool)
{
	if (sz <= 0) return 0;

    Core::PciDevice::ConfigSpace &reg(_parent.getPci().getConfigSpace());
	Cosmos::Mutex::Lock lock(_parent._eepMutex);

	addr &= EEP_MAXADDR;		// Limit to 2048 bytes.
	if ((sz + addr) > EEP_MAXSIZE)
	  sz =  EEP_MAXSIZE - addr;

	_waitReady(reg);
	reg.wr8 (I2C_CSR,   I2C_CSR_EEDET); // Enable Controller
	for(int idx(0); idx < sz; idx++, addr++) {
	  reg.wr8 (I2C_DATA, data[idx]); // Set EEPROM data
	  reg.wr8 (I2C_ADDR,  addr & 0xFF); // Set byte address
	  reg.wr8 (I2C_DEVID, EEP_DEVID | ((addr & 0x700) >> 7)); // Trigger write.
	  Cosmos::MicroSecDelay::wait(5000);
	  _cmdWait(reg);
	  //        _waitReady(reg);
	}
	return sz;
}

int TI_USBHost::CfgEeprom::eRead(Core::HWContext &hwc, int addr, unsigned char data[], int sz)
{
	if (sz <= 0) return 0;

    Core::PciDevice::ConfigSpace &reg(_parent.getPci().getConfigSpace());
	Cosmos::Mutex::Lock lock(_parent._eepMutex);

	addr &= EEP_MAXADDR;		// Limit to 2048 bytes.
	if ((sz + addr) > EEP_MAXSIZE)
	  sz =  EEP_MAXSIZE - addr;

	_waitReady(reg);
        reg.wr8 (I2C_CSR,   I2C_CSR_EEDET); // Enable Controller
	for(int idx(0); idx < sz; idx++, addr++) {
	  reg.wr8 (I2C_ADDR,  addr & 0xFF); // Set byte address
	  reg.wr8 (I2C_DEVID, (EEP_DEVID | ((addr & 0x700) >> 7) | 1)); // Trigger read.
	  _cmdWait(reg);
	  data[idx] = reg.rd8(I2C_DATA);
	}
	return sz;
}

//-----------------------------------------------------------------------------
