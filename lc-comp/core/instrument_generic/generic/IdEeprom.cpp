/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "IdEeprom.h" // Assure can compile standalone.
#include "cosmlib/string_util/EnvAccess.h"
#include <string>
#include "testerbus/hwaccess/HWContext.h"

using namespace LTXC;
using Core::IdEeprom;

//-----------------------------------------------------------------------------
IdEeprom::IdEeprom(Core::Eeprom *eep): 
	_myEeprom(eep), _parId(0)
{
	if (!eep) 
		COSMOS_THROW(Cosmos::RuntimeError, "IdEeprom:: Initialization error",
					 "No Eeprom provided");
}

IdEeprom::~IdEeprom()
{
	delete _myEeprom;
}

//-----------------------------------------------------------------------------
int IdEeprom::_extractString(const Cosmos::ArrayOfOctet &buff, int i, std::string &val)
{
	val.clear();
	while (i < buff.size()-1) {
		char c = buff[i++];
		if ((c == '\n') || (c == 0)) return i;
		val += c;
	}
	return i;
}

int IdEeprom::_addString(Cosmos::ArrayOfOctet &buff, int i, char leader, const std::string &val)
{
	std::size_t len = val.length();
	if ((len > 0) && (i < buff.size()-1)) {
		buff[i++] = leader;
		for (unsigned int x = 0; ((x < len) && (i < buff.size()-1)); x++) buff[i++] = val[x];
		if (i < buff.size()-1) buff[i++] = '\n';
	}
	return i;
}

//-----------------------------------------------------------------------------
void IdEeprom::registerId(Core::InstrumentId &id)
{
	_parId = &id;
}

Core::InstrumentId &IdEeprom::getParentId()
{
	if (_parId) return *_parId;

	COSMOS_THROW(Cosmos::RuntimeError, "IdEeprom::updateInstrId Initialization error",
				 "Parent Instrument Id not available");
}

const Core::InstrumentId &IdEeprom::getId() const
{
	if (_parId) return *_parId;

	COSMOS_THROW(Cosmos::RuntimeError, "IdEeprom::getId Initialization error",
				 "Parent Instrument Id not registered");
}

// IdEeprom::updateInstrId()
//   Fills in the ID based on the eeprom contents.
// Return values:
// * No eeprom
//     Does not change the ID
//     returns false
// * Simulation, No eeprom, or bad eeprom, bad checksum
//     Sets the ID to "**NonExistent_Id**"
//     returns false
// * Otherwise returns true (Eeprom exists, and the ID has a valid checksum)
//
// Notes:
// If the calling code (e.g. the LoadBoardHandler) needs to distinguish
// between non-existent eeproms and bad eeprom content, call
// bool exists = eep->isAvailable() on the underlying I2C eeprom.
bool IdEeprom::updateInstrId(Core::HWContext &hwc)
{
	InstrumentId &id(getParentId());

	unsigned int eeSize(_myEeprom->getSize());
	Cosmos::ArrayOfOctet buff(eeSize);
	unsigned char chkSum(1);
	unsigned int size(0);
    static bool simFlg(!Cosmos::EnvAccess::getStr("CORE_EEPROM_SIM_DIR").empty());
	bool exists = !hwc.isSimMode();
	try {
		size_t numRead(0);
		if (exists || simFlg) {
			numRead = _myEeprom->read(hwc, 0, &buff[0], 16);
		}
		if  ((numRead == 16) && (buff[0] != buff[1]) || (buff[1] != buff[2]) || (buff[2] != buff[3])) {
			size = buff[0];		// Somewhat good looking data.
			if (size > eeSize-1) size = eeSize-1;
			if (size > 15) {
				if ((size == 255) && (eeSize > 260)) {
					// Possible usage of a larger than 260 byte eeprom, 
					//  check for expansion usage, coded as [256-259] = 
					//   0xc0de+(2bytelength) for section1.
					_myEeprom->read(hwc, 16, &buff[16], 244); // Read to 260.
					chkSum = 0; // Lower ChkSum byte located at buff[255]
					for (unsigned int i = 0; (i <= 255); i++) chkSum += buff[i];
					if ((chkSum == 0) && 
						(buff[259] == 0xc0) && (buff[258] == 0xde)) {
						size = (buff[256] | (buff[257] * 256));
						if (size > eeSize-1) size = eeSize-1;
						if (size > 255) // Rem include checksum at end.
							_myEeprom->read(hwc, 260, &buff[255], size-254);
					}
				}
				else 
					_myEeprom->read(hwc, 16, &buff[16], size-15);
			}
			chkSum = 0; // ChkSum byte located at buff[size]
			for (unsigned int i = 0; (i <= size); i++) chkSum += buff[i];
			buff[size] = 0;	// Null terminate buffer, eliminate checksum.

            if (!exists && simFlg && (chkSum==0)) 
                exists = true;
		}
	}
	catch(Cosmos::BaseException &err) {
		hwc.getCOut()
			<< "**IdEeprom read error: "<< err.getErrorData().getDetail() 
			<< ", " << *_myEeprom << std::endl;
		return false;
	}
	Cosmos::BaseException::clearException();
	InstrumentId::Updater updater(id);
	updater.setDefault();
	if (!exists || (chkSum != 0)) {
		updater.setParent("**NonExistent");
		updater.setPartName("Id**");
		return exists;
	}
	else {
		updater.setParent("Generic");
		for (unsigned int i = 1; (i < size); ) {
			char c = buff[i++];
			std::string val;
			if      (c == '@') { i=_extractString (buff,i,val); updater.setParent(val); }
			else if (c == '=') { i=_extractString (buff,i,val); updater.setPartName(val); }
			else if (c == '&') { i=_extractString (buff,i,val); updater.setVarId(val); }
			else if (c == '^') { i=_extractString (buff,i,val); updater.setRevId(val); }
			else if (c == '$') { i=_extractString (buff,i,val); updater.setPartNum(val); }
			else if (c == '#') { i=_extractString (buff,i,val); updater.setSerialNum(val); }
			else if (c == '~') { i=_extractString (buff,i,val); updater.setSwDriver(val); }
			else if (c == '?') { i=_extractString (buff,i,val); updater.setComment(val); }
			else break;
		}
	}
	return true;
}

