/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CmiRevInfo.h" // Assure can compile standalone.

using namespace LTXC;
using CmiCdb::SWFpgaRevision;
using CmiCdb::InstrRevisionInfo;

namespace {
	const std::string _emptyStr;

	bool noCaseEq(const std::string &lhs, const std::string &rhs) {
		size_t len(lhs.length());
		if (len != rhs.length()) return false;
		for(size_t i(0); (i < len); ++i)
			if (tolower(lhs[i]) != tolower(rhs[i])) return false;
		return true; // Strings caseless match to get here.
	}


  // Make a unique number based on variation (00-99) and brdrev (AA-ZZ)
	int makeFullRev(const std::string &varId, const std::string &revId) {
	  size_t len(varId.length());
	  size_t mult = 1;
	  size_t rVal = 0;
	  if (len > 2)
	    len = 2;
	  for (int i(len-1);i >= 0;i--,mult *= 10) {
	    if (varId[i] == '?')
	      continue;
	    if (!isdigit(varId[i])) {
	      break;
	    }
	    rVal += (varId[i] - '0') * mult;
	  }
	  len = revId.length();
	  mult = 26;
	  int var = 0;
	  for(unsigned i(0);i < 2 && i < len;i++,mult /= 26) {
	    char va = revId[i];
	    if (va == '?')
	      continue;
	    if (!isalpha(va)) {
	      break;
	    }
	    va = tolower(va);
	    var += (va - 'a') * mult;
	  }
	  rVal = (rVal * 676) + var;
	  return rVal;
	}

        // Get number representing how close a HW variation is to a DB entry. Negative number means HW variation is below DB variation
        // and we are not interested. 0 means an exact match or the rules don't care. Positive number means HW variation greater 
        // than DB so it is interesting. larger value means it is further away from ideal
	int brdRevCompat(const std::string &dbVar, const std::string &hwVar, const std::string &dbRev, const std::string &hwRev) {
		return (makeFullRev(hwVar, hwRev) - makeFullRev(dbVar, dbRev)); // Get difference
	}

}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
SWFpgaRevision::SWFpgaRevision(const std::string &name, const std::string &fpgaRev, 
							   const std::string &minRev, const std::string &maxRev, const std::string &fpgaImage, 
							   const std::string &hwVarStart, const std::string &hwVarEnd, 
							   const std::string &brdRev, Core::Fpga::revType cmdType):
	_instrName(""),_fpgaName(name), _fpgaRev(fpgaRev), 
	_minRevision(minRev), _maxRevision(maxRev), _fpgaImage(fpgaImage), 
	_hwVarStart(hwVarStart), _hwVarEnd(hwVarEnd), 
	_brdRev(brdRev), _cmdType(cmdType)
{
}

SWFpgaRevision::SWFpgaRevision(const std::string &instrName, const std::string &hwVarStart, 
                               const std::string name):
	_instrName(instrName),_fpgaName(name), _fpgaRev(""),
        _minRevision(""), _maxRevision(""), _fpgaImage(""),
        _hwVarStart(hwVarStart), _hwVarEnd(""),
        _brdRev(""), _cmdType(Core::Fpga::endType)
{
}

SWFpgaRevision::~SWFpgaRevision()
{
}

bool SWFpgaRevision::identical(const std::string &name, const std::string &fpgaRev, 
							   const std::string &minRev, const std::string &maxRev, const std::string &fpgaImage, 
							   const std::string &hwVarStart, const std::string &hwVarEnd, 
							   const std::string &brdRev, Core::Fpga::revType cmdType) const
{
	return (_cmdType     == cmdType   &&
			_fpgaName    == name      && 
			_fpgaImage   == fpgaImage &&
			noCaseEq(_fpgaRev,     fpgaRev)    &&  // Revision is a case-less check.
			noCaseEq(_minRevision, minRev)     && 
			noCaseEq(_maxRevision, maxRev)     &&
			noCaseEq(_hwVarStart,  hwVarStart) && 
			noCaseEq(_hwVarEnd,    hwVarEnd)   &&
			noCaseEq(_brdRev,      brdRev));
}

void SWFpgaRevision::updateFpga(const std::string &name, const std::string &fpgaRev,
                                const std::string &minRev, const std::string &maxRev, const std::string &fpgaImage,
                                const std::string &hwVarStart, const std::string &hwVarEnd,
                                const std::string &brdRev, Core::Fpga::revType cmdType)
{
    _fpgaName = name;
    _fpgaRev = fpgaRev;
    _minRevision = minRev;
    _maxRevision = maxRev;
    _fpgaImage = fpgaImage;
    _hwVarStart = hwVarStart;
    _hwVarEnd = hwVarEnd;
    _brdRev = brdRev;
    _cmdType = cmdType;
}

