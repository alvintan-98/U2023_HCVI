//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// ConnectionImpl.cxx  --  Private implementation of a tester connection,
//                         used by TesterConnection and TestheadConnection
//                         classes.
//
//
//  Revision History:
//
//  02-04-25   ming   ALIGNMENT project: Removed MODEV related stuff.
//  01-10-10   ming   LTXun17586: Added getTcType().
//  98-12-15   alam   Fixed bug in restartTester() method. Removed
//                        older version of the method.
// 2008-04-29  msh    SPR:119976 - Update cached state data interface.
//
//////////////////////////////////////////////////////////////////////

#include "ConnectionImpl.hxx"
#include "mtplib/evxio_client.hxx"
#include "EVXAInternalStatus.hxx"

#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/param.h>
#include <pwd.h>
#include <vector>
#include <fstream>
#include <sstream>

#include "util/ltx_trans_path.h"
#include "include/files.h"

#include <cassert>

#include "include/dsp_cmds.h"
#include "include/tc_cmds.h"
#include "include/tcif_cmds.h"
#include "cached_state_info.hxx"
#include "EVXAHelper.hxx"
#include "EVXAClientHelper.hxx"
#include <sys/types.h>
#include "cosmlib/file/FileUtil.h"
#include "sstream"
#include <string>


#include <iostream>
using namespace std;
using namespace cached_state;


#define TA_DBG_INFO_NONE          0x0000 /* No debug information will be output */
#define TA_DBG_INFO_CONNECT_ALLOW 0x0001 /* Gives details of request to allow connection*/
#define TA_DBG_INFO_TESTER_EVENTS 0x0002 /* Details of incoming tester events printed   */
#define TA_DBG_INFO_CONVERT_STS   0x0004 /* Details of STS to status conversion         */
#define TA_DBG_INFO_IPC_MSGS      0x0010 /* incoming and outgoing IPC msgs printed      */
#define TA_DBG_INFO_ALL           0x0017 /* All available debug info will be output     */


