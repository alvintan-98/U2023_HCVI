/*************************************************************************\    
* (c) Copyright 2008-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CalFile.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

//-----------------------------------------------------------------------------
using namespace LTXC;
using Core::CalFile;	  // Our deliverable is the CalFile mechanism.

//-------------------------------------------------------------------------------------------
namespace {
	// Filesize break point for paged read access versus whole buffer access.
	//  Whole mode will consume virtual memory space while active, so a limit is needed.
	enum { LargeFileSize = 0x1000000   // Limit to 16Meg as an arbitrary limit.
	};

	// Simple wrapper for an if stream, used to page-read through large cal files.
	class IstreamFile : public Cosmos::XmlParser::InFile {
		std::ifstream _ifile;
    public:
		IstreamFile(const std::string &name): InFile(name), _ifile(name.c_str()) { 
		}
		~IstreamFile() { 
		}
		operator bool() const { 
			// Modern C++ made the bool operator explicit
			return static_cast<bool>(_ifile); // Return true if file is ready to use after open.
		}
		char get() { 
			return _ifile.get(); 
		}
		void clear() {
			_ifile.clear();
		}
		int rdstate() {
			return _ifile.rdstate();
		}
		void putback(char c) {
			_ifile.putback(c); 
		}
    private: // Disallow copies of any kind.
		IstreamFile(const IstreamFile&);
		IstreamFile &operator=(const IstreamFile&);
	}; 

#ifndef _WINDOWS
	// MemoryMap a file into process space (ReadOnly) mode for fastest possible access.
	class MappedInFile : public Cosmos::XmlParser::InFile {
		int _fd;
		char *_map;
		unsigned int _idx;
		unsigned int _size;
    public:
		MappedInFile(const std::string &name, unsigned int size):
			InFile(name), _fd(-1), _map(0), _idx(0), _size(0) {
			if (!size) return;
			_fd = open(fileName().c_str(), O_RDONLY); 
			if (_fd >= 0) {
				_map = (char*)mmap(0, size, PROT_READ, MAP_PRIVATE, _fd, 0);
				if (_map != 0) _size = size;
				else {
					close (_fd);
					_fd = -1;
				}
			}
		}
		~MappedInFile() { 
			if (_size > 0) {
				munmap(_map, _size);
				close(_fd);
			}
		}
		operator bool() const { 
			return _map != 0 && _size > 0; 
		}
		void clear() {
			_idx = 0;
		}
		char get() { 
			if (_idx < _size) return _map[_idx++];
			_idx = _size +1;
			return 0; 
		}
		void putback(char c) { // Simply backup index.
			if (_idx > 0) --_idx;
		}
		int rdstate() {
			return (_idx > _size) ? std::ios::eofbit : 0;
		}
    private: // Disallow copies of any kind.
		MappedInFile(const MappedInFile&);
		MappedInFile &operator=(const MappedInFile&);
	}; 
#endif
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
CalFile::CalFile(const std::string &n):
	_fileName(n)
{
}

CalFile::~CalFile()
{
}

std::string CalFile::getName() const
{
	return "file: "+_fileName;
}

Cosmos::XmlParser::InFile *CalFile::openInFile()
{
	Cosmos::long64 fsize(Cosmos::FileUtil::getFileSize(_fileName));
	if (fsize > LargeFileSize) {
		// Use a standard system ifile to page load the input file.
		return new IstreamFile(_fileName);
	}
	// Otherwise open the whole file in a single buffer.
#ifdef _WINDOWS
	return new Cosmos::XmlParser::FullFileBuffer(_fileName);
#else
	return new MappedInFile(_fileName, fsize);
#endif
}

std::ostream *CalFile::openOutFile()
{
	std::ofstream *ofile(new std::ofstream);
	ofile->clear();
	ofile->open(std::string(_fileName).c_str(), std::ios::out);
	return ofile;
}

//-------------------------------------------------------------------------------------------
