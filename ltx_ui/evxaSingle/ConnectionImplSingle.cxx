//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// ConnectionImplSingle.cxx  --  Private implementation of a tester connection,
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

#include "ConnectionImplSingle.hxx"
#include "mtplib/evxio_client.hxx"
#include "EVXAInternalStatusSingle.hxx"

#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/param.h>
#include <pwd.h>

#include "include/files.h"

#include "include/dsp_cmds.h"
#include "include/tc_cmds.h"
#include "include/tcif_cmds.h"
#include "../evxa/cached_state_info.hxx"

using namespace cached_state;


#define TA_DBG_INFO_NONE          0x0000 /* No debug information will be output */
#define TA_DBG_INFO_CONNECT_ALLOW 0x0001 /* Gives details of request to allow connection*/
#define TA_DBG_INFO_TESTER_EVENTS 0x0002 /* Details of incoming tester events printed   */
#define TA_DBG_INFO_CONVERT_STS   0x0004 /* Details of STS to status conversion         */
#define TA_DBG_INFO_IPC_MSGS      0x0010 /* incoming and outgoing IPC msgs printed      */
#define TA_DBG_INFO_ALL           0x0017 /* All available debug info will be output     */

/*
SOCK_IPC *ConnectionImplSingle::s_socket[] = { 0, 0, 0 };
SOCK_IPC *ConnectionImplSingle::saved_socket[] = {0, 0, 0 };
int ConnectionImplSingle::s_connectionCount[] = { 0, 0, 0 };
// Size of OPEN_MAX (64).
SOCK_IPC *ConnectionImplSingle::s_notificationSocket[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
int ConnectionImplSingle::s_notificationSocketCount = 0;

const char *ConnectionImplSingle::s_defaultLogFile = "/dev/console";
*/

//-h- ConnectionImplSingle::ConnectionImplSingle(const char *testerName, int head, int timeout)
//
//       *testerName - The tester to connect to.
//       timeout     - The number of seconds after which a connection
//                     attempt should timeout.
//       head        - The head to connect to (defaults to NO_HEAD).
//
//  Initialize the object and create the connection to the tester.
//
ConnectionImplSingle::ConnectionImplSingle(const char *testerName, int timeout, int head)
    : d_name(testerName),
      d_timeout(timeout),
      d_head(head),
      d_nicif(0),
      d_evxioClient(0),
      d_eal(0),
      d_status(new EVXAInternalStatusSingle),
      d_msg(),
      d_debugOutput(0),
      d_syntax_check_only(0),
      d_inReconnect(0),
      m_Id(-1)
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
            fprintf(stderr, "The value of testerName in ConnectionImplSingle.cxx is NULL\n");

        if (head > 0 && head <= 2)
            {
            if (!getenv("HEAD"))
                {
                static char Head_Env[12];
                sprintf(Head_Env, "HEAD=%d", head);
                putenv(Head_Env);
                }
            }
        else if (head == NO_HEAD)
            {;}
        else
            fprintf(stderr, "Warning: invalid head number (head = %d) specified to ConnectionImplSingle constructor!\n", head);
        
    init();
    }


//-h- ConnectionImplSingle::ConnectionImplSingle(const ConnectionImplSingle& cxn, int timeout,
//                                   int head)
//
//       cxn     - The ConnectionImplSingle to copy from.
//       timeout - The timeout to use.
//       head    - The head to use.
//
//
ConnectionImplSingle::ConnectionImplSingle(const ConnectionImplSingle& cxn, int timeout,
                               int head)
    : d_name(cxn.d_name),
      d_timeout(timeout),
      d_head(head),
      d_nicif(0),
      d_evxioClient(0),
      d_eal(0),
      d_status(new EVXAInternalStatusSingle),
      d_msg(),
      d_debugOutput(0),
      d_syntax_check_only(cxn.d_syntax_check_only),
      d_inReconnect(0),
      m_Id(cxn.m_Id)
    {
    init();
    }