SOCK_IPC *ConnectionImpl::s_socket[] = { 0, 0, 0 };
SOCK_IPC *ConnectionImpl::saved_socket[] = {0, 0, 0 };
int ConnectionImpl::s_connectionCount[] = { 0, 0, 0 };
// Size of OPEN_MAX (64).
SOCK_IPC *ConnectionImpl::s_notificationSocket[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
int ConnectionImpl::s_notificationSocketCount = 0;
SOCK_IPC *ConnectionImpl::c_notificationSocket[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
int ConnectionImpl::c_notificationSocketCount = 0;

const char *ConnectionImpl::s_defaultLogFile = "/dev/console";
std::string ConnectionImpl::s_testerVersionString;
int ConnectionImpl::s_testerVersion = 0;
int ConnectionImpl::s_testerBuildNumber = 0;


//-h- ConnectionImpl::ConnectionImpl(const char *testerName, int head, int timeout)
//
//       *testerName - The tester to connect to.
//       timeout     - The number of seconds after which a connection
//                     attempt should timeout.
//       head        - The head to connect to (defaults to NO_HEAD).
//
//  Initialize the object and create the connection to the tester.
//
ConnectionImpl::ConnectionImpl(const char *testerName, int timeout, int head)
    : d_name(testerName),
      d_timeout(timeout),
      d_head(head),
      d_nicif(0),
      d_evxioClient(0),
      d_eal(0),
      d_status(new EVXAInternalStatus),
      d_msg(),
      d_debugOutput(0),
      d_syntax_check_only(0),
      d_inReconnect(0),
      m_bIMA(false), 
      m_isTesterSinglesCreated(false),
      m_isTestheadSinglesCreated(false),
      m_isSemaphoreControlCreated(false),
      m_hostName("")
    {
    if (testerName)
        {
        if (! getenv("LTX_TESTER"))
            {
            static char ConnectionImpl_testerName[256];
            sprintf(ConnectionImpl_testerName, "LTX_TESTER=%s", testerName);
            putenv(ConnectionImpl_testerName);
            }
        }
    else
        fprintf(stderr, "The value of testerName in ConnectionImpl.cxx is NULL\n");

    if (head > 0 && head <= 2)
        {
        if (!getenv("HEAD"))
            {
            static char Head_Env[12];
            sprintf(Head_Env, "HEAD=%d", head);
//            putenv(Head_Env);
            }
        }
    else if (head == NO_HEAD)
        {;}
    else
        fprintf(stderr, "Warning: invalid head number (head = %d) specified to ConnectionImpl constructor!\n", head);

    init();
    }


//-h- ConnectionImpl::ConnectionImpl(const ConnectionImpl& cxn, int timeout,
//                                   int head)
//
//       cxn     - The ConnectionImpl to copy from.
//       timeout - The timeout to use.
//       head    - The head to use.
//
//
ConnectionImpl::ConnectionImpl(const ConnectionImpl& cxn, int timeout,
                               int head)
    : d_name(cxn.d_name),
      d_timeout(timeout),
      d_head(head),
      d_nicif(0),
      d_evxioClient(0),
      d_eal(0),
      d_status(new EVXAInternalStatus),
      d_msg(),
      d_debugOutput(0),
      d_syntax_check_only(cxn.d_syntax_check_only),
      d_inReconnect(0),
      m_bIMA(false), 
      m_isTesterSinglesCreated(false),
      m_isTestheadSinglesCreated(false),
      m_isSemaphoreControlCreated(false),
      m_hostName("")
    {
    init();
    }


//-h- ConnectionImpl::ConnectionImpl(const ConnectionImpl& cxn)
//
//       cxn - The ConnectionImpl to copy from.
//
//
ConnectionImpl::ConnectionImpl(const ConnectionImpl& cxn)
    : d_name(cxn.d_name),
      d_timeout(cxn.d_timeout),
      d_head(cxn.d_head),
      d_nicif(0),
      d_evxioClient(0),
      d_eal(0),
      d_status(new EVXAInternalStatus),
      d_msg(),
	  d_tcStatusStruct(0),
      d_debugOutput(0),
      d_syntax_check_only(cxn.d_syntax_check_only),
      d_inReconnect(0),
      m_bIMA(false), 
      m_isTesterSinglesCreated(false),
      m_isTestheadSinglesCreated(false),
      m_isSemaphoreControlCreated(false),
      m_hostName(cxn.m_hostName)
    {
		init();
    }


ConnectionImpl::ConnectionImpl(const char *hostName, bool bStartExe, bool bConnectParser)
    : d_name(""),
      d_timeout(0),
      d_head(0),
      d_nicif(0),
      d_evxioClient(0),
      d_eal(0),
      d_status(new EVXAInternalStatus),
      d_msg(),
	  d_tcStatusStruct(0),
      d_debugOutput(0),
      d_syntax_check_only(0),
      d_inReconnect(0),
      m_bIMA(false), 
      m_isTesterSinglesCreated(false),
      m_isTestheadSinglesCreated(false),
      m_isSemaphoreControlCreated(false),
      m_hostName(hostName)
    {
		d_status->set(EVXA::DMD_RI_CONNECTION_REFUSED, "ITE no longer supported");
    }

//-h- ConnectionImpl::init() 
// 
// 
//
void ConnectionImpl::init()
    {
    //yux: intialize d_tcStatusStruct to NULL
    d_tcStatusStruct = NULL;
   
    // If something goes wrong while setting up the environment, don't
    // bother to connect.
    if (EVXA::initEnv() != EVXA::OK)
        {
        return;
        }

    //this assignment(calls memcpy for class for which operator"=" is not
    //overloaded) cause UMC error(because of STS.err_msg), but since d_sts
    //is not used anywhere, just comment it
    //d_sts = d_status->sts();

    // Create the connection if this it the first one.
    if ((s_connectionCount[d_head] == 0) && (s_socket[d_head] == 0))
        {
        if (doConnect() != EVXA::OK)
            {
            return;
            }
        }

    // Increment the connection count.
    s_connectionCount[d_head]++;    

    // With a successful connection, create the nicif, evxio, and
    //  eal clients.
    d_nicif = new NICIF_CLIENT(socket(), d_head, d_status->sts());
    d_evxioClient = new EVXIO_CLIENT(socket(), d_head, d_status->sts());
    d_eal = new EAL_CLIENT(socket(), d_head, d_status->sts());
    d_eal->set32Bit(s_testerVersion < 1709);

    return;
    }
    

//-h- ConnectionImpl::~ConnectionImpl()
//
//
ConnectionImpl::~ConnectionImpl()
    {
    if (d_eal)
        {
        delete d_eal;
        d_eal = 0;
        }
    
    if (d_evxioClient)
        {
        delete d_evxioClient;
        d_evxioClient = 0;
        }

    if (d_nicif)
        {
        delete d_nicif;
        d_nicif = 0;
        }

    // Subtract this object from the connection count and close the connection
    //  if this is the last one.
    if(s_connectionCount[d_head] > 0) // only decrement if at least 1 connection.
    s_connectionCount[d_head]--;

    if ((s_connectionCount[d_head] == 0) && (saved_socket[d_head]) &&
        (saved_socket[d_head] != s_socket[d_head]))
        {
        saved_socket[d_head]->close(d_status->sts());
        delete saved_socket[d_head];
        saved_socket[d_head] = 0;
        }

    if ((s_connectionCount[d_head] == 0) && (s_socket[d_head]))
        {        
        s_socket[d_head]->close(d_status->sts());
        delete s_socket[d_head];
        s_socket[d_head] = 0;
        }

    delete d_status;
    d_status = 0;

    //yux: delete d_tcStatusStruct
    if (d_tcStatusStruct)    delete d_tcStatusStruct;
    d_tcStatusStruct = NULL;
    }


//-h- EVXAStatus ConnectionImpl::doConnect()
//
//
//
EVXAStatus ConnectionImpl::doConnect()
    {
    // Copy the tester name into an array for use with later code.
    char testerName[MAXNAMELEN];
    strcpy(testerName, d_name.data());

    // LTXun20893 - We should have a tester here, if it's not, check again...
    if(strcmp(testerName, "") == 0)
      strcpy(testerName, getenv("LTX_TESTER"));

    // If the tester name is a path, then use that.
    //  Otherwise prepend $LTX/testers/ to the tester name to get the path.
    char testerPath[MAXPATHLEN];
    if (is_pathname(testerName))
        {
        strcpy(testerPath, testerName);
        }
    else
        {
        // Check for LTX, can't find testers without it.
        char* ltx = getenv("LTX");
        if (!ltx)
            {
            d_status->set(EVXA::NO_LTX,
                          "LTX environment variable is not set.");
            return (getStatus());
            }

        strcpy(testerPath, ltx);
        strcat(testerPath, "/testers/");
        strcat(testerPath, testerName);
        }

    // Check if this tester exists.
    if (access(testerPath, F_OK))
        {
        d_status->set(EVXA::NOT_EXIST, "Tester %s does not exist.",
                      testerPath);
        return (getStatus());
        }

    // Check if the nicif service is published.
    SOCK_IPC dummy_sock;
    if (!dummy_sock.service_is_published(testerName, eDspif))
        {
        d_status->set(EVXA::NO_NICIF,
                      "The nicif process does not seem to be running for tester %s.",
                      testerName);
        return (getStatus());
        }

    if (s_socket[d_head])
        {
        if (!saved_socket[d_head])
            {
            saved_socket[d_head] = s_socket[d_head];
            }
    else
            {
            delete s_socket[d_head];
            }
        }
    s_socket[d_head] = new SOCK_IPC(testerName, eDspif, d_status->sts());
    if (!ok())
        {
        delete (s_socket[d_head]);
        s_socket[d_head] = 0;
        return (getStatus());
        }

    // Always use an infinite timeout.

    socket()->set_read_timeout(-1);

    // Ask if we are allowed to connect as far as the NIC is concerned.
    // It is possible that if the NIC says it's OK we still won't want to
    // connect because WE know that there is an incompatibility.
    DSP_R_ALLOW_CONNECT_T allow;
    memset(&allow, 0, sizeof(allow));
    allow.requestor_version = ALLOW_CONNECT_VERSION;

    unsigned int cmdsts = DSP_OK;
    WORD cmd = DSP_ALLOW_CONNECT;
    d_msg.write_msg (socket(), DEV_DSPIF, cmd, d_head, cmdsts, d_status->sts());
    if (!ok()) { return (getStatus()); }

    d_msg.write_data (&allow, sizeof(DSP_R_ALLOW_CONNECT_T), d_status->sts());
    if (!ok()) { return (getStatus()); }

    d_msg.close_write (d_status->sts());
    if (!ok()) { return (getStatus()); }

    // Note that this is the ONLY routine that reads a dsp msg without calling
    // initiate read message.
    DSP_HDR hdr;
    d_msg.read_msg (socket(), hdr, d_status->sts());
    if (!ok()) { return (getStatus()); }

    // If the nicif did not recognize the command (pre 5.4 nicif) then there
    // will be no data.
    if (hdr.len)
        {
        d_msg.read_data (&allow, hdr.len, d_status->sts());
        if (!ok()) { return (getStatus()); }
        }
    d_msg.close_read(d_status->sts());
    if (!ok()) { return (getStatus()); }

    // If the command is unknown (nicif pre-5.4) then we can connect. This is a
    // decision made for LTX OS 5.4 based on the fact that there should be no
    // incompatibilities between 5.4 and previous 5.x versions.
    if (d_debugOutput & TA_DBG_INFO_CONNECT_ALLOW)
        {
        if (hdr.status == STS_UNKNOWN_CMD)
            {
            fprintf(stderr,"Tester access version: %d, nicif does not recognize command, connection allowed: YES\n",
                    allow.requestor_version);
            }
        else if (!hdr.status) // status is good, we got info
            {
            fprintf(stderr,"Tester access version: %d, nicif version: %d, connection allowed: %s\n",
                    allow.requestor_version, allow.nicif_version,
                    allow.connection_allowed ? "YES" : "NO");
            }
        }

    // If it is the right reply and the status is good, need to check if the
    //  nicif allows the connection.
    if ((hdr.cmd == cmd+1) && (hdr.status == STS_OK))
        {
        if (!allow.connection_allowed)
            {
            d_status->set(EVXA::CONNECT_NOT_ALLOW,
                          "Connection not allowed between tester access program version %d and nicif version %d.",
                          allow.requestor_version, allow.nicif_version);
            return (getStatus());
            }
        // NOTE: eventually this code will change so that there will be a
        //  version mismatch check done here as well as the one done in the
        //  nicif!
        // CHECK HERE IF WE ALLOW THE CONNECTION...
        }

    // For the first release of this, unknown command is considered an allow
    //  but other bad status is not good, use ta_bad_reply to construct error
    //  message.
    if (hdr.status && (hdr.status != STS_UNKNOWN_CMD))
        {
        //badReply(DSP_ALLOW_CONNECT, &hdr);
        return (getStatus());
        }

    updateTesterVersion(); // update the tester version variable

    return (getStatus());
    }


//-h- EVXAStatus reconnect(int numTrys, int interval)
//
//       numTrys  - Number of reconnections to attempt.
//       interval - Number of seconds to wait between attempts.
//
//
EVXAStatus ConnectionImpl::reconnect(int numTrys, int interval)
    {
    d_inReconnect = 1;

    // Code to reconnect state notification sockets has been moved to the
    // StateNotificationImpl class...
    
    int oldSid = -1;
    
    // If the socket is already constructed, save the old socket id.
    //if (s_socket[d_head])
     //   {
      //  oldSid = s_socket[d_head]->sid();
       // }

    // Attempt to reconnect the EVXA socket.
    for (int j = 0; j < numTrys; j++)
    {
        clearStatus();
    if (doConnect() == EVXA::OK)
        {
            // If there was an old socket, make the old socket id a
            //  duplicate of the new one.
            if (saved_socket[d_head])
                oldSid = saved_socket[d_head]->sid();
            if ((oldSid > 0) && (s_socket[d_head]->sid() != oldSid))
                {
                dup2(s_socket[d_head]->sid(), oldSid);
                }
            break;
        }
    else
        {
        sleep(interval);
        }
    }

    EVXAStatus tmp = getStatus();
    d_inReconnect = 0;
    return (tmp);
    }


//-h- int ConnectionImpl::isTesterReady() 
// 
//       head -
// 
//
int ConnectionImpl::isTesterReady() 
    {
    clearStatus();
		BOOL tester_ready = NO;
	
		if (nicif() == NULL)
			{
		d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
		return 0;
			}
		nicif()->is_tester_ready(tester_ready, d_status->sts());
		if (tester_ready == YES)
		  return (1);
    
    return (0);
    }


//-h- int ConnectionImpl::isHeadPowered(int head)  
// 
//       head - The head to check.
// 
//
int ConnectionImpl::isHeadPowered(int head)
    {
    if (d_syntax_check_only) { return (0); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_TC_STATUS;
    unsigned int cmdsts = DSP_OK;

    d_msg.write_msg (socket(), dest, cmd, head, cmdsts, d_status->sts());
    if (!ok()) { return (0); }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return (0); }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return (0); }

    TC_R_INQ_TC_STS_T stat;

    d_msg.read(&stat, sizeof (TC_R_INQ_TC_STS_T), d_status->sts());
    if (!ok()) { return (0); }

    d_msg.close_read(d_status->sts());
    if (!ok()) { return (0); }

    if (stat.tc_on)
        {
        return (1);
        }
    
    return(0);
    }

//-h- int ConnectionImpl::does_scm_support_iu(int head, char *iu_name)  
// 
//       head - The head to check.
// 
//
int ConnectionImpl::does_scm_support_iu(int head, char *iu_name)
    {
    if (d_syntax_check_only) { return (0); }                          
    WORD dest = DEV_TCIF;
    WORD cmd = TC_SCM_EVXA;
    unsigned int cmdsts = DSP_OK;
    TC_EVXA_IU_NAME_T iu_local;

    strcpy (iu_local.iu_name, iu_name);

    
    d_msg.write_msg (socket(), dest, cmd, head, cmdsts, d_status->sts());
    if (!ok()) { return (0); }
    
    d_msg.write_data (&iu_local, sizeof(TC_EVXA_IU_NAME_T), d_status->sts());
    if (!ok()) { return (getStatus()); }
        
    d_msg.close_write(d_status->sts());
    if (!ok()) { return (0); }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return (0); }

    TC_SCM_EVXA_T stat;

    d_msg.read(&stat, sizeof (TC_SCM_EVXA_T), d_status->sts());
    if (!ok()) { return (0); }

    d_msg.close_read(d_status->sts());
    if (!ok()) { return (0); }

    if (stat.chans_present == YES)
        {
        return (1);
        }
    
    return(0);
    }

