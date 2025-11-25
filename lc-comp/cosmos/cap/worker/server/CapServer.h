/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos CAP Server.  Lives in a process that contains CapWorkers.
 *  CapDrivers register capabilities which are accessed 
 *  by workers the server provides thru the CapFactory.
 *  See wiki: for full documentation.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwAreaFactory implementation.
*/

#pragma once

#include "cosmlib/thread_support/BasicThread.h"

namespace LTXC
{
	namespace Cosmos {
		class CapServant;

		// The server for CapWorkers.
		class CapServer : public BasicThread {
			void Exec(); // Server main loop.

			CapServer(int);
			~CapServer();
		public:
			// Server type refers to life-time and program activity.
			typedef enum { 
				UtilSrv     = 0, 
				ProgSrv     =0x10f,  // Program server = user level, highest program activity/knowledge.
				SessSrv     =0x181,  // Session server = user level, session leader, minimal program activity/knowledge.
                ShrSysSrv   =0x380,  // ShareSys server= user/group level, shared system HW server, no user program knowledge.
				SessLeader  =0x080,  // Session leader establishes session Id.
				BootSrv     =0x800,  // Root process intended to live from reboot to reboot, 0 program activity / knowledge.
				PriorityMsk =0x00f,
				UserMsk     =0x100,
				GrpMsk      =0x200,
				WrldMsk     =0x400,
				RootMsk     =0x800
			} ServerMode;
			// Called from DllMain at library load / unload points.
			static void Initialize();
			static void ShutDown();

			// Called from system startup code when CapServer is to startup.
			static void Startup(int level=UtilSrv);

			// All access is via static methods.
			static bool isAlive();            // Server is alive and listening.
			static ServerMode getServerMode(); 
			static int  getBasePort();        // the Base port# of our session.
			static int  getListenPort();      // the port# we are listening on.
			static void dispose(CapServant*); // Servant calls Server to be deleted.
			static void waitForAbort();       // Wait indefinitely. Throw exception if global abort

            static void displayConfig(std::ostream&);

		private: // Only provides a static interface to outside.
			CapServer(const CapServer&);
			CapServer &operator=(const CapServer&);
		};
	}
}

