/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "ConfigParser.h" // 1st include to assure can compile standalone
#include "cosmlib/file/DirectoryTree.h"
#include "cosmlib/file/FileUtil.h"
#include <fstream>
#include <stdlib.h>

using namespace LTXC;
using CommonSys::ConfigParser;

//-----------------------------------------------------------------------------
namespace {
    Cosmos::PooledString lastConfigFile;
}

ConfigParser::ConfigParser()
{
}

ConfigParser::~ConfigParser()
{
}

namespace {
    // Copied / modified from File_Util:NPIdComp so numericId has higher precedence than extension (case-sensistivity).
    struct ExtIdSort : public std::binary_function<Cosmos::FileUtil::NameParts, Cosmos::FileUtil::NameParts, void> {
    public:
        bool operator()(const Cosmos::FileUtil::NameParts &lhs, const Cosmos::FileUtil::NameParts &rhs) const {
            return (lhs.parentDir() < rhs.parentDir() ||
                    (lhs.parentDir() == rhs.parentDir() &&
                     (lhs.sortName() < rhs.sortName() ||
                      (lhs.sortName() == rhs.sortName() &&
                       (lhs.numericId() < rhs.numericId() ||
                        (lhs.numericId() == rhs.numericId() &&
                         (lhs.extension() < rhs.extension() ||
                          (lhs.extension() == rhs.extension() && 
                           (lhs.baseName() < rhs.baseName()))))))))); }
    };
}

std::string ConfigParser::findBuildConfigFile(const std::string &fpath)
{
    Cosmos::FileUtil::NameParts fileParts(fpath);
    unsigned currBuildId(atoi(Cosmos::FileUtil::getBuildNumber().c_str()));
    if (fileParts.fileName() != fileParts.baseName()) 
        return fpath; // FilePath already has extensions, must be file to use.

    Cosmos::DirectoryTree::FileRevisionList fbase;
    Cosmos::DirectoryTree dtree(fileParts.parentDir());
    dtree.searchAndFillTree("buildid","",false);
    dtree.findFiles(fileParts.baseName(), "buildid", fbase);

    std::set<Cosmos::FileUtil::NameParts, ExtIdSort> fset;
    for(auto const & file : fbase)
        fset.insert(file);

    // Set is lowest to highest, so use reverse iters.
    for(auto itr(fset.rbegin()), etr(fset.rend()); itr != etr; ++itr)
        if (itr->numericId() <= currBuildId)
            return itr->fullPath();

    return fpath; // Return default filepath
}

const Cosmos::PooledString &ConfigParser::getConfigFile()
{
    return lastConfigFile;
}

void ConfigParser::setConfigFile(const std::string &fname)
{
    lastConfigFile = Cosmos::PooledString(fname.c_str());
}

void ConfigParser::clear()
{
	_instrIDs.clear();
}

void ConfigParser::insertId(int slot, const Core::InstrumentId &id)
{
	_instrIDs.insert(std::make_pair(slot, id)); // Direct insert capability.
//std::cout <<"ConfigParser::insertId s'"<<slot<<"' ->"<<_instrIDs[slot]<<std::endl;
}