/* Return a value representing how good a fit a particular DB entry is to the instrument.
   Negative numbers mean not compatible
   zero means exact match or brdRev doesn't care
   positive number indicates compatible, the closer to zero the more compatible
*/
int SWFpgaRevision::revCompat(const std::string &Rev, const std::string &hwVar, 
								  const std::string &brdRev, Core::Fpga::revType cmdType) const
{
	unsigned int cmpRev = convRev(Rev);
	unsigned int minRev = (convRev(_minRevision));
	unsigned int maxRev = (convRev(_maxRevision));
	if ((((minRev & Core::Fpga::ConfigLdFlgs) == Core::Fpga::NoAutoReload) || (cmpRev >= minRev))
	    && (((maxRev & Core::Fpga::ConfigLdFlgs) == Core::Fpga::NoAutoReload) || (cmpRev <= maxRev))) { // Compare SW rev, accept wildcard
	        if (isalnum(hwVar[0])) {
			if (cmdType == _cmdType && 
			    brdRevCompat(_hwVarStart, hwVar, "AA", "AA") >= 0 && 
			    brdRevCompat(hwVar, _hwVarEnd, "AA", "AA") >= 0) {
			  if (!_brdRev.empty() && _brdRev[0] == '=') // Exact match
			    return ((brdRev == "*" || noCaseEq(brdRev, _brdRev.substr(1))) ? 0 : -1);
			  else if (_brdRev.empty() || brdRev == "*" || brdRev.empty())
			    return (brdRevCompat(_hwVarStart, hwVar, "AA", "AA")); // No subrev, compare based on HW rev only
			  else if (isdigit(hwVar[0]))
			    return (brdRevCompat(_hwVarStart, hwVar, _brdRev, brdRev));
			}
		}
	}
	return -1; // Not within range or rev < DB entry
}

