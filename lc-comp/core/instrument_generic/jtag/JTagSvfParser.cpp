/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagSvfParser.h" // Assure can compile standalone
#include "JTagMaster.h"
#include "testerbus/hwaccess/HWContext.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include <iomanip>
#include <errno.h>

#ifdef _WINDOWS
#define DIR_SEP '\\'
#else
#define DIR_SEP '/'
#endif

using namespace LTXC;
using Core::JTagSvfParser;

//-----------------------------------------------------------------------------
// Special exception type for local parsing.
namespace LTXC { 
	namespace Core { 
		COSMOS_DEFINE_EXCEPTION(JTagParseError,Cosmos::BaseException)
	}
}

namespace {
	enum { ValueMask= 0xf, 
		   TapStateCmd = 0x10, SvfCommand = 0x20, IrStateSup=0x040, DrStateSup=0x080, 
		   GenEndState = 0x100 | TapStateCmd, TokenCodes= 0x200, 
		   IrEndState= GenEndState | IrStateSup,
		   DrEndState= GenEndState | DrStateSup,

		   EndCmd=  0, HPadCmd= 1, TPadCmd=  2, ScanCmd= 3, 
		   FreqCmd= 4, RunTCmd= 5, SStatCmd= 6, TRstCmd= 7,
		   FlagCmd= 8,

		   TdiTok=0, TdoTok= 1, MskTok=2, SMskTok= 3, 
		   SecTok=4, TClkTok=5, SClkTok=6,
		   MaxTok=8, EStatTok=9, 