//-h- ConnectionImplSingle::ConnectionImplSingle(const ConnectionImplSingle& cxn)
//
//       cxn - The ConnectionImplSingle to copy from.
//
//
ConnectionImplSingle::ConnectionImplSingle(const ConnectionImplSingle& cxn)
    : d_name(cxn.d_name),
      d_timeout(cxn.d_timeout),
      d_head(cxn.d_head),
      d_nicif(0),
      d_evxioClient(0),
      d_eal(0),
      d_status(new EVXAInternalStatusSingle),
      d_msg(),
      d_debugOutput(0),
      d_syntax_check_only(cxn.d_syntax_check_only),
      d_inReconnect(0),
      m_Id(cxn.m_Id)
    {
    init();
    }


//-h- ConnectionImplSingle::init() 
// 
// 
//
void ConnectionImplSingle::init()
    {
    memset(s_socket, '\0', sizeof(s_socket));
    memset(saved_socket, '\0', sizeof(saved_socket));
    memset(s_connectionCount, '\0', sizeof(s_connectionCount));
    // Size of OPEN_MAX (64).
    memset(s_notificationSocket, '\0', sizeof(s_notificationSocket));
    s_notificationSocketCount = 0;
    
    s_defaultLogFile = "/dev/console";

    //yux: intialize d_tcStatusStruct to NULL
    d_tcStatusStruct = NULL;
   
    // If something goes wrong while setting up the environment, don't
    // bother to connect.
    if (EVXASingle::initEnv() != EVXA::OK)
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
    
    return;
    }

//-h- ConnectionImplSingle::~ConnectionImplSingle()
//
//
ConnectionImplSingle::~ConnectionImplSingle()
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


//-h- EVXAStatus ConnectionImplSingle::doConnect()
//
//
//
EVXAStatus ConnectionImplSingle::doConnect()
    {
    // Copy the tester name into an array for use with later code.
    char testerName[MAXNAMELEN];
    strcpy(testerName, d_name.data());

    // LTXun20893 - We should have a tester here, if it's not, check again...
    if(strcmp(testerName, "") == 0)
      strncpy(testerName, getenv("LTX_TESTER"), MAXNAMELEN);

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

        strncpy(testerPath, ltx, MAXPATHLEN);
        strncat(testerPath, "/testers/", MAXPATHLEN);
        strncat(testerPath, testerName, MAXPATHLEN);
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
    /*else
        {
        //in PMOS, it is required that only the one started the tester can use it,
        //so we check the service owner against this process owner
        TEXT service_file[PATH_MAX] = "";
        sprintf(service_file, "%s/ports/%s", testerPath, get_service_name(eDspif));
        //dummy_sock.get_service_filename(service_file, testerName, eDspif); //this is a private func
        struct stat sfstat;
        stat((const char *)service_file, &sfstat);
        if (sfstat.st_uid != getuid()) //not the same user
            {
            struct passwd *upass = getpwuid(sfstat.st_uid);
            d_status->set(EVXA::CONNECT_NOT_ALLOW,
                          "The current running tester '%s' was started by a different user '%s',"
                          " you can not use it!", testerName, upass ? upass->pw_name : "unknown");
            return (getStatus());
            }
        }*/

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

    // Set an infinite timeout for the entire connection.
    socket()->set_read_timeout(-1);

    // Ask if we are allowed to connect as far as the NIC is concerned.
    // It is possible that if the NIC says it's OK we still won't want to
    // connect because WE know that there is an incompatibility.
    DSP_R_ALLOW_CONNECT_T allow;
    memset(&allow, 0, sizeof(allow));
    allow.requestor_version = ALLOW_CONNECT_VERSION;

    EVXA_ULONG cmdsts = DSP_OK;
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

    return (getStatus());
    }


//-h- EVXAStatus reconnect(int numTrys, int interval)
//
//       numTrys  - Number of reconnections to attempt.
//       interval - Number of seconds to wait between attempts.
//
//
EVXAStatus ConnectionImplSingle::reconnect(int numTrys, int interval)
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


