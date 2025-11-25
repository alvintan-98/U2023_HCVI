/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SRecParser.h" // Assure can build standalone.
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/hwaccess/HWContext.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace LTXC;
using Core::SRecParser;

//-----------------------------------------------------------------------------
// Special exception type for local parsing.
namespace LTXC { 
	namespace Core {
		COSMOS_DEFINE_EXCEPTION(SRecParserError,Cosmos::BaseException)
	}
}
//-----------------------------------------------------------------------------

namespace  { 
  inline 
  char convertToHex(char cCode)
  {
    if      ((cCode -=  '0')      <= ('9'-'0')) return (cCode);   
    else if ((cCode -= ('A'-'0')) <= ('F'-'A')) return (cCode +10);
    else if ((cCode -= ('a'-'A')) <= ('f'-'a')) return (cCode +10);
    COSMOS_THROW(Core::SRecParserError, "Non hex data", "");
  }
  unsigned char invTbl[] = {
    0x0,0x80,0x40,0xc0,0x20,0xa0,0x60,0xe0,0x10,0x90,0x50,0xd0,0x30,0xb0,0x70,0xf0,
    0x8,0x88,0x48,0xc8,0x28,0xa8,0x68,0xe8,0x18,0x98,0x58,0xd8,0x38,0xb8,0x78,0xf8,
    0x4,0x84,0x44,0xc4,0x24,0xa4,0x64,0xe4,0x14,0x94,0x54,0xd4,0x34,0xb4,0x74,0xf4,
    0xc,0x8c,0x4c,0xcc,0x2c,0xac,0x6c,0xec,0x1c,0x9c,0x5c,0xdc,0x3c,0xbc,0x7c,0xfc,
    0x2,0x82,0x42,0xc2,0x22,0xa2,0x62,0xe2,0x12,0x92,0x52,0xd2,0x32,0xb2,0x72,0xf2,
    0xa,0x8a,0x4a,0xca,0x2a,0xaa,0x6a,0xea,0x1a,0x9a,0x5a,0xda,0x3a,0xba,0x7a,0xfa,
    0x6,0x86,0x46,0xc6,0x26,0xa6,0x66,0xe6,0x16,0x96,0x56,0xd6,0x36,0xb6,0x76,0xf6,
    0xe,0x8e,0x4e,0xce,0x2e,0xae,0x6e,0xee,0x1e,0x9e,0x5e,0xde,0x3e,0xbe,0x7e,0xfe,
    0x1,0x81,0x41,0xc1,0x21,0xa1,0x61,0xe1,0x11,0x91,0x51,0xd1,0x31,0xb1,0x71,0xf1,
    0x9,0x89,0x49,0xc9,0x29,0xa9,0x69,0xe9,0x19,0x99,0x59,0xd9,0x39,0xb9,0x79,0xf9,
    0x5,0x85,0x45,0xc5,0x25,0xa5,0x65,0xe5,0x15,0x95,0x55,0xd5,0x35,0xb5,0x75,0xf5,
    0xd,0x8d,0x4d,0xcd,0x2d,0xad,0x6d,0xed,0x1d,0x9d,0x5d,0xdd,0x3d,0xbd,0x7d,0xfd,
    0x3,0x83,0x43,0xc3,0x23,0xa3,0x63,0xe3,0x13,0x93,0x53,0xd3,0x33,0xb3,0x73,0xf3,
    0xb,0x8b,0x4b,0xcb,0x2b,0xab,0x6b,0xeb,0x1b,0x9b,0x5b,0xdb,0x3b,0xbb,0x7b,0xfb,
    0x7,0x87,0x47,0xc7,0x27,0xa7,0x67,0xe7,0x17,0x97,0x57,0xd7,0x37,0xb7,0x77,0xf7,
    0xf,0x8f,0x4f,0xcf,0x2f,0xaf,0x6f,0xef,0x1f,0x9f,0x5f,0xdf,0x3f,0xbf,0x7f,0xff
  };
}

