/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Eeprom.h" // Assure can build standalone
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "testerbus/hwaccess/HWContext.h"
#include <fstream>

using namespace LTXC;
using Core::Eeprom;
using Core::EepromSection;
using Core::HwEeprom;

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	const std::string simDir(Cosmos::EnvAccess::getStr("CORE_EEPROM_SIM_DIR"));;

	const std::string _nullEepName("NullEeprom");
	class NullEeprom : public Eeprom {
	public:
		NullEeprom(): Eeprom(0) {}
		~NullEeprom() {}
		int read(Core::HWContext&, int, unsigned char data[], int) { return 0; }
		int write(Core::HWContext&, int, const unsigned char data[], int, bool,bool) { return 0; }
		const std::string &getName() const { return _nullEepName; }
		void print(std::ostream &str) const { str << getName(); }
	private: // Disallow copies of any kind.
		NullEeprom(const NullEeprom&);
		NullEeprom &operator=(const NullEeprom&);
	};
	NullEeprom _nullEep;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Eeprom::Eeprom(int size):
	_maxSize(size)
{
}

Eeprom::~Eeprom()
{
}

Eeprom &Eeprom::getNullEeprom()
{
	return _nullEep; 
}

namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const Eeprom &rhs) 
	{
		rhs.print(str);
		return str;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
EepromSection::EepromSection(HwEeprom &hw, const std::string &n, int ba, int sz):
	Eeprom(sz), _eep(hw), _hwEep(&hw), _name(n), _baseAddr(ba)
{
}

EepromSection::EepromSection(Eeprom &eep, const std::string &n, int ba, int sz):
	Eeprom(sz), _eep(eep), _hwEep(0), _name(n), _baseAddr(ba)
{
}

EepromSection::~EepromSection()
{
}

int EepromSection::clear(Core::HWContext &hwc, int addr, int size)
{
	return _eep.clear(hwc, addr+getBaseAddr(), size);
}

int EepromSection::read(Core::HWContext &hwc, int addr, unsigned char dtbl[], int size)
{
	return _eep.read(hwc, addr+getBaseAddr(), dtbl, size);
}

int EepromSection::write(Core::HWContext &hwc, int addr, const unsigned char dtbl[], int size, bool clr, bool pg)
{
	return _eep.write(hwc, addr+getBaseAddr(), dtbl, size, clr, pg);
}

void EepromSection::print(std::ostream &str) const
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str << "<Eeprom ";
		if (_hwEep) str<<"slot='"<<_hwEep->getInstrInfo().getSlotId()<<"' ";
		str <<"name='"<< _name <<"'/>";
	}
	else if (!_hwEep)
		str << _name; 
	else
		str << "Slot["<<_hwEep->getInstrInfo().getSlotId()<<"]:"<< _name; 
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
HwEeprom::HwEeprom(const Core::InstrumentInfo &iInfo, const std::string &name, int size):
	Eeprom(size), _iInfo(&iInfo), _name(name), _simMode(0), _simBuff(0)
{
	_simMode  = (!simDir.empty());
}

HwEeprom::~HwEeprom()
{
	delete[] _simBuff;
}

void HwEeprom::updateInstrInfo(const Core::InstrumentInfo &iInfo, const std::string &name)
{
	_iInfo = &iInfo;
	if (!name.empty()) _name = name;
}

void HwEeprom::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str))
		str << "<Eeprom slot='"<<getInstrInfo().getSlotId()<<"' name='"<< _name <<"'/>"; 
	else
		str << "Slot["<<getInstrInfo().getSlotId()<<"]:"<< _name; 
}

//-----------------------------------------------------------------------------
bool HwEeprom::buildSimFName(int slot, const std::string &myName, std::string &pname)
{
	if (simDir.empty()) {			// Sim mode not defined/setup.
		pname = "nil";
		return false;
	}
	pname = simDir;

	if ((pname.length() > 0) && (pname[pname.length()-1] != '/')) pname += '/';
	pname += "Slot";
    pname += std::to_string((long long int)slot);
	pname += '_';
	size_t i = myName.find(":Id");
	if (i != std::string::npos) pname += myName.substr(0,i);
    else pname += myName;
	pname += ".cfg";

	return true;
}

//-----------------------------------------------------------------------------
bool HwEeprom::getSimData()
{
	if (_simFPath.length() == 0) // No SimFile yet, try to open file.
		if (buildSimFName(getInstrInfo().getSlotId(), _name, _simFPath)) {
            _simBuff = new unsigned char[getSize()]; // Always create sim buff in Eeprom sim mode.
            memset(_simBuff, 0xff, getSize());       //  Write operations will then fill with data.
            std::ifstream inFile(_simFPath.c_str(), (std::ios_base::in | std::ios_base::binary));
            if (inFile)
                inFile.read((char*)_simBuff, getSize());
		}

	return (_simBuff != 0);
}

//-----------------------------------------------------------------------------
int HwEeprom::read(Core::HWContext &hwc, int addr, unsigned char dtbl[], int size)
{
	int fillSize = size;
	int rdSize   = 0;

	if (addr <= getSize()) {
		if ((addr + size) > getSize()) size = getSize() - addr;

		if (!_simMode && !hwc.getRegister().isSimMode()) // Real mode, return real data.
			rdSize = eRead(hwc, addr, dtbl, size);
		else {
			if (_simFPath.length() == 0) getSimData();
			if (_simBuff) {
				for (int i = 0, j = addr; (i < size); i++, j++) dtbl[i] = _simBuff[j];
				rdSize = size;
			}
		}
	}
	if (rdSize > 0) fillSize -= rdSize;

	if (fillSize > 0) { 
		// Fill un-read buffer space with all 1's, like default unprogrammed
		//  EEProm data reads back.  This also stops UMR warnings in purify.
		for(int i((rdSize>0)?rdSize:0); (--fillSize >= 0); ++i) dtbl[i] = 0xff;
	}
	if (hwc.getRegister().isSimMode())
        return size;

	return rdSize;
}

//-----------------------------------------------------------------------------
int HwEeprom::write(Core::HWContext &hwc, int addr, const unsigned char dtbl[], int size, bool clr, bool pg)
{
	if (addr > getSize()) return 0;
	if ((addr + size) > getSize()) size = getSize() - addr;

	if (!_simMode && !hwc.getRegister().isSimMode()) // Real mode, write data to hdw.
		return eWrite(hwc, addr, dtbl, size, clr, pg);

	if (_simFPath.length() == 0) getSimData(); // Get latest sim data and overlay with write data.
    if (_simBuff) {
        for (int i = 0, j = addr; (i < size); i++, j++) _simBuff[j] = dtbl[i];
        std::ofstream outFile(_simFPath.c_str(), (std::ios_base::out | std::ios_base::binary));
        if (outFile) 
            outFile.write((char*)_simBuff, getSize());
    }
	return size;
}

//-----------------------------------------------------------------------------
