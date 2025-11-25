/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  JTag SVF file parser.
 *    Parses an ascii SVF formatted file for SVF commands and
 *    calls the JTagAccess object to send the data to the HW.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "cosmlib/token/TokenCodeSet.h"
#include "JTagAccess.h"

namespace LTXC
{
	namespace Core {
		namespace JTagFlags {	// Properties types used by BusCal.
			const static char * const DlogSvfParse    = "JTagDlogSvfParseFlag";
			const static char * const SvfDebugDumpDir = "JTagSvfDebugDumpDir";
			const static char * const SvfBypassDebug  = "JTagSvfBypassDbg";
		}

		class JTagSvfParser {
			mutable Cosmos::AtomicCounter _refCount;

			~JTagSvfParser(); // Only deletable by destroy method.
		public:
			//-------------------------------------------------------------
			// Managed object interface.
			int  getRefCount() const { return _refCount.get(); }
			void incRefCount() const { _refCount.inc(); }
			void destroy()           { if (_refCount.dec()) delete this; }
			typedef Cosmos::ManagedObjectPointer<JTagSvfParser> Pointer;
			//-------------------------------------------------------------
			JTagSvfParser(const std::string&);
			JTagSvfParser(std::istream &strm, const std::string &iFile); // Caller passes an open stream

			void setDlog(std::ostream*);

			bool validate(); // Once validated, can be loaded on multiple threads.

			const std::string &getName() const;
			const std::string &getTokenValue(const std::string&) const;

			// Load interface called from multiple threads, after validation is complete.
			bool load (JTagAccess *jtagAccess, bool printMsg = true) const;

			//--------------------------------------------------------
			// Internal local data objects.
			class ScanData : public JTagAccess::JTagData {
			public:
				ScanData();
				virtual ~ScanData();
				int   numBits() const { return _usedBits;  }
				int  numBytes() const { return _allocSize; }
				int  usedMask() const { return _usedMask; }
				int allocMask() const { return _allocMask; }

				void setSize(int numBits);
				enum { TDI=1, MASKI=2, TDO=4, MASKO=8 };
				unsigned char *allocTbl(int state, int numBits = 128);
				unsigned char *accessTbl(int state) const;
				bool   hasWrData() const { return _tdi   != 0; }
				bool hasRdExpect() const { return _tdo   != 0; }
				bool  hasExpMask() const { return _masko != 0; }
				unsigned char wrData(int byteIndex) const;
				const Expect expData(int byteIndex) const;

			protected:
				int            _allocSize;
				int            _usedBits;
				unsigned char  _usedMask;
				unsigned char  _allocMask; // Arrays that are actually allocated
				unsigned char *_tdi;
				unsigned char *_tdo;
				unsigned char *_maski;
				unsigned char *_masko;
				
			private: // Disallow copies.
				ScanData(const ScanData &);
				ScanData &operator=(const ScanData &);
			};

			struct LoadContext {
				LoadContext(std::ostream *dlg, const std::string &fname);
				~LoadContext();
				std::ostream *_dlogStr;
				std::ostream *_dumpStr;
				double        _frequency;
				bool          _failed;
				unsigned int  _accumWbits;
				unsigned int  _accumRbits;
				unsigned int  _accumItrans;
				unsigned int  _accumIerrs;
				unsigned int  _accumDtrans;
				unsigned int  _accumDerrs;
				unsigned int  _accumRerrs;
			};

			class SvfData { // Virtual object of parsed SVF data line.
				int _lineNum;
			public:
				SvfData(int lnum): _lineNum(lnum) {}
				virtual ~SvfData() {}
				int lineNum() const { return _lineNum; }
				// Processing can run in multiple processes for loading.
				virtual void process(JTagAccess&, LoadContext&) const =0;
			private: // Disallow copies of any kind.
				SvfData(const SvfData&);
				SvfData &operator=(const SvfData&);
			};

		private:
			std::ifstream  _fStream;
			Cosmos::FileUtil::IstreamWrapper _inFile;

			mutable Cosmos::Mutex _parserMutex;
			bool _fileProcessed;
			bool _okToLoad;
			bool _bypassDbg;
			std::ostream *_dlogStr;
			std::ostream *_dumpStr;
			std::string _dumpFname;

			typedef std::map<std::string, std::string> TokenMap;
			TokenMap _tokenMap;

			typedef std::vector<SvfData*> SvfScanList;
			SvfScanList   _scanData;

			void setupDlog();
			void clearData();

			bool extractTokenVal(const std::string&, std::string&, std::string&);
			void extractImageInfo();

			const Cosmos::TokenCode *getToken(std::string &token, char c = 0);
			int  getNumber(double&, int&, std::string&);
			void skipToEnd(int skipType, const std::string &name);

			void getData(int numBits, ScanData &sData, int state);
			void extractScanData(ScanData &sData);
			SvfData *parsePad(Core::JTagAccess::PadType, int &pBits);
			void parseFlags(bool &usClk);
			SvfData *parseFrequency();
			SvfData *parseTRst();
			SvfData *parseState();
			JTagAccess::State parseEndState(bool ireg);
			SvfData *parseRunTest(JTagAccess::State&, JTagAccess::State&, bool us);
			SvfData *parseReg(bool ireg, JTagAccess::State, int hpad, ScanData**);
			bool parseFile();

			// Disallow copies of any kind
			JTagSvfParser(const JTagSvfParser&);
			JTagSvfParser &operator=(const JTagSvfParser&);
		};

	}
}

