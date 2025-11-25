/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "SoftwareI2c.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "cosmlib/time/CpuTickTime.h"
//#include "cosmlib/exception/Exceptions.h"
#include <sstream>

using namespace LTXC;
using Xseries::SoftwareI2c;

//-----------------------------------------------------------------------------
SoftwareI2c::SoftwareI2c(Cosmos::Mutex &mu, int ioReg, const std::string &name, Core::RegisterBus &bus,
	unsigned short clkBit, unsigned short outDataBit, unsigned short inDataBit, unsigned short wrEnableBit)
	: I2C_Bus(name)               // Parent class constructor
	, _regBus(bus)
	, _mutex(mu)
	, _inOutReg(ioReg)
	, _clkOutBit(clkBit)
	, _sdaOutBit(outDataBit)
	, _sdaInBit(inDataBit)
	, _wEnableBit(wrEnableBit)
	, _speed(S100k)
	, _clk_hilo_time(5)
	, _half_clk_time((_clk_hilo_time+1)/2)
	, _regVal(0)
	, _accumErrs(0)
{
	if (_clkOutBit == 0x0000 || _sdaOutBit == 0x0000 || _sdaInBit == 0x0000 ||
		_clkOutBit == 0xffff || _sdaOutBit == 0xffff || _sdaInBit == 0xffff)
	{
		COSMOS_THROW(Cosmos::RuntimeError, "SoftwareI2c:: Illegal bit definition", "");
	}
}

SoftwareI2c::~SoftwareI2c()
{
}

// _taggedWait() is a private method
// It "tags" a register by reading it (like "tagging up" in baseball),
// to make sure all writes are complete, then starts the wait timer.

void SoftwareI2c::_taggedWait(Core::Register &reg, int delay_in_uSec)
{
	// Do the wait the simplest way possible.
	unsigned short readback = reg.read(_inOutReg);
	if ((readback & _sdaInBit) != 0)
		_accumErrs &= ~SDA_STUCK_LOW; // Clear StuckLow bit, it is not stuck anymore.
	Cosmos::MicroSecDelay::wait(delay_in_uSec);	
}

// Clears the previous error state, but may set it again, immediately.
// The only possible error here in init() is data line stuck low.
void SoftwareI2c::init(Core::HWContext &hwc, Core::I2C_Bus::Speed speed)
{
	_speed = speed;
	int periodInUs = 10; // 100KHz
	switch(_speed) {
		case S1M:   periodInUs =  1; break;
		case S4M:   periodInUs =  1; break;
		case S100k: periodInUs = 10; break;
		case S400k: periodInUs =  3; break;
	}

	// Round up to the nearest uSec.  Don't round down (to zero)!!
	_clk_hilo_time = (periodInUs     + 1) / 2; // 50% of period, in uSec
	_half_clk_time = (_clk_hilo_time + 1) / 2; // 25% of period, in uSec

	// Clear any previous errors
	_accumErrs = 0;

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	// Initial condition of register is unknown (read it).
	// Avoid setting SDA (data) high while CLK is high (false start)
	_regVal = reg.read(_inOutReg);

	// Allow resistors to pullup the other bits
	unsigned short otherBits = ~(_clkOutBit | _sdaOutBit | _sdaInBit | _wEnableBit);
	_regVal |= otherBits;

	// Take control of the bus;
	// Care is taken to avoid false start/stop bits.

	//        |   Take
	//        |  Control
	//        |     |
	//        A     B     C    D
	//      __
	// Clk  __\_________________
	//      ________ ___________
	// Data ________/
	//      ______________
	// WP   ______________\_____

	_setLo (reg, _clkOutBit,  _half_clk_time); // A-B
	// Set the input bit high, in case it was inadvertently written low.
	_setHi (reg, _sdaInBit, 0);
	_setHi (reg, _sdaOutBit,  _half_clk_time); // B-C
	// WPROT signal is inverted; write High to enable writes
	_setHi (reg, _wEnableBit, _half_clk_time); // C-D

#if 0 /* debug */
	unsigned short readback = reg.read(_inOutReg);
	std::cout
		<< "SoftwareI2c::init() - register readback = "
		<< "0x" << std::hex << readback << std::dec << std::endl;
#endif /* debug */

	// Check the sdaInBit to detect stuck low.
	// (should be pulled high by external resistor).
	bool isHigh = _getBitVal(reg, _sdaInBit);
	if (!isHigh && !hwc.isSimMode()) {
#if 0 /* debug */
		std::cout << "Error in SoftwareI2c::init() - SDA stuck low"
			<< " (bit 0x" << std::hex << _sdaInBit << std::dec << ")"
			<< std::endl;
#endif /* debug */
		_accumErrs |= SDA_STUCK_LOW;
	}

}; // end init()

