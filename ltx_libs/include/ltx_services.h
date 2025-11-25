/*
 *	LTXService is an enumerated type that specifies the name of an LTX service
 *  (i.e. a server). These are essentially the mailboxes that once existed for
 *  the NIC.
 *
 * Revision History
 * ~~~~~~~~~~~~~~~~
 * 02-10-29    yux      Added eEvTC_main service for the main thread server
 * 02-04-15    yux      Removed tcif related service, changed eTc to eEvTc
 * 00-10-20    duan     LTXun13243: Converted Ev_exec back to internet
 * 00-03-09    jhj      LTXun09436: Converted remaining applicable internet
 *                      sockets to Unix sockets.  Changed default for newly
 *                      created sockets to Unix.  Added eTcifLed service.
 * 99-12-15    jhj      LTXun07690: Added simple class to handle passing
 *                      multiple LTX services as a single argument.
 * 99-12-08    jhj      LTXun07690: Changed eDlogNicif, eEvxioNicif, eTcif,
 *                      eTm, and eDlogTcif to Unix sockets.
 * 99-12-02    jhj      LTXun07690: Added definition of new TC<-->EV_EXEC
 *                      communication path.
 * 99-12-01    jhj      LTXun07690: Upgrade to handle Unix or internet sockets.
 *                      Relocated get_service_name() from SOCK_IPC, since
 *                      a SOCK_IPC object is not required to translate an LTX
 *                      service to a name.  Added get_service_domain() to
 *                      provide a map from LTX services to the desired
 *                      communication domain.
 * 98-03-24    jrm      Added eEvxio(Debug), eFileio(Debug), eEvxioNicif, and
 *                      eEvexecout services.
 * 97-04-29    ero      SPR 9763: Added eSkillNicif for new SkillGateWay service.
 * 96-04-26    bnk      Added ePifTcif, ePifNicif, ePifTcifDebug, ePifNicifDebug,
 *                      ePifGpib for new PIF NIC process.
 * 02-27-95    dano     Added aliases for dspif services.
 * 04-25-94    bkd      Added eTm enum for specifying TC-TM connection service.
 * 02-10-94    alski    Removed the obsolete netvar stuff. Gave the enums a
 *                      known value to guarantee cross platform compliance.
 *                      Added the debug sockets for the services.
 */

/*
 * NOTE: these values should remain consistent such that older revs can work
 *       properly with newer ones.
 *
 * NOTE: Contrary to what you would expect, most of these names specify the 
 *       name of the CLIENT in a given client-server connection:  i.e.:  eTc 
 *       specifies the service provided by the TCIF, that the TC connects to.  
 *       eTcif specifes the NICIF service that the TCIF connects to.
 */

#ifndef LTX_SERVICES_H
#define LTX_SERVICES_H

#include <sys/types.h>
#include <sys/socket.h>

#ifdef LINUX
typedef short index_t;
#else
#endif

#include "include/sts.hxx"

typedef enum
{
    NO_LTX_SERVICE        = 0,
    FIRST_LTX_SERVICE     = 1,
    eDev                  = 1,    eEvxio             = 1,
    eDevDebug             = 2,/* unused service? */
	
    eDevif                = 3,    eEvxioNicif        = 3,
    eDevifDebug           = 4,    eEvxioDebug        = 4,
	
    eDlogDspif            = 5,    eDlogNicif         = 5,
    eDlogDspifDebug       = 6,    eDlogNicifDebug    = 6,
	
    eDlogServerHead1      = 7,
    eDlogServerHead1Debug = 8,
		
    eDlogTcif             = 9,
    eDlogTcifDebug        = 10,
	
    eDspif                = 11,   eNicif             = 11,
    eDspifDebug           = 12,   eNicifDebug        = 12,
	
    eMonit                = 13,
    eMonitDebug           = 14,
	
    eTc                   = 15,   /* new EvTC execution thread connection to nicif*/
    eTcDebug              = 16,

    eTcif                 = 17, /* evtc main thread connection to nicif */
    eTcifDebug            = 18,
    
    eTm                   = 19,

    ePifTcif              = 20,
    ePifTcifDebug         = 21,

    ePifNicif             = 22,
    ePifNicifDebug        = 23,

    ePifGpib              = 24,

    eSkillNicif           = 25,

    eEv_execOT_1          = 26,
    eForeman              = 27,
    eCadence_h1           = 28, /* "Led Server" for head 1 Debugger */
    eTcifEv_exec_h1       = 29,
    eEnvif_1              = 30,
        
    eEvexecout            = 31,
    /* Added eAltEvxio for Unison to enVision bridge to access enVision's evxio socket */
    eAltEvxio             = 32,

    eEvxioErrorTool       = 33,
    eInterruptDaemon      = 34,

    eTcEv_exec_h1         = 35,

    eTcifLed              = 36,

    /* Note: a lot of those services are not used anymore and should be removed later */

    eEvTC_main            = 37, /* EvTC main thread server */
    /* Note: eEv_exec_OT remains as the EvTC exec thread server */

    /* added eNicmond service, a service nicmond publishes for receiving instructions
       from terminator, make it UNIX socket since it is required to be done on the same node
       as the running tester
    */
    eNicmond              = 38,

    /* Added eEnvifServer service to process urgent messages */
    eEnvifServer          = 39, 

    /* Add eFaproc for robots */
    eFaproc		  = 40,

    /* Added eDataAnalysis for DataAnalysis tool */
    eDataAnalysis         = 41,
    
    /* Add CGEM service. SECS/GEM Interface */
    eCGem		  = 42,

    uipcExecThread        = 43, // for uipc exec thread

    NUM_LTX_SERVICES      = 44  /* service starts at 0, this should be 1 plus the last service */
} LTXService;

