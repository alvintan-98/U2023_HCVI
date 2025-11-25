/*************************************************************************\
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "NameToken.h" // Assure can build standalone
#include <iostream>
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/Mutex.h"

#include <map>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>

using namespace LTXC;
using Cosmos::NameToken;
using Cosmos::KeyNameToken;

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
namespace {

	typedef union {
		unsigned long long whole;
		unsigned int       i32[2];
		unsigned char      byte[8];
	} Split64;

	bool isNumeric(const std::string &name)
	{
		int i = name.length();
		if (i <= 0) return false; // Null string
		while (--i >= 0)
			if (!isdigit(name[i])) return false;
		return true; // Fully numeric string.
	}

	typedef std::vector<KeyNameToken*> CollisionList;
	typedef std::map<std::string, KeyNameToken*> NameMap;
	typedef std::map<NameToken::KeyType, CollisionList> KeyMap;

    class NTokPrivData { // Local (static) private data.
        NTokPrivData(); // Private constructor / destructor.
        ~NTokPrivData() {} // This object is never deleted.
    public:
        static NTokPrivData &get() {
            static NTokPrivData *self(new NTokPrivData); // Compiler assures thread safe onetime construction.
            return *self;
        }
        
        // Token debug control flags, controlled by getenv("COSMOS_TokenDebug"), which
        //  is a fileName to log debug info to.  
        //  If not defined, or COSMOS_TokenDebug=0, debugLogging is disabled.
        //  If COSMOS_TokenDebug=#, debugLogging is to std::cout.
        //  If COSMOS_TokenDebug="fileName", debugLogging is to file.
        //  If Debug is enabled, all tokens are put in the key/name Map table for recording.
        // Debug info at startup is the freq / code table values.
        // Most Debug info comes at shutdown time, and will only be visible if the 
        //  logging it to a file.  This includes the token nameMap and frequency usage.
        std::string    debugFileName;
        std::ofstream  debugOutFile;
        std::ostream  *dbgOStr;

        Cosmos::Mutex keyMapLock;
        unsigned char sepChar;
        unsigned char idxOChar; // Open / Close index chars.
        unsigned char idxCChar;
        char codeTbl[256];
        char fillCode;		// 6bit coding, uses #63 as fill.
        char codeMask;		// 6bit coding mask;
        int  digitFlag;		// Flag for digit characters, must be positive and outside codeMask bits.
        int  digitAdjuster; // Adjustment for digits to normalize to 0-9 value.

        NameMap nameMap;
        KeyMap  keyMap;
        std::string keyTmpName;
        int collisionCount;
        bool collisionPrinted;
	};
}

//--------------------------------------------------------------------------------------
NTokPrivData::NTokPrivData():
    dbgOStr(0), sepChar('.'), idxOChar('['), idxCChar(']'),
    fillCode(0x3f), codeMask(0x3f), digitFlag(0x40), digitAdjuster(0x40+53),
    collisionCount(0), collisionPrinted(false)
{
	std::string newName;
    Cosmos::EnvAccess::getStr(newName,"COSMOS_NameTokenDebug");
	if (!newName.empty()) {
		if ((!debugFileName.empty()) && (debugFileName != newName) &&
			(debugOutFile.is_open())) debugOutFile.close();

		if (isdigit(newName[0])) {
			debugFileName = "std::cout";
			dbgOStr = &std::cout; // Default to stdOut if file cannot be opened.
		} else {
			debugFileName = newName;
			debugOutFile.open(newName.c_str());
			if(!debugOutFile.is_open()) {
				std::cout << "NameToken:: Cannot open debug output file: " << debugFileName << std::endl;

				debugFileName = "std::cout";
				dbgOStr = &std::cout; // Default to stdOut if file cannot be opened.
			}
			else dbgOStr = &debugOutFile;
		}
		std::cout << "NameToken:: Debug logging enabled to output: " << debugFileName << std::endl;
	}
	else {
		if (dbgOStr) std::cout << "NameToken:: Debug logging disabled." << std::endl;
		dbgOStr = 0;
		debugFileName.clear();
		if (debugOutFile.is_open()) debugOutFile.close();
	}

	keyTmpName.reserve(128);

	// Init the code table for the legal values: null, ascii A-Z,a-z,0-9 and separator char.
	for (int i = 0; (i < 256); ++i) codeTbl[i] = fillCode;
	int j = 1;
	for (int i = 0; (i  < 26); ++i, ++j) codeTbl[i+'A'] = j; // Codes  1-26
	for (int i = 0; (i  < 26); ++i, ++j) codeTbl[i+'a'] = j; // Codes 27-52
	// Note if digit coding changed, const digitAdjuster needs to match.
	for (int i = 0; (i  < 10); ++i, ++j) codeTbl[i+'0'] = j + digitFlag; // Codes 53-62 + flag
	codeTbl[0]        = -1;	// Null, WhiteSpace, and separator char have result < 0;
	codeTbl[sepChar]  = -3;	//  WhiteSpace is even, special handling codes are odd.
	codeTbl[idxOChar] = -5; // 
	codeTbl[idxCChar] = -7;
	for (int i = 0; (i < 256); ++i)
		if (isspace(i)) codeTbl[i] = -2;

	if (dbgOStr) {
		for (int i = 0; (i < 256); ++i) {
			*dbgOStr << " codeTbl["<<std::setw(4)<<i<<"]:";
			char c = i&0x7f;
			if     (i & 0x80)    *dbgOStr << ' ';
			else if (isprint(c)) *dbgOStr << c;
			else                 *dbgOStr << ' ';
			*dbgOStr <<" / 0x"<<std::hex<<std::setfill('0')<<std::setw(2)<<(i&0xff)
					 <<"   0x"<<std::setw(2)<<(int)codeTbl[i]<<std::setfill(' ')<<std::dec<<std::endl;
		}
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
const NameToken &NameToken::emptyToken() {
    static const KeyNameToken &emptyKey(KeyNameToken::get(NameToken(), true));
	return emptyKey;
}

//--------------------------------------------------------------------------------------
void KeyNameToken::initialize() 
{
}

void KeyNameToken::shutdown()
{
    NTokPrivData &pdat(NTokPrivData::get());
	Mutex::Lock lock(pdat.keyMapLock);

	if (pdat.dbgOStr) { // If debugOutput enabled, display tokens
		*pdat.dbgOStr << std::endl << std::endl << std::dec
				 << "*************************************************************"<<std::endl
				 << "NameToken KeyMap, num entries: "<< pdat.nameMap.size();
		if ((pdat.collisionCount > 0) || (pdat.nameMap.size() != pdat.keyMap.size()))
			*pdat.dbgOStr << ",  **** Key collision detected, num collisions= "
					 << pdat.collisionCount << ", mapDiffs: "<< (pdat.nameMap.size()-pdat.keyMap.size());
		*pdat.dbgOStr << std::endl 
				 << "*************"<<std::endl
				 << std::hex<<std::setfill('0');

		typedef std::map<unsigned int, std::vector<KeyNameToken*> > LengthSortMap;
		LengthSortMap lSortMap;
		for (NameMap::iterator nItr = pdat.nameMap.begin(); (nItr != pdat.nameMap.end()); ++nItr) {
			*pdat.dbgOStr << "  0x"<<std::setw(16)<<nItr->second->key()<<": "<<nItr->first;
			KeyMap::iterator kItr = pdat.keyMap.find(nItr->second->key());
			if (kItr == pdat.keyMap.end()) 
				*pdat.dbgOStr << " *** Unknown key.";
			else if (kItr->second[0] != nItr->second) 
				*pdat.dbgOStr << " *** Key collision: " << kItr->second[0]->getName();
			*pdat.dbgOStr << std::endl;

			// Accum key into length SortMap.
			lSortMap[nItr->first.length()].push_back(nItr->second);
		}

		if (pdat.collisionCount > 0) {
			*pdat.dbgOStr << std::endl 
					 << "**** Key Collisions: ****************************"<<std::endl;
			for (KeyMap::iterator kItr = pdat.keyMap.begin(); (kItr != pdat.keyMap.end()); ++kItr) 
				if (kItr->second.size() > 1) {
					*pdat.dbgOStr << "  0x"<<std::setw(16)<<kItr->second[0]->key()<<": ";
					for (int i = 0, j = kItr->second.size(); (i < j); ++i) {
						if (i > 0) *pdat.dbgOStr << ", ";
						*pdat.dbgOStr << kItr->second[i]->getName();
					}
					*pdat.dbgOStr << std::endl;
				}
			*pdat.dbgOStr << "*************************************************"<<std::endl;
		}

		*pdat.dbgOStr << std::endl
				 << "************************************"<<std::endl
				 << "NameToken KeyMap sorted by token Length:"<< std::endl 
				 << "************************************"<<std::endl
				 << std::hex<<std::setfill('0');
		for (LengthSortMap::iterator itr = lSortMap.begin(); (itr != lSortMap.end()); ++itr) 
			for (int i=0, j=itr->second.size(); i < j; ++i) {
				*pdat.dbgOStr << "  0x"<<std::setw(16)<<itr->second[i]->key()
						 <<": "<<itr->second[i]->getName();
				KeyMap::iterator kItr = pdat.keyMap.find(itr->second[i]->key());
				if (kItr == pdat.keyMap.end()) 
					*pdat.dbgOStr << " *** Unknown key.";
				else if (kItr->second[0] != itr->second[i]) 
					*pdat.dbgOStr << " *** Key collision: " << kItr->second[0]->getName();
				*pdat.dbgOStr << std::endl;
			}

		*pdat.dbgOStr << std::endl << std::setfill(' ')<<std::dec
				 << "*************************************************************"<<std::endl;
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
std::string KeyNameToken::getName(NameToken::KeyType ky)
{
    NTokPrivData &pdat(NTokPrivData::get());
	Mutex::Lock lock(pdat.keyMapLock);

	KeyMap::iterator kItr = pdat.keyMap.find(ky);
	if (kItr == pdat.keyMap.end()) {
		std::stringstream sstr;
		sstr << "Unknown<0x"<<std::hex<<ky<<std::dec<<'>';
		return sstr.str();
	}
	if (kItr->second.size() == 1) 
		return kItr->second.front()->getName();

	std::stringstream sstr;
	sstr << "**Coll<"<<kItr->second.front()->getName()<<">**";
	return sstr.str(); // Return name mark with collision.
}

//--------------------------------------------------------------------------------------
const KeyNameToken &KeyNameToken::get(const NameToken &t, bool noCollisionMsg)
{
	// Create keyNameToken in keyMap.  This uses the token string
	//  as the index to assure uniqueness, even if the token
	//  key is not unique.  The insertion process checks for
	//  uniqueness of keys in the process.

    NTokPrivData &pdat(NTokPrivData::get());
	Mutex::Lock lock(pdat.keyMapLock);
	pdat.keyTmpName = ""; 			// Clear name without memory allocation (if possible).
	t.extract(pdat.keyTmpName);
	const std::string &name(pdat.keyTmpName);

    std::pair<NameMap::iterator,bool> nstat(pdat.nameMap.insert(NameMap::value_type(name,static_cast<KeyNameToken*>(NULL)))); 
    NameMap::iterator &nItr(nstat.first);
	if (nstat.second) { // New key inserted, add value.
		if (isNumeric(name))
			std::cout<<"KeyNameToken:: Illegal numeric key detected: "<< name << std::endl;
		nItr->second= new KeyNameToken(t,nItr->first); // Make new Key pointing to map key string.

        static CollisionList emptyCList;
        std::pair<KeyMap::iterator,bool> kstat(pdat.keyMap.insert(KeyMap::value_type(nItr->second->key(),emptyCList)));
		if (kstat.second)  // New value in map, 
			kstat.first->second.push_back(nItr->second);
		else { // We have a collision.
            KeyMap::iterator &kItr(kstat.first);
			nItr->second->_isUnique = false;
			if (kItr->second.size() == 1) kItr->second[0]->_isUnique = false;
			kItr->second.push_back(nItr->second); // Add to list of colliding keys.
			pdat.collisionCount++;
			if (!pdat.collisionPrinted && !noCollisionMsg) {
				pdat.collisionPrinted = true;	// Only display for first hit.
				std::cout<<"KeyNameToken:: Key collision detected between keys: "
						 << nItr->second->getName() << " != " << kItr->second[0]->getName() << std::endl;
			}
		}
	}
	return *nItr->second;
}

//--------------------------------------------------------------------------------------
const KeyNameToken::KeyList KeyNameToken::getCollisionList() const
{
	NTokPrivData &pdat(NTokPrivData::get());
	Mutex::Lock lock(pdat.keyMapLock);
	KeyList myList;
	KeyMap::iterator kItr = pdat.keyMap.find(key());
	if (kItr != pdat.keyMap.end()) 
		for (int i = 0, j = kItr->second.size(); (i < j); ++i)
			if (kItr->second[i] != this)
				myList.push_back(kItr->second[i]);
	return myList;
}

//--------------------------------------------------------------------------------------
bool KeyNameToken::isMatch(const std::string &rhs) const
{
	size_t size = _myName.length();
	if (size != rhs.length()) return false;
	for (size_t i = 0; (i < size); ++i) 
		if (_myName[i] != rhs[i]) return false;
	return true;
}

//--------------------------------------------------------------------------------------
bool KeyNameToken::isMatch(const NameToken &rhs) const
{
	std::string name;
	rhs.extract(name);
	return isMatch(name);
}

//--------------------------------------------------------------------------------------
KeyNameToken::KeyNameToken(const NameToken &t, const std::string &n):
	NameToken(t), _myName(n), _isUnique(true)
{								// Update token to point to given string char space.
	_head = n.c_str();
	_wide = false;
}

//--------------------------------------------------------------------------------------
KeyNameToken::Index::Index():
	_token(&emptyToken())
{
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
void NameToken::_setupC(const char *b, bool iToken) 
{
    NTokPrivData &pdat(NTokPrivData::get());
	KeyType ky = 0;
	const char *s = b;
	int codeR = 0;
	int state(0); // State: 0= normal, 1= indexEnd, 2= indexStart, 3= indexDigit capturing, -1= notIndexed.
	for (int bitOffs = 0; (1); bitOffs += 6) { // Cased tokens use 6bit coding.
		unsigned int i = *s++ & 0xff;
		codeR = pdat.codeTbl[i];
		if (codeR < 0) {
			if (codeR & 1) {	// Negative&Odd = Null or seperator.
				if (codeR == -1) { // Termination found.
					if (state != 1) _index = -1; // Must end with terminator following indxClose.
					break;
				}
				else if (codeR == -7) { // IndexClose code ']'
					if (state == 3) state = 1;
					else state = -1;
				}
				else if (codeR == -5) { // IndexOpen code '['
					if (iToken) {
						_index = -1;
						break; // Grab token upto index.
					}
					if (state != 0) state = -1;
					else {
						state = 2;
						_index = 0;
					}
				}
				else if (codeR == -3) {
					if (state != 0) state = -1;
					if (!_dot) _dot = s-b; // Capture position of character after the first dot.
				}
			}
			continue;			// Skip coding of embedded WS / Special characters.
		}
		else if (state > 1) {
			if (codeR & pdat.digitFlag) {
				state = 3;
				_index *= 10;
				_index += codeR - pdat.digitAdjuster;
			}
			else state = -1;
		}
		else if (state != 0) state = -1;
		codeR &= pdat.codeMask;
		int codeL = codeR;
		int shift = bitOffs & 0x1f;	// Determine lower/upper 32 bit split.
		if (!shift) codeR = 0;
		else {
			codeL <<= shift;
			codeR >>= (32 - shift);
		}
		Split64 code;
		if (bitOffs & 0x20) code.i32[0] = codeR, code.i32[1] = codeL;
		else                code.i32[0] = codeL, code.i32[1] = codeR;
		ky += code.whole;
	}
	_key    = ky;
	_length = s -b -1;
	if(_dot == _length) _dot = 0; // Termination with a dot does not count.
	if (pdat.dbgOStr) KeyNameToken::get(*this, false); // In debug mode, record all tokens.
}

//--------------------------------------------------------------------------------------
void NameToken::_setupW(const wchar_t *b, bool iToken) 
{
    NTokPrivData &pdat(NTokPrivData::get());
	KeyType ky = 0;
	const wchar_t *s = b;
	int codeR = 0;
	int state(0); // State: 0= normal, 1= indexEnd, 2= indexStart, 3= indexDigit capturing, -1= notIndexed.
	for (int bitOffs = 0; (1); bitOffs += 6) { // Cased tokens use 6bit coding.
		unsigned int i = *s++;
		if (i >= 128) {
			if (state != 0) state = -1;
			codeR = pdat.fillCode;	// Non-ascii char get fillCode result.
		}
		else {
			codeR = pdat.codeTbl[i];
			if (codeR < 0) {
				if (codeR & 1) {	// Negative&Odd = Null or seperator.
					if (codeR == -1) { // Termination found.
						if (state != 1) _index = -1; // Must end with terminator following indxClose.
						break;
					}
					else if (codeR == -7) { // IndexClose code ']'
						if (state == 3) state = 1;
						else state = -1;
					}
					else if (codeR == -5) { // IndexOpen code '['
						if (iToken) {
							_index = -1;
							break; // Grab token upto index.
						}
						if (state != 0) state = -1;
						else {
							state = 2;
							_index = 0;	// Set for start of accumulation of index#.
						}
					}
					else if (codeR == -3) {
						if (state != 0) state = -1;
						if (!_dot) _dot = s-b; // Capture position of character after the first dot.
					}
				}
				continue;			// Skip coding of embedded WS / Special characters.
			}
			else if (state > 1) {
				if (codeR & pdat.digitFlag) {
					state = 3;
					_index *= 10;
					_index += codeR - pdat.digitAdjuster;
				}
				else state = -1;
			}
			else if (state != 0) state = -1;
		}
		codeR &= pdat.codeMask;
		int codeL = codeR;
		int shift = bitOffs & 0x1f;	// Determine lower/upper 32 bit split.
		if (!shift) codeR = 0;
		else {
			codeL <<= shift;
			codeR >>= (32 - shift);
		}
		Split64 code;
		if (bitOffs & 0x20) code.i32[0] = codeR, code.i32[1] = codeL;
		else                code.i32[0] = codeL, code.i32[1] = codeR;
		ky += code.whole;
	}
	_key    = ky;
	_length = s -b -1;
	if(_dot == _length) _dot = 0; // Termination with a dot does not count.
	if (pdat.dbgOStr) KeyNameToken::get(*this, false); // In debug mode, record all tokens.
}

//--------------------------------------------------------------------------------------
std::string &NameToken::extract(std::string &me) const 
{
	me.clear();
	if (!_head) return me;
	if (!_wide) for (int i = 0; (i < _length); ++i) me += _head[i];
	else {
		const wchar_t *b = (const wchar_t*)_head;
		for (int i = 0; (i < _length); ++i) me += toascii(b[i]);
	}
	return me;
}

//--------------------------------------------------------------------------------------
std::wstring &NameToken::extract(std::wstring &me) const 
{
	me.clear();
	if (!_head) return me;
	if (!_wide) for (int i = 0; (i < _length); ++i) me += _head[i];
	else {
		const wchar_t *b = (const wchar_t*)_head;
		for (int i = 0; (i < _length); ++i) me += b[i];
	}
	return me;
}

//--------------------------------------------------------------------------------------
std::string NameToken::str() const
{
	std::string s;
	return extract(s);
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
namespace LTXC { namespace Cosmos {
std::ostream &operator<<(std::ostream &ostr, const NameToken &rhs)
{
	ostr << rhs.str();
	return ostr;
}
}}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
