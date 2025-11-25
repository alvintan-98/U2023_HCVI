/*************************************************************************\
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "Token.h" // Assure can build standalone
#include <iostream>
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/thread_support/Mutex.h"

#include <map>
#include <vector>
#include <fstream>
#include <iomanip>

using namespace LTXC;
using Cosmos::Token;
using Cosmos::KeyToken;
using Cosmos::TokenParser;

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

    enum { CodeTblSize=256, FreqTblSize=26 };
    typedef std::vector<KeyToken*> CollisionList;
    typedef std::map<std::string, KeyToken*, KeyToken::caseLessStrComp> NameMap;
    typedef std::map<Token::KeyType, CollisionList> KeyMap;

    class TokenPrivData {						// Local (static) private data.
        TokenPrivData(); // Private constructor / destructor.
        ~TokenPrivData() {} // This object is never deleted.
    public:
        static TokenPrivData &get() {
            static TokenPrivData *self(new TokenPrivData); // Compiler assures thread safe onetime construction.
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
        unsigned char separator;
        char codeTbl[CodeTblSize];
        char fillCode;
        int freqTable[FreqTblSize];
        NameMap     nameMap;
        KeyMap      keyMap;
        std::string keyTmpName;
        int collisionCount;
        bool collisionPrinted;
        const char *_emptyCstr;
    };
}

//--------------------------------------------------------------------------------------
TokenPrivData::TokenPrivData():
    dbgOStr(0), separator('.'), fillCode(0x1f), 
    collisionCount(0), collisionPrinted(false), _emptyCstr("")
{
        // Default Frequency table (from web search), ascii character a-z
        //  Can be over-ridden with getenv("COSMOS_Token_CharFreq"), which is a fileName
        //  expected file format = #,#,...,#; with 26 values for chars a-z.
    static int fTbl[FreqTblSize] = { 1307,  294,  595,  671, 2102,  360,  415,  707, 1241, // a,b,c,d,e,f,g,h,i,
                                       162,   177,  799,  474, 1231, 1415,  430,   25, 1072, // j,k,l,m,n,o,p,q,r,
                                       1133, 1593,  518, 1222,  370,   55,  276,   16 };     // s,t,u,v,w,x,y,z
    memcpy(freqTable, fTbl, sizeof(freqTable));
    bzero(codeTbl, sizeof(codeTbl));

	std::string newName;
    Cosmos::EnvAccess::getStr(newName,"COSMOS_TokenDebug");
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
				std::cout << "Token:: Cannot open debug output file: " << debugFileName << std::endl;
				
				debugFileName = "std::cout";
				dbgOStr = &std::cout; // Default to stdOut if file cannot be opened.
			}
			else dbgOStr = &debugOutFile;
		}
		std::cout << "Token:: Debug logging enabled to output: " << debugFileName << std::endl;
	}
	else {
		if (dbgOStr) std::cout << "Token:: Debug logging disabled." << std::endl;
		dbgOStr = 0;
		debugFileName.clear();
		if (debugOutFile.is_open()) debugOutFile.close();
	}

	keyTmpName.reserve(128);

	newName = "";
    Cosmos::EnvAccess::getStr(newName,"COSMOS_Token_CharFreq");
	if (!newName.empty()) {
		std::ifstream  inFile;
		inFile.open(newName.c_str());
		if (inFile.is_open()) {
			int tbl[26];
			char c = ',';
			int i;
			for (i = 0; (i < 26); ++i) {
				if (c != ',') break;
				else {
					inFile >> tbl[i];
					inFile >> c;
				}
			}
			if ((i != 26) && (c != ';'))
				std::cout << "Token:: Parse error reading COSMOS_Token_CharFreq file: " << newName << std::endl
						  << " expected file format = #,#,...,#; with 26 values for chars a-z." << std::endl
						  << " Using standard default character frequency table" << std::endl << std::endl;
			else {
				std::cout << "Token:: Using COSMOS_Token_CharFreq file: " << newName << std::endl;
				for (int j = 0; (j < 26); ++j) freqTable[j] = tbl[j];
			}
		}
	}

	std::map<int,int> binList;	// First find frequency bins of characters used.
	for (int i = 'a'; (i <= 'z'); ++i) {
		int hitCount = freqTable[i-'a']; // Assure all 26 characters have unique codes.
		while (binList.find(hitCount) != binList.end()) hitCount++;
		binList.insert(std::map<int,int>::value_type(hitCount,(i-'a')));
	}

	// Numbers 0-9 get codes 22-38, extending past 5 bits. Code 31,32 are skipped.
	// NOT::Numbers 5,6,7,8,9 overlap the 5 most infrequently used characters.
	const int numCodeList[10] = {27,28,29,30,33,34,35,36,37,38};
	// The character code list is rebuildable based on the known tokens.
	int charCodeList[26];
								// (re)Build charCodeList from frequency. Hi(1) to Low(26)
								//  Code 0 is un-used and reserved for no character.
	int code = 26;				// REM: The 5 lowest freq characters overlap numbers 5-9.
	for (std::map<int,int>::iterator itr = binList.begin(); (itr != binList.end()); ++itr, --code) {
		charCodeList[itr->second] = code;
		if (dbgOStr)
			*dbgOStr << " freqOrder["<<std::setw(4)<<code<<"]="<< (char)(itr->second+'A')<<std::endl;
	}

	// Init the code table for the legal values: null, ascii 0-9,a-z,A-Z, and separator char.
	for (int i = 0; (i < 256); ++i) codeTbl[i] = fillCode;
	for (int i = 0; (i  < 10); ++i) codeTbl[i+'0'] = numCodeList[i];
	for (int i = 0; (i  < 26); ++i) {
		codeTbl[i+'a'] = charCodeList[i];
		codeTbl[i+'A'] = charCodeList[i];
	}
	codeTbl[0]         = -1;	// Null, WhiteSpace, and separator char have result < 0;
	codeTbl[separator] = -3;	//  WhiteSpace is even, stoppers are odd.
	for (int i = 0; (i < 256); ++i)
		if (isspace(i)) codeTbl[i] = -2;

	if (dbgOStr) {
		for (int i = 0; (i < 10); ++i) {
			*dbgOStr << " numCodeList["<<std::setw(4)<<i<<"]: "<< (char)(i+'0')
					 <<" / 0x"<<std::hex<<std::setfill('0')<<std::setw(2)<<(i&0xff)
					 <<"   0x"<<std::setw(2)<<numCodeList[i]<<std::setfill(' ')<<std::dec<<std::endl;
		}
		for (int i = 0; (i < 26); ++i) {
			*dbgOStr << " charCodeList["<<std::setw(4)<<i<<"]:"<< (char)(i+'A')
					 <<" / 0x"<<std::hex<<std::setfill('0')<<std::setw(2)<<(i&0xff)
					 <<"   0x"<<std::setw(2)<<charCodeList[i]<<std::setfill(' ')<<std::dec<<std::endl;
		}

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
const Token &Token::emptyToken() { // Returns KeyToken base.
    static const KeyToken &emptyKey(KeyToken::get(Token(), true));
	return emptyKey;
}

//--------------------------------------------------------------------------------------
void KeyToken::initialize() 
{
}

void KeyToken::shutdown() 
{
    TokenPrivData &pdat(TokenPrivData::get());
	Mutex::Lock lock(pdat.keyMapLock);

	if (pdat.dbgOStr) {	
		// If debugOutput enabled, display token and accumulate char frequencies.
		int numTbl[10];
		int charTbl[26];
		memset(numTbl,  0, sizeof(numTbl));
		memset(charTbl, 0, sizeof(charTbl));

		*pdat.dbgOStr << std::endl << std::endl << std::dec
                      << "*************************************************************"<<std::endl
                      << "Token KeyMap, num entries: "<< pdat.nameMap.size();
		if ((pdat.collisionCount > 0) || (pdat.nameMap.size() != pdat.keyMap.size()))
			*pdat.dbgOStr << ",  **** Key collision detected, num collisions= "
                          << pdat.collisionCount << ", mapDiffs: "<< (pdat.nameMap.size()-pdat.keyMap.size());
		*pdat.dbgOStr << std::endl 
                      << "*************"<<std::endl
                      << std::hex<<std::setfill('0');

		typedef std::map<unsigned int, std::vector<KeyToken*> > LengthSortMap;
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

			std::string lname;	// Accumulate character frequency from name.
			nItr->second->lowerName(lname);
			for (size_t i = 0, j = lname.size(); (i < j); ++i) 
				if      (isalpha(lname[i])) charTbl[lname[i]-'a']++;
				else if (isdigit(lname[i])) numTbl [lname[i]-'0']++;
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
                      << "Token KeyMap sorted by token Length:"<< std::endl 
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
                      << "*************************************************************"<<std::endl
                      << "Char Frequency:"<< std::endl;
		for (int i = 0; (i < 26); ++i)
			*pdat.dbgOStr << "  "<<(char)(i+'a')<<" = "<<charTbl[i]<<std::endl;
		*pdat.dbgOStr << std::endl
                      << "Number Frequency:"<< std::endl;
		for (int i = 0; (i < 10); ++i)
			*pdat.dbgOStr << "  "<<(char)(i+'0')<<" = "<<numTbl[i]<<std::endl;
		*pdat.dbgOStr << "*************************************************************"<<std::endl
                      << "Char FreqTables:"<<std::endl
                      << "Cur:"<<pdat.freqTable[0];
		for (int i = 1; (i < 26); ++i) *pdat.dbgOStr<<','<<pdat.freqTable[i];
		*pdat.dbgOStr<<';'<<std::endl
                     << "New:"<<charTbl[0];
		for (int i = 1; (i < 26); ++i) *pdat.dbgOStr<<','<<charTbl[i];
		*pdat.dbgOStr<<';'<<std::endl
                     << "*************************************************************"<<std::endl;
	}
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
const KeyToken &KeyToken::get(const Token &t, bool noCollisionMsg)
{
	const KeyToken *tkey(dynamic_cast<const KeyToken*>(&t));
	if (tkey) return *tkey;		// If already a key, simply return it.

	// Create keyToken in keyMap.  This uses the token string
	//  as the index to assure uniqueness, even if the token
	//  key is not unique.  The insertion process checks for
	//  uniqueness of keys in the process.
    TokenPrivData &pdat(TokenPrivData::get());
	Mutex::Lock lock(pdat.keyMapLock);
	pdat.keyTmpName = ""; 			// Clear name without memory allocation (if possible).
	t.extractName(pdat.keyTmpName);
	const std::string &name(pdat.keyTmpName);

    std::pair<NameMap::iterator, bool> nstat(pdat.nameMap.insert(NameMap::value_type(name,static_cast<KeyToken*>(NULL))));
    NameMap::iterator &nItr(nstat.first);
	if (nstat.second) { // New key needed.  Make it.
		if (isNumeric(name))
			std::cout<<"KeyToken:: Illegal numeric key detected: "<< name << std::endl;
		nItr->second= new KeyToken(t,nItr->first); // pointing to map key string.

        static CollisionList emptyCList;
        std::pair<KeyMap::iterator, bool> kstat(pdat.keyMap.insert(KeyMap::value_type(nItr->second->key(),emptyCList)));
        if (kstat.second) // New value in map, 
			kstat.first->second.push_back(nItr->second);
		else { // We have a collision.
            KeyMap::iterator &kItr(kstat.first);
			nItr->second->_isUnique = false;
			if (kItr->second.size() == 1) kItr->second[0]->_isUnique = false;
			kItr->second.push_back(nItr->second); // Add to list of colliding keys.
			pdat.collisionCount++;
			if (!pdat.collisionPrinted && !noCollisionMsg) {
				pdat.collisionPrinted = true;	// Only display for first hit.
				std::cout<<"KeyToken:: Key collision detected between keys: "
						 << nItr->second->getName() << " != " << kItr->second[0]->getName() << std::endl;
			}
		}
	}
	return *nItr->second;
}

//--------------------------------------------------------------------------------------
bool KeyToken::noCaseLT(const std::string &lhs, const std::string &rhs)
{
	size_t llen = lhs.length(), rlen = rhs.length(), size = rlen;
	if (size > llen) size = llen; // Pick shorter of two.
	for (size_t i = 0; (i < size); ++i) {
		int delta(tolower(lhs[i]) - tolower(rhs[i]));
		if (delta != 0) return (delta < 0);
	}
	return (llen < rlen); // Common length of strings match, use length as determining factor.
}

//--------------------------------------------------------------------------------------
bool KeyToken::isMatch(const std::string &rhs) const
{
	size_t size = _myName.length();
	if (size != rhs.length()) return false;
	for (size_t i = 0; (i < size); ++i) 
		if (tolower(_myName[i]) != tolower(rhs[i])) return false;
	return true;
}

//--------------------------------------------------------------------------------------
bool KeyToken::isMatch(const Token &rhs) const
{
	std::string name;
	rhs.extractName(name);
	return isMatch(name);
}

//--------------------------------------------------------------------------------------
const KeyToken::KeyList KeyToken::getCollisionList() const
{
	TokenPrivData &pdat(TokenPrivData::get());
	Mutex::Lock lock(pdat.keyMapLock);
	KeyToken::KeyList myList;
	KeyMap::iterator kItr = pdat.keyMap.find(key());
	if (kItr != pdat.keyMap.end()) 
		for (int i = 0, j = kItr->second.size(); (i < j); ++i)
			if (kItr->second[i] != this)
				myList.push_back(kItr->second[i]);
	return myList;
}

//--------------------------------------------------------------------------------------
KeyToken::KeyToken(const Token &t, const std::string &n):
	Token(t), _myName(n), _isUnique(true)
{								// Update token to point to given string char space.
	_head  = n.c_str();
	_begin = n.c_str();
	_more  = false;
	_wide  = false;
}

KeyToken::Index::Index():
	_token(&Token::emptyToken())
{
}

bool KeyToken::Index::alphaTok(const Index &lhs, const Index &rhs)
{
	return strcmp(lhs.get().c_str(), rhs.get().c_str()) < 0;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
void Token::_setupC(const char *b) 
{
    TokenPrivData &pdat(TokenPrivData::get());
	KeyType ky = 0;
	const char *s = b;
	int codeR = 0;
	for (int bitOffs = 0; (1); bitOffs += 5) {
		unsigned int i = *s++;
		codeR = pdat.codeTbl[i];
		if (codeR < 0) {
			if (codeR & 1) break; // Negative&Odd = Null or seperator.
			if (bitOffs == 0) b = s; // For leading WS move beginning pointer.
			continue;			// Skip embedded WS.
		}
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
	_more   = codeR != -1;
	_length = s -b -1;
	_begin  = b;
	if (pdat.dbgOStr) KeyToken::get(*this, false); // In debug mode, record all tokens.
}

//--------------------------------------------------------------------------------------
void Token::_setupW(const wchar_t *b) 
{
    TokenPrivData &pdat(TokenPrivData::get());
	KeyType ky = 0;
	const wchar_t *s = b;
	int codeR = 0;
	for (int bitOffs = 0; (1); bitOffs += 5) {
		unsigned int i = *s++;
		if (i >= 128) codeR = pdat.fillCode;	// Non-ascii char get fillCode result.
		else {
			codeR = pdat.codeTbl[i];
			if (codeR < 0) {
				if (codeR & 1) break;	// Negative&Odd = Null or seperator.
				if (bitOffs == 0) b = s; // For leading WS move beginning pointer.
				continue;			// Skip embedded WS.
			}
		}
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
	_more   = codeR != -1;
	_length = s -b -1;
	_begin  = (const char*)b;
	if (pdat.dbgOStr) KeyToken::get(*this, false); // In debug mode, record all tokens.
}

//--------------------------------------------------------------------------------------
const char *Token::c_str() const 
{
	if (empty()) return TokenPrivData::get()._emptyCstr;
	if (!_wide)  return _begin;
	extractRemaining(_cStr);
	return _cStr.c_str();
}

//--------------------------------------------------------------------------------------
std::string &Token::extractName(std::string &me) const 
{
	me.clear();
	if (!_head) return me;
	if (!_wide) for (int i = 0; (i < _length); ++i) me += _begin[i];
	else {
		const wchar_t *b = (const wchar_t*)_begin;
		for (int i = 0; (i < _length); ++i) me += toascii(b[i]);
	}
	return me;
}

//--------------------------------------------------------------------------------------
std::wstring &Token::extractName(std::wstring &me) const 
{
	me.clear();
	if (!_head) return me;
	if (!_wide) for (int i = 0; (i < _length); ++i) me += _begin[i];
	else {
		const wchar_t *b = (const wchar_t*)_begin;
		for (int i = 0; (i < _length); ++i) me += b[i];
	}
	return me;
}

//--------------------------------------------------------------------------------------
std::string &Token::lowerName(std::string &me) const 
{
	me.clear();
	if (!_head) return me;
	if (!_wide) for (int i = 0; (i < _length); ++i) me += tolower(_begin[i]);
	else {
		const wchar_t *b = (const wchar_t*)_begin;
		for (int i = 0; (i < _length); ++i) me += toascii(towlower(b[i]));
	}
	return me;
}

//--------------------------------------------------------------------------------------
std::string &Token::extractRemaining(std::string &me) const 
{
	me.clear();
	if (_length > 0) {
		if (!_wide) {
			const char *cptr = _begin;
			for (char c;    ((c = *cptr++) != 0); me += c);
		}
		else {
			const wchar_t *cptr = (const wchar_t*) _begin;
			for (wchar_t c; ((c = *cptr++) != 0); me += toascii(c));
		}
	}
	return me;
}

//--------------------------------------------------------------------------------------
std::string &Token::extractFull(std::string &me) const 
{
	me.clear();
	if (!_head) return me;
	if (!_wide) {
		const char *cptr = _head;
		for (char c;    ((c = *cptr++) != 0); me += c);
	}
	else {
		const wchar_t *cptr = (const wchar_t*) _head;
		for (wchar_t c; ((c = *cptr++) != 0); me += toascii(c));
	}
	return me;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
std::ostream &Token::extractName(std::ostream &ostr) const 
{
	if (!_head) return ostr;
	if (!_wide) for (int i = 0; (i < _length); ++i) ostr.put(_begin[i]);
	else {
		const wchar_t *b = (const wchar_t*)_begin;
		for (int i = 0; (i < _length); ++i) ostr.put(toascii(b[i]));
	}
	return ostr;
}

std::ostream &Token::extractRemaining(std::ostream &ostr) const 
{
	if (_length > 0) {
		if (!_wide) {
			const char *cptr = _begin;
			for (char c;    ((c = *cptr++) != 0); ostr.put(c));
		}
		else {
			const wchar_t *cptr = (const wchar_t*) _begin;
			for (wchar_t c; ((c = *cptr++) != 0); ostr.put(toascii(c)));
		}
	}
	return ostr;
}

std::ostream &Token::extractFull(std::ostream &ostr) const 
{
	if (!_head) return ostr;
	if (!_wide) {
		const char *cptr = _head;
		for (char c;    ((c = *cptr++) != 0); ostr.put(c));
	}
	else {
		const wchar_t *cptr = (const wchar_t*) _head;
		for (wchar_t c; ((c = *cptr++) != 0); ostr.put(toascii(c)));
	}
	return ostr;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
std::string Token::str(bool currTokenOnly, bool bracketCurr) const
{
	std::string st;
	if (!_head) return st;
	if (currTokenOnly) return extractName(st);
	if (!bracketCurr)  return extractFull(st);

	bool stt = false;
	if (_wide) {
		const wchar_t *b = (const wchar_t*)_begin;
		for (int i = 0; (i < _length); ++i)
			st += ((char) toascii(b[i]));
	}
	else {
		const char *cptr = _head;
		const char *bptr = &_head[offset()+1];
		const char *eptr = &_begin[length()];
		char c;
		while ((c = *cptr++) != 0) {
			if ((!stt) && (cptr == bptr)) {
				stt = true;
				if (st.empty()) st += "[ ";
				else           st += " [ ";
			}
			st += c;
			if (stt && (cptr == eptr)) {
				stt = false;
				st += " ] ";
			}
		}
	}
	if (stt) st += " ]";
	return st;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
TokenParser::TokenParser(const char *tStr, const char *sep):
	_matchAny(false), _isWild(false)
{
    TokenPrivData &pdat(TokenPrivData::get());
	// Init the parseTbl from system code tbl.
	for (int i = 0; (i < 256); ++i) _parseTbl[i] = pdat.codeTbl[i];
	_parseTbl[pdat.separator] = pdat.fillCode; // Fillin system separator with fill-code.

	unsigned int c;		// Add in user defined separators.
	while ((c = *sep++) != 0) _parseTbl[c] = -3;
	_parseTbl[(int)'*'] = -4; // WildCard is even.

	_head  = tStr;
	_begin = tStr;
	if (_begin) _parse(_begin);
}

//--------------------------------------------------------------------------------------
bool TokenParser::less(std::string const &lhs, std::string const &rhs)
{
	size_t llen = lhs.size(), rlen = rhs.size(), size = rlen;
	if (size > llen) size = llen; // Pick shorter of two.
	for (size_t i = 0; (i < size); ++i) {
		char lc = toupper(lhs[i]), rc = toupper(rhs[i]);
		if (lc != rc) return lc < rc;
	}
	return llen < rlen; // Common length of strings match, use length as determining factor.
}

//--------------------------------------------------------------------------------------
void TokenParser::_parse(const char *b)
{
	_isWild = false;
	KeyType ky = 0;
	const char *s = b;
	int codeR = 0;
	int bitOffs = 0; 
	while (1) {
		unsigned int i = *s++;
		codeR = _parseTbl[i];
		if (codeR < 0) {
			if (codeR & 1) break;	// Negative&Odd = Done, Null or seperator.
			if (bitOffs == 0) b = s; // For leading WS move beginning pointer.
			if (codeR == -4) _isWild = true;
			continue;			// Skip embedded WS.
		}
		int codeL = codeR;
		int shift = bitOffs & 0x1f;
		if (!shift) codeR = 0;
		else {
			codeL <<= shift;
			codeR >>= (32 - shift);
		}
		Split64 code;
		if (bitOffs & 0x20) code.i32[0] = codeR, code.i32[1] = codeL;
		else                code.i32[0] = codeL, code.i32[1] = codeR;
		ky += code.whole;
		bitOffs += 5;
	}
	_key    = ky;
	_more   = codeR != -1;
	_length = s -b -1;
	_begin  = b;
	if (TokenPrivData::get().dbgOStr) KeyToken::get(*this, false); // In debug mode, record all tokens.
}

//--------------------------------------------------------------------------------------
bool TokenParser::tokenize()
{
	while(1) {
		if (_isWild) {
			if (_key == 0) _matchAny = true; // Full wildcard: *
			else _wildCards.insert(str(true));
		}
		else if (_key != 0) 
			_tokenSet.insert(*this);
		if (atEnd()) return _matchAny || !_tokenSet.empty() || !_wildCards.empty();
		next();
	}
}

bool TokenParser::contains(const Cosmos::Token &rhs) const
{
	if (_matchAny) return true;
	if (_tokenSet.count(rhs)) return true;
	for(StringSet::const_iterator itr(_wildCards.begin()); itr != _wildCards.end(); ++itr)
		if (_wildMatch(itr->c_str(), rhs)) return true;
	return false;
}
			
//--------------------------------------------------------------------------------------
bool TokenParser::_wildMatch(const char *wildstr, const Cosmos::Token &rhs) const
{
	return false;
}

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
namespace LTXC { namespace Cosmos {
	std::ostream &operator<<(std::ostream &str, const Token &rhs)
	{
		str << rhs.getPrintable(false);
		return str;
	}
} }

//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------