//-h- int ConnectionImpl::isProgramLoaded()  
// 
// Return 1 if program is loaded on the current head, else return 0.
// (Use isTesterLoaded() to check all heads for loaded programs)
//
int ConnectionImpl::isProgramLoaded() 
{
		cached_state_data::flag f = cached_state_info().data().isProgramLoaded();
		if (f.valid) { return f; } // note: cast operator returns int
		BOOL loaded = NO;
		clearStatus();
	
		if (nicif() == NULL)
		{
			d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
			return 0;
		}
		nicif()->is_program_loaded(loaded, d_status->sts());
		if (loaded == YES)
		{
			return (1);
		}
	return (0);
}



//-h- int ConnectionImpl::isEnvisionLoaded() 
// 
// 
//
int ConnectionImpl::isEnvisionLoaded() 
    {
    BOOL loaded = NO;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    return 0;
        }
    nicif()->is_envision_loaded(loaded, d_status->sts());
    if (loaded == YES)
        {
        return (1);
        }
    return (0);
    }


//-h- int ConnectionImpl::isTesterLoaded()  
// 
// Return 1 if a program is loaded on any head of the tester, else returns 0.
//
int ConnectionImpl::isTesterLoaded() 
    {
    BOOL loaded = NO;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    return 0;
        }
    nicif()->is_tester_loaded(loaded, d_status->sts());
    if (loaded == YES)
        {
        return (1);
        }
    return (0);
    }