//-----------------------------------------------------------------------------
SRecParser::SRecParser(const std::string &iFile, bool invBytes) :
	_fname(iFile), _parserMutex(__FILE__),
	_fileProcessed(false), _okToLoad(false),
	_lineCount(0), _recCount(0), _numFileBytes(0),
	_priorAddress(0), _upAddress(0), _invBytes(invBytes), _raw(false)
{
	_srecFile.open(_fname.c_str(), std::ios::in | std::ios::binary); // Open the FPGA file
	if(!_srecFile.is_open()) { // Otherwise create a new one
		HWContext::getCurrentThreadHWContext().getCOut()
			<< "SRecParser:: Cannot open Fpga image file: " << _fname << std::endl;

		_fileProcessed = true;
		return;
	}
	if ((iFile.substr(iFile.find_last_of('.')) == ".rpd"))
	        _raw = true;
}

SRecParser::~SRecParser()
{
	if (_srecFile.is_open()) _srecFile.close();
}

const std::string &SRecParser::getName() const 
{
	return _fname;
}

const Cosmos::ConstArrayOfOctet &SRecParser::getDataBuffer() const 
{
	Cosmos::Mutex::Lock lock(_parserMutex);
	if (!_okToLoad) 
		COSMOS_THROW(Core::SRecParserError, "Image not valid to load", ("File="+getName()));
	return _processedData;
}

bool SRecParser::validate()
{
	Cosmos::Mutex::Lock lock(_parserMutex);
	if (!_fileProcessed) {
		_fileProcessed = true;
		_okToLoad = false;
		_okToLoad = _parseFile();
	}
	return _okToLoad;
}

//------------------------------------------------------------------------------------------------
void SRecParser::_parseData(char *cptr, int recSize, int addrSize, enum recordType parseType)
{
	unsigned char dByte, recType;
	union {
		unsigned int  dataWord;
		unsigned char byteTbl[4];
	} dataSplitter;

	// Start checksum calculation for record.
	unsigned char chkSum = recSize;

	int i;
	// Srecord data records: <aa..><dd..><cc>
	//   <aa..> is the memory address. Xilinx starts at 0.
	//   <dd..> is the 8bit data stream, typically in 16byte chunks.
	// Determine dataSize accounting for addrSize and chkSum(1byte).
	int dataSize = recSize;
	if (parseType == Motorola)
		dataSize -= addrSize + 1;

	//--------------------------------
	// Get address.  We only need this for the chkSum and file validity.
	dataSplitter.dataWord = 0;
	for (i = addrSize; (--i >= 0); ) {
		dByte   = convertToHex(*cptr++) << 4;
		dByte  |= convertToHex(*cptr++);
		chkSum += dByte;
		dataSplitter.byteTbl[i] = dByte;
	}
	if (parseType == Intel) {
		dataSplitter.dataWord += _upAddress;
		recType   = convertToHex(*cptr++) << 4;
		recType  |= convertToHex(*cptr++);
		chkSum += recType;
		if (recType == 0x04) {
			if (dataSize != 2)
				COSMOS_THROW(Core::SRecParserError, "Invalid dataSize for Intel extended address record", "");
			dataSplitter.dataWord = 0; // Extended address record, prior address unimportant
			for (i = 2; (--i >= 0); ) {
				dByte   = convertToHex(*cptr++) << 4;
				dByte  |= convertToHex(*cptr++);
				chkSum += dByte;
				dataSplitter.byteTbl[i] = dByte;
			}
			dataSplitter.dataWord <<= 16;
			_upAddress = dataSplitter.dataWord;
			dataSize -= 2; // Adjuest data size
		}
		else if (recType == 0x01) // End of file, fake out address
			dataSplitter.dataWord = _priorAddress;
		else if (recType != 0x0)
		    COSMOS_THROW(Core::SRecParserError, "Unrecognized or unsupported Intel record type", "");
	}
	// Assure address is sequential
	if (dataSplitter.dataWord != _priorAddress)
		COSMOS_THROW(Core::SRecParserError, "Non sequencial S-record addresses, not handled.", "");

	_priorAddress += dataSize;

	//-------------------------------
	// Get data in 32 bit words and write it to the Fpga.
	for (i = 0; (i < dataSize); i++,_numFileBytes++) {
		dByte   = convertToHex(*cptr++) << 4;
		dByte  |= convertToHex(*cptr++);
		if (_invBytes)
			_dataArray[_numFileBytes] = invTbl[dByte];
		else
			_dataArray[_numFileBytes] = dByte;
		chkSum += dByte;
	}
	
	//-------------
	// Validate the checksum
	dByte   = convertToHex(*cptr++) << 4;
	dByte  |= convertToHex(*cptr++);
	chkSum += dByte;

	if (chkSum != ((parseType == Motorola) ? 0xff : 0) )
		COSMOS_THROW(Core::SRecParserError, "Invalid checksum", "");
}

