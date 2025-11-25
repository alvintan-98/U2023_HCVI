#pragma once
/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  UILB / UILBII Xseries I2C bus interface 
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
 *  connected to two registers in the UILB CPLD as follows:
 *  Addr     Bit      Desc
 *  ----     ---      ----
 *  0x2        0      SCLK0OUT
 *  0x2        4      SDA0OUT
 *  0x3        0      SCLK0IN
 *  0x3        4      SDA0IN
 *
 *  Data input and output are presented on different bits in the CPLD
 *  register, but they are wire-or'ed on the board with open-drain outputs
 *  and pullup resistor, per I2C bus spec.
 *  Input (on either of the 2 bits) can only be done when
 *  the data output bit is high.
 *
 *  The caller will perform read/write using the API defined in the base class,
 *  read() and write().  A write() of the address, etc is required before reading,
 *  probably start, write parameters, stop, start, read data, stop.
 *  See file
 *    /vobs/lc-comp/core/instrument_generic/i2c/I2cBus.h
*/
/*
Acknowledgments:
Much of the code comes from
/vobs/idrivers/config/infrastructures/XseriesInfrastruc/databus/SoftwareI2c.h
and SoftwareI2c.cpp.
*/
#include "instrument_generic/i2c/I2cBus.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Xseries {

		class DutBusI2c : public Core::I2C_Bus
		{
			Core::RegisterBus *_regBus;
			Cosmos::Mutex &_mutex;

			// Port definition:
			const int            _outReg;    // Clock and data output port number
			const int            _inReg;     // Clock and data input port number
			const unsigned short _clkOutBit;    // data out Clock   bit
			const unsigned short _clkInBit;     // data in Clock   bit
			const unsigned short _sdaOutBit;    // DataOut bit
			const unsigned short _sdaInBit;     // DataIn  bit (can be the same as _sdaOutBit)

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
			DutBusI2c(Cosmos::Mutex&, int outReg, int inReg, const std::string &name,
				// See section 4 of func spec 924H0040 for register definitions.
				unsigned short clkOutBit = 0x0001,     // DUT_REG3 bit 0
				unsigned short clkInBit  = 0x0001,     // DUT_REG4 bit 0
				unsigned short sdaOut = 0x0010,        // DUT_REG3 bit 4
				unsigned short sdaIn  = 0x0010         // DUT_REG4 bit 4
				);
				//not needed. unsigned short wrProt = 0x0004;    // from EEPROM_WRITE_PROTECT (true = write enable)
			~DutBusI2c();

			void setRegisterBus(LTXC::Core::RegisterBus *b) {_regBus = b; };
			bool isValid();
			virtual void init(Core::HWContext&, Core::I2C_Bus::Speed);

			Cosmos::Mutex &getMutex() { return _mutex; }

			// Boolean function returns true on error
			bool hasError(Core::HWContext&, std::string *str=0);

			// Boolean functions return true on success, false on error:
			bool write(Core::HWContext&, const unsigned char data[], int size, 
					   bool issueStartBefore, bool issueStopAfter);
			bool read (Core::HWContext&, unsigned char data[], int size, 
					   bool issueStartBefore, bool issueStopAfter);

		private: // Disallow copies of any kind.
			DutBusI2c(const DutBusI2c&);
			DutBusI2c &operator=(const DutBusI2c&);
		};  // class DutBusI2c
	}
}