//-h- int ConnectionImpl::isProgramRunning() 
// 
// 
//
int ConnectionImpl::isProgramRunning() 
{
	cached_state_data::flag f = cached_state_info().data().isProgramRunning();
    if (f.valid) { return f; } // note: cast operator returns int
    BOOL running = NO;
    clearStatus();

    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        return 0;
    }
    nicif()->is_program_running(running, d_status->sts());
    if (running == YES)
    {
        return (1);
    }
    return (0);
}

//-h- int ConnectionImpl::isLedRunning() 
//
//
//
int ConnectionImpl::isLedRunning() 
    {
    BOOL running = NO;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    return 0;
        }
    nicif()->is_led_running(running, d_status->sts());
    if (running == YES)
        {
        return (1);
        }
    return (0);
    }



//-h- int ConnectionImpl::isGemRunning() 
// 
// 
//
int ConnectionImpl::isGemRunning() 
    {
    BOOL running = NO;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    return 0;
        }
    nicif()->is_gem_running(running, d_status->sts());
    if (running == YES)
        {
        return (1);
        }
    return (0);
    }


std::string ConnectionImpl::getBuildVersion() 
    {
    d_testerRevision = "";

    if (d_syntax_check_only) { return (d_testerRevision.data()); }

    WORD dest = DEV_DSPIF;
    WORD cmd = DSP_INQ_BUILD_VERSION;
    unsigned int cmdsts = DSP_OK;

    d_msg.write_msg(socket(), dest, cmd, d_head, cmdsts, d_status->sts());
    if (!ok()) { return (d_testerRevision.data()); }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return (d_testerRevision.data()); }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return (d_testerRevision.data()); }

    COUNT len;
    TEXT buf [MAXPATHLEN];
    TEXT *end = 0;

    d_msg.read(len, d_status->sts());
    if (!ok()) { return (d_testerRevision.data()); }

    d_msg.read(buf, len, d_status->sts());
    if (!ok()) { return (d_testerRevision.data()); }

    d_msg.close_read(d_status->sts());
    if (!ok()) { return (d_testerRevision.data()); }

    d_testerRevision = buf;

    return (d_testerRevision.data());
    }