//-----------------------------------------------------------------------------
void SRecParser::_parseCount(char *cptr, int recSize, unsigned int recCount)
{
	unsigned char dByte;
	union {
		unsigned int  dataWord;
		unsigned char byteTbl[4];
	} dataSplitter;

	// Data record count record: <recordCount><cc>
	// Determine recCount dataSize accounting for chkSum(1byte).
	int dataSize = recSize - 1;
	if (dataSize > 4)
		COSMOS_THROW(Core::SRecParserError, "Invalid recordSize", "");

	// Start checksum calculation for record.
	unsigned char chkSum = recSize;

	dataSplitter.dataWord = 0;
	for (int i = dataSize; (--i >= 0); ) {
		dByte   = convertToHex(*cptr++) << 4;
		dByte  |= convertToHex(*cptr++);
		chkSum += dByte;
		dataSplitter.byteTbl[i] = dByte;
	}
	// Verify data line record count.
	if (dataSplitter.dataWord != recCount)
		COSMOS_THROW(Core::SRecParserError, "Mismatch in data record count", "");

	//-------------
	// Validate the checksum
	dByte   = convertToHex(*cptr++) << 4;
	dByte  |= convertToHex(*cptr++);
	chkSum += dByte;
	if (chkSum != 0xff)
		COSMOS_THROW(Core::SRecParserError, "Invalid checksum", "");
}