//-h- int ConnectionImplSingle::isTesterReady() 
// 
//       head -
// 
//
int ConnectionImplSingle::isTesterReady() 
    {
    BOOL tester_ready = NO;
    clearStatus();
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


//-h- int ConnectionImplSingle::isHeadPowered(int head)  
// 
//       head - The head to check.
// 
//
int ConnectionImplSingle::isHeadPowered(int head)
    {
    if (d_syntax_check_only) { return (0); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_TC_STATUS;
    EVXA_ULONG cmdsts = DSP_OK;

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

//-h- int ConnectionImplSingle::does_scm_support_iu(int head, char *iu_name)  
// 
//       head - The head to check.
// 
//
int ConnectionImplSingle::does_scm_support_iu(int head, char *iu_name)
    {
    if (d_syntax_check_only) { return (0); }                          
    WORD dest = DEV_TCIF;
    WORD cmd = TC_SCM_EVXA;
    EVXA_ULONG cmdsts = DSP_OK;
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

//-h- int ConnectionImplSingle::isProgramLoaded()  
// 
// Return 1 if program is loaded on the current head, else return 0.
// (Use isTesterLoaded() to check all heads for loaded programs)
//
int ConnectionImplSingle::isProgramLoaded() 
{
    cached_state_data::flag f = cached_state_info(m_Id).data().isProgramLoaded();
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

#ifdef UNUSED_CADENCE
//-h- int ConnectionImplSingle::isCadenceLoaded() 
// 
// 
//
int ConnectionImplSingle::isCadenceLoaded()
    {
    BOOL loaded = NO;
    clearStatus();

    if (nicif() == NULL)
        {
    d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
    return 0;
        }
    nicif()->is_cadence_loaded(loaded, d_status->sts());
    if (loaded == YES)
        {
        return (1);
        }
    return (0);
    }
#endif // UNUSED_CADENCE

//-h- int ConnectionImplSingle::isEnvisionLoaded() 
// 
// 
//
int ConnectionImplSingle::isEnvisionLoaded() 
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


//-h- int ConnectionImplSingle::isTesterLoaded()  
// 
// Return 1 if a program is loaded on any head of the tester, else returns 0.
//
int ConnectionImplSingle::isTesterLoaded() 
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


//-h- int ConnectionImplSingle::isProgramRunning() 
// 
// 
//
int ConnectionImplSingle::isProgramRunning() 
{
    cached_state_data::flag f = cached_state_info(m_Id).data().isProgramRunning();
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

//-h- int ConnectionImplSingle::isLedRunning() 
//
//
//
int ConnectionImplSingle::isLedRunning() 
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



//-h- int ConnectionImplSingle::isGemRunning() 
// 
// 
//
int ConnectionImplSingle::isGemRunning() 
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


std::string ConnectionImplSingle::getBuildVersion() 
    {
    d_testerRevision = "";

    if (d_syntax_check_only) { return (d_testerRevision.data()); }

    WORD dest = DEV_DSPIF;
    WORD cmd = DSP_INQ_BUILD_VERSION;
    EVXA_ULONG cmdsts = DSP_OK;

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

//-h- const char *ConnectionImplSingle::getTesterRevision(int getBuildNumber) 
//
//       getBuildNumber - Flag whether or not the build number is
//                        included in the returned string.  Defaults to 0.
//
//  Return a string showing the release, version, revision, and build numbers
//   for the software currently running on the tester.  Upon error, the empty
//   string is returned.
//
const char *ConnectionImplSingle::getTesterRevision(int ) 
{
    static char testerRevision[80];
    std::string buildVersion = getBuildVersion();

    // getBuildVersion will return revision@buildNumber, so return the text before the @
    buildVersion = buildVersion.substr(0, buildVersion.find_first_of('@'));
    sprintf (testerRevision, buildVersion.c_str(), 80);
    return testerRevision;
}

//-h- const char *ConnectionImplSingle::getBuildNumber() 
//
//  Return a string showing the buildNumber for the software currently running on the tester
const char *ConnectionImplSingle::getTesterBuildNumber()
{
    static char buildNumber[80];
    std::string buildVersion = getBuildVersion();

    // getBuildVersion will return revision@buildNumber, so return the text after the @
    buildVersion = buildVersion.substr(buildVersion.find_first_of('@') + 1);
    sprintf (buildNumber, buildVersion.c_str(), 80);
    return buildNumber;
}

//-h- const char *ConnectionImplSingle::getTcStatus(int head) 
//
//       head      - The head to report.
//
const char *ConnectionImplSingle::getTcStatus(int head) 
    {
    d_tcStatus = "";

    if (d_syntax_check_only) { return (d_tcStatus); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_TC_STATUS;
    EVXA_ULONG cmdsts = DSP_OK;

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

//-h- TC_STATUS *ConnectionImplSingle::getTcStatusStruct(int head) 
// 
//       head -
// 
//
TC_STATUS *ConnectionImplSingle::getTcStatusStruct(int head) 
    {
    if (!d_tcStatusStruct)
        {
        d_tcStatusStruct = new TC_STATUS;
        }
    
    if (d_syntax_check_only) { return (d_tcStatusStruct); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_TC_STATUS;
    EVXA_ULONG cmdsts = DSP_OK;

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

//-h- int ConnectionImplSingle::getDigitalHdwBaseline()
//
//
int ConnectionImplSingle::getDigitalHdwBaseline()
    {
    int baseline = 2; //default digital hardware baseline
    
    if (!socket()) { return (baseline); }

    WORD dest = DEV_TCIF;
    WORD cmd = TC_INQ_DIGITAL_BASELINE;
    EVXA_ULONG cmdsts = DSP_OK;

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

//-h- const char *ConnectionImplSingle::getUserInfo() 
// 
// 
//
const char *ConnectionImplSingle::getUserInfo() 
{
    char buf[(MAXPATHLEN*5)+5];
    snprintf(buf, sizeof(buf),
            "Program Name:\t%s\nProgram Path:\t%s\nTime Started:\t%s\nUsername:\t%s\nDisplay:\t%s\n",
            getProgramName(), getProgramPath(), getStartTime(), getUserName(), getDisplay());

    d_userInfo = buf;

    return(d_userInfo.data());
}


//-h- const char *ConnectionImplSingle::getProgramName() 
// 
// 
//
const char *ConnectionImplSingle::getProgramName() 
{
    clearStatus();
    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        cached_state_info_rw(m_Id).data().invalidate_all();
        d_programName = "";
        return (d_programName.data());
    }
    cached_state_data::pstr s = cached_state_info(m_Id).data().getProgramName();
    if (s.valid) { return s; } // cast operator returns const char*

    char *buf = (char *)0;
    nicif()->get_program_name(buf, d_status->sts());
    d_programName = buf;
    cached_state_info_rw(m_Id).data().setProgramName(buf);
    delete [] buf;
    return (d_programName.data());
}


//-h- const char *ConnectionImplSingle::getProgramPath() 
// 
// 
//
const char *ConnectionImplSingle::getProgramPath() 
{
    clearStatus();
    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        cached_state_info_rw(m_Id).data().invalidate_all();

        d_programPath = "";
        return (d_programPath.data());
    }
    cached_state_data::pstr s = cached_state_info(m_Id).data().getProgramPath();
    if (s.valid) { return s; }
    char *buf = (char *)0;
    nicif()->get_program_path(buf, d_status->sts());
    d_programPath = buf;
    cached_state_info_rw(m_Id).data().setProgramPath(buf);
    delete [] buf;    
    return (d_programPath.data());
}


//-h- const char *ConnectionImplSingle::setProgramPath() 
// 
// 
//
EVXAStatus ConnectionImplSingle::setProgramPath(const char *path) 
{
    if ((path != NULL) &&(path[0] != '\0')) {
    cached_state_info_rw(m_Id).data().setProgramPath(path);
	d_status->set(EVXA::OK, "Good Status\n");
    }
    else {
	d_status->set(EVXA::BAD_STATUS, "programPath is not valid\n");
    }
    return (getStatus());
}


//-h- const char *ConnectionImplSingle::getUserName() 
// 
// 
//
const char *ConnectionImplSingle::getUserName() 
{
    clearStatus();
    if (nicif() == NULL)
    {
        d_status->set(EVXA::NO_NICIF, "NICIF does not exist.\n");
        cached_state_info_rw(m_Id).data().invalidate_all();

        d_userName = "";
        return (d_userName.data());
    }
    cached_state_data::pstr s = cached_state_info(m_Id).data().getUserName();
    if (s.valid) { return s; }
    char *buf = (char *)0;
    nicif()->get_user_name(buf, d_status->sts());
    d_userName = buf;
    cached_state_info_rw(m_Id).data().setUserName(buf);
    delete [] buf;
    return (d_userName.data());
}


//-h- const char *ConnectionImplSingle::getUserId() 
// 
// 
//
const char *ConnectionImplSingle::getUserId() 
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


//-h- const char *ConnectionImplSingle::getStartTime() 
// 
// 
//
const char *ConnectionImplSingle::getStartTime() 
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


//-h- const char *ConnectionImplSingle::getDisplay() 
// 
// 
//
const char *ConnectionImplSingle::getDisplay() 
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


//-h- int ConnectionImplSingle::storeNotificationSocket(SOCK_IPC *notificationSocket) 
// 
//       *notificationSocket -
// 
//
int ConnectionImplSingle::holdNotificationSocket(SOCK_IPC *notificationSocket)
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


//-h- void ConnectionImplSingle::dropNotificationSocket(int index) 
// 
//       index -
// 
//
void ConnectionImplSingle::dropNotificationSocket(int index)
    {
    s_notificationSocket[index] = 0;
    s_notificationSocketCount--;

    return;
    }


//-h- EVXAStatus ConnectionImplSingle::setOperationMode(EVX_OPERATION_MODE mode) 
// 
//       mode -
// 
//
EVXAStatus ConnectionImplSingle::setOperationMode(EVX_OPERATION_MODE mode)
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


//-h- EVXAStatus ConnectionImplSingle::executeCmd(unsigned short dest, unsigned short cmd)
//
//       dest - Destination of the command.
//       cmd  - Command to be sent.
//
//
EVXAStatus ConnectionImplSingle::executeCmd(unsigned short dest, unsigned short cmd)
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


//-h- EVXAStatus ConnectionImplSingle::sendCmd(unsigned short dest,
//                                       unsigned short cmd,
//                                       unsigned long cmdsts,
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
EVXAStatus ConnectionImplSingle::sendCmd(unsigned short dest, unsigned short cmd, 
                                   EVXA_ULONG cmdsts, void *data,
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

        unsigned int cmdsts_uint = 0;
        d_msg.read_reply_msg((cmd+1), cmdsts_uint, d_status->sts());
        cmdsts = cmdsts_uint;
        if (!ok()) { return (getStatus()); }

        d_msg.close_read(d_status->sts());
        if (!ok()) { return (getStatus()); }

        d_msg.format_read(NULL);
        }
    
    return (getStatus());
    }


//-h- int ConnectionImplSingle::ok() 
//
//
//
int ConnectionImplSingle::ok()
    {
    connectionStatus();
    return (d_status->ok());
    }


//-h- EVXAStatus ConnectionImplSingle::getStatus() 
//
//
//
EVXAStatus ConnectionImplSingle::getStatus()
    {
    connectionStatus();
    return (d_status->code());
    }


//-h- const char *ConnectionImplSingle::getStatusBuffer() 
//
//
//
const char *ConnectionImplSingle::getStatusBuffer()
    {
    connectionStatus();
    return (d_status->buffer());
    }


//-h- void ConnectionImplSingle::connectionStatus()
//
//
//
void ConnectionImplSingle::connectionStatus()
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


//-h- EVXAStatus ConnectionImplSingle::clearStatus()
//
//
//
EVXAStatus ConnectionImplSingle::clearStatus()
    {
    d_status->clear();
    return (d_status->code());
    }


//-h- void ConnectionImplSingle::printer(char *printer) 
// 
//       *printer -
// 
//
void ConnectionImplSingle::printer(char *printer)
    {
    ta_printer(printer);
    return;
    }


//-h- void ConnectionImplSingle::statusCmdf(CMDF_STATUS *status) 
// 
//       *status -
// 
//
void ConnectionImplSingle::statusCmdf(CMDF_STATUS *status)
    {
    ta_status_cmdf(status);
    return;
    }


//-h- void ConnectionImplSingle::statusDebug(DEBUG_STATUS *status) 
// 
//       *status -
// 
//
void ConnectionImplSingle::statusDebug(DEBUG_STATUS *status)
    {
    ta_status_debug(status);
    return;
    }


//-h- void ConnectionImplSingle::statusPrinter(PRINTER_STATUS *status) 
// 
//       *status -
// 
//
void ConnectionImplSingle::statusPrinter(PRINTER_STATUS *status)
    {
    ta_status_printer(status);
    return;
    }


//-h- void ConnectionImplSingle::setTimeout(int time) 
// 
//       time -
// 
//
void ConnectionImplSingle::setTimeout(int time)
    {
    ta_set_timeout(time);
    return;
    }

void ConnectionImplSingle::setModuleId(int ID)
{
    m_Id = ID;
    cached_state_info_ima::createCacheState(m_Id);
}