void ConnectionImpl::updateTesterVersion()
{
    // Version is used to switch up evxa functionality for compatability
    // As of right now, we only care about two different cases:
    // U4.4 and U1709/U1909.
    // U1709/U1909 are similar enough that we don't need to distinguish and
    // U4 is the only older version still in use.
    static std::map<std::string, int> versionStringToNumberMap = {
        { "U2023", 2023},
        { "U1909", 1909 },
        { "U1709", 1709 },
        { "U5", 520 }, 
        { "U4", 440 }  
    };
    static int DefaultVersionNumber = 2023;

    // Find the UnisonRelease.h file

    std::string buildVersion = getBuildVersion();
    size_t atPos = buildVersion.find_first_of('@');
    std::string versionName = buildVersion.substr(0, atPos);
    std::string buildNumber = (atPos != std::string::npos) ? buildVersion.substr(atPos + 1) : "";
    std::string versionFile = LTXC::Cosmos::FileUtil::getReleaseArchPath(versionName, buildNumber, true) + "/unison/ltx/include/UnisonRelease.h";

    // Now parse it and find the release name/number, this should be consistent regardless of the build name
    // U1909 and U1709 have this line: #define UTL_UNISON_VERSION_MAJOR 1909
    // U4.4.5 only has this line: #define UTL_UNISON_RELEASE      "U4.4.5"
    // Prefer the VERSION_MAJOR when it's there, if it's not do string matching on the
    // UTL_UNISON_RELEASE string.
    // 
    s_testerVersionString.clear();
    s_testerVersion = 0;
    s_testerBuildNumber = 0;

    if (!buildNumber.empty())
    {
        std::istringstream buildNumberStream(buildNumber);
        buildNumberStream >> s_testerBuildNumber;
    }
    std::string str;
    std::ifstream versionFileStream(versionFile);
    std::vector<std::string> lines;
    while (std::getline(versionFileStream, str))
        lines.push_back(str);

    if (lines.empty())
        std::cerr << "Warning: ConnectionImpl::updateTesterVersion() failed to read " << versionFile << std::endl;

    // Search the lines of the files for the #defines we are looking for
    for (auto line : lines)
    {
        std::string token;
        std::istringstream lineStream(line);
        lineStream >> token;
        if (token == "#define")
        {
            lineStream >> token;
            if (token == "UTL_UNISON_RELEASE")
                lineStream >> s_testerVersionString;
            else if (token == "UTL_UNISON_VERSION_MAJOR")
                lineStream >> s_testerVersion;
        }
    }
    // If the file didn't have the UTL_UNISON_VERSION_MAJOR define, do a string match
    // on the version string from the UTL_UNISON_RELEASE define
    if (s_testerVersion == 0)
    {
        for (auto version : versionStringToNumberMap)
        {
            if (s_testerVersionString.find(version.first) != std::string::npos)
            {
                s_testerVersion = version.second;
                break;
            }
        }
    }
    // Oops, still haven't identified the release. Print a warning and choose the default.
    // This function isn't called as part of one of the API functions, so EVXA status isn't
    // really an option for error reporting.
    if (s_testerVersion == 0)
    {
        s_testerVersion = DefaultVersionNumber;
        std::cerr << "Warning: Unable to identify Unison Release version that libevxa is connected to. Defaulting to U2023." << std::endl;
    }
    // Tell eal whether we are talking to a 32-bit system (i.e. U4)
    if (d_eal)
        d_eal->set32Bit(s_testerVersion < 1709);

    // Update local environment variables to match what we are talking to
    EVXA::setLtxhome(versionName.c_str(), nullptr, buildNumber.empty() ? nullptr : buildNumber.c_str());
}

// get tester version as an int
int ConnectionImpl::getTesterVersion()
{
    return s_testerVersion;
}

// get tester build number as an int
int ConnectionImpl::getTesterBuildNumberCached()
{
    return s_testerBuildNumber;
}

//-h- const char *ConnectionImpl::getTesterRevision(int getBuildNumber) 
//
//       getBuildNumber - Flag whether or not the build number is
//                        included in the returned string.  Defaults to 0.
//
//  Return a string showing the release, version, revision, and build numbers
//   for the software currently running on the tester.  Upon error, the empty
//   string is returned.
//
const char *ConnectionImpl::getTesterRevision(int ) 
{
    static char testerRevision[80];
    std::string buildVersion = getBuildVersion();

    // getBuildVersion will return revision@buildNumber, so return the text before the @
    buildVersion = buildVersion.substr(0, buildVersion.find_first_of('@'));
    sprintf (testerRevision, buildVersion.c_str(), 80);
    return testerRevision;
}

//-h- const char *ConnectionImpl::getBuildNumber() 
//
//  Return a string showing the buildNumber for the software currently running on the tester
const char *ConnectionImpl::getTesterBuildNumber() 
{
    static char buildNumber[80];
    std::string buildVersion = getBuildVersion();

    // getBuildVersion will return revision@buildNumber, so return the text after the @
    size_t atPos = buildVersion.find_first_of('@');
    if (atPos != std::string::npos)
        buildVersion = buildVersion.substr(atPos + 1);
    else
        buildVersion.clear();
    sprintf (buildNumber, buildVersion.c_str(), 80);
    return buildNumber;
}

//-h- const char *ConnectionImpl::getNicLtxhome() 
//
//  Gets the current value of the Nic LTXHOME
//
const char *ConnectionImpl::getNicLtxhome() 
    {
    char *buf = (char *)0;
    d_nicif->get_nic_ltxhome(buf, d_status->sts());
    d_nicLtxhome = buf;
    delete [] buf;
    return (d_nicLtxhome.data());
    }