void ConfigParser::parseConfig(const std::string &configFilename, bool init)
{
	if (init) {
		_instrIDs.clear();
		_fname.clear();
	}
//std::cout <<"parsing "<<configFilename<<std::endl;
	std::ifstream configFile(configFilename.c_str());
	if (!configFile) return;

	if (init)
		lastConfigFile = _fname = Cosmos::PooledString(configFilename.c_str());

	char buff[4096];
	int slotOffset(-2); // -2 is skip mode.
	enum { ANY, UNISON, USER } state(ANY);
	std::string rackStr("RackInventory");
	std::string pxiStr("PxiInventory");
	std::string tsthStr("TestHeadInventory");
	std::string crateStr("CRATE");
	while (configFile.getline(buff, sizeof(buff))) {
		char c, *linePtr(buff);
		while (((c = *linePtr++) != 0) && isspace(c));
		if (c == 0) continue;
		char nc = *linePtr;
		if (nc == 0) continue;
		if ((c == ';') || ((c == '-') && (nc == '-')))
			continue; // Skip complete comment lines, either format.

		if (c == '[') {
			if (state == USER) { 
				// ** Should be an error, but nothing simple that
				//   can be done here, so do best we can and try to handle mix.
			}
			state = UNISON;
			std::string line(linePtr);
			if      (line.find(rackStr) != std::string::npos) slotOffset = 191;
			else if (line.find(pxiStr) != std::string::npos) slotOffset = 0;
			else if (line.find(tsthStr) != std::string::npos) slotOffset = 0;
			else slotOffset = -2; // Restore back to skipMode.
			continue;
		}
		else if ((c == 'C') && (nc == 'R')) {
			if (state == UNISON) { 
				// ** Should be an error, but nothing simple that
				//   can be done here, so do best we can and try to handle mix.
			}
			state = USER;
			std::string line(linePtr-1);
			if (line.find(crateStr) != 0) continue;
			// found a crate declaration line
			// format: CRATE <crate> : <crateName>
			linePtr += crateStr.size()-1;
			int crate(atoi(linePtr));
			switch( crate ) {
			case 68 :
				slotOffset = 238; // UTL Crate68 Slot17 => last tb slot 255, offset = (32 * 8 - 1) - 17 (NON_EE_PSEUDO_CRATE)
				break;
			case 100 :          // UTL Crate100 => tb slot 192+, offset = (32 * 6 - 1)		- usable for both X series and DiamondX (CX CRATE)
			case 104 :          // UTL Crate104 => tb slot 192+, offset = (32 * 6 - 1)		- usable for DiamondX only (GENERIC CRATE)
				slotOffset = 191;
				break;
			default :
				slotOffset = -1;   // P slots need -1 adjustment.
				break;
			}
			//	std::cout << "crate" << crate << " -> slotOffset=" << slotOffset << std::endl;
			continue;
		}

		if ((slotOffset >= -1) && ((c == 'P') || (c == 'S'))) {
			// found a slot declaration line
			// userconfig   format: P<slot> : xxxxx
			// unisonconfig format: S<slot> = xxxxx

			// Board syntax xxxxx supports 2 formats:
			// LTXC style: <boardName>[,] <partNumber>-<revision>-<serialNumber>[,] [sd=<SwDriverName>] <options>
			//        with <partNumber> = ppp-nnnn-vv
			//
			// 3rd party vendor / customer partnumbers
			//  Generic style: <vendor>_<boardName>[,] <partNumber> <variation>.<revision> <serialNumber>[,] [sd=<SwDriverName>]

			// get slot
			int slot(atoi(linePtr));
			if (slotOffset == 191 && slot > 11);
			else slot += slotOffset;

			// get board name
			nc = (c == 'P') ? ':' : '=';
			while (((c = *linePtr++) != 0) && (c != nc));
			if (c == nc) c = *linePtr++;
			while ((c != 0) && isspace(c)) c = *linePtr++;
			if (c == 0) continue;

			char *startPtr(linePtr-1);
			while (((c = *linePtr++) != 0) && !isspace(c));
			std::string boardName(startPtr, linePtr - startPtr -1);
			if (boardName.at(linePtr - startPtr -2) == ',') boardName.erase(linePtr - startPtr -2);

			while((c != 0) && (isspace(c) || ispunct(c))) c = *linePtr++;
			startPtr = linePtr-1;
			int dcnt(0); // get part number / variation / revision / serialNumber / swdriver
			char *varPtr(0);
			char *revPtr(0);
			char *snPtr(0);
			if (c != 0) {
				while ((c = *linePtr++) != 0)
					if (isspace(c)) break;
					else if (c == '-') {
						++dcnt;
						while (((c = *linePtr) != 0) && isspace(c)) linePtr++; // skip white spaces
						if      (dcnt == 2) varPtr = linePtr;
						else if (dcnt == 3) revPtr = linePtr;
						else if (dcnt == 4) snPtr  = linePtr;
					}
			}
			std::string vendor("LTXC");
			std::string partNumber(startPtr, linePtr - startPtr -1);
			std::string variation;
			std::string serialNumber;
			std::string revId;
			if (dcnt >= 2) { // LTX style: [,] xxx-yyyy-vv-rr[-sernumzzzz][,] [sd=<swDriver>] <comment...>
				// vv = variation.
				// rr = revId.
				if (!varPtr) varPtr = linePtr;
				if (!revPtr) revPtr = linePtr;
				if (!snPtr)  snPtr  = linePtr;

				partNumber.resize(varPtr-startPtr-1);
				if (partNumber.size() < 8) { // prepend with '0'
					partNumber.insert(0, 3 - partNumber.find('-'), '0');
					partNumber.insert(4, 8 - partNumber.size(), '0');
				}

				if (varPtr != linePtr) {
					variation = std::string(varPtr, revPtr - varPtr -1);
					std::size_t variation_dash = variation.rfind('-'); // strip out -, if present
					if (variation_dash != std::string::npos) variation.erase(variation_dash);
				}

				if (revPtr != linePtr) {
					revId     = std::string(revPtr, snPtr - revPtr -1);
					std::size_t revId_dash = revId.rfind('-'); // strip out -, if present
					if (revId_dash != std::string::npos) revId.erase(revId_dash);
					if (revId == "?") revId.clear();
					if (revId == "*") revId.clear();
				}

				if (snPtr != linePtr) {
					serialNumber = std::string(snPtr, linePtr - snPtr -1);
					std::size_t serialNumber_dash = serialNumber.rfind('-'); // strip out -, if present
					if (serialNumber_dash != std::string::npos) serialNumber.erase(serialNumber_dash);
					if (serialNumber.at(linePtr - snPtr -2) == ',') serialNumber.erase(linePtr - snPtr -2);
					if (serialNumber == "?") serialNumber = "0"; // for backward compatibility
					if (serialNumber == "*") serialNumber.clear();
				}
			}
			else { // Free-form style: Vendor_BoardName[,] partnum&aBcD var123.revABC sernumzzzz[,] [sd=<swDriver>] [commentString...]<\n>
				size_t venP(boardName.find('_'));
				if ((venP != std::string::npos) && (venP < boardName.size())) {
					vendor = boardName.substr(0,venP);
					boardName.erase(0,venP+1);
				}

				if (c != 0) // Get variation.
					while (((c = *linePtr++) != 0) && isspace(c));
				if (c != 0) { // Get variation.
					varPtr = linePtr-1;
					int dcnt(0);
					while (((c = *linePtr++) != 0) && !isspace(c))
						if (c == '.') {
							dcnt++;
							revPtr = linePtr;
						}
					if (dcnt != 1)
						variation = std::string(varPtr, linePtr - varPtr -1);
					else {
						variation = std::string(varPtr, revPtr  - varPtr -1);
						revId     = std::string(revPtr, linePtr - revPtr -1);
					}
					if (variation == "?") variation.clear();
					if (variation == "*") variation.clear();
					if (revId == "?") revId.clear();
					if (revId == "*") revId.clear();
				}
				if (c != 0)
					while (((c = *linePtr++) != 0) && isspace(c));
				if (c != 0) { // Get serialnumber.
					snPtr = linePtr-1;
					while (((c = *linePtr++) != 0) && !isspace(c));
					serialNumber = std::string(snPtr, linePtr - snPtr -1);
				}
				if (serialNumber == "?") serialNumber.clear();
				if (serialNumber == "*") serialNumber.clear();
			}
			std::string swDriver;
			std::string commentString;
			if (c != 0)
				while (((c = *linePtr++) != 0) && isspace(c));
			if (tolower(c) == 's') {
				char *sdPtr(linePtr);
				if ((tolower(*sdPtr++) == 'd') && (*sdPtr++ == '=')) {
					linePtr = sdPtr;
					while (((c = *linePtr++) != 0) && !isspace(c)); // Find end of name.
					swDriver = std::string(sdPtr, linePtr - sdPtr -1);

					if (c != 0)  // Scan to next nonWS character.
						while (((c = *linePtr++) != 0) && isspace(c));
				}
			}
			if (c != 0) // Get freeform comment which is remainder of line.
				commentString = &linePtr[-1];

			if (!commentString.empty()) {
				// Strip trailing space off of comment string.
				int x(commentString.size());
				while (--x >= 0 && isspace(commentString[x]));
				if (x < 0)
					commentString.clear();
				else if (x+1 < (int)commentString.size())
					commentString.resize(x+1); // Trim off trailing WS.

				// Strip preceding space
				x = 0;
				while ((x < (int)commentString.size()) && (commentString.at(x) == ',' || isspace(commentString.at(x))))
					++x;
				commentString.erase(0, x);
			}

			_instrIDs[slot] = Core::InstrumentId(vendor, boardName, variation, partNumber, serialNumber, revId);
			if (!swDriver.empty() || !commentString.empty()) {
				Core::InstrumentId::Updater upd(_instrIDs[slot]);
				if (!swDriver.empty())      upd.setSwDriver(swDriver);
				if (!commentString.empty()) upd.setComment(commentString);
			}
//std::cout <<buff<<" -> s'"<<slot<<"' ->"<<_instrIDs[slot]<<std::endl;
		}
	}
	configFile.close();
}
