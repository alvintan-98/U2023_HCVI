/*************************************************************************\
* (c) Copyright 2010-2012 LTX-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of LTX-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DIBUI2cBus.h" // Assure can compile standalone.
#include "iomanip"                      // for std::setw()

namespace /*unnamed*/ {
		
	const unsigned long POWER_FAULT   = 0x2;    // I2C_PWR_CSR
	const unsigned long SET_POWER_ON  = 0x1;
	const unsigned long SET_POWER_OFF = 0x0;

	const unsigned long CORE_ENABLE   = 0x80;   // I2C_CTRL

	const unsigned long SLAVE_READ    = 0x01;   // I2C_TX_RX
	const unsigned long SLAVE_WRITE   = 0x00;

	const unsigned long START_BIT     = 0x80u;  // I2C_CSR writes
	const unsigned long STOP_BIT      = 0x40u;
	const unsigned long READ_BIT      = 0x20u;
	const unsigned long WRITE_BIT     = 0x10u;
	const unsigned long TX_NACK_BIT   = 0x08u;

	const unsigned long STATUS_ACK    = 0x80u;  // I2C_CSR status
	const unsigned long BUSY_BIT      = 0x40u;  // Set from Start to Stop
	const unsigned long TIP_BIT       = 0x02u;  // Transfer In Progress
	const unsigned long ARB_LOST      = 0x20u;  // Arbitration Lost

} // end unnamed namespace

using namespace LTXC;
using Diamond::DIBUI2cBus;

//-----------------------------------------------------------------------------
DIBUI2cBus::DIBUI2cBus(Cosmos::Mutex &mu, unsigned int baseReg, const std::string &name, Core::RegisterBus &bus):
	I2C_Bus(name), _regBus(bus), _mutex(mu),
	_baseRegister(baseReg),
	_lastStatus(0), 
	_accumErrs(0)
{
}

DIBUI2cBus::~DIBUI2cBus()
{
}

unsigned int DIBUI2cBus::_calcFunc(unsigned int func)
{
	return (unsigned int) func + _baseRegister;
}

// Returns true on success, false on timeout
bool DIBUI2cBus::_busyWait(Core::Register& reg, unsigned int mask)
{
	int delay_in_uSec(1);
	int time_remaining(15000); // 15mS
	while (time_remaining--) {
		_lastStatus = reg.read(_calcFunc(I2C_CSR));
		if ((_lastStatus & mask) == 0) {
			return true;
		}
		if (time_remaining) {
			Cosmos::MicroSecDelay::wait(delay_in_uSec);
		}
	}
	if (_lastStatus & mask) {
		_accumErrs |= (_lastStatus & mask);
	}
	return false;
}

//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Returns true if there are no errors
bool DIBUI2cBus::_checkStatus(Core::Register &reg)
{
	_busyWait(reg, TIP_BIT);

	// Accum errors builds up all non-Nack type errors.
	unsigned int errBits = _lastStatus & (ARB_LOST | TIP_BIT);
	if (_lastStatus & errBits) {
		_accumErrs |= (_lastStatus & (ARB_LOST | TIP_BIT));
	}
	unsigned int errorBits = _accumErrs | (_lastStatus & STATUS_ACK);

	// Nack errors are included in status check.
	return (errorBits == 0);
}

void DIBUI2cBus::init(Core::HWContext &hwc, Core::I2C_Bus::Speed speed)
{
	double Frequency = 1e6;
	switch(speed) {
	case S4M:   Frequency = 4000e3; break;
	case S1M:   Frequency = 1000e3; break;
	case S400k: Frequency =  400e3; break;
	case S100k: Frequency =  100e3; break;
	}
	static const double I2C_INPUT_CLOCK = (50000000 / 5); // Assume 50MHz pre-divided by 5
	unsigned int prescale = static_cast<unsigned int>(static_cast<int>((I2C_INPUT_CLOCK / Frequency - 1)));

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	// Turn off the core while changing the speed
	unsigned int old_prescale = (reg.read(_calcFunc(I2C_PRESCALE_HI)) << 8) & 0xFF00;
	old_prescale             |= (reg.read(_calcFunc(I2C_PRESCALE_LO)) & 0xFF);
	if (prescale != old_prescale)
	{
		reg.write(_calcFunc(I2C_CTRL), 0); // Core Disable
		reg.write(_calcFunc(I2C_PRESCALE_LO), (prescale & 0xFF));
		reg.write(_calcFunc(I2C_PRESCALE_HI), ((prescale >> 8) & 0xFF));
	}

	reg.write(_calcFunc(I2C_CTRL), CORE_ENABLE);
	reg.write(_calcFunc(I2C_PWR_CSR), SET_POWER_ON); // Power for Loadboard ID Eeprom

	_accumErrs = 0;
}

