/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ThreadTagger.h" // Assure can build standalone
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include <iostream>
#include <iomanip>
#include <sys/syscall.h>
#include <unistd.h> // syscall

pid_t gettid(void)
{
  return syscall(__NR_gettid);
}

using namespace LTXC;
using Cosmos::ThreadTagger;

namespace {
	// Special class to handle the log file to assure it is closed correctly.
	// A static instance of the ofstream crashes at destruction 
	//   time if the file is never used.
	// Also handles the tagBuff table for efficiency.

    class ProcessTagManager : public ThreadTagger::TagFile {
		std::vector<ThreadTagger::TagBuff*> _bufTbl;
		std::set<pthread_t> _knownThreads;
    public:
	    ProcessTagManager(): TagFile(0) { 
			// Uninitialized, check Env to see if enabled.
			std::string dirName;
			Cosmos::EnvAccess::getStr(dirName, "COSMOS_THREADTAGGER_DIRECTORY");
			if (!dirName.empty()) {
				if (dirName[dirName.size()-1] != '/') dirName+= '/';
				std::string pname(Cosmos::ProcessInfo::getProcessName());
				if ((pname.size() > 0) && pname[pname.size()-1] == '.') 
					pname.resize(pname.size()-1);
				std::stringstream sstr;
				time_t tmark;
				time(&tmark);
				struct tm tval;		
				localtime_r(&tmark, &tval);
				sstr<<dirName<<"PLog"<<std::setfill('0')
					<<std::setw(2)<<tval.tm_mon+1
					<<std::setw(2)<<tval.tm_mday
					<<'_'
					<<std::setw(5)<<Cosmos::ProcessInfo::getProcessId()
					<<".log_"<<pname
					<<std::setfill(' ');
				openLog(sstr.str().c_str());
			}
		}
	    ~ProcessTagManager() {}

		bool newThreadId(pthread_t id) {
			Cosmos::Mutex::Lock lck(getMutex());
			if (_knownThreads.count(id) != 0) return false;
			_knownThreads.insert(id);
			return true;
		}

		virtual bool addStartTag(bool doPrint) {
			if (!isValid()) return false;
			pthread_t id(pthread_self());
			if (newThreadId(id)) {
				if (TagFile::addStartTag())
					(*_file)<<"NewThread:Tid="<<std::hex<<gettid()<<std::dec
							<<" "<<Cosmos::ProcessInfo::getProcessName()
							<<std::endl;
			}
			return TagFile::addStartTag(doPrint);
		}

		// Generic TagBuff management, allowing object re-use.
		std::streambuf *allocateTagBuffer(ThreadTagger::TagFile &tfil) {
			ThreadTagger::TagBuff *tbuf(0);
			{
				Cosmos::Mutex::Lock lck(getMutex());
				if (!_bufTbl.empty()) {
					tbuf = _bufTbl.back();	
					_bufTbl.pop_back();
				}
			}
			if (!tbuf) // Alloc outside of lock.
				tbuf = new ThreadTagger::TagBuff;

			tbuf->assignFile(tfil);
			return tbuf;
		}
		void returnTagBuffer(ThreadTagger::TagBuff *tbuf) 
		{
			Cosmos::Mutex::Lock lck(getMutex());
			_bufTbl.push_back(tbuf);
		}

	private: // Disallow copies.
	    ProcessTagManager(const ProcessTagManager&);
	    ProcessTagManager &operator=(const ProcessTagManager&);
	};
	ProcessTagManager &getTagManager() {
		// Use compiler one-time instanciation control to assure thread safety.
		static ProcessTagManager *mgr(new ProcessTagManager());
		return *mgr;
	}

    class TagInitializer {
	public:
		TagInitializer() { // Objects all created on heap so can exist to absolute end of process.
		}
		~TagInitializer() { 
			ThreadTagger::TagFile &tfile(getTagManager());
			if (tfile.isValid()) {
				Cosmos::Mutex::Lock _locker(tfile.getMutex());
				if (tfile.addStartTag())
					(*tfile.getFile())<<"ThreadTagger:Shutdown"
									  <<std::endl;
			}
		}

	private: // Disallow copies of any kind.
		TagInitializer(const TagInitializer&);
		TagInitializer &operator=(const TagInitializer&);
	};
	TagInitializer _doInit;

