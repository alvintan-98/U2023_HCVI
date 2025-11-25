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
 *
 *  AutoLog: A simple log system used to capture
 *   transactions at various interfaces.
 *
 *  The system is initialized at CosmLib dll load time, 
 *	 and can be activated interactively.
 *	   environment variable: COSMOS_DEBUG_TRACE_FILE
 * 	   interactive set by setS(Cap.Debug.TraceFile, 'fileName')
 *
*/
/*
Acknowledgments: Tranfered from Xtos AutoLog mechanism.
*/

#include "cosmlib/string_util/PooledString.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "cosmlib/token/TokenCodeSet.h"
#include <fstream>

namespace LTXC
{
	namespace Cosmos {

		class AutoLog : public std::ostream {
		public:
			typedef enum { // Level BitMask, for selective log control
				AlogNone = 0, 
				Level1=0x01,
				Level2=0x02,
				Level3=0x04,
				Level4=0x08,
				Level5=0x10,
				Level6=0x20,
				Level7=0x40,
				Level8=0x80,
				All = 0xff, 
				NameMatch=0x10000000,
				TesterBus = Level1, // typically mapings.
				HwRuntime = Level2,
				Property  = Level3,
				Ita       = Level3,
				SwRuntime = Level4,
				Cap       = Level5,
				OSystem   = Level6,
				Any  = 0xff,
				Default = Property | Cap | OSystem
			} Level;

			//-----------------------------------------------
			// Special class to handle the log file.
			class LogFile : public ThreadTagger::TagFile {
				mutable AtomicCounter _refCount;
			protected:
				virtual ~LogFile(); // Only deletable by destroy method.
			public:
				//-------------------------------------------------------------
				// Managed object interface.
				int  getRefCount() const { return _refCount.get(); }
				void incRefCount() const { _refCount.inc(); }
				void destroy()           { if (_refCount.dec()) delete this; }
				//-------------------------------------------------------------
				LogFile(const char *fname);
				virtual bool isActive(int traceMask) const;
			private: // Disallow copies of any kind.
				LogFile(const LogFile&);
				LogFile &operator=(const LogFile&);
			};
			//-----------------------------------------------------------------------------
			// Global control methods: controled by the Cap/Prop/TesterBus debug interface.
			static LogFile &getTraceFile();
			static void setTraceFile (const std::string&);
			static int  getTraceLevel();
			static void enableTraceLevel(int logLevel, int mask);
			static void setGlobalTag(const PooledString&);
			static PooledString getGlobalTag();
			static bool isEnabled(int logLevel, const PooledString &matchName);
			static bool isEnabled(int logLevel);
			static bool isActivated();
			static const TokenCodeSet &getLogLevelCodes();
			//-----------------------------------------------
			//-----------------------------------------------
			AutoLog(int mask=Any, LogFile &log=getTraceFile()); // Use given LogFile, always active.
			~AutoLog();
			void writeBlock(const char*, int len); // Used to efficiency write a large text block.
			void newTagLine(); // Triggers next line to print with Time:Pthread[threadId] prefix.
            AutoLog &addTag() { newTagLine(); return *this; }
			operator bool() const { return !isNull(); }
			bool isNull() const;
			//-----------------------------------------------
			//-----------------------------------------------
			// Dll init time interface.
			static void initialize();
			//-----------------------------------------------
			//-----------------------------------------------
		private: // Disallow copies of any kind.
			AutoLog(const AutoLog&);
			AutoLog &operator=(const AutoLog&);
		};
	}
}
