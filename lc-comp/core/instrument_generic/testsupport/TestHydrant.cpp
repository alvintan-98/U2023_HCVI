/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TestHydrant.h" // Verify can build standalone.
#include <iostream>
#include <iomanip>

using namespace LTXC;
using Core::TestSupport::TestHydrant;
using Core::TestSupport::BasicMemAddrReg;

//--------------------------------------------------------------------------------------
namespace {
	const Core::TestSupport::HydControlReg _nullCtl(new BasicMemAddrReg(Core::TestSupport::RegisterObj::nullReg(), 0,0));
}

//----------------------------------------------------------------------------------------
TestHydrant::TestHydrant(const std::string &name, const Core::TestSupport::RegisterObj &dReg):
	_name(Cosmos::KeyNameToken::get(name.c_str(), true).getName()),
	_dataReg(dReg), _ctrlReg(_nullCtl), _readReg(Core::TestSupport::RegisterObj::nullReg())
{
}

TestHydrant::TestHydrant(const std::string &name, 
						 const Core::TestSupport::RegisterObj &dReg, 
						 const Core::TestSupport::HydControlReg &cReg,
						 const Core::TestSupport::RegisterObj *rReg):
	_name(Cosmos::KeyNameToken::get(name.c_str(), true).getName()), 
	_dataReg(dReg), _ctrlReg(cReg), _readReg(!rReg?dReg:*rReg)
{
}

TestHydrant::TestHydrant(const TestHydrant &rhs):
	_name(rhs._name), _dataReg(rhs._dataReg), 
	_ctrlReg(rhs._ctrlReg), _readReg(rhs._readReg)
{
}

TestHydrant::~TestHydrant()
{
}

//--------------------------------------------------------------------------------------
bool TestHydrant::operator<(const TestHydrant &rhs) const
{
	if (getName() <  rhs.getName()) return true;
	if (getName() == rhs.getName()) return _dataReg < rhs._dataReg;
	return false;
}

const std::string &TestHydrant::getName() const
{
	return _name;
}

const std::string &TestHydrant::getBusName() const
{
	return _dataReg.getBusName();
}

const Core::TestSupport::RegisterObj &TestHydrant::writePort() const
{
	return _dataReg;
}

const Core::TestSupport::RegisterObj &TestHydrant::readPort() const
{
	return _readReg;
}

const Core::TestSupport::BaseHydControlReg &TestHydrant::getControl() const
{
	if (_ctrlReg.valid()) return *_ctrlReg.get();
	return *_nullCtl;
}

//--------------------------------------------------------------------------------------
const Core::InstrumentTypeInfo &TestHydrant::getInstrTypeInfo() const
{
	return _dataReg.getInstrTypeInfo();
}

const Core::ResourceId &TestHydrant::getRsrcId() const
{
	return _dataReg.getRsrcId();
}

unsigned int TestHydrant::getNumRsrcItems(const Core::Resource &rsrc) const
{
	return _dataReg.getNumRsrcItems(rsrc);
}

const Core::ResourceItem &TestHydrant::getNextRsrcItem (const Core::Resource &rsrc, 
														const Core::ResourceItem &rItem) const
{
	return _dataReg.getNextRsrcItem (rsrc, rItem);
}

bool TestHydrant::isLfsr() const
{
	return _ctrlReg.valid() && _ctrlReg->isLfsr();
}

const Core::TestSupport::BaseHydControlReg *TestHydrant::lfsrControl() const
{		
	if (isLfsr()) return _ctrlReg.get();
	return 0;
}

unsigned int TestHydrant::maxMemSize() const
{
	if (_ctrlReg.valid()) return _ctrlReg->maxMemSize();
	return 0;
}

unsigned int TestHydrant::minAccessSize() const
{
	if (_ctrlReg.valid()) return _ctrlReg->minAccessSize();
	return 0;
}

unsigned int TestHydrant::getWordAccessCount(Core::Register &reg, unsigned int sAddr, unsigned int wSz) const
{
	if (_ctrlReg.valid()) return _ctrlReg->getWordAccessCount(reg, sAddr, wSz);
	return 0;
}

bool TestHydrant::getErrorStatus(Core::Register &reg) const
{
	return _ctrlReg.valid() && _ctrlReg->getErrorStatus(reg);
}

void TestHydrant::initForTest(Core::Register &reg, unsigned int addrSeed, bool wflg) const
{
	if (!_ctrlReg.valid()) return;

	_ctrlReg->initForTest(reg, addrSeed, wflg);
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
BasicMemAddrReg::BasicMemAddrReg(const Core::TestSupport::RegisterObj &aReg, unsigned int mSize, unsigned int mEnb):
	_addrReg(aReg), _maxSize(mSize), _mskEnable(mEnb)
{
}

BasicMemAddrReg::~BasicMemAddrReg()
{
}

void BasicMemAddrReg::initForTest(Core::Register &reg, unsigned int addr, bool) const
{
	addr &= _maxSize;
	_addrReg.dataWrite(reg, addr|_mskEnable);
}

unsigned int BasicMemAddrReg::getWordAccessCount(Core::Register &reg, unsigned int startAddr, unsigned int wsz) const
{
	unsigned int rval = reg.read(_addrReg.getAddr());
	rval &= _maxSize;
	rval -= (startAddr & _maxSize);
	rval += (wsz & ~_maxSize);
	return rval;
}

//--------------------------------------------------------------------------------------
