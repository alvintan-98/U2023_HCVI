/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cExpander.h" // Assure can compile standalone.
#include "cosmlib/exception/Exceptions.h"
#include <sstream>

using namespace LTXC;
using Core::I2C_Expander;

namespace {
	enum { NumBuss = 8 };
}

//-----------------------------------------------------------------------------
I2C_Expander::I2C_Expander(Core::I2C_Bus &i2c, int devId, Core::I2C_Bus::Speed spd, 
						   const std::string &nameList):
	_i2c(i2c), _devId((devId*2) + 0xE0), _speed(spd)
{
	if ((devId < 0) || (devId > 7))
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_Expander() Illegal devId", "");

	std::vector<std::string> names(NumBuss);
	for(int i(0); i<NumBuss; ++i) { // Fill in default bus names.
		names.push_back("Bus0");
		names.back()[3] += i;
	} 
	// Get user defined names (if any).
	for(unsigned int i(0), j(0); j < nameList.size() && i < NumBuss; ++i) {
		size_t k(nameList.find(',',j));
		if (k == std::string::npos) k = nameList.size();
		names[i] = nameList.substr(j,k-j);
		j=k+1;
	}
	for(int i(0); i<NumBuss; ++i) // Create bus's
		_busTbl.push_back(new MuxBus(*this,names[i],i));
}

I2C_Expander::~I2C_Expander()
{
	for(unsigned int i(0); i<_busTbl.size(); ++i) // Create bus's
		delete _busTbl[i];
}

Core::I2C_Bus &I2C_Expander::getBus(int id)
{
	if ((id >= 0) && (id < _busTbl.size()))
		return *_busTbl[id];

	COSMOS_THROW(Cosmos::RuntimeError, "I2C_Expander::getBus() Illegal bus#", "");
}

void I2C_Expander::gang(I2C_Expander &rhs)
{
	if ((&rhs != this) && (&rhs._i2c == &(this->_i2c))) {
		if (_ganged.insert(&rhs).second)
			rhs.gang(*this);	// Assure we are cross linked.
	}
}

void I2C_Expander::_selectPort(Core::HWContext &hwc, unsigned char mask)
{
	unsigned char wcmd[2];
	for(std::set<I2C_Expander*>::const_iterator itr(_ganged.begin()), 
			etr(_ganged.end()); itr != etr; ++itr) {
		wcmd[0] = (*itr)->_devId;
		wcmd[1] = 0;
		_i2c.write(hwc, wcmd, 2, true, true); // Disable port.
	}
	wcmd[0] = _devId;
	wcmd[1] = mask;
	_i2c.write(hwc, wcmd, 2, true, true); // Select port.
}

//------------------------------------------------------------------------------------------
I2C_Expander::MuxBus::MuxBus(I2C_Expander &p, const std::string &n, int id):
	I2C_Bus(n), _parent(p), _portMask(1<<id)
{
	if ((id < 0) || (id > 7))
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_Expander Illegal port#", "");
}

I2C_Expander::MuxBus::~MuxBus()
{
}

void I2C_Expander::MuxBus::init(Core::HWContext &hwc, Speed spd)
{
	_parBus().init(hwc, (spd > _parent._speed) ? _parent._speed : spd);
	_parent._selectPort(hwc, _portMask);
}

void I2C_Expander::MuxBus::disable(Core::HWContext &hwc)
{
	_parent._selectPort(hwc, 0); // Disable port.
	_parBus().disable(hwc);
}

//------------------------------------------------------------------------------------------
// All other methods pass thru to parent implementor.
Cosmos::Mutex &I2C_Expander::MuxBus::getMutex() 
{ 
	return _parBus().getMutex();
}

bool I2C_Expander::MuxBus::hasError(Core::HWContext &hwc, std::string *str) 
{ 
	return _parBus().hasError(hwc, str); 
}

bool I2C_Expander::MuxBus::hasCollision(Core::HWContext &hwc)
{ 
	return _parBus().hasCollision(hwc);
}

bool I2C_Expander::MuxBus::write(Core::HWContext &hwc, const unsigned char data[], 
								 int size, bool issueStartBefore, bool issueStopAfter) 
{ 
	return _parBus().write(hwc, data, size, issueStartBefore, issueStopAfter); 
}

bool I2C_Expander::MuxBus::read (HWContext &hwc, unsigned char data[], 
								 int size, bool issueStartBefore, bool issueStopAfter) 
{
	return _parBus().read (hwc, data, size, issueStartBefore, issueStopAfter); 
}

bool I2C_Expander::MuxBus::blockWrite(HWContext &hwc,
									  const unsigned char wcmd[], int wSize,
									  const unsigned char data[], int dSize)
{
	return _parBus().blockWrite(hwc, wcmd, wSize, data, dSize);
}

bool I2C_Expander::MuxBus::blockRead(HWContext &hwc,
									 const unsigned char wcmd[], int wSize,
									 const unsigned char rcmd[], int rSize,
									 unsigned char data[], int dSize)
{
	return _parBus().blockRead(hwc, wcmd, wSize, rcmd, rSize, data, dSize);
}

//------------------------------------------------------------------------------------------
