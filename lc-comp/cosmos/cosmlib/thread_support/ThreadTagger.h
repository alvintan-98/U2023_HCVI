/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
This file contains: a ThreadTagging mechanism for usage in a multi-thread application.
* @class LTXC::Cosmos::ThreadTagger
*
* A stack based object to write a thread info line to a log file, intended for
* temporary usage in any system application. The thread log locks access to the 
* output buffer while it exists assuring no interaction across threads.
* 
* The thread logger is enabled via the env variable:
*   COSMOS_THREADTAGGER_DIRECTORY
* If non-null, the variable is expected to point to the directory the thread
* log files are created in.  The log file is created with the Processes ID.
* It then adds the thread/file for the current call if it has not already been logged.
* Each call to the ostr pre-pends the threadId to the output.
*  
* @par
* <B>Expected usage:</B>
* @verbatim
*   {
*       ThreadTagger tagIt(__FILE__);
*       tagIt << mystuff to print << std::endl;
*       tagIt << mystuff to print << std::endl;
*   }   //On scope exit (tagIt destruction) the lock is released.
* @endverbatim
*
* @sa LTXC::Cosmos::ThreadTagger
*/

#include "cosmlib/time/CpuTickTime.h"
#include "Mutex.h"
#include <fstream>

namespace LTXC
{
	namespace Cosmos {

		class ThreadTagger : public std::ostream {
			friend std::ostream &operator<<(ThreadTagger&, const char*);
		public:
			//-----------------------------------------------
			// Special class to handle the log file.
			class TagFile {
				std::string _name;
				CpuTickTime _refTime;
				Mutex       _mutex;
			protected:
				std::ofstream *_file; 
				void openLog(const char *fname);
				void closeLog();
			public:
				TagFile(const char *fname);
				virtual ~TagFile();
				Mutex               &getMutex()       { return _mutex; }
				const std::string &getLogName() const { return _name; }
				std::ostream         *getFile() const { return _file; }
				bool                  isValid() const {	return (_file != 0); }

				virtual bool      isActive(int) const { return isValid(); }
				virtual bool addStartTag(bool doPrint=true); // Adds time/Thread Id to line, expect to be used in lock.

			private: // Disallow copies of any kind.
				TagFile(const TagFile&);
				TagFile &operator=(const TagFile&);
			};
			//-----------------------------------------------
			//-----------------------------------------------
			class TagBuff : public std::streambuf {
				enum {BUFFER_SIZE = 1024};
				char _pbuffer[BUFFER_SIZE];
				TagFile *_assigned;
				bool _doTag;
			public:
			    TagBuff();
				~TagBuff();
				int overflow(int c);
				int sync();
				void assignFile(TagFile&);
				void releaseFile();
				void timeTag(bool enable);
				void writeBlock(const char *, int);
				static std::streambuf *nullLogBuff();
				static std::streambuf *allocateBuffer(bool,TagFile&);
				static void releaseBuffer(std::streambuf*);

			private: // Disallow copies of any kind.
				TagBuff(const TagBuff&);
				TagBuff &operator=(const TagBuff&);
			};
			//*********************************************************************

			ThreadTagger(TagFile &t=getProcessTagFile()); // Use given TagFile which determines active state.
			~ThreadTagger();

			void writeBlock(const char*, int len); // Used to efficiency write a large text block.

			const char* tagLine(); // Triggers next line to print with Time:Pthread[threadId] prefix.
			void newTagLine(); // Triggers next line to print with Time:Pthread[threadId] prefix.
            ThreadTagger &addTag() { newTagLine(); return *this; }
            
			operator bool() const { return !isNull(); }
			bool isNull() const;
			static TagFile &getProcessTagFile();  // Default process tagFile enabled by env variable.

			//-----------------------------------------------
		private: // Disallow copies of any kind.
			ThreadTagger(const ThreadTagger&);
			ThreadTagger &operator=(const ThreadTagger&);
		};
	}
}