//-h- const char *ConnectionImpl::getTcStatus(int head) 
//
//       head      - The head to report.
//
const char *ConnectionImpl::getTcStatus(int head) 
    {
    d_tcStatus = "";

    if (d_syntax_check_only) { return (d_tcStatus); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_TC_STATUS;
    unsigned int cmdsts = DSP_OK;

    d_msg.write_msg (socket(), dest, cmd, head, cmdsts, d_status->sts());
    if (!ok()) { return (d_tcStatus); }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return (d_tcStatus); }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return (d_tcStatus); }

    TC_R_INQ_TC_STS_T stat;

    d_msg.read(&stat, sizeof (TC_R_INQ_TC_STS_T), d_status->sts());
    if (!ok()) { return (d_tcStatus); }

    d_msg.close_read(d_status->sts());
    if (!ok()) { return (d_tcStatus); }

    TEXT buf [MAXPATHLEN];
    sprintf (buf, "Tester:      %s: Head %d\n  Power:     %s\n  \
OS:        %s\n  Running:   %s\n  Debugging: %s\n  Locked:    %s\n",
             d_name.data(), head,
             stat.tc_on ? "Yes" : "No",
             stat.tc_alive ? "Yes" : "No",
             stat.tc_running ? "Yes" : "No",
             stat.debug_session ? "Yes" : "No",
             stat.locked ? "Yes" : "No");

    d_tcStatus = buf;

    return (d_tcStatus);
    }

//-h- TC_STATUS *ConnectionImpl::getTcStatusStruct(int head) 
// 
//       head -
// 
//
TC_STATUS *ConnectionImpl::getTcStatusStruct(int head) 
    {
    if (!d_tcStatusStruct)
        {
        d_tcStatusStruct = new TC_STATUS;
        }
    
    if (d_syntax_check_only) { return (d_tcStatusStruct); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_TC_STATUS;
    unsigned int cmdsts = DSP_OK;

    d_msg.write_msg (socket(), dest, cmd, head, cmdsts, d_status->sts());
    if (!ok()) { return (d_tcStatusStruct); }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return (d_tcStatusStruct); }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return (d_tcStatusStruct); }

    TC_R_INQ_TC_STS_T stat;

    d_msg.read(&stat, sizeof (TC_R_INQ_TC_STS_T), d_status->sts());
    if (!ok()) { return (d_tcStatusStruct); }

    d_msg.close_read(d_status->sts());
    if (!ok()) { return (d_tcStatusStruct); }

    d_tcStatusStruct->power           = stat.tc_on;
    d_tcStatusStruct->os              = stat.tc_alive;
    d_tcStatusStruct->running         = stat.tc_running;
    d_tcStatusStruct->debugging       = stat.debug_session;
    d_tcStatusStruct->locked          = stat.locked;
    d_tcStatusStruct->enable_timeouts = stat.enable_timeouts;
    d_tcStatusStruct->tc_timeout      = stat.tc_timeout;
    d_tcStatusStruct->dbus_timeout    = stat.dbus_timeout;

    return (d_tcStatusStruct);
    }

//-h- int ConnectionImpl::getDigitalHdwBaseline()
//
//
int ConnectionImpl::getDigitalHdwBaseline()
    {
    int baseline = 2; //default digital hardware baseline
    
    if (!socket()) { return (baseline); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_DIGITAL_BASELINE;
    unsigned int cmdsts = DSP_OK;

    d_msg.write_msg (socket(), dest, cmd, 1, cmdsts, d_status->sts());
    if (!ok()) { return (baseline); }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return (baseline); }

    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return (baseline); }

    d_msg.read(&baseline, sizeof (baseline), d_status->sts());
    d_msg.close_read(d_status->sts());

    return (baseline);
    }

//-h- const char *ConnectionImpl::getUserInfo() 
// 
// 
//
const char *ConnectionImpl::getUserInfo() 
{
    char buf[(MAXPATHLEN*5)+5];
    snprintf(buf, sizeof(buf),
            "Program Name:\t%s\nProgram Path:\t%s\nTime Started:\t%s\nUsername:\t%s\nDisplay:\t%s\n",
            getProgramName(), getProgramPath(), getStartTime(), getUserName(), getDisplay());

    d_userInfo = buf;

    return(d_userInfo.data());
}


//-h- const char *ConnectionImpl::getProgramName() 
// 
// 
//
const char *ConnectionImpl::getProgramName() 
{
    clearStatus();
    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        cached_state_info_rw().data().invalidate_all();
        d_programName = "";
        return (d_programName.data());
    }
    cached_state_data::pstr s = cached_state_info().data().getProgramName();
    if (s.valid) { return s; } // cast operator returns const char*

    char *buf = (char *)0;
    nicif()->get_program_name(buf, d_status->sts());
    d_programName = buf;
    cached_state_info_rw().data().setProgramName(buf);
    delete [] buf;
    return (d_programName.data());
}


//-h- const char *ConnectionImpl::getProgramPath() 
// 
// 
//
const char *ConnectionImpl::getProgramPath() 
{

    clearStatus();
    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        cached_state_info_rw().data().invalidate_all();
        d_programPath = "";
        return (d_programPath.data());
    }
    cached_state_data::pstr s = cached_state_info().data().getProgramPath();
    if (s.valid) { return s; }

    char *buf = (char *)0;
    nicif()->get_program_path(buf, d_status->sts());
    d_programPath = buf;
    cached_state_info_rw().data().setProgramPath(buf);
    delete [] buf;    
    return (d_programPath.data());
}


//-h- const char *ConnectionImpl::setProgramPath() 
// 
// 
//
EVXAStatus ConnectionImpl::setProgramPath(const char *path) 
{
    if ((path != NULL) &&(path[0] != '\0')) {
	cached_state_info_rw().data().setProgramPath(path);
	d_status->set(EVXA::OK, "Good Status\n");
    }
    else {
	d_status->set(EVXA::BAD_STATUS, "programPath is not valid\n");
    }
    return (getStatus());
}


