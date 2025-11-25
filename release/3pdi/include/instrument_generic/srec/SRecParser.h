/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

#pragma once

#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/thread_support/Mutex.h"

//-----------------------------------------------------------------------------
namespace LTXC
{
	namespace Core {

		class SRecParser {
			mutable Cosmos::AtomicCounter _refCount;

			~SRecParser(); // Only deletable by destroy method.
		public:
			//-------------------------------------------------------------
			// Managed object interface.
			int  getRefCount() const { return _refCount.get(); }
			void incRefCount() const { _refCount.inc(); }
			void destroy()           { if (_refCount.dec()) delete this; }
			typedef Cosmos::ManagedObjectPointer<SRecParser> Pointer;
			//-------------------------------------------------------------
			//SRecParser(std::istream&, const std::string&, bool invBytes = false); // Caller passes an open stream
			SRecParser(const std::string&, bool invBytes = false);

			const std::string &getName() const;
			bool validate();

			const Cosmos::ConstArrayOfOctet &getDataBuffer() const;

		private:
			enum recordType {Unknown, Motorola, Intel};

			const std::string _fname;
			std::ifstream  _srecFile;

			mutable Cosmos::Mutex _parserMutex;
			bool _fileProcessed;
			bool _okToLoad;

			Cosmos::ConstArrayOfOctet _processedData;

			int          _lineCount;
			unsigned int _recCount;
			int          _numFileBytes; // Number data bytes in file (8bit binary)

			unsigned int _priorAddress;
			unsigned int _upAddress;

			bool         _invBytes; // Invert bit order on bytes. Needed for Altera FPGA's
			Cosmos::ArrayOfOctet _dataArray;
			bool _raw; // Raw file (binary .rdp)

			bool _parseFile();
			void _parseData (char *cptr, int recSize, int addrSize, enum recordType);
			void _parseCount(char *cptr, int recSize, unsigned int recCount);

			// Disallow copies of any kind
			SRecParser(const SRecParser&); // Disallow.
			SRecParser &operator=(const SRecParser&); // Disallow.
		};
	}
}
/*****************************************************************************/

