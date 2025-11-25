/*************************************************************************\
* (c) Copyright 2002-2025, Cohu Inc, unpublished work.                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "cosmlib/string_util/OStreamFlags.h"
#include "testerbus/hwaccess/HWContext.h"
#include "JTagMaster.h"
#include <iomanip>
#include <sstream>

using namespace LTXC;
using Core::JTagDevice;

namespace {
	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
}
//-----------------------------------------------------------------------------
JTagDevice::JTagDevice(Core::JTagPort &prt, const std::string &name, int chainIndex, 
					   const DevControl &devC, bool iDangle):
	_port(prt), _name(name), _chainIndex(chainIndex),
	_devCtrl(devC), _isDangling(iDangle), 
	// Pick defaults to put into safe bypass mode.
	_padHir(32), _padTir(32), _padHdr(64), _padTdr(64), _trailILen(0), _validated(false),
	_iStatus(2), _devId(0xffffffff), _userCode(0xffffffff) // Default to an illegal code.
{
	_port.registerDevice(this);
}

JTagDevice::~JTagDevice()
{
}

//-----------------------------------------------------------------------------
void JTagDevice::updateInfo(Core::HWContext &cxt)
{
	if (isValid()) master().updateDevInfo(cxt, *this);
}

bool JTagDevice::isValid() const
{
	return ((!_isDangling) && (_validated));
}

bool JTagDevice::isProgrammed() const
{
	if (!isValid()) return false; // Need to update 
	return ((_iStatus & _devCtrl.iStatMask()) == _devCtrl.iStatProgExp());
}

bool JTagDevice::isCompatible(const Core::JTagDevBase *other) const
{
	const JTagDevice *rhs = dynamic_cast<const JTagDevice *>(other);
	if (this == rhs) return true;
	if (!rhs) return false;
	return ((_padHir  == rhs->_padHir)  && (_padTir == rhs->_padTir) &&
			(_padHdr  == rhs->_padHdr)  && (_padTdr == rhs->_padTdr) &&
			(_trailILen  == rhs->_trailILen) && 
			(_devCtrl.instLen()    == rhs->_devCtrl.instLen()) && 
			(_devCtrl.iCodeDevId() == rhs->_devCtrl.iCodeDevId()) &&
			(port().isCompatible(&rhs->port())));
}

JTagDevice *JTagDevice::getDevN(unsigned int idx)
{
	if (idx == 0) return this;
	COSMOS_THROW(Cosmos::RuntimeError, "JTagDevice:: getDev, illegalIndex for single device",
				 ("Index="+itos(idx)));
}

//-----------------------------------------------------------------------------
void JTagDevice::setPadHir(unsigned int offs)
{
	if (offs == 0) return;
	COSMOS_THROW(Cosmos::RuntimeError, "JTagDevice:: illegal padHir for single device",
				 ("Pad="+itos(offs)));
}

void JTagDevice::setPadHdr(unsigned int offs)
{
	if (offs == 0) return;
	COSMOS_THROW(Cosmos::RuntimeError, "JTagDevice:: illegal padHdr for single device",
				 ("Pad="+itos(offs)));
}

void JTagDevice::setPadTir(unsigned int offs)
{
	if (offs == 0) return;
	COSMOS_THROW(Cosmos::RuntimeError, "JTagDevice:: illegal padTir for single device",
				 ("Pad="+itos(offs)));
}

void JTagDevice::setPadTdr(unsigned int offs)
{
	if (offs == 0) return;
	COSMOS_THROW(Cosmos::RuntimeError, "JTagDevice:: illegal padTdr for single device",
				 ("Pad="+itos(offs)));
}

//-----------------------------------------------------------------------------
void JTagDevice::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<Dev name='"<<_name<<"'>";
		if (_isDangling) str << "<isHidden/>";
		else {
			str << "<Type>"<<_devCtrl.devType()<< "</Type>"
			    << std::hex 
				<< "<Id>0x"      <<_devId   <<"</Id>";

			if (_devCtrl.iCodeDevId() != _devCtrl.iCodeUserCode()) // Output userCode if supported.
				str << "<UserCode>0x"<<_userCode<<"</UserCode>";

			str << "<Status>0x"  <<_iStatus <<"</Status>"
				<< std::dec;
		}
		str << "</Dev>";
	}
	else {
		str << _name;
		if (_isDangling) str << ", **** is hidden ****";
		else {
			str << std::hex << std::setfill('0')
				<< " == "<<_devCtrl.devType()
				<< ", DevID:0x"    << std::setw(8) << _devId;

			if (_devCtrl.iCodeDevId() != _devCtrl.iCodeUserCode()) // Output userCode if supported.
				str << ", UserCode:0x" << std::setw(8) << _userCode;

			str << ", Status:0x"   << std::setw((_devCtrl.instLen()+3)/4) << _iStatus
				<< std::setfill(' ') << std::dec;
		}
	}
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core { 
	std::ostream &operator<<(std::ostream &str, const Core::JTagDevBase &rhs) {
		rhs.print(str);
		return str;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	class DevManager {
		typedef std::map<Cosmos::KeyToken::Index, const JTagDevice::DevControl*> DevMap;
		DevMap _dMap;

		void insert(const JTagDevice::DevControl *dev) {
			_dMap[Cosmos::KeyToken::get(dev->devType().c_str(),false)] = dev;
		}

	public: 
		// Define how to talk to our FPGA family's. Entry per family, not per device.
		// JTag chain speed controlled with JTagMaster::setPortIndependentMaxSpeed(), not device JTag speed.
		// Info in FPGA vendor BSDL description file (browse "{device_name} bsdl") and datasheet (search jtag, config or boundary).
		//  Device JTag Speed in MHz       : datasheet: jtag, config or boundary
		//  Instruction register length    : bsdl: INSTRUCTION_LENGTH
		//  DeviceID                       : bsdl: IDCODE
		//  UserCode                       : bsdl: USERCODE
		//  Istatus Programmed mask        : bsdl: mask of INSTRUCTION_CAPTURE
		//  Istatus Programmed expect value: bsdl: INSTRUCTION_CAPTURE
		DevManager() { //	                  TypeName,   spd, IRLen, idCode, ucCode, PMask, PExp
			insert(new JTagDevice::DevControl("XC2S",       10,   5,    0x09,   0x08,  0x07,  0x05)); // Xilinx Spartan 2
			insert(new JTagDevice::DevControl("XC3S",       20,   6,    0x09,   0x08,  0x23,  0x21)); // Xilinx Spartan 3
			insert(new JTagDevice::DevControl("XC3SAN",     20,   6,    0x09,   0x08,  0x23,  0x21)); // Xilinx Spartan 3AN
			insert(new JTagDevice::DevControl("XC6S",       30,   6,    0x09,   0x08,  0x23,  0x21)); // Xilinx Spartan 6
			insert(new JTagDevice::DevControl("XC4V",       30,  10,   0x3c9,  0x3c8,  0x23,  0x21)); // Xilinx Virtex 4 (single proc)
			insert(new JTagDevice::DevControl("XC4V2",      30,  14,  0x03c9, 0x03c8,  0x23,  0x21)); // Xilinx Virtex 4 (dual proc)
			insert(new JTagDevice::DevControl("XC5V",       30,  10,   0x3c9,  0x3c8,  0x23,  0x21)); // Xilinx Virtex 5
			insert(new JTagDevice::DevControl("XC6V",       30,  10,   0x3c9,  0x3c8,  0x23,  0x21)); // Xilinx Virtex 6
			insert(new JTagDevice::DevControl("XC18V",      10,   8,    0xFE,   0xFD,  0x00,  0x00)); // Xilinx XC18V flash
			insert(new JTagDevice::DevControl("XC18VSLO",   1,    8,    0xFE,   0xFD,  0x00,  0x00)); // Xilinx XC18V flash, slow JTAG
			insert(new JTagDevice::DevControl("XC2C",       30,   8,    0x01,   0xFD,  0x00,  0x00)); // Xilinx Coolrunner CPLD
			insert(new JTagDevice::DevControl("XC7K",       30,   6,    0x09,   0x08,  0x23,  0x21)); // Xilinx Kintex 7 XC7K325T
			insert(new JTagDevice::DevControl("XCKUxP",     66,   6,    0x09,   0x08,  0x23,  0x21)); // AMD/Xilinx Kintex UltraScale+ ie XCKU5P XCKU15P
			insert(new JTagDevice::DevControl("XCF",        15,  16,    0xFE,   0xFD,  0x00,  0x00)); // Xilinx Platform flash (parallel)
			insert(new JTagDevice::DevControl("XCFS",       15,   8,    0xFE,   0xFD,  0x00,  0x00)); // Xilinx Platform flash (serial)
			insert(new JTagDevice::DevControl("SRAM",       20,   3,     0x1,    0x0,  0x00,  0x00)); // K7N643645 SRAM
			insert(new JTagDevice::DevControl("EP2AGX",     33,  10,   0x006,  0x007,  0x03,  0x01)); // Altera Arria2GX
			insert(new JTagDevice::DevControl("EP5AGX",     33,  10,   0x006,  0x007,  0x03,  0x01)); // Altera Arria5GX
			insert(new JTagDevice::DevControl("EP3SL",      33,  10,   0x006,  0x007,  0x03,  0x01)); // Altera Stratix III
			insert(new JTagDevice::DevControl("EP2S",       30,  10,   0x006,  0x007,  0x03,  0x01)); // Altera Stratix II
			insert(new JTagDevice::DevControl("MAX2",       10,  10,   0x006,  0x007, 0x3fb, 0x151)); // Altera MAX2 CPLD
			insert(new JTagDevice::DevControl("MAX10",      20,  10,   0x006,  0x007, 0x3fb, 0x151)); // Altera MAX10 CPLD Family
			insert(new JTagDevice::DevControl("MAX7K",      10,  10,   0x059,  0x007,  0x00,  0x00)); // Altera MAX7000 CPLD
			insert(new JTagDevice::DevControl("EP3C10",     25,  10,   0x006,  0x007, 0x3ff, 0x155)); // Altera Cyclone III
			insert(new JTagDevice::DevControl("EP3C",       25,  10,   0x006,  0x007, 0x3ff, 0x155)); // Altera Cyclone III
			insert(new JTagDevice::DevControl("XC7A200T",   50,   6,    0x09,   0x08,  0x23,  0x21)); // Xilinx Artix 7 7A200T
		}
		~DevManager() {
			for(DevMap::iterator itr(_dMap.begin()); itr != _dMap.end(); ++itr)
				delete itr->second;
		}

		const JTagDevice::DevControl *find(const Cosmos::Token &t) {
			DevMap::iterator itr(_dMap.find(Cosmos::KeyToken::SearchIndex(t)));
			if (itr != _dMap.end()) return itr->second;
			return 0;
		}

	private: // Disallow copies of any kind.
		DevManager(const DevManager&);
		DevManager &operator=(const DevManager&);
	};

	DevManager _devList;
}

const JTagDevice::DevControl *JTagDevice::findControl(const std::string &devType)
{
	return _devList.find(devType.c_str());
}

const JTagDevice::DevControl &JTagDevice::getControl(const std::string &devType)
{
	const JTagDevice::DevControl *devC(_devList.find(devType.c_str()));
	if (devC) return *devC;

	COSMOS_THROW(Cosmos::RuntimeError, "JTagMaster:: Unknown JTagDevice type", devType);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
