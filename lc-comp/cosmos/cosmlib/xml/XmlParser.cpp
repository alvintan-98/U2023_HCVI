/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "XmlParser.h" // Assure can compile standalone
#include "cosmlib/exception/Exceptions.h"
#include <string>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cstring>
#include <cstdio>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

using namespace LTXC;
using Cosmos::XmlParser;

//-----------------------------------------------------------------------------
namespace {
	const XmlParser::FilePosition nullPos;
	const XmlParser::TagList emptyTagList;

	const std::string sEmpty;
	const std::string sBadTag    ("BadTag");
	const std::string sBadComment("BadComment");
	const std::string sBadString ("BadString");
	const std::string sBadAttrib ("BadAttrib");
	const std::string sNoClose   ("NoClose");
	const std::string sNoOpen    ("NoOpen");
	const std::string sNoHeader  ("NoHeader");
	const std::string sRandomData("RandomData");
	const std::string sRecursion ("Recursion");
	const std::string sMultiRoot ("MultiRoot");
	const std::string sMultiCtent("MultiContent");
	const std::string sEmbedHead ("EmbeddedHeader");
	const std::string sUnKnown   ("UnKnown");

	const XmlParser::CharBuffer _nullCBuf;

	//-------------------------------------------------------------------------
	class CharCloser {
		XmlParser::CharBuffer *_buf;
		XmlParser::TagSection *_tag;
	public:
		bool valid() const { return _buf != 0; }
		CharCloser(XmlParser::CharBuffer *b=0): _buf(b), _tag(0) { }
		~CharCloser() { 
			if (_tag) _tag->setStorage(*_buf);
		}
		void update(XmlParser::CharBuffer &b, XmlParser::TagSection &t) {
			if (_tag) _tag->setStorage(*_buf); 
			b.init();
			_buf = &b; _tag = &t; 
		}
		XmlParser::CharBuffer *operator->() const { return &get(); }
		XmlParser::CharBuffer &get() const { 
			if (_buf) return *_buf;
			COSMOS_THROW(Cosmos::RuntimeError, "XmlParser, Access null content pointer", "");
		}
	private: // Disallow copies of any kind.
		CharCloser(const CharCloser&);
		CharCloser &operator=(const CharCloser&);
	};
		
	//-------------------------------------------------------------------------
	class AttribSection : public XmlParser::TagSection {
		const Cosmos::KeyNameToken &_key;
		const XmlParser::FilePosition _start;
		const char  _qChar;
		XmlParser::CharBuffer _value;
		~AttribSection() {};	// Only deletable by baseclass destroy method.
	public:
		AttribSection(const Cosmos::KeyNameToken &k, const XmlParser::FilePosition &s, char qc):
			_key(k), _start(s), _qChar(qc) {}
		XmlParser::TagSectionType sectionType() const { return XmlParser::Attrib; }
		const Cosmos::KeyNameToken  &keyToken() const { return _key; }
		const XmlParser::FilePosition  &start() const { return _start; }
		const XmlParser::CharBuffer &contents() const { return _value; }
		char           getQuoteChar() const { return _qChar; }
		bool               isAttrib() const { return true; }

		// Attrib prints as ' name=qvalueq'
		void printTree(std::ostream &out, int, bool addCr, const std::string&) const {
			out<<' '<<name()<<'='<<_qChar<<_value<<_qChar;
			if (addCr) out << std::endl;
		}
		unsigned int printLen() const { return name().size() + _value.size() +4; }
		unsigned int  memSize() const { return _value.size() + sizeof(*this); }
		unsigned int numTags(unsigned int d, unsigned int&, unsigned int &a) const { ++a; return d; }
		void setStorage(const XmlParser::CharBuffer &b) { _value.stuff(b); }
	private: // Disallow copies of any kind.
		AttribSection(const AttribSection&);
		AttribSection &operator=(const AttribSection&);
	};

	//-------------------------------------------------------------------------
	class CommentSection : public XmlParser::TagSection {
		const XmlParser::FilePosition _start;
		XmlParser::CharBuffer _comment;
	protected:
		virtual ~CommentSection() {}; // Only deletable by baseclass destroy method.

		virtual XmlParser::TagSectionType sectionType() const { return XmlParser::Comment; }

		// Comment prints as '<!XXXX>'
		virtual unsigned int printLen() const { return _comment.size() +3; }
		unsigned int  memSize() const { return _comment.size() + sizeof(*this); }
		unsigned int numTags(unsigned int d, unsigned int &c, unsigned int&) const { ++c; return d; }
		void tagPrint(std::ostream &out, bool openTag) const { out<<(openTag?"<!":"!>"); }
		void printTree(std::ostream &out, int, bool addCr, const std::string &offs) const {
			out<<offs; tagPrint(out,true); out << contents(); tagPrint(out,false);
			if (addCr) out << std::endl;
			return;
		}
	public:
		CommentSection(const XmlParser::FilePosition &s): _start(s) {}
		const XmlParser::CharBuffer &contents() const { return _comment; }
		const XmlParser::FilePosition  &start() const { return _start; }
		void setStorage(const XmlParser::CharBuffer &b) { _comment.stuff(b); }
	private: // Disallow copies of any kind.
		CommentSection(const CommentSection&);
		CommentSection &operator=(const CommentSection&);
	};

	class MultiCommentSection : public CommentSection {
		~MultiCommentSection() {};	// Only deletable by baseclass destroy method.
		// MultiLine comment prints as: '<!--XXXX-->'
		unsigned int printLen() const { return CommentSection::printLen()+4; }
		void tagPrint(std::ostream &out, bool openTag) const { out<<(openTag?"<!--":"-->"); }
	public:
		MultiCommentSection(const XmlParser::FilePosition &s): CommentSection(s) {}
	private: // Disallow copies of any kind.
		MultiCommentSection(const MultiCommentSection&);
		MultiCommentSection &operator=(const MultiCommentSection&);
	};

	class CDataSection : public CommentSection {
		~CDataSection() {};	// Only deletable by baseclass destroy method.
		// CData prints as '<![CDATAXXXX]]>'
		unsigned int printLen() const { return CommentSection::printLen()+8; }
		void tagPrint(std::ostream &out, bool openTag) const { out<<(openTag?"<![CDATA":"]]>"); }
	public:
		CDataSection(const XmlParser::FilePosition &s): CommentSection(s) {}
		XmlParser::TagSectionType sectionType() const { return XmlParser::CData; }
	private: // Disallow copies of any kind.
		CDataSection(const CDataSection&);
		CDataSection &operator=(const CDataSection&);
	};

	//-------------------------------------------------------------------------
	class BasicSection : public XmlParser::TagSection {
		const Cosmos::KeyNameToken &_key;
		const XmlParser::FilePosition _start;
		XmlParser::TagList _tagList;
		XmlParser::CharBuffer _contents;
	protected:
		virtual ~BasicSection() {};	// Only deletable by baseclass destroy method.