	const char *_nullStr("");
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
namespace {
	class NullSBuf : public std::streambuf {
		int overflow(int c) { return c; }
	public:
		NullSBuf() {}
		~NullSBuf() {}
	private:
		NullSBuf(const NullSBuf&);
		NullSBuf &operator=(const NullSBuf&);
	};
}

ThreadTagger::TagFile::TagFile(const char *fname):
	_refTime(0), _mutex(__FILE__), _file(0) 
{
	openLog(fname);
}

ThreadTagger::TagFile::~TagFile()
{
	closeLog();
}

void ThreadTagger::TagFile::closeLog()
{
	std::ofstream *tmp(_file); 
	_file = 0;
	if (tmp) delete tmp;  // Assure logFile is closed properly. 
}

void ThreadTagger::TagFile::openLog(const char *fname)
{
	closeLog();
	if ((fname != 0) && (fname[0] != 0)) {
		_name = fname;
		_file = new std::ofstream(fname);
	}
}

bool ThreadTagger::TagFile::addStartTag(bool doPrint) 
{
	if (!isValid()) return false;
	Cosmos::CpuTickTime currTime;
	if (doPrint) {
        static bool tagRawTime(Cosmos::EnvAccess::getInt("COSMOS_TAG_RAWTIME",0));
        if (tagRawTime)
            (*_file)<<std::hex<<std::setfill('0')<<std::setw(13)<<currTime.count() // Default to 13 digits. Will expand to 16 if needed.
                    <<std::dec<<std::setfill(' ');
        else {
            int saved(_file->precision(10)); // Use 10 digits with floating decimal point.
            (*_file)<<Cosmos::SecondsValue(currTime.time(_refTime));
            _file->precision(saved);
        }
        (*_file)<<":PThrdId["<<std::hex<<pthread_self()<<std::dec<<"]:";
	}
	if (!_refTime.count()) _refTime = currTime;
	// Modern C++ made the bool operator explicit
	return static_cast<bool>(*_file);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
ThreadTagger::TagBuff::TagBuff():
	_assigned(0), _doTag(true)
{
	setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
}

ThreadTagger::TagBuff::~TagBuff()
{
	_assigned=0;
}

void ThreadTagger::TagBuff::timeTag(bool enable)
{
	_doTag = enable;
}

int ThreadTagger::TagBuff::overflow(int c)
{
	{
		Mutex::Lock csLock(_assigned->getMutex());
		if (_assigned->addStartTag(_doTag))
			_assigned->getFile()->write(_pbuffer,BUFFER_SIZE); // Output to the logfile.
	}
	_doTag = false;
	if (c != std::char_traits<char>::eof()) {
		// Reset the buffer and insert the character at the start
		// (hence call setp with &_pbuffer[1] not &_pbuffer[0].
		_pbuffer[0] = c;
		setp(&_pbuffer[1], &_pbuffer[BUFFER_SIZE]);
	}
	return c;
}

int ThreadTagger::TagBuff::sync() 
{
	int len = pptr() - _pbuffer;
	if (len > 0) { // Make sure we have something to flush out.
		Mutex::Lock csLock(_assigned->getMutex());
		if (_assigned->addStartTag(_doTag))
			_assigned->getFile()->write(_pbuffer,len); // Output to the logfile.
	}
	_doTag = false;
	// Reset the buffer back to the start.
	setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
	return 0;
}

void ThreadTagger::TagBuff::writeBlock(const char *udata, int dlen)
{ // Direct write a large block to logFile, in one CSLock.
	int plen = pptr() - _pbuffer; // Flush any pending outout.
	{
		Mutex::Lock csLock(_assigned->getMutex());
		if (_assigned->addStartTag(_doTag)) {
			if (plen > 0) _assigned->getFile()->write(_pbuffer,plen);
			_assigned->getFile()->write(udata,dlen); // Output to the logfile.
		}
	}
	_doTag = false;
	// Reset the buffer back to the start.
	setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
}

void ThreadTagger::TagBuff::assignFile(ThreadTagger::TagFile &log) 
{
	// Reset the buffer back to the start.
	setp(_pbuffer, &_pbuffer[BUFFER_SIZE]);
	_assigned = &log;
	_doTag = true;
}

void ThreadTagger::TagBuff::releaseFile()
{
	_assigned = 0;
}

// Static TagBuff method:
std::streambuf *ThreadTagger::TagBuff::nullLogBuff() 
{
	static NullSBuf *_nulBuf(new NullSBuf); // Use compiler one-time instanciation control to assure thread safety.
	return _nulBuf; 
} 

// Static TagBuff method:
std::streambuf *ThreadTagger::TagBuff::allocateBuffer(bool isActive, ThreadTagger::TagFile &tfil)
{
	if (isActive && tfil.isValid()) return getTagManager().allocateTagBuffer(tfil);
	return nullLogBuff();
}

// Static TagBuff method:
void ThreadTagger::TagBuff::releaseBuffer(std::streambuf *ubuf) 
{
	if (ubuf == 0) return;
	ThreadTagger::TagBuff *tbuf(dynamic_cast<ThreadTagger::TagBuff*>(ubuf));
	if (tbuf == 0) return;
	getTagManager().returnTagBuffer(tbuf);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
ThreadTagger::ThreadTagger(ThreadTagger::TagFile &log):
	std::ostream(TagBuff::allocateBuffer(true,log))
{
}

ThreadTagger::~ThreadTagger()
{
	TagBuff::releaseBuffer(rdbuf());
}

const char* ThreadTagger::tagLine()
{
	newTagLine();
	return _nullStr;
}

void ThreadTagger::newTagLine()
{
	TagBuff *tbuf(dynamic_cast<TagBuff*>(rdbuf()));
	if (tbuf) tbuf->timeTag(true);
}

bool ThreadTagger::isNull() const 
{
	return rdbuf() == TagBuff::nullLogBuff();
}

void ThreadTagger::writeBlock(const char *blk, int len)
{
	TagBuff *tbuf(dynamic_cast<TagBuff*>(rdbuf()));
	if (tbuf == 0 || (len <= 0)) return;
	tbuf->writeBlock(blk, len);
}

ThreadTagger::TagFile &ThreadTagger::getProcessTagFile()
{
	return getTagManager(); // TagManager is the process file.
}

namespace LTXC { namespace Cosmos { 
	std::ostream &operator<<(ThreadTagger &instr, const char *str) {
		std::ostream &ostr(instr);
		if (!str) ostr<<"<NullStr>";
		else ostr<<str;
		return ostr;
	}
}}

//-----------------------------------------------------------------------