bool DIBUI2cBus::hasError(Core::HWContext &hwc, std::string *str)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	_checkStatus(reg);

	// Should look at Nack and accumulated errors.
	unsigned int allErrs = _accumErrs;
	if (allErrs & (ARB_LOST | TIP_BIT))
	{
		if (str) {
			*str = "I2C["+name()+"]";
			if (allErrs & ARB_LOST)    *str += " I2C-Collison";
			if (allErrs & TIP_BIT )    *str += " Transfer Timeout";
			*str += " error detected";
		}
		return true;			// SW control errors detected.
	}
	return false; 				// No errors.
}

bool DIBUI2cBus::hasCollision(Core::HWContext &hwc)
{
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);
	_checkStatus(reg);
	return (_lastStatus & ARB_LOST) != 0;
}

// returns true if there are no errors
bool DIBUI2cBus::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool istrt, bool istop)
{
	if (sz <= 0) return false;
#if 0 /* debug */
	std::cout << "DIBUI2cBus::write("
		<< "sz=" << sz
		<< ",istrt=" << (istrt ? "true" : "false")
		<< ",istop=" << (istop ? "true" : "false")
		<< ")\ndata=";
	for (int x=0; x < sz; x++) {
		std::cout
			<< std::hex << std::setfill('0') << std::setw(2) << static_cast<unsigned int>(data[x])
			<< std::setw(1) << " ";
	}
	std::cout << std::setw(1) << std::dec << std::setfill(' ') << std::endl;
#endif /* 0 */

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	bool success = _busyWait(reg, TIP_BIT);
#if 0 /* debug */
	if (!success) {
		std::cout << "Failure 1 in DIBUI2cBus::write(sz=" << sz << ")" << std::endl;
	}
#endif /* 0 */

	for(int i = 0; (i < sz) && success; i++)
	{
		reg.write(_calcFunc(I2C_TX_RX), data[i]);
		success &= _busyWait(reg, TIP_BIT);
#if 0 /* debug */
		if (!success) {
			std::cout << "Failure 2 in DIBUI2cBus::write(i=" << i << ") sz=" << sz << ")" << std::endl;
		}
#endif /* 0 */

		unsigned int write_cmd(WRITE_BIT);
		if (istrt && (i == 0)) {
			write_cmd |= START_BIT;
		}
		unsigned int waitFor(TIP_BIT | STATUS_ACK);
		if (i == (sz-1)) {
			if (istop) {
				write_cmd |= STOP_BIT;
				waitFor = (TIP_BIT | BUSY_BIT);
			} else {
				write_cmd |= TX_NACK_BIT;
			}
		}
		reg.write(_calcFunc(I2C_CSR), write_cmd);
		success &= _busyWait(reg, waitFor);
#if 0 /* debug */
		if (!success) {
			std::cout << "Failure 4 in DIBUI2cBus::write(i=" << i << ") sz=" << sz << ")" << std::endl;
		}
#endif /* 0 */

	}

	return success && _checkStatus(reg);
}

bool DIBUI2cBus::read(Core::HWContext &hwc, unsigned char data[], int sz, bool /*istrt*/, bool istop)
{
	if (sz <= 0) return true;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	bool success = _busyWait(reg, TIP_BIT);

	for (int i = 0; (i < sz) && success; i++)
	{
		if (i < (sz-1)) {
			reg.write(_calcFunc(I2C_CSR), READ_BIT);
			success &= _busyWait(reg, (TIP_BIT | STATUS_ACK));
		} else {
			reg.write(_calcFunc(I2C_CSR), READ_BIT | TX_NACK_BIT);
			success &= _busyWait(reg, TIP_BIT);
		}
		unsigned int recByte = reg.read(_calcFunc(I2C_TX_RX));
		data[i] = (recByte & 0xFF);
	}

	if (istop) {
		unsigned  int write_cmd = (STOP_BIT | WRITE_BIT);
		reg.write(_calcFunc(I2C_CSR), write_cmd);
		success &= _busyWait(reg, TIP_BIT);
	}

	return success && _checkStatus(reg);
}

//-----------------------------------------------------------------------------
// 20120516
// Base class does not have istop in the first write.
bool DIBUI2cBus::blockRead(
	Core::HWContext &hwc,
	const unsigned char wcmd[],
	int wSize,
	const unsigned char rcmd[],
	int rSize,
	unsigned char data[],
	int dSize)
{
	return (write(hwc, wcmd, wSize, true,  true) &&
            write(hwc, rcmd, rSize, true,  false) &&
            read (hwc, data, dSize, false, true));
}

//-----------------------------------------------------------------------------