		unsigned int memSize() const {
			unsigned int size = sizeof(*this) + _contents.size();
			for(int i = _tagList.size(); --i >= 0; size += _tagList[i]->memSize());
			return size; 
		}
		void tagPrint (std::ostream &out, bool openTag) const { 
			if      (openTag)   out<<'<'<<name();
			else if (isEmpty()) out<<"/>";
			else                out<<"</"<<name()<<'>';
		}

	public:
		BasicSection(const Cosmos::KeyNameToken &k, const XmlParser::FilePosition &s, const XmlParser::TagList &a):
			_key(k), _start(s) {
			for(unsigned int i=0; i<a.size(); ++i) addTag(a[i]);
		}
		virtual XmlParser::TagSectionType sectionType() const { return XmlParser::Tag; }
		const Cosmos::KeyNameToken  &keyToken() const { return _key; }
		const XmlParser::CharBuffer &contents() const { return _contents; }
		const XmlParser::FilePosition  &start() const { return _start; }
		const XmlParser::TagList     &tagList() const { return _tagList; }
		bool isEmpty() const { 
			return _contents.empty() && (_tagList.empty() || (_tagList.back()->isAttrib())); }
		bool hasAttribs() const { return !_tagList.empty() && _tagList.front()->isAttrib(); }

		void addTag(XmlParser::TagSection *t) { _tagList.push_back(t); }
		void setStorage(const XmlParser::CharBuffer &b) { _contents.stuff(b); }

	private: // Disallow copies of any kind.
		BasicSection(const BasicSection&);
		BasicSection &operator=(const BasicSection&);
	};

	class HeaderSection : public BasicSection {
		~HeaderSection() {};	// Only deletable by baseclass destroy method.
		void tagPrint (std::ostream &out, bool openTag) const { 
			if (openTag) out<<"<?"<<name();
			else         out<<"?>"; }
	public:
		HeaderSection(const Cosmos::KeyNameToken &k, const XmlParser::FilePosition &s,
					  const XmlParser::TagList &a): BasicSection(k, s, a) { }
		XmlParser::TagSectionType sectionType() const { return XmlParser::Header; }
		bool isEmpty() const { return true; }
	private: // Disallow copies of any kind.
		HeaderSection(const HeaderSection&);
		HeaderSection &operator=(const HeaderSection&);
	};

	//-------------------------------------------------------------------------
	enum { EmptyCcode  =0x80000000,
		   NullCcode   =0x0000,
		   SpaceCcode  =0x0001, // isspace()
		   CrCcode     =0x0002, // '\n'
		   NStartCcode =0x0004, // isalpha() '_' ':'
		   NBodyCcode  =0x0008, // isalnum() '_' ':' '-' '.'
		   EqCcode     =0x0010, // '='
		   QuoteCcode  =0x0020, // '\'' '\"'
		   OpenCcode   =0x0040, // '<'
		   CloseCcode  =0x0080, // '>'
		   EndCcode    =0x0100, // '/'
		   CommentCcode=0x0200, // '!'
		   HeaderCcode =0x0400, // '?'
		   XSeq1Ccode  =0x00010000,
		   MSeq2Ccode  =0x00020000,
		   LSeq3Ccode  =0x00040000,
		   MCSeq1Ccode =0x00080000, // Multicomment ends in --> shifts <<
		   MCSeq2Ccode =0x00100000, 
		   CSeq3Ccode  =0x00200000,
		   CDSeq2Ccode =0x00400000, // CData ends in ]]>, shifts >>
		   CDSeq1Ccode =0x00800000,
		   Quote1Ccode =0x01000000, // '\"'
		   Quote2Ccode =0x02000000  // '\''
	};

	class CCodeTableIniter {
		enum { TblSize=256, TblMask=0x00ff };
		unsigned int _cTbl[TblSize];
	public:
		CCodeTableIniter() {
			for(int i = TblSize; --i>=0; ) _cTbl[i] = 0;
			for(int i = 128; --i>=0; ) {
				if (isspace(i)) _cTbl[i] |= SpaceCcode;
				if (isalpha(i)) _cTbl[i] |= NStartCcode;
				if (isalnum(i)) _cTbl[i] |= NBodyCcode;
			}
			_cTbl[(int)'\n'] |= CrCcode;
			_cTbl[(int)'_']  |= (NStartCcode | NBodyCcode);
			_cTbl[(int)':']  |= (NStartCcode | NBodyCcode);
			_cTbl[(int)'-']  |= (NBodyCcode | MCSeq1Ccode | MCSeq2Ccode);
			_cTbl[(int)']']  |= (CDSeq1Ccode | CDSeq2Ccode);
			_cTbl[(int)'.']  |= NBodyCcode;
			_cTbl[(int)'=']  |= EqCcode;
			_cTbl[(int)'\"'] |= (QuoteCcode | Quote1Ccode);
			_cTbl[(int)'\''] |= (QuoteCcode | Quote2Ccode);
			_cTbl[(int)'<']  |= OpenCcode;
			_cTbl[(int)'>']  |= (CloseCcode | CSeq3Ccode);
			_cTbl[(int)'/']  |= EndCcode;
			_cTbl[(int)'!']  |= CommentCcode;
			_cTbl[(int)'?']  |= HeaderCcode;
			_cTbl[(int)'x']  |= XSeq1Ccode;
			_cTbl[(int)'m']  |= MSeq2Ccode;
			_cTbl[(int)'l']  |= LSeq3Ccode;
			_cTbl[(int)'X']  |= XSeq1Ccode;
			_cTbl[(int)'M']  |= MSeq2Ccode;
			_cTbl[(int)'L']  |= LSeq3Ccode;

			// Assure all entries are non-zero other than [0].
			for(int i = TblSize; --i>0; ) 
				if (!_cTbl[i]) _cTbl[i] = EmptyCcode;
		}
		~CCodeTableIniter() {}

		unsigned int operator[](char c) {
			return _cTbl[c&TblMask];
		}

	private:
		CCodeTableIniter(const CCodeTableIniter&);
		CCodeTableIniter &operator=(const CCodeTableIniter&);
	};
	CCodeTableIniter cCodeTbl; // Fill table at Dll loadtime.

	class CodedChar {
		union {
			unsigned short _arr[2];
			unsigned int   _whole;
		};
	public:
		CodedChar(bool, char cc) { _arr[0]=cc, _arr[1] = (cCodeTbl[cc] & 0xffff); };
		CodedChar(unsigned int v): _whole(v) { };
		CodedChar &operator=(unsigned int v) { _whole=v; return *this; };

		unsigned int        val() const { return  _whole; }
		char                  c() const { return  _arr[0] & 0xff; }
		bool is(unsigned short m) const { return (_arr[1] & m) != 0; }
	};