//-h- const char *ConnectionImpl::getUserName() 
// 
// 
//
const char *ConnectionImpl::getUserName() 
{
    clearStatus();
    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        cached_state_info_rw().data().invalidate_all();
        d_userName = "";
        return (d_userName.data());
    }
    cached_state_data::pstr s = cached_state_info().data().getUserName();
    if (s.valid) { return s; }

    char *buf = (char *)0;
    nicif()->get_user_name(buf, d_status->sts());
    d_userName = buf;
    cached_state_info_rw().data().setUserName(buf);
    delete [] buf;
    return (d_userName.data());
}


//-h- const char *ConnectionImpl::getUserId() 
// 
// 
//
const char *ConnectionImpl::getUserId() 
{
    char buf[MAXPATHLEN];
    int id = 0;
    clearStatus();

    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        d_userId = "0";
        return (d_userId.data());
    }
    nicif()->get_user_id(id, d_status->sts());
    sprintf(buf, "%d", id);
    d_userId = buf;
    return (d_userId.data());
}


//-h- const int ConnectionImpl::get_TesterHostId() 
// 
// 
//
const long ConnectionImpl::get_TesterHostId() 
    {
    long host_id = 0;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    return 0;
        }
    nicif()->get_tester_host_id(host_id, d_status->sts());
    return (host_id);
    }


//-h- const char *ConnectionImpl::getStartTime() 
// 
// 
//
const char *ConnectionImpl::getStartTime() 
    {

    char *buf = (char *)0;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    d_startTime = "";   
    return (d_startTime.data());
        }
    nicif()->get_start_time(buf, d_status->sts());
    d_startTime = buf;
    delete [] buf;
    return (d_startTime.data());
    }


//-h- const char *ConnectionImpl::getDisplay() 
// 
// 
//
const char *ConnectionImpl::getDisplay() 
    {
    char *buf = (char *)0;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    d_display = "";
    return (d_display.data());
    }
    nicif()->get_display(buf, d_status->sts());
    d_display = buf;
    delete [] buf;
    return (d_display.data());
    }


//-h- EVXAStatus ConnectionImpl::restartTester(const char *options,
//                                             const char *logFile) 
// 
//       *options -
//       *logFile -
// 
//
EVXAStatus ConnectionImpl::restartTester(const char *options,
                                         const char *logFile)
    {
    //yux:
    clearStatus();

	const char *found = strstr(options, "-k");

	if (EVXA::restartTester(d_name.data() ,options, logFile) != EVXA::OK)
		{
		d_status->set(EVXA::getStatus(), EVXA::getStatusBuffer());
		return (EVXA::getStatus());
		}
    
    //amargary 19 Aug 2010
    //no reconnect should be performed in case if we are 
    //terminating tester processes
    if (found != NULL) 
        {
        return (EVXA::OK);
        }
  
    // Now reconnect to the tester.
    if (reconnect(20, 5) != EVXA::OK)
        {
        return (getStatus());
        }

    return (getStatus());
    }


//-h- EVXAStatus ConnectionImpl::lockFile(int fd, const char *filename) 
// 
//       fd        -
//       *filename -
// 
//
EVXAStatus ConnectionImpl::lockFile(int fd, const char *filename)
    {
    int status;

    //yux
    clearStatus();
    fprintf(stderr, "Attempting to lock file %s...\n", filename);
    lseek(fd, 0L, SEEK_SET);
    if ((status = lockf(fd, F_TLOCK, 0L)) == -1)
        {
        d_status->set(EVXA::LOCKF_FAILED,
                      "Could not lock file %s\n",
                      filename);
        return (getStatus());
        //sprintf(buffer, "Lock could not be acquired on \"%s\" - ", filename);
        //write(fd, buffer, strlen(buffer));
        //perror(buffer);
        }
    
    return (getStatus());
    }


//-h- int ConnectionImpl::storeNotificationSocket(SOCK_IPC *notificationSocket) 
// 
//       *notificationSocket -
// 
//
int ConnectionImpl::holdNotificationSocket(SOCK_IPC *notificationSocket)
    {
    int i;
    for (i=0; s_notificationSocket[i]; i++);

    if ((i+1) >= OPEN_MAX)
        {
        return (-1);
        }
    
    s_notificationSocket[i] = notificationSocket;
    s_notificationSocketCount++;

    return (i);
    }


//-h- int ConnectionImpl::holdCmdNotificationSocket(SOCK_IPC *notificationSocket) 
// 
//       *notificationSocket -
// 
//
int ConnectionImpl::holdCmdNotificationSocket(SOCK_IPC *notificationSocket)
    {
    int i;
    for (i=0; c_notificationSocket[i]; i++);

    if ((i+1) >= OPEN_MAX)
        {
        return (-1);
        }
    
    c_notificationSocket[i] = notificationSocket;
    c_notificationSocketCount++;

    return (i);
    }


//-h- void ConnectionImpl::dropNotificationSocket(int index) 
// 
//       index -
// 
//
void ConnectionImpl::dropNotificationSocket(int index)
    {
    s_notificationSocket[index] = 0;
    s_notificationSocketCount--;

    return;
    }


//-h- void ConnectionImpl::dropCmdNotificationSocket(int index) 
// 
//       index -
// 
//
void ConnectionImpl::dropCmdNotificationSocket(int index)
    {
    c_notificationSocket[index] = 0;
    c_notificationSocketCount--;

    return;
    }


//-h- EVXAStatus ConnectionImpl::setOperationMode(EVX_OPERATION_MODE mode) 
// 
//       mode -
// 
//
EVXAStatus ConnectionImpl::setOperationMode(EVX_OPERATION_MODE mode)
    {
    //yux
    clearStatus();
    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    return (getStatus());
        }
    nicif()->set_operation_mode(mode, d_status->sts());
    return (getStatus());
    }