void SoftwareI2c::_setLo (Core::Register &reg, unsigned short bitPos, int delayInUsec)
{
	_regVal &= ~bitPos;
	reg.write(_inOutReg, _regVal);
	_taggedWait(reg, delayInUsec);
}

void SoftwareI2c::_setHi (Core::Register &reg, unsigned short bitPos, int delayInUsec)
{
	_regVal |=  bitPos;
	reg.write(_inOutReg, _regVal);
	_taggedWait(reg, delayInUsec);
}

// Reads the state of one data line. true = high, false = low
bool SoftwareI2c::_getBitVal(Core::Register &reg, unsigned short bitPos)
{
	unsigned short readback = reg.read(_inOutReg);
	unsigned short regbit   = (readback & bitPos);
	bool bitVal = (regbit != 0);
	return bitVal;
}

// returns true if errors occurred.
bool SoftwareI2c::hasError(Core::HWContext &hwc, std::string *str)
{
	if (_accumErrs != 0)
	{
		if (str) {
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_regBus);
			unsigned int rval(reg.read(_inOutReg));
			std::stringstream sstr;
			sstr<<"I2C["<<name()<<"]:RegData=0x"<<std::hex<<rval<<std::dec;
			if (_accumErrs & SDA_STUCK_LOW  ) sstr<<" SDA stuck low";
			if (rval == 0) {
				reg.write(_inOutReg, _regVal);
				rval = reg.read(_inOutReg);
				sstr<<" Re-write:0x"<<std::hex<<_regVal<<", Rd:0x"<<rval
					<<" TickTime:0x"<<Cosmos::CpuTickTime::readCpuClockCount()<<std::dec;
			}
			*str = sstr.str();
		}
		return true;			// SW control errors detected.
	}
	return false; 				// No errors.
}

void SoftwareI2c::_sendStart(Core::Register &reg)
{
	// Start bit definition: Data goes low while clock is high.

	// Initial condition of register is clock low, data unknown

	//    Thd:STA          |hold |
	//    Tsu:STA    |setup|
	//         A     B     C     D
	//                ___________
	// Clk  _________/           \_____
	//                      START
	//      ___ ___________
	// Data ___/           \___________

	_setHi(reg, _sdaOutBit, _half_clk_time); // A-B
	_setHi(reg, _clkOutBit, _clk_hilo_time); // B-C Tsu:STA
	_setLo(reg, _sdaOutBit, _clk_hilo_time); // C-D Thd:STA
	_setLo(reg, _clkOutBit, _half_clk_time); // D-

	// Clock cannot change for another half-clock

}; // end _sendStart()

void SoftwareI2c::_sendStop(Core::Register &reg)
{
	// Stop bit definition: Data goes high while clock is high.
	//
	// Initial condition of register should be
	// clock low, data unknown from previous _rawRd() or _rawWr().
	// (but this code does not assume it)

	//       Take    |   Assert
	//      Control  |   Stop
	//         |     |     |
	//       __             ___________
	// Clk   __\___________/      STOP
	//                            state
	// Data  ________             _____
	// Out   ________\___________/

	_setLo(reg, _clkOutBit, _clk_hilo_time);
	_setLo(reg, _sdaOutBit, _clk_hilo_time);
	_setHi(reg, _clkOutBit, _clk_hilo_time);
	_setHi(reg, _sdaOutBit, _clk_hilo_time);

}; // end _sendStop()

// Read one data bit.

