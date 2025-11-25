#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 LTX-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of LTX-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 *  DIBU I2C Bus interface 
 *
 *  The DIBU uses the OpenCores I2C Master Core
 *  The implementation uses a series of registers for each I2C bus,
 *  for example the DIBU IC_DIB_I2C_CSR and surrounding registers.
 *
 *  If found on other boards, the core should be promoted.
 * 
*/
#include "instrument_generic/i2c/I2cBus.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC {
namespace Diamond { 

class DIBUI2cBus : public Core::I2C_Bus
{
	Core::RegisterBus &_regBus;
	Cosmos::Mutex &_mutex;

	// regOffsets are the offsets from the first register (PRESCALE_LO)
	// used in _calcFunc()
	enum regOffsets { 
		I2C_PRESCALE_LO = 0x00,
		I2C_PRESCALE_HI = 0x04,
		I2C_CTRL        = 0x08,
		I2C_TX_RX       = 0x0c,
		I2C_CSR         = 0x10,
		I2C_PWR_CSR     = 0x20
	};

	// The _calcFunc method allows for this common class to be used with multiple 
	unsigned int _baseRegister;
	unsigned int _calcFunc(unsigned int func);

	unsigned int _lastStatus;
	unsigned int _accumErrs;

	void _rawWr(Core::Register&, const unsigned char data[], int size, bool issueStartBefore, bool issueStopAfter);
	bool _busyWait(Core::Register&, unsigned int busy_bits);
	bool _checkStatus(Core::Register&);

public:
	DIBUI2cBus(Cosmos::Mutex&, unsigned int basereg, const std::string &name, Core::RegisterBus&);
	~DIBUI2cBus();

	Cosmos::Mutex &getMutex() { return _mutex; }

	void init (Core::HWContext&, Speed);
	bool hasCollision(Core::HWContext&);
	bool hasError(Core::HWContext&, std::string *str=0);
	bool write(Core::HWContext&, const unsigned char data[], int size, bool issueStartBefore, bool issueStopAfter);
	bool read (Core::HWContext&, unsigned char data[], int size, bool issueStartBefore, bool issueStopAfter);
    bool blockRead(Core::HWContext &, const unsigned char wcmd[], int wSize, const unsigned char rcmd[], int rSize, unsigned char data[], int dSize);

	// Can't do DMA with this interface (no blockWrite() or blockRead())

private: // Disallow copies of any kind.
	DIBUI2cBus(const DIBUI2cBus&);
	DIBUI2cBus &operator=(const DIBUI2cBus&);
};

}
}