	// Char Buffer stats.
	enum { MinReserveSize = 32 }; 
	Cosmos::AtomicCounter _cBufNum; // CharBuff info counters, num buffs.
	Cosmos::AtomicCounter _cBufRsrv; // Num with reserved space.
	Cosmos::AtomicCounter _cBufRtrn; // Num disposed (returned).
	Cosmos::AtomicCounter _cBufStff; // Num stuffed heap storage.
	Cosmos::AtomicCounter _cBufGrwn; // Num times size grew.
	Cosmos::AtomicCounter _cBufSGrw; // ** StuffGrown.   Should be none.
	Cosmos::AtomicCounter _cBufSCnv; // ** StuffConvert. Should be none.
	Cosmos::AtomicCounter _cBufGCnv; // ** GrowConvert.  Should be none.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// Static methods provided by XmlParser.
//--------------------------------------
// Tagname includes xml name check.
bool XmlParser::isValidTagName(const char *name) {
	// char 0, must be NStartCcode.
	unsigned int ccode = cCodeTbl[*name++];
	if (!(ccode & NStartCcode)) return false;
	unsigned int xmlMask = ccode & XSeq1Ccode; xmlMask <<= 1;

	// char 1..n, must be NBodyCcode.
	ccode = cCodeTbl[*name++];
	if (!(ccode & NBodyCcode)) return !ccode;
	xmlMask &= ccode; xmlMask <<= 1;

	// char 2, must be NBodyCode, but also check that xml mask is 0.
	ccode = cCodeTbl[*name++];
	if (xmlMask & ccode) return false;
	// remaining characters must be NBodyCode.
	while(ccode & NBodyCcode)
		ccode = cCodeTbl[*name++];

	return !ccode;
}

// Attribname only checks for NameCodes.
bool XmlParser::isValidAttribName(const char *name) {
	// char 0, must be NStartCcode.
	unsigned int ccode = cCodeTbl[*name++];
	if (!(ccode & NStartCcode)) return false;
	// char 1..n, must be NBodyCcode.
	while ((ccode = cCodeTbl[*name++]) & NBodyCcode);
	return !ccode;
}

// Checks for '<' in content data.
bool XmlParser::isValidContent(const char *content) {
	while(true) {				// Single char-type check do not use codetbl.
		char c(*content++);
		if (c ==   0) return true;
		if (c == '<') return false;
	}
}

// SingleTagComment: <!xxxx>, checks for '>' in comment data.
bool XmlParser::isValidSingleTagComment(const char *comment) {
	while(true) {				// Single char-type check do not use codetbl.
		char c(*comment++);
		if (c ==   0) return true;
		if (c == '>') return false;
	}
}

// MultiTagComment: <!--xxxx-->, checks for '-->' in comment data or trailing end of '-' '--'
bool XmlParser::isValidMultiTagComment(const char *comment) {
	unsigned int mask(MCSeq1Ccode);
	while(mask != CDSeq2Ccode) {
		unsigned int ccode = cCodeTbl[*comment++];
		if (!ccode) return mask == MCSeq1Ccode;
		mask &= ccode; 
		if (!mask) mask = MCSeq1Ccode;
		else mask <<= 1;
	}
	return false;
}

// CData: <![CDATAxxxx]]>, checks for ']]>' in cdata.
bool XmlParser::isValidCData(const char *cdata) {
	unsigned int mask(CDSeq1Ccode);
	while(mask != MCSeq2Ccode) {
		unsigned int ccode = cCodeTbl[*cdata++];
		if (!ccode) return mask == CDSeq1Ccode;
		mask &= ccode; 
		if (!mask) mask = CDSeq1Ccode;
		else mask >>= 1;
	}
	return false;
}

// Returns 0 if not a usable attribute value, otherwise quote character to enclose quote with.
char XmlParser::getAttribQuoteChar(const char *attrib) {
	unsigned int qcode(0);
	while(true) {
		unsigned int ccode = cCodeTbl[*attrib++];
		if (!ccode) break;
		if (ccode & QuoteCcode) qcode |= ccode;
	}
	if ((qcode & (Quote1Ccode | Quote2Ccode)) == (Quote1Ccode | Quote2Ccode))
		return 0; // Both values detected, string is not quotable.
	if (qcode & Quote1Ccode) return '\'';
	return '\"';
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
XmlParser::XmlParser():
	_inFile(0), _eof(false), _err(false), _tagName(32), _bldBuff(256) {
}

XmlParser::~XmlParser() {
}

void XmlParser::addSectionHandler(const XmlParser::SectionHandlerPtr &ptr) {
	_handlers.insert(ptr->getKey().key(), ptr);
}

const XmlParser::ParseErrList &XmlParser::getErrors() const {
	return _errList;
}

const XmlParser::TagList &XmlParser::getHeaders() const {
	return _headerTags;
}

unsigned int XmlParser::getRecursionCount() const {
	return _recursionCount;
}

unsigned int XmlParser::getCDataCount() const {
	return _cdataCount;
}

unsigned int XmlParser::getCommentCount() const {
	return _commentCount;
}

//-----------------------------------------------------------------------------
// TestCase helper output methods.
void XmlParser::displayWithLineNums(std::ostream &out, std::istream &xml, unsigned int lnum) const 
{
	for(; !(xml.rdstate()&(std::ios::badbit | std::ios::failbit | std::ios::eofbit)); ++lnum) {
		std::string instr;
		std::getline(xml, instr, '\n');
		out<<lnum<<": "<<instr<<std::endl;
	}
}

bool XmlParser::displayErrInfo(std::ostream &out, const std::string &name, std::istream &xml) const
{
	if (_treeRoot.valid() && _errList.empty()) return false;
	out <<"*************************************************************"<<std::endl
		<<"**** "<<name<< std::endl;
	displayWithLineNums(out, xml);
	out <<"*************************************************************"<<std::endl;
	for(unsigned int i = 0; i < _errList.size(); ++i)
		out<<"  "<<*_errList[i]<<std::endl;
	out <<"*************************************************************"<<std::endl
		<< std::endl;
	return true;
}

void XmlParser::displayStreamInfo(std::ostream &out, const std::string &name, std::istream &xml) const
{
	out <<"-------------------------------------------------------------"<<std::endl
		<<" "<< name << std::endl;
	displayWithLineNums(out, xml);
	out <<"-------------------------------------------------------------"<<std::endl;
	_treeRoot->displayInfo(out, false, "  ");
	out <<"-------------------------------------------------------------"<<std::endl
		<< std::endl;
}

//-----------------------------------------------------------------------------
XmlParser::TagSectionPtr XmlParser::parseFile(XmlParser::InFile &iStr, bool checkHeader,
											  bool allowRecursion, bool captureComments, 
											  XmlParser::SectionHandler::ContextData *cData)
{
	_filePos.clear(); // Init for start of new file parse.
	_filePos.inc(true);
	_errList.clear();
	_tagMap.clear();
	_tagStack.clear();
	_headerTags.clear();
	_treeRoot = 0;
	_inFile   = &iStr;
	_cxtData  = cData;
	_eof      = false;
	_err      = false;
	_recursionCount = 0;
	_commentCount = 0;
	_cdataCount = 0;
	_captureComments = captureComments;
	_allowRecursion  = allowRecursion;

	_tagStart.clear();
	_parseState = StartState;

	_inFile->clear();			// Clear possible eof flag setting before reposition to begining of file
	while (!_eof)
		_nextTag();

	if (checkHeader && _headerTags.empty())
		_errList.push_back(new ParseErr(ParseErr::NoHeader, nullPos, nullPos, 0, _nullCBuf));

	for(; !_tagStack.empty(); _tagStack.pop_back())
		_errList.push_back(new ParseErr(ParseErr::NoClose, nullPos, nullPos, _tagStack.back(), _nullCBuf));
	return _treeRoot;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
unsigned int XmlParser::_getC(bool skipws)
{
	while(true) {
		CodedChar ccode(true, _inFile->get());
		int stat = _inFile->rdstate();
		if (stat & (std::ios::badbit | std::ios::failbit | std::ios::eofbit)) {
			_err = ((stat & (std::ios::badbit | std::ios::failbit)) != 0);
			_eof = true;
			return 0;
		}
		_filePos.inc(ccode.is(CrCcode));
		if (!skipws || !ccode.is(SpaceCcode)) return ccode.val();
	}
}

//-----------------------------------------------------------------------------
// Comment start detected, scan for close.
void XmlParser::_closeComment()
{
	std::pair<std::string, std::string> multi("--","-->"), cdata("[CDATA","]]>"), *curr=0;
	CharCloser capStr;
	TagSectionPtr tPtr; // auto pointer for proper deletion.
	_parseState |= CommentDetect;
	unsigned int idx = 1;
	// State Flow: 0->1->2->3-> exit: Multi line or CData.
	//              -> ->6->7-> exit: Single line.
	//  Transition from 2->3, 6->7, we check to see if a tagSection is needed to capture the data.
	int state = 0;
	while(!_eof && 	(_parseState & CommentDetect)) {
		CodedChar ccode(_getC(false));
		if (_eof) {
			_errList.push_back(new ParseErr(ParseErr::BadComment, _tagStart, _filePos, 0, _nullCBuf));
			return;
		}

		switch(state) {
		case 1: // Startup of multi-character comment
			if  (ccode.c() !=curr->first[idx]) state = 6; // Drop back to single comment.
			else if (++idx >=curr->first.size()) idx = 0, state = 2; // Beginning of multi-line comment detect.
			break;

		case 3: // multi-tag <!--xxxxx--> comment 
			if  (ccode.c() !=curr->second[idx])   idx = 0;
			else if (++idx >=curr->second.size()) _parseState &= ~CommentDetect;
			break;

		case 0: // Look for multi-line comment start or end of content text.
			state = 6;
			if (ccode.is(CloseCcode)) _parseState &= ~CommentDetect;
			else if (ccode.c() == multi.first[0]) state = 1, curr = &multi;
			else if (ccode.c() == cdata.first[0]) state = 1, curr = &cdata;
			break;

		case 7: // single-tag <!xxxxx> comment 
			if (ccode.is(CloseCcode)) _parseState &= ~CommentDetect;
			break;

		default: // Should never get here.
			std::stringstream detail;
			detail <<"file="<<_inFile->fileName()<<", "<<_filePos<<std::endl;
			COSMOS_THROW(Cosmos::RuntimeError,
						 "XmlParser, Comment parsing corruption detected", detail.str());
		}
		if (capStr.valid()) capStr->accum(ccode.c());
		if ((state & 3) == 2) {
			if ((state == 2) && (curr == &cdata)) {
				tPtr = new CDataSection(_tagStart);
				_cdataCount++;
			}
			else {
				_commentCount++;
				if (_captureComments) {
					if (state == 2) tPtr = new MultiCommentSection(_tagStart);
					else            tPtr = new CommentSection(_tagStart); // Single line tag.
				}
			}
			if(tPtr.valid()) capStr.update(_bldBuff, *tPtr);
			++state;
		}
	}
	if (tPtr.valid() && !_eof) {
		int len = (curr)?curr->second.size():1;
		capStr->trim(len);
		if (!_tagStack.empty()) _tagStack.back()->addTag(tPtr);
	}
}

//-----------------------------------------------------------------------------
unsigned int XmlParser::_closeAttrib()
{
	FilePosition atStart;
	TagSectionPtr atPtr;
	CodedChar ccode(0);
	while(true) {
		ccode = _getC(true); // Skip ws between attribute sections.
		if (!ccode.is(NStartCcode)) return ccode.val();

		atStart = _filePos; // New attribute, set file position.

		// Fill in name.
		_bldBuff.init(); 			// Init attrib name without memory clear.
		while(true) {
			_bldBuff.accum(ccode.c());
			ccode = _getC(false);
			if (!ccode.is(NBodyCcode)) break;
		}

		char qchar(0);  // Find: = 'quoteChar' skipping ws.
		if (ccode.is(SpaceCcode)) ccode = _getC(true);
		if (ccode.is(EqCcode)) {
			ccode = _getC(true);
			if (ccode.is(QuoteCcode)) qchar = ccode.c();
		}

		AttribSection *attrib(new AttribSection(KeyNameToken::get(_bldBuff.c_str(), false), atStart, qchar));
		atPtr = attrib;
		if (!qchar) break; // Error.

		_bldBuff.init(); 			// Init attrib value without memory clear.
		// Find end of quoted string, filling in value.
		char sc(0);
		while(true) {
			ccode = _getC(false);
			sc = ccode.c();
			if (_eof || (sc == qchar)) break;
			_bldBuff.accum(sc);
		}
		attrib->setStorage(_bldBuff);
		if (sc != qchar) break; // Error.

		_attribList.push_back(attrib);
	}
	// Fall out here means there was a parse error.
	_errList.push_back(new ParseErr(ParseErr::BadAttrib, atStart, _filePos, atPtr, _nullCBuf));
	return ccode.val();
}

//-----------------------------------------------------------------------------
bool XmlParser::_malformedTag(unsigned int v, XmlParser::TagType ttype)
{
	// Handle malformed tag, scanning till we find the tagClose or next tagOpen.
	FilePosition badStart(_filePos);
	_badChars.init();
	CodedChar ccode(v);
	while(true) {
		if (ccode.is(CloseCcode)) break; // TagClose, report err.
		if (ccode.is(OpenCcode)) {	// TagOpen,
			_inFile->putback(ccode.c()); // Put character back into input stream.
			break;				// then report err.
		}

		_badChars.accum(ccode.c());
		if (ccode.is(QuoteCcode)) {
			char qc = ccode.c(); // Quoted string detected, scan for close
			FilePosition start(_filePos);
			while(true) {
				ccode = _getC(false);
				if (_eof) {
					_errList.push_back(new ParseErr(ParseErr::BadString, start, _filePos, 0, _nullCBuf));
					return false;
				}
				char sc(ccode.c());
				_badChars.accum(sc);
				if (sc == qc) break;
			}
		}
		ccode = _getC(false);
		if (_eof) break; // End of file report error.
	}
	_errList.push_back(new ParseErr(ParseErr::BadTag, badStart, _filePos, 0, _badChars));
	return !_eof;
}

//-----------------------------------------------------------------------------
XmlParser::TagType XmlParser::_findTag()
{
	_badContent.init();			// Clear contents without memory free.
	CharCloser cStr(&_badContent); // Default reference to this item.

	int state(0);
	while(true) {
		// Skip leading tag ws (state == 0).
		CodedChar ccode(_getC(state == 0));
		if (_eof) return NoTag;

		TagType errType(NoTag);
		switch(state) {
		case 1: // First character of open tag
			if      (ccode.is(NStartCcode)) { state = 2; _tagName.accum(ccode.c()); }
			else if (ccode.is(EndCcode))      state = 10; // Close tag.
			else if (ccode.is(HeaderCcode))   state = 20; // Header tag.
			else if (ccode.is(CommentCcode)) { _closeComment(); state = 0; }
			else errType = OpenTag;
			break;

		case 2: // String build up of tagName
			if     (ccode.is(NBodyCcode)) _tagName.accum(ccode.c());
			else {
				if (ccode.is(SpaceCcode)) ccode = _closeAttrib(); // Parse out attributes.

				if (ccode.is(CloseCcode)) return OpenTag; // End of OpenTag with possible attributes.
				if (ccode.is(EndCcode)) state = 3; // OpenCloseTag end detect.
				else errType = OpenTag;
			}
			break;

		case 3: // End of OpenCloseTag handling.
			if (ccode.is(CloseCcode)) return EmptyTag; // End of empty open/close tag.
			else errType = EmptyTag;
			break;
			
			//-------------------------------------------------------------
			//-------------------------------------------------------------
		case 10: // First character of close tag
			if (ccode.is(NStartCcode)) { state = 11; _tagName.accum(ccode.c()); }
			else errType = CloseTag;
			break;

		case 11: // String build up of close tagName, skipping trailing spaces.
			if       (ccode.is(NBodyCcode)) _tagName.accum(ccode.c());
			else if  (ccode.is(CloseCcode)) return CloseTag; // End of CloseTag.
			else if (!ccode.is(SpaceCcode)) errType = CloseTag;
			break;

			//-------------------------------------------------------------
			//-------------------------------------------------------------
		case 20: // First character of header tag
			if (ccode.is(NStartCcode)) { state = 21; _tagName.accum(ccode.c()); }
			else errType = HeaderTag;
			break;

		case 21: // String build up of tagName
			if (ccode.is(NBodyCcode)) _tagName.accum(ccode.c());
			else {
				if (ccode.is(SpaceCcode)) ccode = _closeAttrib();
				if (ccode.is(HeaderCcode)) state = 22; // HeaderTag end detect, with possible attributes.
				else errType = HeaderTag;
			}
			break;

		case 22: // End of HeaderTag handling
			if (ccode.is(CloseCcode)) return HeaderTag; // End of Header tag.
			else errType = HeaderTag;
			break;
			
			//-------------------------------------------------------------
			//-------------------------------------------------------------
		default: // Look for start of tag or content text.
			if (ccode.is(OpenCcode)) {
				state = 1;
				_tagStart = _filePos;
				_tagName.init(); // Init fields without clearing memory (if this is possible).
				_attribList.erase();

				if (!cStr->empty()) // Trim trailing spaces off of Contents (if any)
					for(int i= cStr->size(), n=0; --i>=0; ++n)
						if (!isspace(cStr.get()[i])) {
							if (n) cStr->trim(n);
							break;
						}
			}
			else { // Actual content data, add to prior Tag in the stack until '<' char is found.
				if (state == 0)	{
					_contentStart = _filePos; // Mark beginning of content section.
					if (!_tagStack.empty() && _tagStack.back()->contents().empty())
						cStr.update(_bldBuff, *_tagStack.back());
				}
				state = 40;
				cStr->accum(ccode.c());
			}
			break;
		}
		if (errType != NoTag) {
			if (_malformedTag(ccode.val(), HeaderTag)) state = 0;
			else return NoTag;
		}
	}
}

//-----------------------------------------------------------------------------
void XmlParser::_nextTag()
{
	TagType ttype = _findTag();
	if (ttype == NoTag) return;

	NameToken tag(_tagName.c_str());
	if (tag.key() == 0) {
		_errList.push_back(new ParseErr(ParseErr::BadTag, _tagStart, _filePos, 0, _tagName));
		return;					// Cannot process the tag if it has no key.
	}

	if (ttype == HeaderTag) {
		HeaderSection *hTag(new HeaderSection(KeyNameToken::get(tag,false), _tagStart, _attribList));
		_headerTags.push_back(hTag);

		if (!_tagStack.empty()) // See if embedded header tag.
			_errList.push_back(new ParseErr(ParseErr::EmbedHead, nullPos, nullPos, hTag, _nullCBuf));
		return;
	}

	if (!_badContent.empty()) {
		if (_tagStack.empty())
			_errList.push_back(new ParseErr(ParseErr::RandomData,   _contentStart, _tagStart, 0, _badContent));
		else 
			_errList.push_back(new ParseErr(ParseErr::MultiContent, _contentStart, _tagStart, _tagStack.back(), _badContent));
	}

	// Tag reference must be kept at this level to keep Closed Tags from being deallocated 
	//  as they are moved from the parsing _tagStack, into parent BasicSection TagList 
	TagSectionPtr tPtr;
	if (ttype == CloseTag) {
		// Verify we have a matching open item.
		TagMap::iterator titr(_tagMap.find(tag.key()));
		if ((titr == _tagMap.end()) || titr->second.empty()) {
			_errList.push_back(new ParseErr(ParseErr::NoOpen, _tagStart, _filePos, 0, _tagName));
			return;
		}

		while(!_tagStack.empty()) {
			tPtr = _tagStack.back();
			_tagStack.pop_back();
			TagMap::iterator itr(_tagMap.find(tPtr->keyToken().key()));
			if ((itr == _tagMap.end()) || itr->second.empty() ||
				(itr->second.back() != _tagStack.size())) {
				std::stringstream detail;
				detail<<"Error detected in file: "<<_inFile->fileName()
					  <<", "<<_filePos<<", string: "<<*tPtr;
				COSMOS_THROW(RuntimeError,
							 "XmlParser, TagStack / TagMap corruption detected", detail.str());
			}
			itr->second.pop_back();

			// See if it is our closing item.  It should be.
			if (tPtr->keyToken().key() == tag.key()) break;

			// Not our closing item, issue error.
			_errList.push_back(new ParseErr(ParseErr::NoClose, nullPos, _tagStart, tPtr, _nullCBuf));
			tPtr = 0;		// Clear reference incase we empty the stack
		}
	}
	else { // An open / empty tag.
		tPtr = new BasicSection(KeyNameToken::get(tag,false), _tagStart, _attribList);

		// See if recursion is detected.
		IndexList &iList(_tagMap[tag.key()]);
		if (!iList.empty()) {
			_recursionCount++;
			if (!_allowRecursion) {
				if (iList.back() >= _tagStack.size()) {
					std::stringstream detail;
					detail<<"Error detected in file: "<<_inFile->fileName()
						  <<", "<<_filePos<<", string: "<<*tPtr;
					COSMOS_THROW(RuntimeError,
								 "XmlParser, TagStack / TagMap corruption detected", detail.str());
				}
				TagSectionPtr prev = _tagStack[iList.back()];
				_errList.push_back(new ParseErr(ParseErr::Recursion, prev->start(), nullPos, tPtr, _nullCBuf));
			}
		}
		// Add open tag to the stack.
		if (ttype == OpenTag) {
			iList.push_back(_tagStack.size());
			_tagStack.push_back(tPtr);
			return;
		}
	}

	if (tPtr.valid()) {		// We have a closed item.
		if (!_tagStack.empty()) _tagStack.back()->addTag(tPtr);
		else if (!_treeRoot.valid()) _treeRoot = tPtr;
		else _errList.push_back(new ParseErr(ParseErr::MultiRoot, nullPos, nullPos, tPtr, _nullCBuf));
		SectionHandler *handler(_handlers.find(tPtr->keyToken().key()));
		if (!handler) handler = _handlers.find(0);	// Find 0 key item if exists.
		if (handler) handler->processTree(tPtr, _cxtData, this);
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
XmlParser::FilePosition::~FilePosition() {
}

XmlParser::FilePosition::FilePosition():
	_lineNum(0), _charPos(0) {
}

XmlParser::FilePosition::FilePosition(const XmlParser::FilePosition &rhs): 
	_lineNum(rhs._lineNum), _charPos(rhs._charPos) {
}

XmlParser::FilePosition &XmlParser::FilePosition::operator=(const XmlParser::FilePosition &rhs) {
	if (this != &rhs) {
		_lineNum = rhs._lineNum; 
		_charPos = rhs._charPos; 
	}
	return *this;
}

bool XmlParser::FilePosition::eof() const { 
	return !_lineNum && !_charPos;
}

void XmlParser::FilePosition::inc(bool newLine) { 
	if (newLine) {
		++_lineNum;
		_charPos=0; 
	}
	else ++_charPos;
}

void XmlParser::FilePosition::clear() { 
	_lineNum =0; 
	_charPos =0; 
}

namespace LTXC { namespace Cosmos {
	std::ostream &operator<<(std::ostream &ostr, const XmlParser::FilePosition &rhs) {
		if (rhs.eof()) ostr <<"EndOfFile";
		else ostr<<"Line#"<<rhs._lineNum<<",Pos:"<<rhs._charPos;
		return ostr;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
XmlParser::TagSection::~TagSection() {
}

XmlParser::TagSection::TagSection() {
}

const Cosmos::KeyNameToken &XmlParser::TagSection::keyToken() const {
	return KeyNameToken::get("", false);
}

const std::string &XmlParser::TagSection::name() const {
	return keyToken().getName();
}

const XmlParser::CharBuffer &XmlParser::TagSection::contents() const {
	return _nullCBuf;
}

const XmlParser::FilePosition &XmlParser::TagSection::start() const {
	return nullPos;
}

const XmlParser::TagList &XmlParser::TagSection::tagList() const {
	return emptyTagList;
}

bool XmlParser::TagSection::isEmpty() const {
	return true;
}

bool XmlParser::TagSection::isAttrib() const {
	return false;
}

bool XmlParser::TagSection::hasAttribs() const {
	return false; 
}

void XmlParser::TagSection::tagPrint(std::ostream &out, bool closeTag) const {
}

void XmlParser::TagSection::setStorage(const XmlParser::CharBuffer&) {
	COSMOS_THROW(RuntimeError,
				 ("XmlParser, TagSection:"+name()+" illegal setStorage access"), "");
}

void XmlParser::TagSection::addTag(XmlParser::TagSection*) {
	COSMOS_THROW(RuntimeError,
				 ("XmlParser, TagSection:"+name()+" illegal addTag access"), "");
}

unsigned int XmlParser::TagSection::count(const Cosmos::NameToken &key, bool goDeep) const {
	const TagList &tList(tagList());
	unsigned int num(0);
	for(unsigned int i = 0, end = tList.size(); i<end; ++i) {
		if (tList[i]->keyToken() == key) ++num;
		if (goDeep) num += tList[i]->count(key, true);
	}
	return num;
}

XmlParser::TagSection *XmlParser::TagSection::find(const Cosmos::NameToken &key, unsigned int idx) const {
	const TagList &tList(tagList());
	for(unsigned int i = 0, end = tList.size(), num = 0; i<end; ++i)
		if (tList[i]->keyToken() == key)
			if (idx == num++) return tList[i];
	return 0;
}

unsigned int XmlParser::TagSection::numTags(unsigned int depth, unsigned int &tags, unsigned int &atts) const {
	unsigned int max = depth;
	++tags;
	++depth;
	const TagList &tList(tagList());
	for(int i = tList.size(); --i >= 0; ) {
		unsigned int x(tList[i]->numTags(depth, tags, atts));
		if (x > max) max = x;
	}
	return max;
}

unsigned int XmlParser::TagSection::printLen() const {
	unsigned int len(name().size());
	if (!isEmpty()) { len *= 2; len += 2; }
	len += contents().size() +3;
	const TagList &tList(tagList());
	for(int i = tList.size(); --i >= 0; len += tList[i]->printLen());
	return len;
}

void XmlParser::TagSection::displayInfo(std::ostream &ostr, bool goDeep, const std::string &offs) const
{
	unsigned int nTags(0);
	unsigned int nAtts(0);
	unsigned int depth(numTags(0,nTags,nAtts));
	unsigned int mSize(memSize());

	const TagList &tList(tagList());
	ostr<<offs<<*this<<", #Tags:"<<nTags<<", #Atts:"<<nAtts<<", Depth:"<<depth<<", size:"<<mSize<<std::endl;
	if (goDeep) 
		for(unsigned int i = 0; i < tList.size(); ++i)
			tList[i]->displayInfo(ostr, goDeep, offs+"  ");
	else {
		unsigned int num(_cBufNum.get());
		unsigned int esg(_cBufSGrw.get());
		unsigned int esc(_cBufSCnv.get());
		unsigned int egc(_cBufGCnv.get());
		ostr<<offs<<"CharBufs: #"<<num
			<<", Act:"<<num-_cBufRtrn.get()
			<<", Rsv:"<<_cBufRsrv.get()
			<<", Stf:"<<_cBufStff.get()
			<<", Grwn:"<<_cBufGrwn.get();
		if ((esg+esc+egc) > 0) 
			ostr<<", **SG:"<<_cBufSGrw.get()
				<<", **SC:"<<_cBufSCnv.get()
				<<", **GC:"<<_cBufGCnv.get();
		ostr<<std::endl;
	}
}

namespace LTXC { namespace Cosmos {
	std::ostream &operator<<(std::ostream &ostr, const XmlParser::TagSection &rhs) {
		if (rhs.sectionType() == XmlParser::Attrib) ostr<<"Attrib:"<<rhs.name();
		else ostr<<"Tag:"<<rhs.name()<<", FileStart:"<<rhs.start();
		return ostr;
	}
}}

//-----------------------------------------------------------------------------
// Print self and all children in condensed format.
// if attrib, print one 1 line.
//  MaxLen < 0: output on 1 line.
//  MaxLen = 0: 1 tag per line, with content on separate line
void XmlParser::TagSection::printTree(std::ostream &out, int maxLen, bool addCr, const std::string &offs) const
{
	const TagList &tList(tagList());
	// output on given line.
	int myLen = (maxLen < 0) ? maxLen : (!maxLen) ? 1 : (int) (offs.size() + printLen() * 0.90);
	if (myLen <= maxLen && (contents().find_first_of('\n') == std::string::npos)) {
		out<<offs;
		tagPrint(out,true);
		bool closed = isEmpty();
		for(unsigned int i = 0; i < tList.size(); ++i) {
			if (!closed && (tList[i]->sectionType() != Attrib)) {
				out<<'>';
				closed = true;
			}
			tList[i]->printTree(out, -1);
		}
		if (!closed) out << '>';
		out << contents();
		tagPrint(out,false);
		if (addCr) out << std::endl;
		return;
	}

	int endNameLen = offs.size()+name().size()+1;
	int curLen = endNameLen;
	out<<offs;
	tagPrint(out,true);
	// Print attributes first.
	unsigned int i = 0; 
	for(; i < tList.size() && tList[i]->isAttrib(); ++i) {
		int alen = tList[i]->printLen();
		curLen += alen;
		if ((i > 0) && (curLen > maxLen)) {
			out<<std::endl<<std::setw(endNameLen)<<' ';
			curLen = endNameLen+alen;
		}
		tList[i]->printTree(out, -1);
	}
	if (!isEmpty()) out << '>' <<std::endl;
	// Print content items, 1 per line.
	if (!contents().empty() || (i < tList.size())) {
		std::string suboffs(offs);
		suboffs+="  ";
		for(; i < tList.size(); ++i)
			tList[i]->printTree(out, maxLen, true, suboffs);

		if (!contents().empty()) {
			if (contents().find_first_of('\n') != std::string::npos)
				out <<contents()<<std::endl;	// Multi-line content prints without offset.
			else out <<suboffs<<contents()<<std::endl;
		}
	}
	if (!isEmpty()) out<<offs;
	tagPrint(out,false);
	out<<std::endl;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
XmlParser::ParseErr::~ParseErr() {
}

XmlParser::ParseErr::ParseErr(XmlParser::ParseErr::ErrType e, 
							  const XmlParser::FilePosition &p,
							  const XmlParser::FilePosition &r,
							  XmlParser::TagSection *t, const XmlParser::CharBuffer &s):
	_errType(e), _errStart(p), _recovered(r), _errText(s.c_str()), _section(t) {
}

const std::string &XmlParser::ParseErr::errTypeName() const {
	switch(_errType) {
	case BadAttrib:    return sBadAttrib;
	case BadComment:   return sBadComment;
	case BadString:    return sBadString;
	case BadTag:       return sBadTag;
	case EmbedHead:    return sEmbedHead;
	case MultiContent: return sMultiCtent;
	case MultiRoot:    return sMultiRoot;
	case NoClose:      return sNoClose;
	case NoHeader:     return sNoHeader;
	case NoOpen:       return sNoOpen;
	case RandomData:   return sRandomData;
	case Recursion:    return sRecursion;
	default:           return sUnKnown;
	}
}

namespace LTXC { namespace Cosmos {
	std::ostream &operator<<(std::ostream &ostr, const XmlParser::ParseErr &rhs) {
		ostr<<"ParseErr["<<rhs.errTypeName()<<"]";
		if (rhs.tagSection()) ostr <<", "<<*rhs.tagSection();
		if (!rhs.errStart().eof())  ostr<<", Start:"<<rhs.errStart();
		if (!rhs.recovered().eof()) ostr<<", Recovered:"<<rhs.recovered();
		if (!rhs.errText().empty()) ostr<<", ErrString:"<<rhs.errText();
		return ostr;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
XmlParser::CharBuffer::CharBuffer(size_t reserve)
{
	_cBufNum.inc();
	if (reserve >= sizeof(_data._local._arr)) {
		if (reserve < MinReserveSize) 
			reserve = MinReserveSize;
		_data._heap._hFlg = 0xff;
		_data._heap._sFlg = 0;
		_data._heap._used = 0;
		_data._heap._alloc= reserve;
		_data._heap._buf  = new char[reserve];
		_data._heap.x64   = 0;
		_cBufRsrv.inc();
	}
	else memset(&_data, 0, sizeof(_data));
}

XmlParser::CharBuffer::~CharBuffer()
{
	_cBufRtrn.inc();
	if (isHeap())
		delete[] _data._heap._buf;
}

bool XmlParser::CharBuffer::isHeap() const 
{
	return _data._heap._hFlg == 0xff;
}

void XmlParser::CharBuffer::stuff(const XmlParser::CharBuffer &rhs)
{
	size_t need(rhs.size());
	if (isHeap()) {
		if (need < _data._heap._alloc-1) {
			memcpy(_data._heap._buf, rhs.c_str(), need+1); // Inc term[0]
			_data._heap._used = need;
			return;
		}
	}
	else 
		if (need < sizeof(_data._local._arr)-1) {
			memcpy(&_data._local._arr[0], rhs.c_str(), need+1); // Inc term[0]
			_data._local._size = need;
			return; 
		}

	// If we got here we need to make a heap buffer.
	_cBufStff.inc();
	char *newbuf(new char[need+1]);
	memcpy(newbuf,rhs.c_str(),need+1);
	if (isHeap()) {
		delete[] _data._heap._buf; 
		if (_data._heap._sFlg != 0xff)
			_cBufSCnv.inc();
		else 
			_cBufSGrw.inc();
	}
	else 
		_data._heap._hFlg = 0xff;

	_data._heap._sFlg = 0xff; // stuff should be fixed size.
	_data._heap._buf  = newbuf;
	_data._heap._alloc= need+1;
	_data._heap._used = need;
}

void XmlParser::CharBuffer::accum(char c) 
{
	int idx(0);
	if (isHeap()) {
		if ((idx = _data._heap._used) < _data._heap._alloc-1) {
			_data._heap._buf[idx++] = c; 
			_data._heap._buf[idx  ] = 0; 
			_data._heap._used = idx;
			return;
		}
	}
	else 
		if ((idx = _data._local._size) < sizeof(_data._local._arr)-1) {
			_data._local._arr[idx++] = c; 
			_data._local._arr[idx  ] = 0;
			_data._local._size = idx;
			return; 
		}

	// If we got here we need to resize the buffer.
	_cBufGrwn.inc();
	int newSize(isHeap()?_data._heap._alloc*2:MinReserveSize);
	char *newbuf(new char[newSize]);
	memcpy(newbuf,c_str(),idx);
	if (isHeap()) {
		delete[] _data._heap._buf;
		if (_data._heap._sFlg == 0xff)
			_cBufGCnv.inc();
	}
	else
		_data._heap._hFlg = 0xff;

	newbuf[idx++] = c; 
	newbuf[idx  ] = 0; 
	_data._heap._sFlg = 0;
	_data._heap._buf  = newbuf;
	_data._heap._alloc= newSize;
	_data._heap._used = idx;
}

void XmlParser::CharBuffer::init()
{
	if (isHeap()) {
		_data._heap._used   = 0;
		_data._heap._buf[0] = 0;
	}
	else {
		_data._local._size   = 0;
		_data._local._arr[0] = 0;
	}
}

void XmlParser::CharBuffer::trim(int num)
{
	if (num <= 0) return;
	if (isHeap()) {
		if (num >= _data._heap._used)
			_data._heap._used   = 0;
		else _data._heap._used -= num;
		_data._heap._buf[_data._heap._used] = 0;
	}
	else {
		if (num >= _data._local._size)
			_data._local._size   = 0;
		else _data._local._size -= num;
		_data._local._arr[_data._local._size] = 0;
	}
}

const char *XmlParser::CharBuffer::c_str() const 
{
	return isHeap() ? _data._heap._buf : &_data._local._arr[0];
}

unsigned int XmlParser::CharBuffer::size() const 
{
	return isHeap() ? (unsigned int) _data._heap._used : (unsigned int) _data._local._size;
}

bool XmlParser::CharBuffer::empty() const 
{
	return size() == 0;
}

char XmlParser::CharBuffer::operator[](int idx) const
{
	if (isHeap()) {
		if (idx <= _data._heap._used) 
			return _data._heap._buf[idx];
	} 
	else if (idx <= _data._local._size) 
		return _data._local._arr[idx];

	return 0;
}

size_t XmlParser::CharBuffer::find_first_of(char c) const
{
	const char *cptr(c_str());
	for(unsigned int i(0), mx(size()); i < mx; ++i)
		if (c == *cptr++) 
			return i;
	return std::string::npos;	// Not found.
}

namespace LTXC { namespace Cosmos {
	std::ostream &operator<<(std::ostream &ostr, const XmlParser::CharBuffer &rhs) {
		ostr<<rhs.c_str();
		return ostr;
	}
}}

#ifdef skipit
XmlParser::CharBuffer &CharBuffer::operator=(const CharBuffer &rhs)
{
	if (&rhs != this) {
		if (rhs.size() < sizeof(_data._localStore._buf)) {

		}
		if (reserve < MinReserveSize) 
			reserve = MinReserveSize;
		_data._heapStore._heapFlg = 0xff;
		_data._heapStore._fixFlg  = 0xff;
		_data._heapStore._used    = 0;
		_data._heapStore._alloc   = reserved;
		_data._heapStore._buf     = new char[reserved];
		_data._heapStore.x64      = 0;
	}
	else memset(_data, 0, sizeof(data));
		if (reserve < MinReserveSize) 
			reserve = MinReserveSize;
		_data._heapStore._heapFlg = 0xff;
		_data._heapStore._fixFlg  = 0xff;
		_data._heapStore._used    = 0;
		_data._heapStore._alloc   = reserved;
		_data._heapStore._buf     = new char[reserved];
		_data._heapStore.x64      = 0;
	}
	else memset(_data, 0, sizeof(data));
}

#endif

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// For File buffer handler access.
// Included here to limit pollution of whole enviroment.

#include <fcntl.h>
#include <errno.h>

//-----------------------------------------------------------------------------
XmlParser::FullFileBuffer::FullFileBuffer(const std::string &fname):
	InFile(fname), _buf(0), _idx(0), _size(0)
{
	_errString = "Open in process / error condition unknown";

	int fd = open(fileName().c_str(), O_RDONLY);
	if (fd < 0) {
		_errString = "Error opening file: " + ErrorData::getSysErrNumString(errno);
		return;
	}
 
	struct stat fdstat;
	int fsize(0);
	if (fstat(fd, &fdstat) >= 0) {
		fsize = fdstat.st_size;
		if (fsize == 0)
			_errString = "Empty file";
	}
	else
		_errString = "Error getting file status: " + ErrorData::getSysErrNumString(errno);

	if (fsize > 0) {
		_buf = new char[fsize];
		int tsize(0), loopCnt(0);
		while (tsize < fsize) {
			++loopCnt;
			int rqsz(fsize - tsize);
			int rdsz(read(fd, &_buf[tsize], rqsz));
			if (rdsz > 0) tsize += rdsz;
			else if (errno != EINTR) {
				_errString = "Bad read: " + ErrorData::getSysErrNumString(errno);
				delete[] _buf;
				_buf  = 0;
				fsize = 0;
			}
		}
		_size = fsize;
		if (fsize > 0) _errString = ""; // Clear string without memory clear.
	}
	close(fd);
}

XmlParser::FullFileBuffer::~FullFileBuffer() 
{
	delete[] _buf;
}

XmlParser::FullFileBuffer::operator bool() const
{ // Return true if file is ready to use after open.
	return _buf != 0 && _size > 0;
}

void XmlParser::FullFileBuffer::clear() 
{
	_idx = 0;
}

char XmlParser::FullFileBuffer::get()
{ 
	if (_idx < _size) return _buf[_idx++];
	_idx = _size +1;
	return 0; 
}

void XmlParser::FullFileBuffer::putback(char c) 
{
	if (_idx > 0) _buf[--_idx] = c;
}

int XmlParser::FullFileBuffer::rdstate() 
{
	return (_idx > _size) ? std::ios::eofbit : 0;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