#if defined(_LTX_CXX)


 
// Extremely simple class for masking together multiple services.  
/* Replaces bit manipulation from Solaris bitmap.h */
#define LTX_BIT_INT_SHIFT 5
#define LTX_BIT_INT_BITS  (1 << LTX_BIT_INT_SHIFT)
#define LTX_BIT_INT_MASK  (LTX_BIT_INT_BITS - 1)

#define LTX_BIT_WIM(bitmap, bitindex) \
        ((bitmap)[(bitindex) >> LTX_BIT_INT_SHIFT])
#define LTX_BIT_BIW(bitindex) \
        (1U << ((bitindex) & LTX_BIT_INT_MASK))

#define LTX_BIT_TEST(bitmap, bitindex) \
        ((LTX_BIT_WIM((bitmap), (bitindex)) & LTX_BIT_BIW(bitindex)) ? 1 : 0)
#define LTX_BIT_SET(bitmap, bitindex) \
        { LTX_BIT_WIM((bitmap), (bitindex)) |= LTX_BIT_BIW(bitindex); }

#define LTXSERVICEMASK_WORDS ((NUM_LTX_SERVICES + LTX_BIT_INT_MASK) / LTX_BIT_INT_BITS)


//slight modification: make the default serv to LTXServiceMask as NUM_LTX_SERVICES, when
//that value is passed in, no bits (service) is masked. So it becomes the default constructor
//that init a mask to be nothing - yux 10-30-2002
//Note: normally LTX_NO_SERVICE is returned to indicate no valid service
//      in mtp_server.cxx, LTX_NO_SERVICE means any registered services
//      the default copy constructor and assignment operator should be OK
class LTXServiceMask
{
       unsigned int mask[LTXSERVICEMASK_WORDS];
 
public:    
    LTXServiceMask (LTXService serv)
    {
        for (int i=0; i < LTXSERVICEMASK_WORDS; i++) mask[i] = 0;      
            LTX_BIT_SET (mask, (int)serv);
    }

    LTXServiceMask operator| (const LTXServiceMask& in)
    {
        LTXServiceMask tmp = *this;
        for (int i=0; i < LTXSERVICEMASK_WORDS; i++) tmp.mask[i] |= in.mask[i];
        return tmp;
    }

    int operator[] (LTXService serv) { return LTX_BIT_TEST(mask, (int)serv); }
};

// Will translate a head number into the appropriate Ev_Exec <--> Tcif
// service. The head should be specified in Westwood style (i.e. 1 or 2).
inline LTXService getEvExecTcifSer(INT /*i_head*/)
    {
    return (eEv_execOT_1);
    }

// Will translate a head number into the appropriate Ev_Exec <--> Tc
// service. The head should be specified in Westwood style (i.e. 1 or 2).
inline LTXService
getEvExecTcSer (INT /*i_head*/)
    {
    return eEv_execOT_1;
    }

// Will translate a head number into the appropriate Ev_Exec <--> Tc/Tcif
// service mask. The head should be specified in Westwood style (i.e. 1 or 2).
inline LTXServiceMask
getEvExecTcMask (INT /*i_head*/)
{
    return ((LTXServiceMask)getEvExecTcSer  (1));
}

#ifdef UNUSED_CADENCE
// Will translate a head number into the appropriate Debugger "Led Server"
// service. The head should be specified in Westwood style (i.e. 1 or 2).
inline LTXService getCadenceSer(INT /*i_head*/)
    {
    return (eCadence_h1);
    }
#endif // UNUSED_CADENCE

