/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cBus.h" // Assure can compile standalone.

using namespace LTXC;
using Core::I2C_Bus;

namespace {
	Cosmos::Mutex _noopI2cMutex;
	class NullI2c : public Core::I2C_Bus {
	public:
		NullI2c(): I2C_Bus("NullI2c") {}
		~NullI2c() {}
		Cosmos::Mutex &getMutex() { return _noopI2cMutex; }
		void init(Core::HWContext&, Speed) { }
		bool hasError(Core::HWContext&, std::string*) { return false; }
		bool write(Core::HWContext&, const unsigned char[], int, bool, bool) { return false; }
		bool read(Core::HWContext&, unsigned char[], int, bool, bool) { return false; }
	private: // Disallow copies of any kind.
		NullI2c(const NullI2c&);
		NullI2c &operator=(const NullI2c&);
	};
	NullI2c _nullI2c;
}

//-----------------------------------------------------------------------------
I2C_Bus::I2C_Bus(const std::string &n): 
	_name(n) 
{
}

I2C_Bus::~I2C_Bus()
{
}

I2C_Bus &I2C_Bus::getNullBus()
{
	return _nullI2c;
}

//-----------------------------------------------------------------------------
