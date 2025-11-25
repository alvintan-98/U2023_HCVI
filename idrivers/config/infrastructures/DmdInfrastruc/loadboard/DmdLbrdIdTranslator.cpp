/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DmdLbrdIdTranslator.h"
#include "testerbus/hwaccess/HWContext.h"
#include "map"                          // for std::map
#include "iostream"                     // for std::ostringstream
#include "iomanip"                      // for std::setw()

using namespace LTXC;
using namespace LTXC::Diamond;

//--------------------------------------------------------------------------------
// constructor
DmdLbrdIdTranslator::DmdLbrdIdTranslator(Core::Eeprom *eeprom)
	: IdEeprom(eeprom)
{
}

DmdLbrdIdTranslator::~DmdLbrdIdTranslator()
{
}

bool DmdLbrdIdTranslator::updateInstrId(Core::HWContext &hwc)
{
	Core::InstrumentId &id(getParentId());

	if (hwc.isSimMode())
	{
		return false;
	}

	Cosmos::ArrayOfOctet buf(32);
	Core::Eeprom &dmd_eeprom(eeprom());
	dmd_eeprom.readArr(hwc, 0, buf);

	unsigned char *eep = buf.getBuffer();

#if 0 /* debug */
	unsigned int *p = (unsigned int *) eep;
	for (int i = 0; i < buf.size(); ) {
		std::cout << std::setw(4) << std::dec << std::setfill(' ') << i << " ";
		for (int j = 0; j < 8; ++j, i += 4, ++p) {
			std::cout << std::hex << std::setfill('0') << std::setw(8) << *p << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::setw(1) << std::dec << std::setfill(' ') << std::endl;
#endif /* debug */

	unsigned int partNumber(0);
	unsigned short variation(0);
	unsigned int serialNumber(0);
	char boardRev[3] = { 0, 0, 0 };

	memcpy(&partNumber,   &eep[ 0], 4);
	memcpy(&boardRev,     &eep[ 4], 2);
	memcpy(&serialNumber, &eep[ 6], 4);
	memcpy(&variation,    &eep[16], 2);

	// PartNumber conversion from integer to string:
	// If 7-digits or less, the version is always 0:
	//     integer  first 7  end  | result
	//           0  1000000  ""   | 000-0000-00 (note 4)
	//           1  1000000  ""   | 000-0001-00 (note 4)
	//     1000000  9999999  ""   | 100-0000-00
	//     9999999  9999999  ""   | 999-9999-00
	//
	// If 8-digits or 9-digits, the first 7 digits is the part number
	// same as above, and the end (1 or 2 digits) is the version:
	//     integer  first 7  end  | result
	//    10000000  1000000  "0"  | 100-0000-00
	//    10000001  1000000  "1"  | 100-0000-01  (note 2)
	//    99999990  9999999  "0"  | 999-9999-00  (note 3)
	//    99999991  9999999  "1"  | 999-9999-01
	//   100000000  1000000  "00" | 100-0000-00
	//   100000001  1000000  "01" | 100-0000-01  (note 2)
	//   100000099  1000000  "99" | 100-0000-99  (note 1)
	//   999999900  9999999  "00" | 999-9999-00  (note 3)
	//   999999999  9999999  "99" | 999-9999-99  (note 1)
	//
	// Note (1) There is only one integer representation for versions 10-99
	// Note (2) There are 2 different integer representations for versions 01-09
	// Note (3) There are 3 different integer representations for version 00
	// Note (4) Diamond part numbers must be greater than 099-9999

	std::ostringstream varStream;
	varStream << std::dec << std::setw(2) << std::setfill('0') << variation;
	std::string varStr(varStream.str());

	std::ostringstream pnStream;
	pnStream  << std::dec << std::setw(7) << std::setfill('0') << partNumber;
	std::string partStr(pnStream.str()); // "0000000"
	if (partStr.substr(partStr.length()-varStr.length(), varStr.length()) == varStr) {
		// e.g. if PN = 671222211 and variation == 11, change 671222211 to
		// 6712222
		partStr = partStr.substr(0, partStr.length()-varStr.length());
		while (partStr.length() < 7)
			partStr.insert(0, "0");
	}
	else if ((partStr.size() > 7) && (variation == 0)) {
		// For some non-LTXC cases, variation in EEPROM does not == last 'n'
		// digits of part num.  Extract variation from the part number.
		varStr  = partStr.substr(7);
		partStr = partStr.substr(0,7);
	}
	// Change 0000000 to 000-0000 (or 6712222 to 671-2222)
	std::string partName(partStr);
	if (partStr.size() == 7) {
		partStr.insert(3,"-");
	}

	std::ostringstream snStream;
	snStream << serialNumber;
	std::string serialStr(snStream.str());

	std::ostringstream revStream;
	revStream << boardRev;
	std::string revStr(revStream.str());

#if 0  /* debug */
	std::cout 
		<< "## DmdLbrdIdTranslator updateInstrId:"
		<< " PN="   << '"' << partStr   << '"'
		<< " Var="  << '"' << varStr << '"'
		<< " Rev="  << '"' << revStr  << '"'
		<< " SN="   << '"' << serialStr   << '"'
		<< std::endl;
#endif /* debug */

	{	// New scope to force Updater to run constructor/destructor
		Core::InstrumentId::Updater updater(id);
		updater.setDefault();

		if (!partStr.empty()) {
			updater.setPartNum   (partStr);
			updater.setVarId     (varStr);
			updater.setRevId     (revStr);
			updater.setSerialNum (serialStr);

			// Name is Vendor="LoadBoard", PartName="6719744", FullName="LoadBoard_6719744"
			// where 671-9744 is the part number from the eeprom
			updater.setParent    ("LoadBoard");
			updater.setPartName  (partName);
		}
	}

#if 0  /* debug */
	std::cout
		<< "## DmdLbrdIdTranslator updateInstrId:" << std::endl
		<< id << std::endl;
#endif /* debug */

	return true;
}

void DmdLbrdIdTranslator::updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &id)
{
#if 0
	if (hwc.isSimMode())
	{
		return;
	}
#endif /* 0 */

	//--------------------------------------------------------------------------
	// This code converts all input formats to the Diamond loadboard format
	//--------------------------------------------------------------------------
	// When using CapConfigUpdater, the ID could be entered as follows:
	//   8 to 11 char numeric part number
	//     (671-2222, 671222201, 671-2222-01)
	//   5-char variation (65536)
	//   1 or 2-char revision   -u=A or -u=AA
	//   10-char serial number
	//
	// When using dutwrite, 
	//   8-char part number with dash in pos 3 (671-2222)
	//   5-char variation (65536)
	//   1 or 2-char revision (A or AA)
	//   10-char serial number (4294967295)
	//
	//--------------------------------------------------------------------------

	std::string partStr(id.partNum());
	while (1) {
		size_t dashPos = partStr.find_first_of('-');
		if (dashPos == std::string::npos) {
			break;
		}
		partStr = partStr.erase(dashPos,1);
	}

	// Append (a copy of the) variation to the part Number (as a string)
	// This is for compatibility with existing DMD (AC Cal) loadboards
	std::string versionStr(id.variationId());         // "01"
	if (partStr.size() == 7) {
		partStr += versionStr;                        // "671222201"
	}
	unsigned int partNumMain(atoi(partStr.c_str()));  // 671222201

	unsigned short variation (atoi(versionStr.c_str()));  // 1

	char boardRev[3] = { 0, 0, 0 };
	strncpy(boardRev, id.revisionId().c_str(), 2);

	std::string serialStr(id.serialNum());
	unsigned int serialNum(atoi(serialStr.c_str()));

	//--------------------------------------------------------------------------

	unsigned char eep[32];
	memset(eep, 0, sizeof(eep));

	memcpy(&eep[ 0], &partNumMain,  4);
	memcpy(&eep[ 4], &boardRev,     2);
	memcpy(&eep[ 6], &serialNum,    4);
	memcpy(&eep[16], &variation,    2);

	//--------------------------------------------------------------------------

#if 0  /* debug */
	std::cout 
		<<"## DmdLbrdIdTranslator UpdateEeprom:"
		<<" PN=" << partNumMain
		<<" Ver=" << variation
		<<" Rev=" << '"' << boardRev << '"'
		<<" SN="  << serialNum
		<< std::endl;
#endif /* debug */

	// false means the buffer should not be delete []'ed
	bool rflg = false;

	int numBytes = sizeof(eep);
	// Construct a Cosmos array which uses eep[array] as its buffer space.
	Cosmos::ArrayOfOctet theBuf (eep, numBytes, rflg);

#if 0  /* debug */
	unsigned int *p = (unsigned int *) theBuf.getBuffer();
	for (int i = 0; i < numBytes; ) {
		std::cout << std::setw(4) << std::dec << std::setfill(' ') << i << " ";
		for (int j = 0; j < 8; ++j, i += 4, ++p) {
			std::cout << std::hex << std::setfill('0') << std::setw(8) << *p << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::setw(1) << std::dec << std::setfill(' ') << std::endl;
#endif /* debug */

	// Write it to hardware
	Core::Eeprom &dmd_eeprom(eeprom());
	dmd_eeprom.writeArr(hwc, 0, theBuf);

#if 0  /* debug */
	{
		dmd_eeprom.readArr(hwc, 0, theBuf);
		for (int i = 0; i < numBytes; ) {
			std::cout << std::setw(4) << std::dec << std::setfill(' ') << i << " ";
			for (int j = 0; j < 8; ++j, i += 4, ++p) {
				std::cout << std::hex << std::setfill('0') << std::setw(8) << *p << " ";
			}
			std::cout << std::endl;
		}
		std::cout << std::setw(1) << std::dec << std::setfill(' ') << std::endl;
	}
#endif /* debug */

	getParentId() = id;

} // end DmdLbrdIdTranslator::updateEepromInfo()