//-h- EVXAStatus ConnectionImpl::executeCmd(unsigned short dest, unsigned short cmd)
//
//       dest - Destination of the command.
//       cmd  - Command to be sent.
//
//
EVXAStatus ConnectionImpl::executeCmd(unsigned short dest, unsigned short cmd)
    {
    //yux
    clearStatus();
    if (d_syntax_check_only) { return (getStatus()); }

    
    d_msg.write_msg(socket(), dest, cmd, d_head, DSP_OK, d_status->sts());
    if (!ok()) { return (getStatus()); }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return (getStatus()); }

    //the following must be read_reply() to handle errors - shah
    d_msg.read_reply((cmd+1), d_status->sts());
    if (!ok()) { return (getStatus()); }

    d_msg.close_read(d_status->sts());
    if (!ok()) { return (getStatus()); }

    return (getStatus());
    }


//-h- EVXAStatus ConnectionImpl::sendCmd(unsigned short dest,
//                                       unsigned short cmd,
//                                       unsigned int cmdsts,
//                                       void *data, int datalen, int verbose) 
// 
//       dest    - destination for the command
//       cmd     - command itself
//       cmdsts  - status to be sent with the command
//       *data   - pointer to any data
//       datalen - length of the data
//       verbose - if 1 the message buffers will be formated to stderr
//
//  Send an arbitray command to any NIC process destination.  This call is
//  meant for internal LTX use only!!  Misuse of this command WILL lead to
//  DISATROUS results.
//
EVXAStatus ConnectionImpl::sendCmd(unsigned short dest, unsigned short cmd, 
                                   unsigned int cmdsts, void *data,
                                   int datalen, int verbose)
    {
    F_STRM strm_stderr = stderr;

    //yux
    clearStatus();
    d_msg.write_msg(socket(), dest, cmd, d_head, cmdsts, d_status->sts());
    if (!ok()) { return (getStatus()); }

    // If the caller indicated verbose, just assume that she wants it to
    //  stderr!  This is actually a cop-out, but until someone who uses this
    //  routine (besides cex) wants otherwise, we'll just leave it like this.
    if (verbose)
        {
        fprintf(stderr, "\nCommand:\n");
        d_msg.format_write(&strm_stderr);
        }

    if (datalen)
        {
        d_msg.write(data, datalen, d_status->sts());
        if (!ok()) { return (getStatus()); }
        }

    d_msg.close_write(d_status->sts());
    if (!ok()) { return (getStatus()); }

    // If they asked for verbose, reset it to not verbose.
    if (verbose)
        {
        d_msg.format_write ( NULL );
        }

    // Read the reply if necessary, if verbose output the information
    if (!(cmd & NO_REPLY_NEEDED))
        {
        if (verbose)
            {
            fprintf (stderr, "\nReply:\n");
            d_msg.format_read(&strm_stderr);
            }

        d_msg.read_reply_msg((cmd+1), cmdsts, d_status->sts());
        if (!ok()) { return (getStatus()); }

        d_msg.close_read(d_status->sts());
        if (!ok()) { return (getStatus()); }

        d_msg.format_read(NULL);
        }
    
    return (getStatus());
    }


//-h- int ConnectionImpl::ok() 
//
//
//
int ConnectionImpl::ok()
    {
    connectionStatus();
    return (d_status->ok());
    }


//-h- EVXAStatus ConnectionImpl::getStatus() 
//
//
//
EVXAStatus ConnectionImpl::getStatus()
    {
        connectionStatus();
        return (d_status->code());
    }


//-h- const char *ConnectionImpl::getStatusBuffer() 
//
//
//
const char *ConnectionImpl::getStatusBuffer()
    {
    connectionStatus();
    return (d_status->buffer());
    }


//-h- void ConnectionImpl::connectionStatus()
//
//
//
void ConnectionImpl::connectionStatus()
    {
    if (d_status->code() != EVXA::OK)
        {
        if (d_status->code() == EVXA::CONNECTION_RESET)
            {
            // If you are already attempting a reconnect, don't recurse.
            if (d_inReconnect)
                {
                return;
                }
            else
                {
                // This is a guess.
                EVXAStatus status = reconnect(4, 2);
                if (status == EVXA::CONNECTION_RESET)
                    {
                    d_status->set(EVXA::RECONNECT_FAILED,
                                  "Connection to tester %s lost.  Automatic reconnect attempt failed.",
                                  d_name.data());
                    }
                }
            }
        }

    return;
    }


//-h- EVXAStatus ConnectionImpl::clearStatus()
//
//
//
EVXAStatus ConnectionImpl::clearStatus()
    {
    d_status->clear();
    return (d_status->code());
    }


//-h- void ConnectionImpl::printer(char *printer) 
// 
//       *printer -
// 
//
void ConnectionImpl::printer(char *printer)
    {
    ta_printer(printer);
    return;
    }


//-h- void ConnectionImpl::statusCmdf(CMDF_STATUS *status) 
// 
//       *status -
// 
//
void ConnectionImpl::statusCmdf(CMDF_STATUS *status)
    {
    ta_status_cmdf(status);
    return;
    }


//-h- void ConnectionImpl::statusDebug(DEBUG_STATUS *status) 
// 
//       *status -
// 
//
void ConnectionImpl::statusDebug(DEBUG_STATUS *status)
    {
    ta_status_debug(status);
    return;
    }


//-h- void ConnectionImpl::statusPrinter(PRINTER_STATUS *status) 
// 
//       *status -
// 
//
void ConnectionImpl::statusPrinter(PRINTER_STATUS *status)
    {
    ta_status_printer(status);
    return;
    }


//-h- void ConnectionImpl::setTimeout(int time) 
// 
//       time -
// 
//
void ConnectionImpl::setTimeout(int time)
    {
    ta_set_timeout(time);
    return;
    }

