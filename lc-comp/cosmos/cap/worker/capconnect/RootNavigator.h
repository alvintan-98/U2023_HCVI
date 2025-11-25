/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * CapImpl::RootNavigator.
 *
 *   Provides knowledge to the system about available CapServers.
 *   - Maintains a list of known CapServers and capabilities.
 *   - Assists CapArea(local&remote)->rootArea(path) creation process.
 *      Unless the path defines a specific navigation path, the RootNavigator
 *      information is used to determine the appropriate server to be used.
 *
 *    Socket address is formatted as:  <host>#<port#>
 *      Where host = hostName / INet4 or INet6 formatted network id.
 *
 *   A CapArea client forwards rootArea requests to an available capServer. 
 *    This may include a list of known servers.
 *
*/

#pragma once

#include "cap/area/CapArea.h"
#include "cap/worker/driver/CapFactory.h"

struct sockaddr_in; // Forward declare of standard internet address structure (both Windows/Linux)
namespace LTXC
{
	namespace Cosmos {
		namespace CapConnect { // Methods to allow correct DllMain initialization order.

			class RootNavigator : public Cosmos::CapFactory {
				class NavDriver : public Cosmos::CapDriver {
					// Selected user/sessionId.
					unsigned int _userId;
					unsigned int _sessionId;
					int _basePortId;
					std::string _sessionName;
					std::string _installDir;
					Cosmos::OwnerToken _reqArea;

                    RootNavigator &navFactory();

				public:
					NavDriver(RootNavigator&);
					~NavDriver();

					// Invoke server to check known information.
					void invkResync(const Cosmos::Token&, Cosmos::CapContext&);
					void doResyncB(const Cosmos::Token&, bool&, Cosmos::CapContext&);

					// Sets to establish area to find.
					void setUserId    (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
					void setSessionId (const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
					void setBasePortId(const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
					void setSessName  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
					void setInstallDir(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
					void setReqArea   (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

					// Main work area. Returns socket address of server for given area.
					void getAreaServer(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
					void getRemainArea(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

					// Simple retrieval of set data.
					void getReqArea   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
					void getInstallDir(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
					void getSessName  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
					void getBasePortId(const Cosmos::Token&, int&, Cosmos::CapContext&);
					void getSessionId (const Cosmos::Token&, int&, Cosmos::CapContext&);
					void getUserId    (const Cosmos::Token&, int&, Cosmos::CapContext&);

					void doDisplay    (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
					void getDisplay   (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				private: // Disallow copies of any kind.
					NavDriver(const NavDriver&);
					NavDriver &operator=(const NavDriver&);
				};

				// General server info query interfaces.
				void getBldCount (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvInsDir(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSrvProcNm(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSrvSessNm(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
                void getTesterNm (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSrvUserId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvSessId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvSLeadr(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvBPort (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvProcId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvParId (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvMode  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSrvAddr  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSrvAreas (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				// Set session leader of server, (performed by Session server process on resync request).
				void setSrvSLeadr(const Cosmos::Token&, int, Cosmos::CapContext&, bool);

				void byeServer(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setServers(const Cosmos::Token&, const Cosmos::ConstArrayOfString&, int,int, Cosmos::CapContext&, bool);
				void getServers(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getKnwnAreas(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

			public:
				RootNavigator(const std::string&, void *);
				~RootNavigator();

				RootNavigator *factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*) { return this; }
				NavDriver *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
				const Cosmos::CapImpl::DriverDesc &getDescription() const;
				void doInit(Cosmos::CapContext&);
				void doReset(Cosmos::CapContext&);
				
				// Add possible server to our knowledge base.
				static void AddServer(int portNum);

				// Helper interface to detect the session server.
				static bool detectSessionLeader();
				static bool establishSessionLeader(const std::string&);
				static bool establishSessionLeaderFromConfigPath(const std::string&);
				// Helper interface to create a new capArea referencing our session leader.
				//  if localCpuOnly, only opened if session leader is on same (local) CPU.
				//  ** establish/detectSessionLeader / resync needed prior to access being viable.
                //      Once setup for process, stays available until leader dies or is replaced.
				//      Without prior detection, access always returns an empty CapArea.
				static CapArea::Pointer accessSessionLeader(bool localCpuOnly=true);
				// Returns our network based address: x.x.x.x#port
				static const std::string &getSessionAddress();

				// DLL Init / Unload interfaces.
				static void Initialize(); 
				static void GoodBye(); // Inform areas we are going away.

			private: // Disallow any copies.
				RootNavigator(const RootNavigator&);
				RootNavigator &operator=(const RootNavigator&);
			};
		}
	}
}
