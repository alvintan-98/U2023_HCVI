/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SpiBus.h" // Assure can compile standalone.

using namespace LTXC;
using Core::SPI_Bus;

namespace {
	Cosmos::Mutex _noopSpiMutex;
	class NullSpi : public Core::SPI_Bus {
	public:
		NullSpi(): SPI_Bus("NullSpi") {}
		~NullSpi() {}
		Cosmos::Mutex &getMutex() { return _noopSpiMutex; }
		void init(Core::HWContext&, int, SpiMode) {}
		bool hasError(Core::HWContext&, std::string*) { return false; }
		void write(Core::HWContext&, const unsigned char[], int, bool) { }
		void read (Core::HWContext&, unsigned char[], int, bool) { }
	private: // Disallow copies of any kind.
		NullSpi(const NullSpi&);
		NullSpi &operator=(const NullSpi&);
	};
	NullSpi _nullSpi;
}

//-----------------------------------------------------------------------------
SPI_Bus::SPI_Bus(const std::string &n): 
	_name(n) 
{
}

SPI_Bus::~SPI_Bus()
{
}

SPI_Bus &SPI_Bus::getNullBus()
{
	return _nullSpi;
}

//-----------------------------------------------------------------------------