/* Returns the name of the specified service in a readable form.  The SOCK_IPC
** method of the same name has been removed, since you do not need a SOCK_IPC
** object to obtain this information.
*/
inline TEXT
*get_service_name (LTXService service, STS &sts)
{
 switch (service)
     {

     case eDlogNicif                          : return ((TEXT*)"dlog_utlnic");
     case eDlogNicifDebug                     : return ((TEXT*)"dlog_utlnic_d");
     case eDlogServerHead1                    : return ((TEXT*)"udlog_hd1");
     case eDlogServerHead1Debug               : return ((TEXT*)"udlog_hd1_d");
     case eDlogTcif                           : return ((TEXT*)"dlog_utcif");
     case eDlogTcifDebug                      : return ((TEXT*)"dlog_utcif_d");
     case eNicif                              : return ((TEXT*)"utlnicV2");
     case eNicifDebug                         : return ((TEXT*)"utlnicV2_d");
     case eMonit                              : return ((TEXT*)"umonit");
     case eMonitDebug                         : return ((TEXT*)"umonit_d");
     case eTc                                 : return ((TEXT*)"utc");
     case eTcDebug                            : return ((TEXT*)"utc_d");
     case eTcif                               : return ((TEXT*)"utcif");
     case eTcifDebug                          : return ((TEXT*)"utcif_d");
        
     case eTcEv_exec_h1                       : return ((TEXT*)"utlrt_h1");
         //case eTcif                               : return ((TEXT*)"tcif");
         //case eTcifDebug                          : return ((TEXT*)"tcif_d");
     case eTm                                 : return ((TEXT*)"utm");
     case ePifTcif                            : return ((TEXT*)"upif_tcif");
     case ePifTcifDebug                       : return ((TEXT*)"upif_tcif_d");
     case ePifNicif                           : return ((TEXT*)"pif_utlnic");
     case ePifNicifDebug                      : return ((TEXT*)"pif_utlnic_d");
     case ePifGpib                            : return ((TEXT*)"upif_gpib");
     case eSkillNicif                         : return ((TEXT*)"uskill_nicif");
     case eEv_execOT_1                        : return ((TEXT*)"utlrt_1");
     case eForeman                            : return ((TEXT*)"uEIM_ProcV2");
     case eFaproc                             : return ((TEXT*)"Faproc");
     case eDataAnalysis                       : return ((TEXT*)"uDataAnalysis");
     case eCadence_h1                         : return ((TEXT*)"uCadenceV2_h1");
     case eTcifEv_exec_h1                     : return ((TEXT*)"uTcifEv_exec_h1");
     case eTcifLed                            : return ((TEXT*)"uTcifLed");
     case eEnvif_1                            : return ((TEXT*)"unisonif_1");
     case eEvxio                              : return ((TEXT*)"utlioV2");
     case eEvxioDebug                         : return ((TEXT*)"utlioV2_d");
     case eEvxioNicif                         : return ((TEXT*)"utlio_nicif");
     case eEvexecout                          : return ((TEXT*)"uevexecout");
     case eAltEvxio                           : return ((TEXT*)"evxioV2");
     case eEvxioErrorTool                     : return ((TEXT*)"unxio_errortool");
     case eInterruptDaemon                    : return ((TEXT*)"uInterruptDaemon");
        
     case eEvTC_main                          : return ((TEXT*)"utlinv_main");
     case eNicmond                            : return ((TEXT*)"utlmon"); 	//want to make it hidden but can't because access with F_OK                   
     case eEnvifServer                        : return ((TEXT*)"unisonif_srv");
     case eCGem			      	      : return ((TEXT*)"eCGem");
     case uipcExecThread	      	      : return ((TEXT*)"uipc_client");

     default                                  :
         sts.error (STS_ERROR,"get_service_name : unknown service requested");
         return ((TEXT*)"(UNKNOWN)");

     } // end switch
}

inline TEXT
*get_service_name (LTXService service)
    { STS sts(STS_DIE); return get_service_name(service, sts); }

/* Returns the communication domain of the specified service. */
inline INT
get_service_domain (LTXService service, STS &sts)
{
    INT domain;

    switch (service)
    {
        /*
              debugging sockets connectable from anywhere - must be internet
        */
      case eDevDebug:
      case eDlogNicifDebug:
      case eDlogServerHead1Debug:
      case eDlogTcifDebug:
      case eEvxioDebug:
      case eMonitDebug:
      case eNicifDebug:
      case ePifNicifDebug:
      case ePifTcifDebug:
      case eTcifDebug:
      case eTcDebug:

        /*
              old, unused interfaces - no reason to make Unix
        */
      case eInterruptDaemon:
      case eMonit:
      case eSkillNicif:

        /*
              sockets used by optool, dataviewer, and others - must be internet
        */
      case eCadence_h1:
      case eEvxio:
      case eAltEvxio:
      case eForeman:
      case eFaproc:
      case eNicif:
      case eEvxioErrorTool:
      case eDataAnalysis:
 
        /*
              PIF sockets kept as internet due to risk - can be Unix if desired
        */
      case ePifTcif:
      case ePifNicif:
      case ePifGpib:

      case eEv_execOT_1:

      case eEvTC_main:
      case eEnvifServer:

        domain = AF_INET;
        break;

        /*
              all other sockets should be local
        */
      default: 
        domain = AF_UNIX;

    } /* end switch */

    if (service >= NUM_LTX_SERVICES) {
        sts.error (STS_ERROR, "get_service_domain: unknown service requested");
        domain = AF_UNSPEC;
    } /*  end if */

    return domain;
}

inline INT
get_service_domain (LTXService service)
    { STS sts(STS_DIE); return get_service_domain(service, sts); }

#endif /* _LTX_CXX */

/* ID's for synchronizing system variables between enVision and the TC.
 * These ID's are used in EVX_SYNC_CADENCE and EVX_SYNC_EV messages. 
*/

#define EVX_ID_LOTID      0
#define EVX_ID_SUBLOTID   1
#define EVX_ID_OPERATOR   2
#define LAST_EVX_ID       2

#endif