// Convert the string revision (as found in the database) to an unsigned integer number 
//  (like what is in an FPGA revision register)
unsigned int SWFpgaRevision::convRev(const std::string &fpgaRev) const
{
	unsigned int numRev = 0, tmpRev, flags = 0;
	if (fpgaRev == "x.x.x") // D10-CdbInstrumentDepends.properties method of don't care
	  return Core::Fpga::NoAutoReload;

    unsigned i(0);
	if (fpgaRev[0] == '*') {
		flags = Core::Fpga::NoAutoReload; // Compatible with any rev
		++i;
	}
	else if (fpgaRev[0] == '@') {
		flags = Core::Fpga::AlwaysReload; // Compatible with any rev
		++i;
	}

	while (i < fpgaRev.size()) {
		for(; i<fpgaRev.size() && isspace(fpgaRev[i]); ++i); // SkipWS
		for(tmpRev=0; i<fpgaRev.size() && isdigit(fpgaRev[i]); ++i) 
			tmpRev *= 10, tmpRev+= fpgaRev[i]-'0';
		for(; i<fpgaRev.size() && isspace(fpgaRev[i]); ++i); // SkipWS

		if ((tmpRev >= 256) || 
			((i < fpgaRev.size()) && (fpgaRev[i] != '.')))
			return 0; // If invalid rev, return no info.

		numRev *= 256; // We have another field, shift current value up 8 bits
		numRev += tmpRev; // Add in new field.
		++i;  // Skip '.' to next field.
	}
	return flags | numRev;
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
InstrRevisionInfo::InstrRevisionInfo(const std::string &name):
	_name(name)
{
}

InstrRevisionInfo::~InstrRevisionInfo()
{
  for(unsigned i(0);i < _fpgaRevList.size();i++)
    delete _fpgaRevList[i];
}

const SWFpgaRevision *InstrRevisionInfo::findImage(const Core::Fpga *fpga, const std::string &name, 
														const std::string &revision, const std::string &hwVar, 
														const std::string &brdRev, Core::Fpga::revType cmdType) const
{
	if (!_fpgaRevList.empty()) { // If we have no overrides, then simply look through the normal table.
		int bestFit = -1;
		unsigned int bestIndex = 0;
		for (unsigned int i = 0;i < _fpgaRevList.size();i++) {
			if (((fpga != 0) && fpga->matchName(_fpgaRevList[i]->name())) ||
				(_fpgaRevList[i]->name() == name)) {
				int fitVal = _fpgaRevList[i] -> revCompat(revision, hwVar, brdRev, cmdType);
				if (fitVal < 0)
					continue;
				else if (fitVal == 0) {
					bestFit = 0;
					bestIndex = i;
					break;
				}
				else if (bestFit == -1 || fitVal < bestFit) {
					bestFit = fitVal;
					bestIndex = i;
				}
			}
		}
		if (bestFit >= 0) 
			return _fpgaRevList[bestIndex];
	}
	return 0;
}

void InstrRevisionInfo::add(const std::string &name, const std::string &fpgaRev,
							const std::string &minRev, const std::string &maxRev, const std::string &fpgaPath,
							const std::string &hwVarStart, const std::string &hwVarEnd,
							const std::string &brdRev, Core::Fpga::revType cmdType)
{
	for(SWFpgaRevisionList::const_iterator itr(_fpgaRevList.begin()),
			etr(_fpgaRevList.end()); itr != etr; ++itr)
		if ((*itr)->identical(name, fpgaRev, minRev, maxRev, fpgaPath, hwVarStart, hwVarEnd, brdRev, cmdType))
			return;

	_fpgaRevList.push_back(new SWFpgaRevision(name, fpgaRev, minRev, maxRev, fpgaPath, hwVarStart, hwVarEnd, brdRev, cmdType));
}

void InstrRevisionInfo::add(const std::string &instrName, const std::string &hwVarStart, 
                            const std::string name)
{
    _fpgaRevList.push_back(new SWFpgaRevision(instrName, hwVarStart, name));
}

bool InstrRevisionInfo::containsFpga(const std::string &name) const 
{
	for(SWFpgaRevisionList::const_iterator itr(_fpgaRevList.begin()),
			etr(_fpgaRevList.end()); itr != etr; ++itr)
		if ((*itr)->name() == name) return true;
	return false;
}

std::set<std::string> InstrRevisionInfo::getFpgas() const 
{
    std::set<std::string> nameList;
	for(SWFpgaRevisionList::const_iterator itr(_fpgaRevList.begin()),
			etr(_fpgaRevList.end()); itr != etr; ++itr)
		nameList.insert((*itr)->name());
	return nameList;
}

CmiCdb::SWFpgaRevisionList InstrRevisionInfo::getFpgaList(const std::string &name) const 
{
    SWFpgaRevisionList fpgaList;
	for(SWFpgaRevisionList::const_iterator itr(_fpgaRevList.begin()),
			etr(_fpgaRevList.end()); itr != etr; ++itr)
		if ((*itr)->name() == name)
            fpgaList.push_back(*itr);
	return fpgaList;
}

//------------------------------------------------------------------------------
namespace {
// static methods for global process access.
    typedef std::map<std::string, InstrRevisionInfo*> InstrCdbMap;
    InstrCdbMap &getCdbMap() {
        static InstrCdbMap *self(new InstrCdbMap); // The compiler assures thread-safe one-time instantiaion.
        return *self;
    }
}

InstrRevisionInfo *InstrRevisionInfo::findInstr(const std::string &iname) 
{
    const InstrCdbMap &cdbMap(getCdbMap());
    InstrCdbMap::const_iterator itr(cdbMap.find(iname));
    if (itr != cdbMap.end()) return itr->second;
    return 0;
}

std::set<std::string> InstrRevisionInfo::getInstruments() 
{
    std::set<std::string> nameList;
    const InstrCdbMap &cdbMap(getCdbMap());
    for(InstrCdbMap::const_iterator itr(cdbMap.begin()),
            etr(cdbMap.end()); itr != etr; ++itr)
        nameList.insert(itr->first);
    return nameList;
}

bool InstrRevisionInfo::addInstr(const std::string &iname) 
{
    InstrCdbMap &cdbMap(getCdbMap());
    if (cdbMap.find(iname) != cdbMap.end()) return false; // Already in map
    cdbMap[iname] = new InstrRevisionInfo(iname);
    return true;
}

void InstrRevisionInfo::clearList()
{
    InstrCdbMap &cdbMap(getCdbMap());
    for(InstrCdbMap::iterator itr(cdbMap.begin()),
            etr(cdbMap.end()); itr != etr; ++itr)
        delete itr->second;
    cdbMap.clear();
}

//------------------------------------------------------------------------------
