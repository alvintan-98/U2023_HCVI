/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// GX1 Diagnostic Pattern parser

#include "GX1DiagPatternParser.h"
#include <iomanip>
#include <iterator>
#include <errno.h>
#include <map>
#include <iostream>

#define GX1_DEBUG

using namespace LTXC;
using namespace LTXC::GX1DiagPatPsr;

int vecIdx = -1;

GX1DiagPatternParser *GX1DiagPatternParser::current(0);

std::string GX1DiagTokenParser::pop() {
  std::string tempStr;
  if (_tokenSet.size()) {
    tempStr = _tokenSet.front();
    _tokenSet.erase(_tokenSet.begin());
  }
  else
    tempStr.clear();
  return tempStr;
}

GX1DiagTokenParser::GX1DiagTokenParser(const std::string &tStr, const char separator)
{
  size_t head(0);
  size_t i;
  do {
    i = tStr.find_first_of(separator, head);
    if (i == std::string::npos)
      i = tStr.size(); // Force it to be the end
    std::string tokenStr(tStr.substr(head, i-head));
    head = tStr.find_first_not_of(separator, i);
    //    std::cout << "head = " << head << " i = " << i << " tokenStr = " << tokenStr << std::endl;
    if (tokenStr.size())
      _tokenSet.push_back(tokenStr);
  } while(head != std::string::npos && head <= tStr.size());
}

Vector::Vector(const GX1DiagPatternRec *patRec, int const size) :
  size(size), data(new unsigned short[size]), refCount(0), _opcode(0),
  _patRec(patRec)
{
  memset(data, 0, sizeof(unsigned short) * size); // sizeof(data) is size of pointed int
  _opcode |= patRec -> getTimeSet() | (patRec -> getPattSelect() << 8); // Initialize default time set and pattern select from main pattern record
}

Vector::~Vector()
{
  delete [] data;
}

void Vector::parseFlag(unsigned int flagNum, GX1DiagTokenParser &myParser) {
        std::string tokStr(myParser.pop());
	if (tokStr == "ON") { // Unconditional is default, do nothing.
	  setFlag(flagNum, true);
	}
	else if (tokStr == "OFF") {
	  setFlag(flagNum, false);
	}
	else
	  std::cout << "Invalid flag state: " << tokStr << std::endl;
	parseCondition(myParser);
}

void Vector::parseCondition(GX1DiagTokenParser &myParser) {
        std::string tokStr(myParser.pop());
	if (tokStr == "COND") {
	  tokStr = myParser.pop();
	  if (tokStr == "UNCOND") { // Unconditional is default, do nothing.
	    setCond(UNCOND);
	  }
	  else if (tokStr == "CPU") {
	    setCond(CPU);
	  }
	  else if (tokStr == "GLOBAL_SF") {
	    setCond(GLOBAL_SF);
	  }
	  else if (tokStr == "FLAG1") {
	    setCond(UFLAG1);
	  }
	  else if (tokStr == "FLAG2") {
	    setCond(UFLAG2);
	  }
	  else if (tokStr == "FLAG3") {
	    setCond(UFLAG3);
	  }
	  else if (tokStr == "MSPGBUSY") {
	    setCond(MSPGBUSY);
	  }
	  else if (tokStr == "EVAL") {
	    setCond(EVAL);
	  }
	  else
	    std::cout << "Illiegal COND attribute: " << tokStr << std::endl;
	}
	else
	  myParser.unpop(tokStr);
}