bool SoftwareI2c::_rawRdBit(Core::Register &reg)
{

	// Condition of register is clock low, data unknown
	//
	//      A          B           C          |
	//                  ___________
	// Clk  ___________/          R\___________
	//                            ^ Read
	//       _ ...
	// Data /                <valid>          X

	_setHi(reg, _sdaOutBit, _clk_hilo_time); // A
	_setHi(reg, _clkOutBit, _clk_hilo_time); // B
	bool bit = _getBitVal(reg, _sdaInBit);   // Read
	_setLo(reg, _clkOutBit, _clk_hilo_time); // C
	return bit;

}; // end _rawRdBit()


// Write one data bit.
void SoftwareI2c::_rawWrBit(Core::Register &reg, bool isHigh)
{

	// Condition of register is clock low, data unknown
	//
	//        |<----- one bitPos----->|
	//        |<-   |         ->|hold |<
	//      ->|setup|<-         |
	//        A     B           C
	//               ___________
	// Clk  ________/           \_____
	//
	// Data __ _______________________
	// Out  __X_______data valid______X

	if (isHigh) {
		_setHi(reg, _sdaOutBit, _half_clk_time); // A
	} else {
		_setLo(reg, _sdaOutBit, _half_clk_time); // A
	}
	
	_setHi(reg, _clkOutBit, _clk_hilo_time); // B
	_setLo(reg, _clkOutBit, _half_clk_time); // C

}; // end _rawWrBit()

// Transactions return true if transmission is ok.
// Returns true if ACK was received for this byte, false if NAK.
bool SoftwareI2c::_rawWrByte(Core::Register &reg, const unsigned char data)
{
	for(unsigned char bitPos = 0x80; bitPos; bitPos >>= 1)
	{
		bool bitVal = ((data & bitPos) != 0);
		_rawWrBit(reg, bitVal);
	}

	// After last bit, read ACK/NAK from device.

	bool NAK = _rawRdBit(reg);
	return !NAK;

}; // end _rawWrByte()

// Returns true if every byte received ACK, false if any NAK occurred.
bool SoftwareI2c::_rawWr(Core::Register &reg, const unsigned char data[], int sz, bool istart, bool istop)
{
	if (istart) {
		// WPROT is inverted, write 1 to enable write
		_sendStart(reg);
	}

	bool all_ACK = true;
	for (int i = 0; (i < sz) && all_ACK; i++)
	{
		unsigned char byte = data[i];
		bool ACK = _rawWrByte(reg, byte);
		all_ACK &= ACK;
	}

	if (istop) {
		_sendStop(reg);
	}
	return all_ACK;

}; // end _rawWr()

// Transactions return true if transmission is ok (all ACK's)
bool SoftwareI2c::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool istart, bool istop)
{
	if (sz <= 0) {
		return false;
	}

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	bool ACK = _rawWr(reg, data, sz, istart, istop);
	return ACK;
}

unsigned char SoftwareI2c::_rawRdByte(Core::Register &reg, bool send_NAK)
{
	unsigned char data = 0;
	for(int i = 0; i < 8; i++)
	{
		data <<= 1;
		bool bit = _rawRdBit(reg);
		if (bit) {
			data |= 1;
		}
	}

	// After the last bit, send ACK or NAK to the remote device.
	// (ACK tells an eeprom to read another memory location)

	_rawWrBit(reg, send_NAK);

	return data;

};  // end _rawRdByte()


bool SoftwareI2c::read(Core::HWContext &hwc, unsigned char data[], int sz, bool istart, bool istop)
{
	if (sz <= 0) {
		return false;
	}

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_regBus);

	if (istart) {
		_sendStart(reg);
	}

	for (int i = 0; i < sz; i++)
	{
		// NAK tells the remote device to stop sending data
		// (conversely, ACK tells it to continue)
		bool lastByte = (i == (sz - 1));
		bool send_NAK = lastByte;
		
		unsigned char byte = _rawRdByte(reg, send_NAK);
		data[i] = byte;

	}

	if (istop) {
		_sendStop(reg);
	}

	return true;

}; // end read()

//-----------------------------------------------------------------------------