//-----------------------------------------------------------------------------
bool SRecParser::_parseFile()
{
	enum recordType parseType = Unknown;
	_srecFile.clear();			// Clear possible eof flag setting before reposition to begining of file

	// Ready to start, initialize
	_lineCount = 1;
	_recCount  = 0;
	_upAddress  = 0;
	_priorAddress  = 0;
	_numFileBytes  = 0;			// Number data bytes in file (8bit binary)
	_dataArray.clear();
	_srecFile.seekg(0, std::ios_base::end); // Find size of the file
	if (_raw) {
	        _numFileBytes = _srecFile.tellg(); // Size of binary array needed
		_srecFile.seekg(0, std::ios_base::beg); // Reset back to the beginning
	        _dataArray.alloc(_numFileBytes); // Set array size
		_srecFile.read ((char *)_dataArray.getBuffer(), _numFileBytes); // Read the whole file
		for (int i(0);_invBytes && i<_numFileBytes;i++) // Invert the bits in each byte if necessary
		  _dataArray[i] = invTbl[_dataArray[i]];
	}
	else {
	        _dataArray.alloc(_srecFile.tellg()/2); // Crude estimate of size of array. Wll always be a little larger than needed.
		_srecFile.seekg(0, std::ios_base::beg);
		try { // Process a line at a time depending on record type.
		        char line[1024];		// Char string for current line.
			bool done = false;
			for ( ; ((!done) && (!_srecFile.eof())); _lineCount++) {
			  _srecFile.getline(line, sizeof(line));
			  char *cptr = line;
			  char c = *cptr++;
			  
			  if (c == 'S')
			    parseType = Motorola;
			  else if (c == ':')
			    parseType = Intel;
			  else	// Unrecognized format line, skip it.
			    continue;
			  // iHex format:    :<nn><aaaa><tt><xxxxxx?<cs>
			  //  <nn> == Num bytes (2 hex-char::1 data byte) for <xxxxxx> data
			  //  <aaaa> == 16 bit address
			  //  <tt> Record type
			  //  <xx> == Record data, typeCode specific.
			  //  <cs> == Check sum for record, 
			  //          sum of bytes: <nn><aaaa><tt><xx xx xx><cs> == 0x0.
			  
			  // Srecord format:  S<t><nn><xxxxxxxxx><cs>
			  //  <t>  == typeCode (1 char).
			  //  <nn> == recSize  (2 hex-char::1 data byte)
			  //          nn == Num bytes for <xxxxxx><cs> data.
			  //  <xx> == Record data, typeCode specific.
			  //  <cs> == Check sum for record, 
			  //          sum of bytes: <nn><xx xx xx><cs> == 0xff.

			  if (parseType == Motorola) {
			          char typeCode = *cptr++;
				  // Extract record size in data bytes: <nn> == <xxxxxxxxx><csum>
				  unsigned int recSize;
				  recSize  = convertToHex(*cptr++) << 4;
				  recSize |= convertToHex(*cptr++);
				  if (recSize > ((strlen(line) / 2) - 2))
				          COSMOS_THROW(Core::SRecParserError, "Bad record length", "");

				  int addrSize = 1;
				  switch (typeCode) {
				  case '0': continue; // Optional header record - ignore, skip checksum check.
				  case '3': addrSize++; // 32bit Address record:  S3<nn><aaaaaaaa><dddd><cc>
				  case '2': addrSize++; // 24bit Address record:  S2<nn><aaaaaa><dddddd><cc>
				  case '1': addrSize++; // 16bit Address record:  S1<nn><aaaa><dddddddd><cc>
				          _parseData (cptr, recSize, addrSize, parseType);
					  _recCount++;
					  break;
			    
				  case '5': // Data record count record: S5<nn><recordCount><cc>
					  _parseCount(cptr, recSize, _recCount);
					  _recCount = 0;
					  break;
				  case '6': /* Some conversion tools can make this type at end. Just treat as termination record */
				  case '7': /* A termination record for a block of S3 records. */
				  case '8': /* A termination record for a block of S2 records. */
				  case '9': /* A termination record for a block of S1 records. */
					  done = true;
				          break;			// Done

				  default:			// Bail out, a fatal error for unKnown data.
					  COSMOS_THROW(Core::SRecParserError, "Unknown S-record type", "");
				  } // end of switch (typeCode)
			  }
			  else {
			          unsigned int recSize;
				  recSize  = convertToHex(*cptr++) << 4;
				  recSize |= convertToHex(*cptr++);
				  if (recSize > ((strlen(line) - 11) / 2))
					  COSMOS_THROW(Core::SRecParserError, "Bad record length", "");
				  _parseData (cptr, recSize, 2, parseType);
				  _recCount++;
			  }
			} // end of for (line = getline)
			// Write any left over bytes, with 1's extention for remainder.
		} // end of try 
		catch (Cosmos::BaseException &err) {
		        _srecFile.close(); 			// Close the file.
			std::ostringstream extraDetail;
			extraDetail << "Error occurred at line: "<<std::dec<<_lineCount <<" in Fpga file: " <<_fname;
			err.prependDetail(extraDetail.str(), true);
			throw err;
		}
	}
	Cosmos::BaseException::clearException();
	// resize() does not shrink capacity, thus call xetBuffer instead
	_processedData.setBuffer(_dataArray.getBuffer(true), _numFileBytes, true); // Switch data to const processed buffer handle
	_srecFile.close(); // Close the file.

	std::string dmpPath;
	Cosmos::EnvAccess::getStr(dmpPath,"SREC_PARSE_DUMP_FILE");
	if (!dmpPath.empty()) {
		std::ofstream dmpStr(dmpPath.c_str());
		if (!dmpStr.is_open())
			HWContext::getCurrentThreadHWContext().getCOut()
				<< "Failed to open SRecParer dump file : " << dmpPath << std::endl;
		else {
			for (int i = 0;i < _numFileBytes;i++) {
				dmpStr << std::hex << std::setw(2) << std::setfill('0') << (unsigned int)_processedData[i];
				if (i % 32 == 31) {
					dmpStr << std::endl;
				}
			}
		}
	}
	return true;
}

//-----------------------------------------------------------------------------