		   UnknownCode = 0x0
	};
	Cosmos::TokenCodeSet _parseTbl; // CodeSet the JTag Tap state names.
	const Cosmos::TokenCode _cReset("RESET",     (+Core::JTagAccess::Reset  | GenEndState),  _parseTbl);
	const Cosmos::TokenCode _cIdle ("IDLE",      (+Core::JTagAccess::Idle   | GenEndState),  _parseTbl);
	const Cosmos::TokenCode _cDSel ("DRSELECT",  (+Core::JTagAccess::DRSelect |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cDCap ("DRCAPTURE", (+Core::JTagAccess::DRCapture|TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cDShft("DRSHIFT",   (+Core::JTagAccess::DRShift  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cDExt1("DREXIT1",   (+Core::JTagAccess::DRExit1  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cDPaus("DRPAUSE",   (+Core::JTagAccess::DRPause  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cDExt2("DREXIT2",   (+Core::JTagAccess::DRExit2  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cDUpd ("DRUPDATE",  (+Core::JTagAccess::DRUpdate |DrEndState),  _parseTbl);
	const Cosmos::TokenCode _cISel ("IRSELECT",  (+Core::JTagAccess::IRSelect |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cICap ("IRCAPTURE", (+Core::JTagAccess::IRCapture|TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cIShft("IRSHIFT",   (+Core::JTagAccess::IRShift  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cIExt1("IREXIT1",   (+Core::JTagAccess::IRExit1  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cIPaus("IRPAUSE",   (+Core::JTagAccess::IRPause  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cIExt2("IREXIT2",   (+Core::JTagAccess::IRExit2  |TapStateCmd), _parseTbl);
	const Cosmos::TokenCode _cIUpd ("IRUPDATE",  (+Core::JTagAccess::IRUpdate |IrEndState),  _parseTbl);

	const Cosmos::TokenCode _cPEdr ("ENDDR",     (+EndCmd  | DrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPEir ("ENDIR",     (+EndCmd  | IrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPHdr ("HDR",       (+HPadCmd | DrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPHir ("HIR",       (+HPadCmd | IrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPSdr ("SDR",       (+ScanCmd | DrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPSir ("SIR",       (+ScanCmd | IrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPTdr ("TDR",       (+TPadCmd | DrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPTir ("TIR",       (+TPadCmd | IrStateSup | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPFreq("FREQUENCY", (+FreqCmd | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPRunT("RUNTEST",   (+RunTCmd | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPStat("STATE",     (+SStatCmd| SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPTRst("TRST",      (+TRstCmd | SvfCommand), _parseTbl);
	const Cosmos::TokenCode _cPFlag("FLAG",      (+FlagCmd | SvfCommand), _parseTbl);

	const Cosmos::TokenCode _cPTdi ("TDI",       (+TdiTok  | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPTdo ("TDO",       (+TdoTok  | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPMask("MASK",      (+MskTok  | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPSMsk("SMASK",     (+SMskTok | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPSec ("SEC",       (+SecTok  | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPTck ("TCK",       (+TClkTok | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPSck ("SCK",       (+SClkTok | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPMax ("MAXIMUM",   (+MaxTok  | TokenCodes), _parseTbl);
	const Cosmos::TokenCode _cPEStt("ENDSTATE",  (+EStatTok| TokenCodes), _parseTbl);

	Core::JTagAccess::State getJState(const Cosmos::TokenCode *code) {
		if (!code) return Core::JTagAccess::Reset;
		return (Core::JTagAccess::State)(code->code() & ValueMask);
	}

	char convertToHex(char cCode)
	{
		if      ((cCode -=  '0')      <= ('9'-'0')) return (cCode);   
		else if ((cCode -= ('A'-'0')) <= ('F'-'A')) return (cCode +10);
		else if ((cCode -= ('a'-'A')) <= ('f'-'a')) return (cCode +10);
		COSMOS_THROW(Core::JTagParseError, "Non hex data", "");
	}
	int caselessFind(const std::string &s1, const std::string &s2, int startOffs, bool eflg) {
		int const e2 = s2.length();
		int const e1 = s1.length() - e2 + 1;
		for(int idx = startOffs; idx < e1; ++idx) {
			int jdx = idx, kdx = 0;
			for(; kdx < e2; ++jdx, ++kdx)
				if (toupper(s1[jdx]) != toupper(s2[kdx]))
					break;
			if (kdx == e2)
				return (eflg) ? jdx : idx; // Found match, return endIndex or startIndex.
		}
		return -1; // Not found.
	}

	const std::string _nulString;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
JTagSvfParser::JTagSvfParser(std::istream &strm, const std::string &iFile): 
	_inFile(strm, iFile), _parserMutex(__FILE__),
	_fileProcessed(false), _okToLoad(false),
	_bypassDbg(false), _dlogStr(0), _dumpStr(0)
{
	setupDlog();
}

JTagSvfParser::JTagSvfParser(const std::string &iFile):
	_inFile(_fStream, iFile), _parserMutex(__FILE__),
	_fileProcessed(false), _okToLoad(false),
	_bypassDbg(false), _dlogStr(0), _dumpStr(0)
{
	_fStream.open(iFile.c_str(), std::ios::in | std::ios::binary); // Open the FPGA file
	if(!_fStream.is_open()) { // Otherwise create a new one
		HWContext::getCurrentThreadHWContext().getCOut()
			<< "JTagSvfParser:: Cannot open Fpga image file: " << iFile << std::endl;

		_fileProcessed = true;
		return;
	}
	setupDlog();
}

JTagSvfParser::~JTagSvfParser()
{
	if (_fStream.is_open()) _fStream.close();
	if (_dumpStr) delete _dumpStr;
	clearData();
}

void JTagSvfParser::setupDlog() 
{
	_bypassDbg = (Cosmos::EnvAccess::getStr(JTagFlags::SvfBypassDebug) == "On");

	std::string dbgStr;
	Cosmos::EnvAccess::getStr(dbgStr,JTagFlags::DlogSvfParse);
	if (dbgStr == "On") 
		_dlogStr = &HWContext::getCurrentThreadHWContext().getCOut();
	else
		_dlogStr = NULL;

	std::string fpath;
	Cosmos::EnvAccess::getStr(fpath,JTagFlags::SvfDebugDumpDir);
	if (!fpath.empty()) {
		unsigned int i,j;
		if ((fpath.length() > 0) && (fpath[fpath.length()-1] != DIR_SEP)) fpath += DIR_SEP;
		std::string fileName(getName());
		for(j = fileName.length(); (j > 0); j--)
			if (fileName[j] == DIR_SEP) break;
		for(i = j; (i < fileName.length()); i++)
			if (fileName[i] != '.') fpath += fileName[i];
			else i = fileName.length();
		_dumpFname = fpath;
		std::stringstream tname;
		tname<<".parse"<<std::hex<<pthread_self()<<std::dec;
		fpath += tname.str();
		std::ofstream *dfile = new std::ofstream;
		dfile->open(fpath.c_str());
		if(!dfile->is_open()) {
			HWContext::getCurrentThreadHWContext().getCOut()
				<< "JTagSvfParser:: Cannot open DumpFile: " << fpath << std::endl;
			delete dfile;
		}
		else {
			HWContext::getCurrentThreadHWContext().getCOut()
				<< "JTagSvfParser:: Dumping to file: " << fpath << std::endl;
			_dlogStr = _dumpStr = dfile;
		}
	}
}

void JTagSvfParser::clearData()  
{
	for(SvfScanList::iterator itr(_scanData.begin()), etr(_scanData.end()); itr != etr; ++itr)
		delete (*itr);
	_scanData.clear();
}

void JTagSvfParser::setDlog(std::ostream *dstr)
{
	if (dstr) 
		_dlogStr = dstr;
	else if (_dumpStr) 
		_dlogStr = _dumpStr;
	else if (Cosmos::EnvAccess::getStr(JTagFlags::DlogSvfParse) == "On")
		_dlogStr = &HWContext::getCurrentThreadHWContext().getCOut();
	else 
		_dlogStr = 0;
}

const std::string &JTagSvfParser::getName() const 
{
	return _inFile.fileName();
}

const std::string &JTagSvfParser::getTokenValue(const std::string &tname) const 
{
	TokenMap::const_iterator itr(_tokenMap.find(tname));
	if (itr != _tokenMap.end()) return itr->second;
	return _nulString;
}

//------------------------------------------------------------
const Cosmos::TokenCode *JTagSvfParser::getToken(std::string &token, char c)
{
	token.clear();				// Empty token to start fresh fill.
	while (c == 0) {
	    c = _inFile.nextC(false);
		if ((c != '\n') && isspace(c)) c = 0; // Consume WS.
		else if (!isalpha(c)) {
			if (c != 0) _inFile.putC(c);		
			return 0;
		}
	}
	if (isalpha(c) != 0) 
		token += toupper(c);	// Convert to uppercase tokens.
	else if (c != 0) return 0;

	while(true) {
	    c = _inFile.nextC(false);
		if (isalnum(c)) token += toupper(c); // Convert to uppercase tokens.
		else {
			if ((c != 0) && (!isspace(c))) _inFile.putC(c);
			return _parseTbl.find(token.c_str());
		}
	}
}

int JTagSvfParser::getNumber(double &dval, int &ival, std::string &fltStr)
{
	ival = 0;
	dval = 0.0;
	fltStr.clear();
	int state(-1);
	for( ; true; ) { // Once thru indicates a good token.
	    char c = _inFile.nextC(false);
		if (isdigit(c)) {
			if (state < 0) state = 1;
			if (state == 1) ival *= 10, ival += (c - '0');
		}
		else if ((state < 0) || (c == 0) || isspace(c) || (c == ';')) {
			if (c != 0) _inFile.putC(c);
			break;
		}
		else state = 0;			// Not an integer.
		fltStr += c;			// Accumulate float value.
	}
	if (state == 0) {
		errno = 0; // Parse double value.
		dval = strtod(fltStr.c_str(), NULL);
		if (errno != 0) state = -1;
	}
	return state;
}

//------------------------------------------------------------
void JTagSvfParser::skipToEnd(int skipType, const std::string &name)
{
	if ((_dlogStr) && (name.length() > 0)) *_dlogStr << "  : " << name << std::endl; 
	while (true) {
		char c = _inFile.nextC(false);
		if (c == 0) return;		// End of file found.
		if      ((c == ';')  && (skipType != 0)) return;
		else if ((c == '\n') && (skipType == 0)) return;
	}
}

//------------------------------------------------------------
void JTagSvfParser::getData(int numBits, ScanData &sData, int state)
{
	char c = _inFile.nextC();
	if (c != '(') 
		COSMOS_THROW(Core::JTagParseError, "Data missing '('","");

	// Table loaded in reverse order.
	int numNibs = (numBits+3)/4;
	int val = 0, nibCnt = 0;
	if (numNibs & 0x1) {
		numNibs++;
		//	  _inFile.putC('0'); // Off number of nibbles, preload MSNib to 0
	}
	unsigned char *dataTbl = sData.allocTbl(state, numBits);
	unsigned char *dPtr = &dataTbl[numNibs/2];
	while (true) {
	    c = _inFile.nextC();
	    if (c == 0) break;
	    if (isxdigit(c)) {
			if ((nibCnt & 1) == 0)
				val = (convertToHex(c) << 4);
			else {
				val |= convertToHex(c);
				*--dPtr = val;		// Reverse data order in table so tbl[0] is first, tbl[nBytes-1] is last.
			}
			if (--numNibs < 0) break;
			nibCnt++;
	    }
	    else {
			break;
	    }
	}
	for (;numNibs > 1; numNibs-=2) { // Some SVF files don't fill out full record. Pad out with 0's
		*--dPtr = 0;
		nibCnt += 2;
	}
	if ((nibCnt & 1) == 1) { // Odd number of nibbles, we must adjust the data buffer
		--numNibs; // Adjust count
		*--dPtr = val; // Save what we have
		dataTbl[0] >>= 4; // At minimum we have the first byte to do
		for (int i = 1;i < (numBits+7)/8;i++) {
			dataTbl[i-1] |= (dataTbl[i] & 0x0F) << 4; // Get LS nibble and make it MS nibble for next lower byte
			dataTbl[i] >>= 4;
		}
	}
	if (c != ')') {
		if (c) _inFile.putC(c);
		COSMOS_THROW(Core::JTagParseError, "Data missing ')'","");
	}
	if (numNibs < 0) {
		COSMOS_THROW(Core::JTagParseError, "Data size mis-match","");
	}
}

//------------------------------------------------------------
void JTagSvfParser::extractScanData(ScanData &sData)
{
	int numBits;
	double tmp;
	std::string inToken; 
	if (getNumber(tmp, numBits, inToken) != 1)
		COSMOS_THROW(Core::JTagParseError, "Missing scanData bit lenth", ("Token:"+inToken));

	sData.setSize(numBits);

	int currState = 0;
	char c;
	while ((c = _inFile.nextC()) != 0) {
		if ((c == ';') || (c == 0)) break;
		else if (isalpha(c)) {
			int state = 0;
			const Cosmos::TokenCode *code(getToken(inToken, c));
			if      (code == &_cPTdi)  state = ScanData::TDI;
			else if (code == &_cPSMsk) state = ScanData::MASKI;
			else if (code == &_cPTdo)  state = ScanData::TDO;
			else if (code == &_cPMask) state = ScanData::MASKO;
			else 
				COSMOS_THROW(Core::JTagParseError, "Unknown Scan token", ("Token:"+inToken));

			if (currState & state)
				COSMOS_THROW(Core::JTagParseError, "Duplicate data","");

			getData (numBits, sData, state);
			currState |= state;
		}
		else if (c == '#') skipToEnd(0, "Comment Line");
		else
			COSMOS_THROW(Core::JTagParseError, "Unexpected token char","");
	}
	if (c != ';')
		COSMOS_THROW(Core::JTagParseError, "Statement missing ';'","");
}

//------------------------------------------------------------------------------------------------
namespace {
	struct PadData : public JTagSvfParser::SvfData {
		Core::JTagAccess::PadType _pad;
		JTagSvfParser::ScanData   _data;

		PadData(int lnum, Core::JTagAccess::PadType pad): SvfData(lnum), _pad(pad) {}

		const char *name() const {
			switch(_pad) {
			case Core::JTagAccess::Hir: return "HIR"; 
			case Core::JTagAccess::Hdr: return "HDR"; 
			case Core::JTagAccess::Tir: return "TIR"; 
			case Core::JTagAccess::Tdr: return "TDR"; 
			default: return "*Unknown*";
			}
		}
		int numBits() const {
			return _data.numBits();
		}

		JTagSvfParser::ScanData &scanData() { return _data; }
		void process(Core::JTagAccess &jtag, JTagSvfParser::LoadContext &lCxt) const {
			jtag.setPadding(_pad, _data);
			if (lCxt._dlogStr)
				*lCxt._dlogStr << "  : Pad-"<<name()<<" NumBits/Bytes: " 
							   <<numBits()<< " / " << ((numBits()+7)/8) 
							   <<" used("<<std::hex<<_data.usedMask()<<std::dec<< ")"<<std::endl;
		}
	};
}

JTagSvfParser::SvfData *JTagSvfParser::parsePad(Core::JTagAccess::PadType pad, int &pbits)
{
	PadData *data(new PadData(_inFile.lineCount(), pad));
	extractScanData(data->scanData());
	pbits = data->numBits();
	if (_dlogStr)
	    *_dlogStr << "  : parsedPad "<<data->name()
				  <<" NumBits/Bytes: "<<data->numBits()
				  <<" / "<<((data->numBits()+7)/8)<<std::endl;
	return data;
}

//-----------------------------------------------------------------------------
void JTagSvfParser::parseFlags(bool &usClk)
{
	if (_dlogStr) *_dlogStr << "  : SetFlag";

	char c;
	while ((c = _inFile.nextC()) != 0) {
		if ((c == ';') || (c == 0)) break;
		else if (isalpha(c)) {
			std::string flagType;
			getToken(flagType, c);
			if (flagType.empty())
				COSMOS_THROW(Core::JTagParseError, "Error parsing flag token","");

			c = _inFile.nextC();
			if (c != '=') 
				COSMOS_THROW(Core::JTagParseError, "Flag missing '='","");

			std::string flagVal;
			getToken(flagVal, c);
			if (flagVal.empty())
				COSMOS_THROW(Core::JTagParseError, "Flag missing value","");

			if (flagType == "RUNTEST") {
				if      (flagVal == "MICROSEC")  usClk = true;
				else if (flagVal == "/MICROSEC") usClk = false;
				else
					COSMOS_THROW(Core::JTagParseError, "Unknown RunTest flag",("Value="+flagVal));
			}
 			else 
				COSMOS_THROW(Core::JTagParseError, "Unhandled flag",("Type:"+flagType));

			if (_dlogStr) *_dlogStr <<' '<<flagType<<'='<<flagVal<<std::endl;
		}
		else if (c == '#') skipToEnd(0, "Comment Line");
		else
			COSMOS_THROW(Core::JTagParseError, "Unexpected token char ","");
	}
	if (c != ';')
		COSMOS_THROW(Core::JTagParseError, "Flag statement missing ';'","");

	if (_dlogStr) *_dlogStr << std::endl;
}

//-----------------------------------------------------------------------------
namespace {
	struct SFreq : public JTagSvfParser::SvfData {
		SFreq(int lnum): SvfData(lnum), _freq(1e6) {}

		double _freq;

		void process(Core::JTagAccess &jtag, JTagSvfParser::LoadContext &lCxt) const {
			jtag.setFrequency(_freq);
			lCxt._frequency = _freq;
			if (lCxt._dlogStr) {
				*lCxt._dlogStr << "  : Frequency == ";
				if (_freq < 0) *lCxt._dlogStr << "unlimited";
				else           *lCxt._dlogStr << Cosmos::FrequencyValue(_freq);
				*lCxt._dlogStr << std::endl;
			}
		}
	};
}

JTagSvfParser::SvfData *JTagSvfParser::parseFrequency()
{
	SFreq *data(new SFreq(_inFile.lineCount()));

	int tmp;
	std::string tVal;
	if (getNumber(data->_freq,tmp,tVal) < 0) {
		if (!tVal.empty()) {
			delete data;
			COSMOS_THROW(Core::JTagParseError, "Unparsed frequency", ("Value="+tVal));
		}

		data->_freq = -1; // No number, unlimited speed allowed.
	}

	skipToEnd(1,"");

	if (_dlogStr) {
		*_dlogStr << "  : parse Frequency == ";
		if (tVal.empty()) *_dlogStr << "unlimited";
		else              *_dlogStr << Cosmos::FrequencyValue(data->_freq);
		*_dlogStr << std::endl;
	}
	return data;
}

//-----------------------------------------------------------------------------
namespace {
	struct TReset : public JTagSvfParser::SvfData {
		TReset(int lnum): SvfData(lnum) {}

		void process(Core::JTagAccess &jtag, JTagSvfParser::LoadContext &lCxt) const {
			jtag.gotoState(Core::JTagAccess::Reset);

			if (lCxt._dlogStr) 
				*lCxt._dlogStr << "  : Generated TRST" << std::endl;
		}
	};
}

JTagSvfParser::SvfData *JTagSvfParser::parseTRst()
{
	TReset *data(new TReset(_inFile.lineCount()));

	std::string trstMode;
	getToken(trstMode);
	skipToEnd(1,"");
	if (_dlogStr) 
		*_dlogStr << "  : parse TRST mode  == " << trstMode << std::endl;

	return data;
}

//-----------------------------------------------------------------------------
namespace {
	struct SetState : public JTagSvfParser::SvfData {
		SetState(int lnum): SvfData(lnum) {}

		std::vector<Core::JTagAccess::State> _stateTbl;

		void process(Core::JTagAccess &jtag, JTagSvfParser::LoadContext &lCxt) const {
			for(int i(0); i < _stateTbl.size(); ++i)
				jtag.gotoState(_stateTbl[i]);

			if (lCxt._dlogStr) {
				*lCxt._dlogStr << "  : SetState ==";
				for(int i(0); i < _stateTbl.size(); ++i)
					*lCxt._dlogStr << " "<< jtag.getStateName(_stateTbl[i]);
				*lCxt._dlogStr << std::endl;
			}
		}
	};
}

JTagSvfParser::SvfData *JTagSvfParser::parseState()
{
	SetState *data(new SetState(_inFile.lineCount()));

	std::string stateType;
	const Cosmos::TokenCode *code, *last(0);
	for(; code = getToken(stateType); last = code) {
		if (code->code() & TapStateCmd)
			data->_stateTbl.push_back(getJState(code));
		else {
			delete data;
			COSMOS_THROW(Core::JTagParseError, "Unhandled state", ("Type:"+stateType));
			}
	}
	skipToEnd(1,"");

	if (!last) {
		delete data;
		COSMOS_THROW(Core::JTagParseError, "Undefined end-state", ("Type="+stateType));
		}
	if (!(last->code() & GenEndState)){
		delete data;
		COSMOS_THROW(Core::JTagParseError, "Illegal end-state", ("Type="+stateType));
		}

	if (_dlogStr) {
		*_dlogStr << "  : parse State ==";
		for(int i(0); i < data->_stateTbl.size(); ++i)
			*_dlogStr << " "<< Core::JTagAccess::getStateName(data->_stateTbl[i]);
		*_dlogStr << std::endl;
	}
	return data;
}

//-----------------------------------------------------------------------------
Core::JTagAccess::State JTagSvfParser::parseEndState(bool iReg)
{
	std::string endType;
	const Cosmos::TokenCode *code(getToken(endType));
	if (_dlogStr) *_dlogStr <<"  : parse EndState "<<(iReg?"IReg ":"DReg ")<<endType<<std::endl;
	skipToEnd(1,"");

	if (!code) 
		COSMOS_THROW(Core::JTagParseError, "Undefined end-state", ("Type="+endType));
	if (!(code->code() & GenEndState))
		COSMOS_THROW(Core::JTagParseError, "Illegal end-state", ("Type="+endType));

	if (code->code() & (DrStateSup | IrStateSup))
		if (code->code() & (iReg?DrStateSup:IrStateSup))
			COSMOS_THROW(Core::JTagParseError, "Unhandled end-state type",
						 ((iReg?"IReg type: ":"DReg type: ")+endType));

	return getJState(code);
}

//-----------------------------------------------------------------------------
namespace {
	struct RunTest : public JTagSvfParser::SvfData {
		RunTest(int lnum, bool uc, int nc, Core::JTagAccess::State rs, Core::JTagAccess::State es): 
			SvfData(lnum), _usClk(uc), _numClks(nc), _runState(rs), _endState(es) {}
		
		bool _usClk;
		int _numClks;
		Core::JTagAccess::State _runState;
		Core::JTagAccess::State _endState;

		void process(Core::JTagAccess &jtag, JTagSvfParser::LoadContext &lCxt) const {
			
			Core::JTagAccess::State preState(jtag.getCurrState());
			if (_runState != preState) jtag.gotoState(_runState);
			jtag.genClk(_numClks, _usClk?Core::JTagAccess::MicroSec:Core::JTagAccess::NumClks);
			if (_endState != _runState) jtag.gotoState(_endState);

			if (lCxt._dlogStr) {
				*lCxt._dlogStr << "  : RunTest";
				if (preState != _runState) *lCxt._dlogStr << " " << jtag.getStateName(preState);
				*lCxt._dlogStr << " " << jtag.getStateName(_runState)
							   << " " << _numClks << (_usClk?"uSec":" Clks");
				if (_endState != _runState) *lCxt._dlogStr << " " << jtag.getStateName(_endState);
				*lCxt._dlogStr << std::endl;
			}
		}
	};
}

JTagSvfParser::SvfData *JTagSvfParser::parseRunTest(Core::JTagAccess::State &rstat, Core::JTagAccess::State &estat, bool usClk)
{
	std::string stateType;
	const Cosmos::TokenCode *rcode(getToken(stateType));
	if (rcode && !(rcode->code() & GenEndState))
		COSMOS_THROW(Core::JTagParseError, "Illegal runState", ("Type="+stateType));

	std::string clkValue;
	double runTime;
	int numClocks;
	int ctype(getNumber(runTime, numClocks, clkValue));
	const Cosmos::TokenCode *vcode(getToken(stateType));
	if (ctype < 0 || (!vcode) || ((vcode->code() & (SecTok|TokenCodes)) != (SecTok|TokenCodes)))
		COSMOS_THROW(Core::JTagParseError, "Illegal runTest clock", 
					 ("Value="+clkValue+" Type="+stateType));
	if ((ctype == 0) && ((vcode->code() & ValueMask) != SecTok))
		COSMOS_THROW(Core::JTagParseError, "Illegal runTest clock",
					 ("Value="+clkValue+" expected Integer "+stateType));
	if (ctype == 0) {
		numClocks = (int) (runTime / 1e-6); // Convert to uSec time value.
		usClk = true; // clk count is uSec tick time.
	}

	const Cosmos::TokenCode *ecode(getToken(stateType));
	std::string maxV, xSec; // Extract: "time SEC" tokens.
	if (ecode == &_cPMax) { // Detected MAXIMUM time statement.
		double xTime;
		int xTmp;
		getNumber(xTime, xTmp, maxV);
		getToken(xSec); // capture SEC value.

		ecode = getToken(stateType); // Check for ENDSTATE.
	}
	if (ecode == &_cPEStt) {
		ecode = getToken(stateType); // GetEndState value it must exist since ENDSTATE detected.
		if (!ecode || !(ecode->code() & GenEndState))
			COSMOS_THROW(Core::JTagParseError, "Illegal endState", ("Type="+stateType));
	}
	else if (!stateType.empty())
		COSMOS_THROW(Core::JTagParseError, "Illegal runTest syntax", ("Code="+stateType));
	skipToEnd(1,"");

	if (rcode) rstat = estat = getJState(rcode); // RunState established new run&end State.
	if (ecode) estat = getJState(ecode); // End state established new end State.

	RunTest *data(new RunTest(_inFile.lineCount(), usClk, numClocks, rstat, estat));
	if (_dlogStr) {
		*_dlogStr << "  : parse RunTest";
		if (rcode) *_dlogStr << " " << Core::JTagAccess::getStateName(rstat);
		*_dlogStr << " " << numClocks << (usClk?"uSec":" Clks");
		if (ecode) *_dlogStr << " " << Core::JTagAccess::getStateName(estat);
		*_dlogStr << std::endl;
	}
	return data;
}

//-----------------------------------------------------------------------------
namespace {
	class ActiveData : public JTagSvfParser::ScanData {
		Core::JTagAccess::State _endState;
		Cosmos::ConstArrayOfInt _burstData; // Only used for dataReg scans.
	public:
		ActiveData(): _endState(Core::JTagAccess::Idle) {}
		~ActiveData() { }

		const Cosmos::ConstArrayOfInt &burstImage() const { return _burstData; }

		void initJTag(Core::JTagAccess::State es, JTagSvfParser::ScanData *pData) {
			_endState = es;
			if (pData && (numBits() == pData->numBits())) {
				if (!accessTbl(MASKI)) _maski = pData->accessTbl(MASKI);
				if (!accessTbl(MASKO)) _masko = pData->accessTbl(MASKO);
				// Set used mask but not allocated mask so we don't double free
				_usedMask |= (pData->usedMask() & (MASKI | MASKO));
			}
		}
		void stuffBurst() { buildImage(_burstData); } // Only used on DReg transfers.
	};

	struct RegData : public JTagSvfParser::SvfData {
		ActiveData _data;
		RegData(int lnum): SvfData(lnum) {}

		virtual void byPassDbg(int hpad) = 0;
		virtual const char *name() const = 0;
		int numBits() const { return _data.numBits(); }
		ActiveData &activeData() { return _data; }
	};

	struct IRegD : public RegData {
		IRegD(int lnum): RegData(lnum) {}
		const char *name() const { return "IReg"; } 

		void byPassDbg(int hirPad) {
			unsigned char *itbl = _data.allocTbl(_data.TDI);   // Force bypass mode.
			unsigned char *mtbl = _data.allocTbl(_data.MASKO); //   with no compare of data.
			for(int i = 0; (i < _data.numBytes()); ++i) itbl[i]= 0xff, mtbl[i]= 0;
		}

		void process(Core::JTagAccess &jtag, JTagSvfParser::LoadContext &lCxt) const {

			int failBits(jtag.accessInstReg(_data, (lCxt._dumpStr == 0), lineNum()));

			if (failBits) lCxt._failed = true;
			lCxt._accumItrans++;
			if (failBits) lCxt._accumIerrs++;
			if (lCxt._dlogStr) {
				*lCxt._dlogStr <<"  : IReg NumBits/Bytes: "<<numBits()<<" / "<< ((numBits()+7)/8) 
							   <<" used("<<std::hex<<_data.usedMask()<<"/"<<_data.allocMask()
							   <<std::dec<<"), end="<<jtag.getStateName(_data.endState());
				if (failBits == 0) *lCxt._dlogStr << std::endl;
				else *lCxt._dlogStr << ",  **** FailBits: " << failBits << std::endl;

				if (lCxt._dumpStr) jtag.logScanData(*lCxt._dumpStr, _data, "Inst");
			}
		}
	};

	struct DRegD : public RegData {
		DRegD(int lnum): RegData(lnum) {}
		const char *name() const { return "DReg"; }

		void byPassDbg(int hdrPad) {
			union {
				unsigned short whole;
				unsigned char byte[2];
			} osplit, msplit;
			unsigned int numDev = 1 + hdrPad;

			unsigned char *itbl = _data.allocTbl(_data.TDI);
			unsigned char *mtbl = _data.allocTbl(_data.MASKI);
			unsigned char *otbl = _data.allocTbl(_data.TDO);
			unsigned char *ntbl = _data.allocTbl(_data.MASKO);
			msplit.byte[0] = mtbl[0];
			msplit.whole <<= numDev;
			ntbl[0] = msplit.byte[0];
			msplit.byte[0] = mtbl[0];
			osplit.byte[0] = itbl[0] & mtbl[0];
			osplit.whole <<= numDev;
			otbl[0] = osplit.byte[0];
			osplit.byte[0] = itbl[0] & mtbl[0];
			for(int i = 1; (i < _data.numBytes()); ++i) {
				msplit.byte[1] = mtbl[i];
				msplit.whole <<= numDev;
				ntbl[i] = msplit.byte[1];
				msplit.byte[0] = mtbl[i];

				osplit.byte[1] = itbl[i] & mtbl[i];
				osplit.whole <<= numDev;
				otbl[i] = osplit.byte[1];
				osplit.byte[0] = itbl[i] & mtbl[i];
			}
		}

		void process(Core::JTagAccess &jtag, JTagSvfParser::LoadContext &lCxt) const {

			int failBits(jtag.accessDataReg(_data, (lCxt._dumpStr == 0), lineNum()));

			if (failBits) lCxt._failed = true;
			lCxt._accumDtrans++;
			if (failBits) {
				lCxt._accumDerrs++;
				lCxt._accumRerrs += failBits;
			}
			if ( _data.usedMask() & 0x1) lCxt._accumWbits += _data.numBits();
			if ((_data.usedMask() & 0xC) || (lCxt._dumpStr != 0)) lCxt._accumRbits += _data.numBits();
			if (lCxt._dlogStr) {
				*lCxt._dlogStr <<"  : DReg NumBits/Bytes: "<<numBits()<<" / "<< ((numBits()+7)/8) 
							   <<" used("<<std::hex<<_data.usedMask()<<"/"<<_data.allocMask()
							   <<std::dec<<"), end="<<jtag.getStateName(_data.endState());
				if (failBits == 0) *lCxt._dlogStr << std::endl;
				else *lCxt._dlogStr << ",  **** FailBits: " << failBits << std::endl;

				if (lCxt._dumpStr) jtag.logScanData(*lCxt._dumpStr, _data, "Data");
			}
		}
	};
}

JTagSvfParser::SvfData *JTagSvfParser::parseReg(bool iReg, Core::JTagAccess::State eStat, 
												int hpad, JTagSvfParser::ScanData **priorData)
{
	RegData *data(iReg ? (RegData*) new IRegD(_inFile.lineCount()) 
				  : (RegData*) new DRegD(_inFile.lineCount()));
	extractScanData(data->activeData());
	data->activeData().initJTag(eStat, *priorData);
	if (_bypassDbg) data->byPassDbg(hpad);
	if (!iReg) data->activeData().stuffBurst();
	*priorData = &data->activeData();
	if (_dlogStr)
		*_dlogStr <<"  : parsedReg "<<data->name()
				  <<" NumBits/Bytes: "<<data->numBits()
				  <<" / "<<((data->numBits()+7)/8)<<std::endl;
	return data;
}

//-----------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
bool JTagSvfParser::extractTokenVal(const std::string &str, std::string &token, std::string &rslt)
{
	int tokBegPos = caselessFind(str, "<", 0, 1); // Extract the token within XML '<...>'
	rslt.clear();
	if (tokBegPos < 0 || tokBegPos >= static_cast<int>(str.length()))
		return false;
	int tokEndPos = caselessFind(str, ">", 1, 1);
	if (tokEndPos < 0 || tokEndPos >= static_cast<int>(str.length()))
		return false;
	token = str.substr(tokBegPos, tokEndPos-tokBegPos-1);
	int endPos = caselessFind(str, "</", tokEndPos, 0); // Find the closing XML tag '</...>'
	if (endPos < 0 || endPos >= static_cast<int>(str.length()))
		return false;
	rslt = str.substr(tokEndPos,endPos-tokEndPos); // Get the value
	return true;
}

//---------------------------------------------------
// scan string for supported info fields.
// Moved from FpgaLoader to here so file is scanned only once
// Scans for XML tags within comment lines and places tags/values into a collection
void JTagSvfParser::extractImageInfo()
{
	std::string tokStr, valStr, str;
	char c;
	while ((c = _inFile.nextC(false)) > 0) {
		if (c == '\n') { // Scan until end of line
			if (extractTokenVal(str, tokStr, valStr)) { // Get the token and value if it exists
				for(int idx(valStr.size() - 1); idx >= 0; --idx)
					valStr[idx] = toupper(valStr[idx]);	// Convert to uppercase tokens.
				_tokenMap[tokStr] = valStr; // Put in collection
			}
			return;
		}
		else
			str += c; // Build up the comment line
	}
}

//------------------------------------------------------------------------------------------------
bool JTagSvfParser::parseFile()
{
	_inFile.clear(); // Clear possible eof flag setting before reposition to begining of file
	bool parseErr  = false;
	int state = 0;
	int cmdLine =0;
	clearData();				// Clear all
	
	try {
		int hirPad(0), hdrPad(0), tirPad(0), tdrPad(0);
		JTagAccess::State  iEStat(JTagAccess::Idle);
		JTagAccess::State  dEStat(JTagAccess::Idle);
		JTagAccess::State  rTStat(JTagAccess::Idle);
		JTagAccess::State  rEStat(JTagAccess::Idle);
		ScanData *iScan(0); // For keeping sticky MASK buffers
		ScanData *dScan(0);
		bool usClk(false);

		char c;
		std::string token; 
		while ((c = _inFile.nextC()) > 0) {
			if (_dlogStr)
				*_dlogStr << "  [" << _inFile.lineCount() << "]";
			cmdLine = _inFile.lineCount();
			if (c == '/' && state < 2) {
				++state;	// Start of comment line //
				if (state == 2) {
					extractImageInfo();
					state = 0;
				}
				continue;
			}
			else if (c == '#' && state < 1) {
				extractImageInfo();
				state = 0;
				continue;
			}
			else
				state = 0;

			if (isalpha(c)) {
				const Cosmos::TokenCode *code(getToken(token, c));
				if      (code == &_cPHir ) _scanData.push_back(parsePad(JTagAccess::Hir, hirPad));
				else if (code == &_cPHdr ) _scanData.push_back(parsePad(JTagAccess::Hdr, hdrPad));
				else if (code == &_cPTir ) _scanData.push_back(parsePad(JTagAccess::Tir, tirPad));
				else if (code == &_cPTdr ) _scanData.push_back(parsePad(JTagAccess::Tdr, tdrPad));
				else if (code == &_cPFlag) parseFlags(usClk);
				else if (code == &_cPFreq) _scanData.push_back(parseFrequency());
				else if (code == &_cPTRst) _scanData.push_back(parseTRst());
				else if (code == &_cPStat) _scanData.push_back(parseState());
				else if (code == &_cPRunT) _scanData.push_back(parseRunTest(rTStat, rEStat, usClk));
				else if (code == &_cPEir ) iEStat = parseEndState(true);
				else if (code == &_cPEdr ) dEStat = parseEndState(false);
				else if (code == &_cPSir ) _scanData.push_back(parseReg(true,  iEStat, hirPad, &iScan));
				else if (code == &_cPSdr ) _scanData.push_back(parseReg(false, dEStat, hdrPad, &dScan));
				else 
					COSMOS_THROW(Core::JTagParseError, "Unknown command",("Name:"+token));
			}
			else if (c == '/' || c == '!') skipToEnd(0, "Comment Line");
			else 
				COSMOS_THROW(Core::JTagParseError, "Unexpected command char","");
		}
	}
	catch (Cosmos::BaseException &err) {
		_fStream.close();
		parseErr = true;
		std::ostringstream extraDetail;
		extraDetail << "Error occurred at line: "<<cmdLine <<" in Fpga file: " <<_inFile.fileName();
		err.prependDetail(extraDetail.str(), true);
		throw err;
	}
	Cosmos::BaseException::clearException();
	_fStream.close();

	return !parseErr;
}

//------------------------------------------------------------------------------------------------
// REMEMBER:  Load runs in multiple threads for each FPGA loading this image.
bool JTagSvfParser::load(Core::JTagAccess *jtagAccess, bool printMsg) const
{
	if (!jtagAccess) 
		COSMOS_THROW(Core::JTagParseError, "JTagAccess object not given","");

	{
		Cosmos::Mutex::Lock lock(_parserMutex);
		if (!_okToLoad) 
			COSMOS_THROW(Core::JTagParseError, "Image not valid to load", ("File="+getName()));
	}

	LoadContext lCxt(_dlogStr, _dumpFname);
	std::ostream &ostr(jtagAccess->getHWContext().getCOut());
	if ((lCxt._dlogStr) && (lCxt._dlogStr != &ostr))
		*lCxt._dlogStr<<"\n##############################################################\n"
				 <<"JTagSvfParser:: Processing jtag svf file: "<<_inFile.fileName()<<"\n"<<std::endl;

	Cosmos::CpuTickTime strTime;
	try {
		for(SvfScanList::const_iterator itr(_scanData.begin()), etr(_scanData.end()); itr != etr; ++itr) {
			if (lCxt._dlogStr) *lCxt._dlogStr << "  [" << (*itr)->lineNum() << "]";
			(*itr)->process(*jtagAccess, lCxt);
		}
	}
	catch (Cosmos::BaseException &err) {
		std::ostringstream extraDetail;
		extraDetail << "Error occurred in Fpga file: " <<_inFile.fileName();
		err.prependDetail(extraDetail.str(), true);
		throw err;
	}

	// Assure we end device IStatus updated and in a reset state.
	jtagAccess->updateDeviceIStat();	
	Cosmos::SecondsValue loadTime(Cosmos::CpuTickTime().time(strTime));

	if (lCxt._dlogStr) 
		*lCxt._dlogStr<<"--------------------------------------------------------------"<<std::endl;

	if (lCxt._failed && printMsg) {
		ostr <<"JTagSvfParser::load error detected loading Fpga file: "<<_inFile.fileName()
			 <<" on slot "<< jtagAccess->getMaster().getInstrInfo().getSlotId()<<"\n";
		ostr <<"  "<<lCxt._accumItrans<<" SIR commands with ";
		if (lCxt._accumIerrs) ostr << lCxt._accumIerrs;
		else      ostr << "no";
		ostr << " errors, "<<lCxt._accumDtrans<<" SDR commands with ";
		if (lCxt._accumDerrs) ostr << lCxt._accumDerrs<<" errors.\n";
		else             ostr << "no errors.\n";
		ostr << "  "<<lCxt._accumWbits<<" write bits, "<<lCxt._accumRbits<<" read bits with ";
		if (lCxt._accumRerrs) ostr << lCxt._accumRerrs<<" errors.\n";
		else             ostr << "no errors."<<std::endl;
		jtagAccess->logDevRdErrors(ostr, "  ");

		if ((lCxt._dlogStr) && (lCxt._dlogStr != &ostr)) {
			*lCxt._dlogStr <<"JTagSvfParser:load: error detected loading Fpga file: "<<_inFile.fileName()<<"\n";
			*lCxt._dlogStr << "  "<<lCxt._accumItrans<<" SIR commands with ";
			if (lCxt._accumIerrs) *lCxt._dlogStr << lCxt._accumIerrs;
			else                  *lCxt._dlogStr << "no";
			*lCxt._dlogStr << " errors, "<<lCxt._accumDtrans<<" SDR commands with ";
			if (lCxt._accumDerrs) *lCxt._dlogStr << lCxt._accumDerrs<<" errors.\n";
			else                  *lCxt._dlogStr << "no errors.\n";
			*lCxt._dlogStr << "  "<<lCxt._accumWbits<<" write bits, "<<lCxt._accumRbits<<" read bits with ";
			if (lCxt._accumRerrs) *lCxt._dlogStr << lCxt._accumRerrs<<" errors.\n";
			else                  *lCxt._dlogStr << "no errors."<<std::endl;
			jtagAccess->logDevRdErrors(*lCxt._dlogStr, "  ");
		}
	}
	if (lCxt._dlogStr || (Cosmos::EnvAccess::getStr("CosmosDebugTimeEnable") == "On")){
		ostr << "JTagSvfParser:: JTag time: " <<std::setprecision(5)<<loadTime << std::endl;

		if ((lCxt._dlogStr) && (lCxt._dlogStr != &ostr))
			*lCxt._dlogStr << " JTag time: " <<std::setprecision(5)<<loadTime
					  << "##############################################################" << std::endl;
	}
	if ((lCxt._failed || lCxt._dlogStr) && printMsg) {
		ostr << std::endl;
		if ((lCxt._dlogStr) && (lCxt._dlogStr != &ostr)) *lCxt._dlogStr << std::endl;
	}
	return (!lCxt._failed);
}

//------------------------------------------------------------------------------------------------
bool JTagSvfParser::validate()
{
	Cosmos::Mutex::Lock Lock(_parserMutex); // While constructing the parse tables, lock the object
	if (_fileProcessed) return _okToLoad;

	_fileProcessed = true;
	_okToLoad = false;

	Cosmos::CpuTickTime strTime;
	_okToLoad = parseFile();
	Cosmos::SecondsValue parseTime(Cosmos::CpuTickTime().time(strTime));

	if (_dlogStr || (Cosmos::EnvAccess::getStr("CosmosDebugTimeEnable") == "On")) {
		std::ostream &ostr(HWContext::getCurrentThreadHWContext().getCOut());
		ostr << "JTagSvfParser:: Parse time: " <<std::setprecision(5)<<parseTime<< std::endl;
		if ((_dlogStr) && (_dlogStr != &ostr))
			*_dlogStr << " Parse time: " <<std::setprecision(5)<<parseTime 
					  << "##############################################################" << std::endl;
	}
	return _okToLoad;
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
JTagSvfParser::ScanData::ScanData():
	_allocSize(0), _usedBits(0), _usedMask(0), _allocMask(0),
	_tdi(0), _tdo(0), _maski(0), _masko(0)
{
}

JTagSvfParser::ScanData::~ScanData()
{
	if (_allocMask & TDI)   delete [] _tdi;
	if (_allocMask & MASKI) delete [] _maski;
	if (_allocMask & TDO)   delete [] _tdo;
	if (_allocMask & MASKO) delete [] _masko;
}

void JTagSvfParser::ScanData::setSize(int numBits)
{
	_usedBits = numBits;
}

unsigned char *JTagSvfParser::ScanData::allocTbl(int state, int numBits)
{
	_allocSize = (numBits+7)/8; // Change of size, zero out all tables.

	unsigned char *dPtr = 0;
	if      ((state == TDI)   && (!(dPtr = _tdi  ))) dPtr = _tdi   = new unsigned char [_allocSize];
	else if ((state == MASKI) && (!(dPtr = _maski))) dPtr = _maski = new unsigned char [_allocSize];
	else if ((state == TDO)   && (!(dPtr = _tdo  ))) dPtr = _tdo   = new unsigned char [_allocSize];
	else if ((state == MASKO) && (!(dPtr = _masko))) dPtr = _masko = new unsigned char [_allocSize];
	if (!dPtr) 
		COSMOS_THROW(Core::JTagParseError, "Unknown scanData parse state","");

	_usedMask  |= state;
	_allocMask |= state; // Make sure it can get deleted
	return dPtr;
}

unsigned char *JTagSvfParser::ScanData::accessTbl(int state) const 
{
	if      (state == TDI)   return _tdi;
	else if (state == MASKI) return _maski;
	else if (state == TDO)   return _tdo;
	else if (state == MASKO) return _masko;
	return 0;
}

unsigned char JTagSvfParser::ScanData::wrData(int byteIndex) const
{
	unsigned char d(0xff);
	if ((_tdi != 0) && (byteIndex >= 0) && (byteIndex < _allocSize)) {
		d = _tdi[byteIndex];
		if (_maski != 0) d &= _maski[byteIndex];
	}
	return d;
}

const Core::JTagAccess::JTagData::Expect JTagSvfParser::ScanData::expData(int byteIndex) const
{
	JTagAccess::JTagData::Expect d(0,0xff);
	if ((_tdo != 0) && (byteIndex >= 0) && (byteIndex < _allocSize)) {
		d.val = _tdo[byteIndex];
		if (_masko != 0) d.msk = _masko[byteIndex];
	}
	return d;
}

//------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------
JTagSvfParser::LoadContext::LoadContext(std::ostream *dlg, const std::string &fname):
	_dlogStr(dlg), _dumpStr(0), _frequency(-1), _failed(false), 
	_accumWbits(0),  _accumRbits(0),
	_accumItrans(0), _accumIerrs(0), 
	_accumDtrans(0), _accumDerrs(0), _accumRerrs(0)
{
	if (_dlogStr && !fname.empty()) {
		// Need to create thread local version of output file.
		std::stringstream tname;
		tname<<fname<<".load"<<std::hex<<pthread_self()<<std::dec;
		std::ofstream *dfile = new std::ofstream;
		dfile->open(tname.str().c_str());
		if(!dfile->is_open()) {
			HWContext::getCurrentThreadHWContext().getCOut()
				<< "JTagSvfParser:: Cannot open DumpFile: " << tname.str() << std::endl;
			delete dfile;
		}
		else {
			_dlogStr = _dumpStr = dfile;
		}
	}
}

JTagSvfParser::LoadContext::~LoadContext()
{
	if (_dumpStr) delete _dumpStr;
}

//-----------------------------------------------------------------------------