//-----------------------------------------------------------------------------
void IdEeprom::updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &id)
{
	getParentId();

	int eeSize(_myEeprom->getSize());
	Cosmos::ArrayOfOctet buff(eeSize);
	int i = 1;
	i = _addString(buff, i, '@', id.parentName());
	i = _addString(buff, i, '=', id.partName());
	i = _addString(buff, i, '&', id.variationId());
	i = _addString(buff, i, '^', id.revisionId());
	i = _addString(buff, i, '$', id.partNum());
	i = _addString(buff, i, '#', id.serialNum());
	i = _addString(buff, i, '~', id.swDriver());
	i = _addString(buff, i, '?', id.comment());
	int expand(((i > 255) && (eeSize > 260))?5:0);
	int needSize(i+expand+1); // Include chksum in check.
	if (needSize >= eeSize) {
		std::stringstream detail;
		detail<<"InstrInfo needs "<<needSize<<", Eeprom="<<eeSize<<"bytes";
		COSMOS_THROW(Cosmos::RuntimeError, "IdEeprom:: Eeprom size exceeded",  detail.str());
	}
	buff[0] = (expand)?255:i; // Loc 0 is size of data, not including chkSum.
	unsigned char chk255(0);
	{
		unsigned char chkSum(0);
		int x(0);
		if (expand) {
			for(; (x < 255); x++) chkSum += buff[x];
			chk255 = 256 - chkSum;
		}
	for (; (x < i); x++) chkSum += buff[x];
		buff[i] = 256 - chkSum;
	}
	try {
		if (expand) { 			// Insert expansion fence-post at [255-259] in eeprom.
			_myEeprom->write(hwc, 0, &buff[0], 255); // Write locations 0-254.
			buff[250] = chk255;  // 255  - Lower section checksum.
			buff[251] = i % 256; // 256  - larger size
			buff[252] = i / 256; // 257
			buff[253] = 0xde;    // 258  - marker
			buff[254] = 0xc0;    // 259
			_myEeprom->write(hwc, 255, &buff[250], i-249);
		}
		else 
			_myEeprom->write(hwc, 0, &buff[0], i+1);
	}
	catch (Cosmos::BaseException &err) {
		hwc.getCOut()
			<< "IdEeprom write error: "<< err.getErrorData().getDetail() 
			<< ", " << *_myEeprom << std::endl;
	}
	Cosmos::BaseException::clearException();
	getParentId() = id;
}

//-----------------------------------------------------------------------------