void Vector::parseTimeSet(const std::string &timeset)
{
  char *endPtr;
  unsigned int timeSel = strtoul(timeset.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
  if (*endPtr != '\0') // Invalid number
    std::cout << "Invalid TS number: " << timeset << std::endl;
  else {
    setTimeSet(timeSel);
  }
}

void Vector::parsePatternSelect(const std::string &patternselect)
{
  char *endPtr;
  unsigned int patSel = strtoul(patternselect.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
  if (*endPtr != '\0') // Invalid number
    std::cout << "Invalid PS number: " << patternselect << std::endl;
  else {
    setPatternSelect(patSel);
  }
}

enum Vector::xSPGOpcode Vector::ParseSPG(GX1DiagTokenParser &myParser)
{
      const std::string tokStr(myParser.pop());
      if (tokStr == "NOP") {
	return SPGNOP;
      }
      else if (tokStr == "NEXT") {
	return SPGNEXT;
      }
      else if (tokStr == "EXIT") {
	return SPGEXIT;
      }
      else if (tokStr == "RSVD") {
	return SPGRSVD;
      }
      else { // Not an xSPG option, put it back to process as new microinstruction
	myParser.unpop(tokStr);
	return SPGNOP;
      }
}

enum Vector::FCOpcode Vector::ParseFail(GX1DiagTokenParser &myParser)
{
      const std::string tokStr(myParser.pop());
      if (tokStr == "RST") {
	return FCRST;
      }
      else if (tokStr == "FAILS") {
	return FCFAIL;
      }
      else if (tokStr == "OFF") {
	return FCOFF;
      }
      else if (tokStr == "NOP") {
	return FCNOP;
      }
      else { // Not a Capture option, put it back to process as new microinstruction
	myParser.unpop(tokStr);
      }
      return FCNOP;
}

enum Vector::xcOpcode Vector::ParseCapture(GX1DiagTokenParser &myParser)
{
      const std::string tokStr(myParser.pop());
      if (tokStr == "ON") {
	return xCON;
      }
      else if (tokStr == "ONE") {
	return xCONE;
      }
      else if (tokStr == "OFF") {
	return xCOFF;
      }
      else if (tokStr == "NOP") {
	return xCNOP;
      }
      else { // Not a Capture option, put it back to process as new microinstruction
	myParser.unpop(tokStr);
      }
      return xCNOP;
}

void Vector::parseMicroInst(const std::string &datum)
{
  GX1DiagTokenParser myParser(datum, ' ');
  std::string tokStr(myParser.pop());
  while (tokStr.size()) {
    //    std::cout << tokStr << std::endl;
    if (tokStr == "DC") {
      setDCOpcode(ParseCapture(myParser));
    }
    else if (tokStr == "HC") {
      setHCOpcode(ParseCapture(myParser));
    }
    else if (tokStr == "FCA") {
      setFCAOpcode(ParseFail(myParser));
    }
    else if (tokStr == "FCB") {
      setFCBOpcode(ParseFail(myParser));
    }
    else if (tokStr == "DSPG") {
      setDSPGOpcode(ParseSPG(myParser));
    }
    else if (tokStr == "RSPG") {
      setRSPGOpcode(ParseSPG(myParser));
    }
    else if (tokStr == "ST") {
      setScopeTrg();
    }
    else if (tokStr == "TSU") {
      setTSU();
    }
    else if (tokStr == "FMEAS") {
      setFreqMeas();
    }
    else if (tokStr == "INCR") { // INCR is the default, do nothing
    }
    else if (tokStr == "RPT" || tokStr == "RPTi") {
      char *endPtr;
      bool indirect((tokStr == "RPTi")); // RPT and RPTi are the same syntax, just note which one it was for filling the vector
      tokStr = myParser.pop(); // Get count
      unsigned int rptCount = strtoul(tokStr.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
      if (*endPtr != '\0') // Invalid number
	std::cout << "Invalid count for RPT/RPTi: " << tokStr << std::endl;
      else {
	setRpt(indirect, rptCount);
      }
      parseCondition(myParser);
    }
    else if (tokStr == "STOP" || tokStr == "STOP_FAIL") {
      setStop(tokStr == "STOP_FAIL");
    }
    else if (tokStr == "FLAG1") {
      parseFlag(FLGUFLAG1,myParser);
    }
    else if (tokStr == "FLAG2") {
      parseFlag(FLGUFLAG2,myParser);
    }
    else if (tokStr == "FLAG3") {
      parseFlag(FLGUFLAG3,myParser);
    }
    else if (tokStr == "FLAGCPU") {
      parseFlag(FLGCPU,myParser);
    }
    else if (tokStr == "TRIG") {
      char *endPtr;
      tokStr = myParser.pop(); // Get count
      unsigned int rptCount = strtoul(tokStr.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
      if (*endPtr != '\0') // Invalid number
	std::cout << "Invalid TRIG number: " << tokStr << std::endl;
      else {
	setTrig(rptCount);
      }
      parseCondition(myParser);
    }
    else if (tokStr == "JMP") {
      if (_patRec -> isKap())
	std::cout << "Invalid opcode, 'JMP' in a KAP pattern." << std::endl;
      tokStr = myParser.pop(); // Get address
      if (tokStr == "KAP")
	setJmpKa();
      else {
	setJmpLabel(tokStr);
	parseCondition(myParser);
      }
    }
    else if (tokStr == "LOOPHEAD") {
      char *endPtr;
      tokStr = myParser.pop(); // Get address
      unsigned int rptCount = strtoul(tokStr.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
      if (*endPtr != '\0') // Invalid number
	std::cout << "Invalid count for LOOPHEAD: " << tokStr << std::endl;
      else
	setLoopHead(rptCount);
    }
    else if (tokStr == "LOOPTO") {
      char *endPtr;
      tokStr = myParser.pop(); // Get address
      unsigned int rptCount = strtoul(tokStr.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
      if (*endPtr != '\0') // Invalid number
	std::cout << "Invalid count for LOOPTO: " << tokStr << std::endl;
      else
	setLoopTo(rptCount);
      parseCondition(myParser);
    }
    else if (tokStr == "JSR") {
      if (_patRec -> isKap())
	std::cout << "Invalid opcode, 'JSR' in a KAP pattern." << std::endl;
      tokStr = myParser.pop(); // Get address
      setJsr(tokStr);
      parseCondition(myParser);
    }
    else if (tokStr == "JSRi") {
      if (_patRec -> isKap())
	std::cout << "Invalid opcode, 'JSRi' in a KAP pattern." << std::endl;
      setJsri();
      parseCondition(myParser);
    }
    else if (tokStr == "RET") {
      if (_patRec -> isKap())
	std::cout << "Invalid opcode, 'RET' in a KAP pattern." << std::endl;
      setRet();
      parseCondition(myParser);
    }
    else if (tokStr == "SELECT") {
      tokStr = myParser.pop(); // Get address
      if (tokStr == "RSP" || tokStr == "DSP") {
	tokStr = myParser.pop();
	char *endPtr;
	unsigned int segVal = strtoul(tokStr.c_str(), &endPtr, 0); // Convert using standard decimal, octal or hex rules
	if (*endPtr != '\0') // Invalid number
	  std::cout << "Invalid segment value for SELECT: " << tokStr << std::endl;
	else
	  setSelect(tokStr == "DSP", segVal);
      }
      else
	std::cout << "Invalid SELECT segment: " << tokStr << std::endl;
    }
    else
      std::cout << "Invalid micro-instruction: " << tokStr << std::endl;
    tokStr = myParser.pop();
  }
}

void Vector::parsePinData(std::string const &datum)
{
  int channel(0);
  unsigned short vecDatum[65];

  memset(vecDatum, 0, sizeof(vecDatum));
  vecDatum[64] = 0;
  int vecDatumSubChanBegin(-1);
  int vecDatumSubChanEnd(-1);

  char const *pc(datum.data());
  char const *pcEnd(pc + datum.size());
  for (; pc < pcEnd; ++pc) {
    while (isspace(*pc) && pc < pcEnd)
      ++pc;
    if (pc >= pcEnd)
      break;

    if ((channel > 63 && vecDatumSubChanBegin == -1) || (channel > 64 && vecDatumSubChanBegin != -1)) {
      std::ostringstream detail;
      detail << "Counted " << channel << " In pinData \"" << datum << "\" but 64 is required";
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid number of aliases", detail.str());
    }

    switch (*pc) {
    case '0': vecDatum[channel++] = 0; break;
    case '1': vecDatum[channel++] = 1; break;
    case '7': vecDatum[channel++] = 7; break;
    case '4':
    case 'L':
    case 'l': vecDatum[channel++] = 4; break;
    case '5':
    case 'H':
    case 'h': vecDatum[channel++] = 5; break;
    case '2':
    case 'M':
    case 'm': vecDatum[channel++] = 2; break;
    case '3':
    case 'V':
    case 'v': vecDatum[channel++] = 3; break;
    case '6':
    case 'X':
    case 'x':
    case '.': vecDatum[channel++] = 6; break;

    case '[':
      vecDatumSubChanBegin = channel;
      break;
    case ']': {
      vecDatumSubChanEnd = channel;
      int cnt(atoi(++pc));
      while (isspace(*pc) && pc < pcEnd)
        ++pc;
      while (isdigit(*pc) && pc < pcEnd)
        ++pc;
      --pc;
      if (!cnt) {
        std::ostringstream detail;
        detail << "cnt = " << cnt << " cannot be null in pinData \"" << datum << "\"";
        COSMOS_THROW(Cosmos::ValueSyntax, "Invalid count cnt in [...]cnt", detail.str());
      }

      int const vecDatumSubChanDelta(vecDatumSubChanEnd - vecDatumSubChanBegin);
      for (int idx(cnt - 1); idx > 0; --idx) {
        memcpy(vecDatum + channel, vecDatum + vecDatumSubChanBegin, vecDatumSubChanDelta*sizeof(unsigned short));
        channel += vecDatumSubChanDelta;
      }
      vecDatumSubChanEnd = vecDatumSubChanBegin = -1;
      break;
    }

    default:
      COSMOS_THROW(Cosmos::ValueSyntax, "Invalid vector data syntax", "Value = \"" + datum + "\". Valid syntaxes are [01234567lLhHmMvVxX.][01234567lLhHmMvVxX.]? or multiplicity with [xxx]cnt;");
      break;
    };
  }

  for (int idx(0);idx < 64;idx++) {
    //    std::cout << vecDatum[idx];
    data[idx] = vecDatum[idx];
  }
}

Pattern::Pattern(int loadAddress, std::string const &name) :
  loadAddress(loadAddress), name(name), refCount(0)
{
}
#if 0
void Pattern::getIArray(Cosmos::ArrayOfInt &array, int offset, int length) const
{
  int len(vectors.size());
  if (offset < 0 || (len && offset >= len)) {
    std::ostringstream detail;
    detail << "offset=" << offset << ", must be within [0, " << len << "[";
    COSMOS_THROW(Cosmos::OutOfBounds, "Vector Page offset out of bound", detail.str());
  }
  if (length < 0 || length > len) {
    std::ostringstream detail;
    detail << "length=" << length << ", must be within [0, " << len << "]";
    COSMOS_THROW(Cosmos::OutOfBounds, "Vector Number of pages out of bound", detail.str());
  }

  if (!length)
    length = len;
  len = 0;
  for (int idx(offset); idx < length; ++idx)
    len += vectors[idx]->size;
  array.resize(len);

  for (int idx(offset), kdx(0); idx < length; ++idx) {
    Vector const *const vec(vectors[idx]);
    for (int jdx(0); jdx < vec->size; ++jdx, ++kdx)
      array[kdx] = vec->data[jdx];
  }
}
#endif

GX1DiagPatternParser::GX1DiagPatternParser()
{
  current = this;
}

