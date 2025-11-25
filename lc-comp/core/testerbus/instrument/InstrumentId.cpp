/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrumentId.h" // Assure can compile standalone.
#include <string>
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrumentId;

//-----------------------------------------------------------------------------
InstrumentId::InstrumentId()
{
	setDefault();
}

//-----------------------------------------------------------------------------
InstrumentId::InstrumentId(const InstrumentId &rhs):
	_parent(rhs._parent), _part(rhs._part), _var(rhs._var), _rev(rhs._rev),	
 	_sNum(rhs._sNum), _pNum(rhs._pNum), _swDriver(rhs._swDriver), _info(rhs._info)
{
	initNames();
}

//-----------------------------------------------------------------------------
// Hardcoded config capability for initial config.
//  Only intended for CpuIf / Thif till IdEeproms are available.
InstrumentId::InstrumentId(const std::string &vendor, const std::string &name, 
						   const std::string &var, const std::string &pNum, 
						   const std::string &sNum, const std::string &rev)
{
	setDefault();
	_parent = vendor;
	_part   = name;
	_var    = var;
	_pNum   = pNum;
	_sNum   = sNum;
	_rev    = rev;
	initNames();
}

//-----------------------------------------------------------------------------
InstrumentId::~InstrumentId()
{
}

//-----------------------------------------------------------------------------
InstrumentId &InstrumentId::operator=(const InstrumentId &rhs)
{
	if (this != &rhs) {
		_parent   = rhs._parent;
		_part     = rhs._part;
		_var      = rhs._var;
		_rev      = rhs._rev;
		_sNum     = rhs._sNum;
		_pNum     = rhs._pNum;
		_swDriver = rhs._swDriver;
		_info     = rhs._info;
		initNames();
	}
	return *this;
}

//-----------------------------------------------------------------------------
void InstrumentId::setDefault()
{
	_part   = "*Unknown*";
	_fullName.clear();
	_fullVRev.clear();
	_parent.clear();
	_rev.clear();
	_var.clear();
	_pNum.clear();
	_sNum.clear();
	_swDriver.clear();
	_info.clear();
}

//-----------------------------------------------------------------------------
void InstrumentId::initNames()
{
	if (_parent.length() > 0) {
	  _fullName = _parent + "_" + _part;
	}
	else _fullName = _part;

	if (!_var.empty() || !_rev.empty()) {

		// If var.rev have already been concatenated "01.AA" split them
		size_t vpos(_var.find_first_of('.'));
		size_t rpos(_rev.find_first_of('.'));
		if (_var.empty() && (rpos != std::string::npos)) {
			_var = _rev.substr(0,rpos); // Variation is pre . :: 01 
			_rev = _rev.substr(rpos+1); // Revision is post . :: AA
		}
		else if (_rev.empty() && (vpos != std::string::npos)) {
			_rev = _var.substr(vpos+1); // Revision is post . :: AA
			_var = _var.substr(0,vpos); // Variation is pre . :: 01 
		}

		// Combine variation (01) and revision (AA) into fullVRev (01.AA)
		_fullVRev = _var;		
		if (!_rev.empty()) {
			if (!_fullVRev.empty()) _fullVRev += ".";
			_fullVRev += _rev;
		}
	}
	else _fullVRev = "*";
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const InstrumentId &rhs) {
		// Since IdInfo field could contain arbitray data, but after 
		//  a c-style null-terminator.  Get isolated copy of info field,
		//  taken through a C-String, so the arbitray data is not printed.
		std::string iOk(rhs._info.c_str());
		if(Cosmos::OStreamFlags::isXml(str)) {
			str << "<Id>"
				<< "<Name>"<<rhs._fullName<<"</Name>"
				<< "<PN>"<<rhs._pNum<<"</PN>"
				<< "<SN>"<<rhs._sNum<<"</SN>"
				<< "<VRev>"<<rhs._fullVRev<<"</VRev>";
			if (!rhs._swDriver.empty()) 
				str << "<SwDvr>"<<rhs._swDriver<<"</SwDvr>";
			if (!iOk.empty()) str << "<Info>"<<iOk<<"</Info>";
			str << "</Id>";
		}
		else {
			str << std::left << std::setfill(' ')
				<< std::setw(16)<< (rhs._fullName+',')
				<< std::setw(14)<< ("FRU "+rhs._pNum+',')
				<< std::setw(14)<< ("SN# "+rhs._sNum+',')
				<< std::setw( 9)<< ("VRev "+rhs._fullVRev)
				<< std::right;
			if (!rhs._swDriver.empty()) 
				str << ", SwDvr:"<<rhs._swDriver;
			if (!iOk.empty()) 
				str <<", " <<iOk;
		}
		return str;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrumentId::Updater::Updater(InstrumentId &p):
	_id(p), _changed(false)
{
}

InstrumentId::Updater::~Updater()
{
	if (_changed)
		_id.initNames();
}

void InstrumentId::Updater::setDefault() 
{
	_id.setDefault(); 
	_changed = true;
}

void InstrumentId::Updater::initNames() 
{
	if (_changed) {
		_id.initNames();
		_changed = false;
	}
}

void InstrumentId::Updater::setParent(const std::string &s) 
{
	if (s != _id._parent) {
		_id._parent = s;
		_changed = true;
	}
}

void InstrumentId::Updater::setPartName(const std::string &s)
{
	if (s != _id._part) {
		_id._part = s;
		_changed = true;
	}
}

void InstrumentId::Updater::setVarId(const std::string &s)
{
	if (s != _id._var) {
		_id._var = s;
		_changed = true;
	}
}

void InstrumentId::Updater::setRevId(const std::string &s)
{
	if (s != _id._rev) {
		_id._rev = s;
		_changed = true;
	}
}

void InstrumentId::Updater::setPartNum(const std::string &s)
{
	if (s != _id._pNum) {
		_id._pNum = s;
		_changed = true;
	}
}

void InstrumentId::Updater::setSerialNum(const std::string &s)
{
	if (s != _id._sNum) {
		_id._sNum = s;
		_changed = true;
	}
}

void InstrumentId::Updater::setSwDriver(const std::string &s)
{
	if (s != _id._swDriver) {
		_id._swDriver = s;
		_changed = true;
	}
}

void InstrumentId::Updater::setComment(const std::string &s)
{
	if (s != _id._info) {
		_id._info = s;
		_changed = true;
	}
}

//-----------------------------------------------------------------------------
