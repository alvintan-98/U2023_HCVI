/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "EepromCap.h" // Assure can compile standalone.
#include "testerbus/capconnect/TesterBusCap.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrGeneric::Cap::EepromCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _eepromCapPath("InstrGeneric.Eeprom");

	Cosmos::CapImpl::DriverDesc _eepromDescription("\
InstrGeneric::Eeprom:  Provides access to an Eeprom.");

	Cosmos::CapImpl::CallbackToken tName("Name", "Eeprom name");
	Cosmos::CapImpl::CallbackToken tPath("Path", "Parent instrument/module (resource) name");
	Cosmos::CapImpl::CallbackToken tSize("Size", "Eeprom size (in bytes)");
	Cosmos::CapImpl::CallbackToken tAddr("Addr", "Start address of string data");
	Cosmos::CapImpl::CallbackToken tLen ("Len",  "Length of string to read, size to clear");
	Cosmos::CapImpl::CallbackToken tClr ("Clear","Clear memory at given address, read returns size cleared");
	Cosmos::CapImpl::CallbackToken tData("Data", "Read/Write word/byte/string access");
	Cosmos::CapImpl::CallbackToken tAEof("AtEOF","getS(Data) detected EOF on last transaction");

	// Instanciate (register) our factory.
	EepromCap::Factory       _eepromFactory;
}

//-----------------------------------------------------------------------------
EepromCap::Factory::Factory(): CapFactory(_eepromCapPath.str())
{
	if (this != &_eepromFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(Eeprom) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverSCallback<EepromCap,EepromCap::Factory>(tName,this,0,&EepromCap::getName));
	add(new Cosmos::CapDriverSCallback<EepromCap,EepromCap::Factory>(tPath,this,0,&EepromCap::getPath));
	add(new Cosmos::CapDriverICallback<EepromCap,EepromCap::Factory>(tSize,this,0,&EepromCap::getSize));
	add(new Cosmos::CapDriverICallback<EepromCap,EepromCap::Factory>(tAddr,this,&EepromCap::setAddr,0));
	add(new Cosmos::CapDriverICallback<EepromCap,EepromCap::Factory>(tLen ,this,&EepromCap::setLen,0));
	add(new Cosmos::CapDriverICallback<EepromCap,EepromCap::Factory>(tClr ,this,&EepromCap::clear,&EepromCap::clrLen));
	Cosmos::CapDriverAnyCallback<EepromCap,EepromCap::Factory> *dataCb;
	add(dataCb = new Cosmos::CapDriverAnyCallback<EepromCap,EepromCap::Factory>(tData,this));
	dataCb->addO(0,0,&EepromCap::writeO,&EepromCap::readO);
	dataCb->addI(0,0,&EepromCap::writeI,&EepromCap::readI);
	dataCb->addS(&EepromCap::writeS,&EepromCap::readS);
	add(new Cosmos::CapDriverBCallback<EepromCap,EepromCap::Factory>(tAEof,this,0,&EepromCap::readSAtEof));
}

EepromCap::Factory::~Factory()
{
}

void EepromCap::Factory::doInit(Cosmos::CapContext&)
{
}

void EepromCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &EepromCap::Factory::getDescription() const 
{
	return _eepromDescription;
}

EepromCap *EepromCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	EepromCap *dvr(static_cast<EepromCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" Eeprom not available"), 
					  "Area must be obtained from an Instrument object");
}

const Cosmos::CapRoute::Node *EepromCap::Factory::stuff(Cosmos::CapContext &cxt, Core::Eeprom &eep)
{
	cxt.setDriver(&_eepromFactory, new EepromCap(eep));
	return _eepromFactory.getRouteNode(_eepromCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
EepromCap::EepromCap(Core::Eeprom &eep):
	CapDriver(_eepromFactory), _eep(eep), _atEof(false), _len(0), _addr(0)
{
}

EepromCap::~EepromCap()
{
}

//-----------------------------------------------------------------------------
void EepromCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _eep.getName();
}

void EepromCap::getPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{ // The resource is the pathName of our parent.
	val = TesterBusCap::getHWC(cxt).getResource().getName();
}

void EepromCap::getSize(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _eep.getSize();
}

void EepromCap::setAddr(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_addr = val;
}

void EepromCap::setLen(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_len = val;
}

void EepromCap::clear(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg)
		_len = _eep.clear(TesterBusCap::getHWC(cxt), val, 1);
    else _len = 0;
}

void EepromCap::clrLen(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _len;
}

void EepromCap::writeS(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg)
		_eep.write(TesterBusCap::getHWC(cxt), _addr, (const unsigned char*)val.c_str(), val.size());
	_len =0;
}

void EepromCap::readS(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	_atEof = false; // Always clear eof at start.
	val="";
	if (_len == 0) return;
	Cosmos::ArrayOfOctet arr;
	arr.resize(_len);
	_eep.readArr(TesterBusCap::getHWC(cxt), _addr, arr);
	for(int i(0); !_atEof || (i < _len); ++i) {
		unsigned char c(arr[i]);
		if ((c == 0) || (c == 0xff)) _atEof = true;
		else val += c;
	}
	_len =0;
}

void EepromCap::readSAtEof(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	val = _atEof;
}

void EepromCap::writeO(const Cosmos::Token&, const Cosmos::ConstArrayOfOctet &warr,
					   int offs, int size, Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg)
		_eep.writeArr(TesterBusCap::getHWC(cxt), offs, warr);
	_len =0;
}

void EepromCap::readO(const Cosmos::Token&, Cosmos::ArrayOfOctet &rarr, 
					  int offs, int size, Cosmos::CapContext &cxt)
{
	rarr.resize(size);
	_eep.readArr(TesterBusCap::getHWC(cxt), offs, rarr);
	_len =0;
}

void EepromCap::writeI(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &warr,
					   int offs, int size, Cosmos::CapContext &cxt, bool vflg)
{   // 32bit interface, address is 32bit offset
	if (!vflg)
		_eep.write(TesterBusCap::getHWC(cxt), offs*4, (const unsigned char*)warr.getBuffer(), warr.size()*4);
	_len =0;
}

void EepromCap::readI(const Cosmos::Token&, Cosmos::ArrayOfInt &rarr, 
					  int offs, int size, Cosmos::CapContext &cxt)
{   // 32bit interface, address and size are 32bit adjusted.
	rarr.resize(size);
	_eep.read(TesterBusCap::getHWC(cxt), offs*4, (unsigned char*)rarr.getBuffer(), rarr.size()*4);
	_len =0;
}

//--------------------------------------------------------------------------------------------		
