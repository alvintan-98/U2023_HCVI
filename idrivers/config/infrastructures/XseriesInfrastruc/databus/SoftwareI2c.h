#pragma once
/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  Xseries Software I2C bus interface 
 *
 *  Implements an I2C hardware protocol using a parallel register.
 *  The chip at the other end is often an eeprom, but could be an I/O port,
 *  MUX chip, or a combined eeprom and I/O port like the Pca9501.
 *
 *  This class controls the timing of the I2C clock and data signals.
 *  Maximum clock rate is set by the init(,speed) parameter,
 *  however, the CPU cannot keep up with modern device speeds.
 *  Fortunately, these devices have no minimum clock frequency.
 *
 *  This class checks the incoming "ACK/NAK" signal, which
 *  the remote device sends in response to each 8-bit write.
 *  NAK causes write() to return false (false = error)
 *  read() can also return false if NAK is received
 *  in response to the initial control-writes (address, etc).
 *
 *  After a series of reads and writes, the accumulated status
 *  is available from hasError(), with an optional error string.
 *  Errors are cleared by calling init().
 *
 *  The actual data to be transmitted, including the writes
 *  containing the device address or internal memory address,
 *  is passed-in by the caller.
 *
 *  A memory page can be read or written in a single read() or write().
 *  Delays between writes to EEprom pages (typically 5 to 10mS)
 *  are the responsibilty of the caller.
 *   
 *  The I2C bus has 2 signals, SDA (data I/O) and SCL (clock),
 *  connected to 2 (or 3) bits of the register.
 *  If the data input and data output can use different bits,
 *  they will be wire-or'ed on the board (there are only 2 signals).
 *  The output data bit is open drain with pullup resistor;
 *  input (on either of the 2 bits) can only be done when
 *  the data output bit is high.
 *  
 *  The default register numbers, and register bit definitions,
 *  are selected to be the same as the OVI board ID EEprom,
 *  (the convention is used for all Stepbus instruments).
 *
 *  A 3rd signal, "write protect" can be used to protect EEproms.
 *  In Envision, it has traditionally been off for both read and write,
 *  and was left off (i.e. write was enabled) after returning.
 *  It implemented (better?) here, at least experimentally.
 *
 *  In Unison, the first user will be an EEProm object for board ID eeproms.
 *  The caller will perform read/write using the API defined in the parent class,
 *  read() and write().  A write() of the address, etc is required before reading,
 *  probably start, write parameters, stop, start, read data, stop.
 *  See file
 *    /vobs/lc-comp/core/instrument_generic/i2c/I2cBus.h
*/
/*
Acknowledgments:
   Some of the logic was taken from CXSerialEEProm_2416,
   which controlled both the I2C protocol and the eeprom.
*/
#include "instrument_generic/i2c/I2cBus.h"
#include "testerbus/hwaccess/RegisterBus.h"

namespace LTXC
{
	namespace Xseries {

		class SoftwareI2c : public Core::I2C_Bus
		{
			Core::RegisterBus &_regBus;
			Cosmos::Mutex &_mutex;

			// Port definition:
			const int            _inOutReg;     // Clock and data I/O port number
			const unsigned short _clkOutBit;    // Clock   bit
			const unsigned short _sdaOutBit;    // DataOut bit
			const unsigned short _sdaInBit;     // DataIn  bit (can be the same as _sdaOutBit)
			const unsigned short _wEnableBit;   // WriteEnable (aka ChipSelect)

			Core::I2C_Bus::Speed _speed;           // Max I2C clock frequency
			int                  _clk_hilo_time;   // 50% of period, in uSec
			int                  _half_clk_time;   // 25% of period, in uSec

			// The next register value to be written, used by setLo(), setHi()
			unsigned int         _regVal;

			typedef enum ErrorType {
				SDA_STUCK_LOW   = 0x01
			} ErrorType;
			unsigned int _accumErrs; // "or" of the ErrorType's

			// _set methods generate an edge, and wait afterwards
			void _setLo (Core::Register &reg, unsigned short bitPos, int delayInUsec);
			void _setHi (Core::Register &reg, unsigned short bitPos, int delayInUsec);

			// read a register bit, convert to boolean
			bool _getBitVal(Core::Register &reg, unsigned short bitPos);

			// Boolean function return true if ACK, false if NAK
			void _rawWrBit(Core::Register &, bool isHigh);
			bool _rawWrByte(Core::Register&, const unsigned char data);
			bool _rawWr(Core::Register&, const unsigned char data[], int size, 
						bool issueStartBefore, bool issueStopAfter);

			bool          _rawRdBit (Core::Register &);
			unsigned char _rawRdByte(Core::Register &, bool send_Ack);

			void _sendStart(Core::Register &reg);
			void _sendStop(Core::Register &reg);

			// Confirm all writes are complete, then wait.
			void _taggedWait(Core::Register &reg, int delay_in_uSec);

		public:
			SoftwareI2c(Cosmos::Mutex&, int ioReg, const std::string &name, Core::RegisterBus&,
				unsigned short clkBit = 0x0002,     // from EEPROM_CLOCK
				unsigned short sdaOut = 0x0001,     // from EEPROM_WRITE_DATA
				unsigned short sdaIn  = 0x0080,     // from EEPROM_READ_DATA
				unsigned short wrProt = 0x0004);    // from EEPROM_WRITE_PROTECT (true = write enable)
			~SoftwareI2c();

			virtual void init (Core::HWContext&, Core::I2C_Bus::Speed);

			Cosmos::Mutex &getMutex() { return _mutex; }

			// Boolean function returns true on error
			bool hasError(Core::HWContext&, std::string *str=0);

			// Boolean functions return true on success, false on error:
			bool write(Core::HWContext&, const unsigned char data[], int size, 
					   bool issueStartBefore, bool issueStopAfter);
			bool read (Core::HWContext&, unsigned char data[], int size, 
					   bool issueStartBefore, bool issueStopAfter);

		private: // Disallow copies of any kind.
			SoftwareI2c(const SoftwareI2c&);
			SoftwareI2c &operator=(const SoftwareI2c&);
		};
	}
}
