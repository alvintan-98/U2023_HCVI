#ifndef cgem_h_included
#define cgem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        8/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Generic data types, enumerations, constants, etc used
//                  in CGEM applications.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           8/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #pragma warning (disable : 4251)
    #pragma warning (disable : 4786)
    #pragma warning (disable : 4290)

    //#define _WINSOCK2API_ 
    //WARNING: DO not uncomment the line above
    //structures packing problem will arise
    #include <windows.h>
    
    //#define _POSIX_
    #include <limits>
#endif

#include <cassert>
#include <string>
#include <list>
#include <vector>
#include <map>
#include <algorithm>
#include <ctype.h>

#include "CGEMErr.h"
#include "File.h"
#include "secsapi.h"
#include "amcl_threads.h"
#include "MemPool.h"

namespace cgem
{

#define MAX_SECS_MSG_SIZE (0x00800000 + 14) /** 8 Mb */

typedef unsigned int VID;      /**<Variable ID.*/
typedef unsigned int CEID;     /**<Collection Event ID.*/
typedef unsigned int ALID;     /**<Alarm ID.*/
typedef unsigned char LIMID;    /**<Limits ID.*/
typedef unsigned int RPTID;    /**<Report ID.*/

const char MSG_TRASACTION_ACTIVE[] =  
    "The previous operation has not completed!\n"
    "Please wait for the completion or T3 timeout then repeat the operation.";

/**
* Send SECS/SML message status codes.
*/
enum eSMStat
{
    SM_OK,              /**<Message has been sent without an error.*/

    SM_SPOOLED,         /**<Message has been spooled.*/
    
    SM_ABORTED,         /**<Message has been aborted, F0 received.*/

    SM_NOT_ALLOWED,     /**<Message sent is not allowed.*/

    SM_ALLOWED,         /**<Message sent is allowed.*/

    SM_FAIL_TERM,       /**<Message send failed, the HSMS driver is 
                            terminating.*/

    SM_FAIL_NC,         /**<Message send failed, no connection with 
                            opposite entity exists.*/

    SM_FAIL_SEC,        /**<Message send failed, can not send a 
                            secondary message.*/

    SM_FAIL_T3,         /**<Message send failed, T3 timeout occurred 
                            while sending.*/

    SM_FAIL_CANC,       /**<Message send failed, canceled during send.*/

    SM_FAIL_TICKET,     /**<Message send failed, ticketing error.*/

    SM_ALLOC_ERR,       /**<Message send failed, buffer allocation error.*/

    SM_NO_BUFF,         /**<Message send failed, no more buffers available.*/

    SM_ENC_ERR,         /**<Message send failed, message encoding error.*/

    SM_DEC_ERR,         /**<Message send failed, message decoding error.*/

    SM_UNEXP,           /**<Message send failed, unexpected reply received.*/

    SM_ERR              /**<Message send failed, unknown error*/
};

/**
* Wait SECS message status codes.
*/
enum eWMStat
{
    WSM_OK,         /**<Message wait has been completed without an error.*/
    WSM_T3,         /**<Message wait failed, timeout occurred.*/
    WSM_CANC,       /**<Message wait failed, canceled during wait.*/
    WSM_ERR,        /**<Message wait failed, unknown error.*/
    WSM_UNDEF       /**<Message wait status is undefined, default.*/
};

/**
* Equipment's Model Type maximum text length.
*/
#define MAX_MDLN 6

/**
* Equipment's Software Revision maximum text length.
*/
#define MAX_SOFTREV 6

/**
* Maximum Process Program id text length.
*/
#define MAX_PPID 80

/**
* Maximum alarm text length.
*/
#define MAX_ALTX 40

/**
* Maximum terminal message text length.
*/
#define MAX_TERMINAL_TEXT 160

/**
* Maximum processing state text length.
*/
#define MAX_PSTATE_STR 256

/**
* Maximum data set name length
*/
#define MAX_DSNAME_STR 200

/**
* Minimum time-stamp length
*/
#define MIN_TIMESTAMP_STR 12

/**
* Maximum time-stamp length
*/
#define MAX_TIMESTAMP_STR 16

/**
* Maximum error text string
*/
#define MAX_ERRTEXT_STR 80

/**
* Maximum variable name text length
*/
#define MAX_VAR_NAME_STR 80

/**
* Maximum DSPER(Data Sample Period) text length
*/
#define MAX_DSPER_STR 8

/**
* Minimum DSPER(Data Sample Period) text length
*/
#define MIN_DSPER_STR 6

/**
* Maximum OBJTYPE text length
*/
#define MAX_OBJTYPE_STR 40

/**
* Maximum OBJID text length
*/
#define MAX_OBJID_STR 80

/**
* Maximum ATTR_ID text length
*/
#define MAX_ATTRID_STR 40

/**
* Maximum COLHDR text length
*/
#define MAX_COLHDR_STR 20

/**
* "Another" SECS II message. Encapsulates SECSApi's CDataItem and 
*  SECS II message header's some useful fields.
*/
class ASMsg
{
public: 

    /**
    * ASMsg's SECS II message header some useful fields.
    */
    struct HDR
    {
        /**
        * Constructor.
        */
        HDR()
            : S(0)
            , F(0)
            , W(0)
            , T(0)
    {
    }

    /**
    * Constructor.
    *
    * @param    S SECS II message stream number.
    *
    * @param    F SECS II message function number.
    *
    * @param    W SECS II message reply flag (for primary messages only).
    *
    * @param    T SECS II message ticket number.
    */
    HDR(unsigned char S,
        unsigned char F,
        unsigned char W,
        unsigned int  T)
        : S(S)
        , F(F)
        , W(W)
        , T(T)
    {
    }

    /**
    * SECS II message stream number.
    */
    unsigned char S;

    /**
    * SECS II message function number.
    */
    unsigned char F;

    /**
    * SECS II message reply flag (for primary messages only).
    */
    unsigned char W;

    /**
    * SECS II message ticket number.
    */
    unsigned int  T;
    };

    /**
    * Constructor.
    */
    ASMsg()
        : m_Hdr(0, 0, 0, 0)
    {
    }

    /**
    * Constructor.
    *
    * @param    S SECS II message stream number.
    *
    * @param    F SECS II message function number.
    *
    * @param    W SECS II message reply flag (for primary messages only).
    *
    * @param    T SECS II message ticket number.
    */
    ASMsg(unsigned char S,
        unsigned char F, 
        unsigned char W,
        unsigned int T)
        : m_Hdr(S, F, W, T)
    {
    }

    /**
    * Destructor.
    */
    virtual ~ASMsg()
    {
    }

    /**
    * Gets the message header information.
    *
    * @return   Reference to HDR structure, which represents the
    *           SECSII message header,
    */
    inline const HDR& getHeader() const
    {
        return m_Hdr;
    }

    /**
    * Sets the message header information.
    *
    * @param    Reference to HDR structure, which represents the
    *           SECSII message header,
    */
    inline void setHeader(const HDR& hdr)
    {
        m_Hdr = hdr;
    }

    /**
    * Gets the message data for modification.
    *
    * @return   Pointer to CDataItem structure, which represents the
    *           SECSII message data(content),
    */
    inline CDataItem* getData()
    {
        return &m_data;
    }

    inline void setData(const CDataItem& di)
    {
        m_data = di;
    }

    /**
    * Gets the message data.
    *
    * @return   Pointer to CDataItem structure, which represents the
    *           SECSII message data(content),
    */
    inline const CDataItem* getDataC() const
    {
        return &m_data;
    }

private:    

    //ASMsg(const ASMsg& other);
    //ASMsg& operator =(const ASMsg& other);

    HDR m_Hdr;
    CDataItem m_data;
};

struct MsgParam
{
    MsgParam () 
        : m_stat(WSM_UNDEF)
        , m_uiTicket(0)
        , m_uiRecvBufLen(0)
        , m_pRecvBuf(NULL)
        , m_S(0)
        , m_F(0)
        , m_W(0)
        , m_T(0)
        , m_bSync(false)
    {
    }

    MsgParam (unsigned char S, 
              unsigned char F,
              unsigned char W,
              unsigned int  T,
              bool bSync) 
        : m_stat(WSM_UNDEF)
        , m_uiTicket(0)
        , m_uiRecvBufLen(0)
        , m_pRecvBuf(NULL)
        , m_S(S)
        , m_F(F)
        , m_W(W)
        , m_T(T)
        , m_bSync(bSync)
    {
    }

    eWMStat         m_stat;
    unsigned int    m_uiTicket;
    unsigned int    m_uiRecvBufLen;
    SECS_BYTE*      m_pRecvBuf;
    unsigned char   m_S;
    unsigned char   m_F; 
    unsigned char   m_W;
    unsigned int    m_T;
    bool            m_bSync;
};

enum eParamType      
{
    PT_NOTYPE,
    PT_AL,
    PT_CE,
};

class NotifyParam
{
public:

    virtual ~NotifyParam()
    {
    }

    eParamType getType() const
    {
        return m_Type;
    }

protected:
    NotifyParam(eParamType nType = PT_NOTYPE)
        : m_Type(nType)
    {
    }

    eParamType m_Type;
};

class CollEventParam : public NotifyParam
{
public:
    CollEventParam()
        : NotifyParam(PT_CE)
    {
    }

    CEID m_nID;
    ASMsg m_msgReport;
};

class AlarmParam : public NotifyParam
{
public:
    AlarmParam()
        : NotifyParam(PT_AL)
    {
    }

    ALID m_nID;
    bool m_bOn;
};


/**
* GEM Variable type
*/
enum eGemVarType 
{
    /**
    * EC - Equipment Constant
    */
    cgEC, 

    /**
    * SV - Status Variable
    */
    cgSV, 

    /**
    * DV - Data Variable
    */
    cgDV,

    /**
    * Unknown GEM variable type
    */
    cgUNKNOWN_VAR,
};

/**
* GEM Variable access type, cgPUBLIC variables are 'visible'
* for the host system
*/
enum eVarAccess  
{
    /**
    * Public object that can be accessed by Host
    */
    cgPUBLIC, 

    /**
    * Private object that can be accessed by Equipment
    */
    cgPRIVATE,

    /**
    * Unknown object access type
    */
    cgUNKNOWN_ACCESS,
};

/**
* GEM Variable built type, cgBUILTIN variables are required by
* GEM standard
*/
enum eVarBuilt   
{
    /**
    * Built-in to CGEM object (strictly required)
    */
    cgBUILTIN, 

    /**
    * User-defined object
    */
    cgUSERDEF,

    /**
    * Unknown built type of object
    */
    cgUNKNOWN_BUILT,
};

/**
* Link state
* Possible values are: 
*
* cgLinkDisabled, cgLinkEnabledNotComm, cgLinkEnabledComm
*/
enum eCGLinkState
{
    cgLinkDisabled,
    cgLinkEnabledNotComm,
    cgLinkEnabledComm,
    cgLinkUndef
};

/**
* Communication state
* Possible values are: 
*
* cgCommDisabled, cgCommEnabled
*/
enum eCGCommState
{
    cgCommDisabled,
    cgCommEnabled
};

/**
* Control state
* Possible values are: 
*
* cgCntlPowerOn,
* cgEquipOffline, cgAttemptOnline, cgHostOffline, 
* cgOnlineLocal, cgOnlineRemote
*/
enum eCGControlState
{
    cgCntlPowerOn,
    cgEquipOffline,
    cgAttemptOnline,
    cgHostOffline,
    cgOnlineLocal,
    cgOnlineRemote
};

/**
* Spool state
* Possible values are: 
*
* cgSpoolPowerOn,
* cgSpoolInactive, cgSpoolActive
* cgPurgeSpool, cgTransmitSpool, cgNoSpoolOutput, 
* cgSpoolNotFull, cgSpoolFull
*/
enum eCGSpoolState 
{
    cgSpoolPowerOn,
    cgSpoolInactive, 
    cgSpoolActive, 
    cgPurgeSpool, 
    cgTransmitSpool, 
    cgNoSpoolOutput, 
    cgSpoolNotFull, 
    cgSpoolFull,
    cgSpoolUndef
};

/**
* Spool configuration
* Possible values are: 
*
* cgSpoolEnabled, cgSpoolDisabled
*/
enum eCGSpoolConfig
{
    cgSpoolDisabled,
    cgSpoolEnabled
};

/**
* Limit States
* Possible values are: 
*
* cgLimDisabled, cgBelowLimit, cgAboveLimit, cgNoZone
*/
enum eCGLimitState
{
    cgLimDisabled,
    cgBelowLimit,
    cgAboveLimit,
    cgNoZone
};

/**
* Process Program operation codes.
*/
enum ePPOperation
{

    /**
    * Create Process Program.
    */
    CreatePP = 1,

    /**
    * Edit Process Program.
    */
    EditPP = 2,

    /**
    * Delete Process Program.
    */
    DeletePP = 3
};

/**
* Host command acknowledge code
*/
enum eHCACK 
{

    /**
    * Acknowledge, OK
    */
    HCACK_OK = 0,

    /**
    * Command does not exist
    */
    HCACK_CMD_NOT_EXIST = 1,

    /**
    * Cannot perform now
    */
    HCACK_CAN_NOT_PERFORM_NOW = 2,

    /**
    * At least one parameter is invalid
    */
    HCACK_WRONG_PARAM = 3,

    /**
    * Acknowledge, deferred run
    */
    HCACK_DEFERRED_RUN = 4,

    /**
    * Rejected, already in desired condition
    */
    HCACK_REJECT = 5,

    /**
    * No such object exists
    */
    HCACK_NO_OBJECT_EXIST = 6,

    /**
    * Other host command acknowledge
    */
    HCACK_OTHER = 64
};

/**
* Stream 9 error codes
*/
enum eMsgErr
{
    /**
    * No error
    */
    S9_OK = 0,

    /**
    * Unrecognized device type S9F1
    */
    S9_UDN = 1,

    /**
    * Unrecognized stream type S9F3
    */
    S9_USN = 3,

    /**
    * Unrecognized function type S9F5
    */
    S9_UFN = 5,

    /**
    * Illegal data S9F7
    */
    S9_IDN = 7,

    /**
    * Transaction timer timeout S9F9
    */
    S9_TTN = 9,

    /**
    * Data too long S9F11
    */
    S9_DLN = 11,

    /**
    * Conversation timeout S9F13
    */
    S9_CTN = 13,

    /**
    * Unknown S9 error code
    */
    S9_UNKNOWN = 255
};

enum eACKC13
{
    S13_OK = 0,
    S13_TRY_LATER = 1,
    S13_UNKNOWN_DS_NAME = 2,
    S13_CHECKPOINT_ERR = 3,
    S13_TOO_MANY_OPEN_DS = 4,
    S13_DS_OPENED_TOO_MANY_TIMES = 5,
    S13_NO_OPENED_DS = 6,
    S13_CAN_NOT_CONTINUE = 7,
    S13_END_OF_DATA = 8,
    S13_HANDLE_IN_USE = 9,
    S13_PENDING_TRANSACTION = 10,
    S13_UNKNOWN = 128
};

enum eACKC10
{
    S10_OK = 0,
    S10_WILL_NOT_BE_DISPL = 1,
    S10_TERM_NOT_AVAIL = 2,
};

enum eACKC7
{
    S7_OK = 0,
    S7_NOT_GRANTED = 1,
    S7_LENGTH_ERR = 2,
    S7_MATRIX_OVERFLOW = 3,
    S7_PPID_NOT_FOUND = 4,
    S7_MODE_UNSUPPORTED = 5,
    S7_DEFERRED = 6,
    S7_UNKNOWN = 7,
};



/**
* Info about table or parts of table being trasferred or requested.
*/
enum eTblCmd
{
    TBCM_COMPLETE  = 0,     /**<Complete table.*/
    TBCM_NEW_ROWS  = 1,     /**<Add new rows.*/
    TBCM_NEW_COLS  = 2,     /**<Append new columns.*/
    TBCM_REPL_ROWS = 3,     /**<Replace rows.*/
    TBCM_REPL_COLS = 4      /**<Replace columns.*/
};


/**
* Error codes returned by state change functions 
* Possible values are: 
* 
* cgSE_OK, cgSE_Rejected, cgSE_EquipRefuse, 
* cgSE_VarSetErr, cgSE_VarGetErr, cgSE_MsgSendErr
* cgSE_HostEvtSigErr, cgSE_SysError, cgSE_Unknown
*/
enum eCGStateErr
{
    cgSE_OK,
    cgSE_Rejected,
    cgSE_EquipRefuse,
    cgSE_VarSetErr,
    cgSE_VarGetErr,
    cgSE_MsgSendErr,
    cgSE_HostEvtSigErr,
    cgSE_NVMEror,
    cgSE_SysError,
    cgSE_Unknown
};


/**
* Represents descriptions of CGEM states and associated 
* error codes descriptions
*/
class CGStatesDesc
{
public:

    /**
    * Gets the Link state eLinkState description as zero 
    * terminated string
    *
    * @param    eCGLinkState link state 
    *
    * @return   Zero terminated string represents a description
    *           of given eLinkState link state
    */
    static const char* getLinkStateDesc(eCGLinkState State)
    {
        if (State == cgLinkDisabled)
        {
            return "Disabled";
        }
        else if (State == cgLinkEnabledNotComm)
        {
            return "Enabled / Not communicating";
        }
        else if (State == cgLinkEnabledComm)
        {
            return "Enabled / Communicating";
        }
        else
        {
            return "unknown link state";
        }
    }

    /**
    * Gets the Communication state eCGCommState description as zero 
    * terminated string
    *
    * @param    eCGCommState communication state 
    *
    * @return   Zero terminated string represents a description
    *           of given eCGCommState communication state
    */
    static const char* getCommStateDesc(eCGCommState State)
    {
        if (State == cgCommDisabled)
        {
            return "Disabled";
        }
        else if (State == cgCommEnabled)
        {
            return "Enabled";
        }
        else
        {
            return "unknown communication state";
        }
    }

    /**
    * Gets the state error description as zero 
    * terminated string
    *
    * @param    eCGStateErr state 
    *
    * @return   Zero terminated string represents a description
    *           of given eCGStateErr state error code
    */
    static const char* getStateErrDesc(eCGStateErr err)
    {
        if (err == cgSE_OK)
        {
            return "OK";
        }
        else if (err == cgSE_Rejected)
        {
            return "rejected";
        }
        else if (err == cgSE_EquipRefuse)
        {
            return "equipment refuses the change";
        }
        else if (err == cgSE_VarSetErr)
        {
            return "variable(s) set error";
        }
        else if (err == cgSE_VarGetErr)
        {
            return "variable(s) get error";
        }
        else if (err == cgSE_MsgSendErr)
        {
            return "message send error";
        }
        else if (err == cgSE_HostEvtSigErr)
        {
            return "event signaling err";
        }
        else if (err == cgSE_SysError)
        {
            return "system error";
        }
        else
        {
            return "unknown state change error";
        }
    }

    /**
    * Gets the Control state eControlState description as zero 
    * terminated string
    *
    * @param    eCGControlState control state 
    *
    * @return   Zero terminated string represents a description
    *           of given eCGControlState control state
    */
    static const char* getControlStateDesc(eCGControlState State)
    {
        if (State == cgEquipOffline)
        {
            return "Equipment Offline";
        }
        else if (State == cgAttemptOnline)
        {
            return "Attempt Online";
        }
        else if (State == cgHostOffline)
        {
            return "Host Offline";
        }
        else if (State == cgOnlineLocal)
        {
            return "Online Local";
        }
        else if (State == cgOnlineRemote)
        {
            return "Online Remote";
        }
        else
        {
            return "unknown control state";
        }
    }

    /**
    * Gets the Spool state eCGSpoolState description as zero 
    * terminated string
    *
    * @param    eCGSpoolState spool state 
    *
    * @return   Zero terminated string represents a description
    *           of given eCGSpoolState control state
    */
    static const char* getSpoolStateDesc(eCGSpoolState State)
    {
        if (State == cgSpoolInactive)
        {
            return "Inactive";
        }
        else if (State == cgSpoolActive)
        {
            return "Active";
        }
        else if (State == cgSpoolNotFull)
        {
            return "Not Full";
        }
        else if (State == cgSpoolFull)
        {
            return "Full";
        }
        else if (State == cgNoSpoolOutput)
        {
            return "No Spool Output";
        }
        else if (State == cgTransmitSpool)
        {
            return "Transmit Spool";
        }
        else if (State == cgPurgeSpool)
        {
            return "Purge Spool";
        }
        else
        {
            return "unknown spool state";
        }
    }

    static const char* getACKC13Desc(eACKC13 ACKC13)
    {
        if(ACKC13 == S13_OK)
        {
            return "OK";
        }
        else if(ACKC13 == S13_TRY_LATER)
        {
            return "Try Later";
        }
        else if(ACKC13 == S13_UNKNOWN_DS_NAME)
        {
            return "Unknown Data set name";
        }
        else if(ACKC13 == S13_CHECKPOINT_ERR)
        {
            return "Illegal Checkpoint value";
        }
        else if(ACKC13 == S13_TOO_MANY_OPEN_DS)
        {
            return "Too many open Data sets";
        }
        else if(ACKC13 == S13_DS_OPENED_TOO_MANY_TIMES)
        {
            return "Data set open too many times";
        }
        else if(ACKC13 == S13_NO_OPENED_DS)
        {
            return "No open Data set";
        }
        else if(ACKC13 == S13_CAN_NOT_CONTINUE)
        {
            return "Can not continue";
        }
        else if(ACKC13 == S13_END_OF_DATA)
        {
            return "End of data";
        }
        else if(ACKC13 == S13_HANDLE_IN_USE)
        {
            return "Handle in use";
        }
        else if(ACKC13 == S13_PENDING_TRANSACTION)
        {
            return "Pending transaction";
        }
        else
        {
            return "ACKC13 other";
        }
    }

    static const char* getHCACKDesc(eHCACK HCACK)
    {
        if (HCACK == HCACK_OK)
        {
            return "OK";
        }
        else if (HCACK == HCACK_CMD_NOT_EXIST)
        {
            return "command does not exist";
        }
        else if (HCACK == HCACK_CAN_NOT_PERFORM_NOW)
        {
            return "cannot perform now";
        }
        else if (HCACK == HCACK_WRONG_PARAM)
        {
            return "at least one parameter is invalid";
        }
        else if (HCACK == HCACK_DEFERRED_RUN)
        {
            return "command will be performed with completion"
                " signaled later by an event";
        }
        else if (HCACK == HCACK_REJECT)
        {
            return "rejected, already in desired condition";
        }
        else if (HCACK == HCACK_NO_OBJECT_EXIST)
        {
            return "no such object exists";
        }
        else
        {
            return "HCACK other";
        }
    }

    static const char* getSMStatDesc(eSMStat stat)
    {
        if(stat == SM_OK)
        {
            return "OK";
        }
        else if (stat == SM_SPOOLED)
        {
            return "message has been spooled";
        }
        else if (stat == SM_ABORTED)
        {
            return "message has been aborted";
        }
        else if (stat == SM_NOT_ALLOWED)
        {
            return "message send is not allowed";
        }
        else if (stat == SM_ALLOWED)
        {
            return "message send is allowed";
        }
        else if (stat == SM_FAIL_TERM)
        {
            return "message send is not allowed, terminating";
        }
        else if (stat == SM_FAIL_NC)
        {
            return "message send is not allowed, no connection";
        }
        else if (stat == SM_FAIL_SEC)
        {
            return "can not send a secondary message";
        }
        else if (stat == SM_FAIL_T3)
        {
            return "message send failed, T3 timeout";
        }
        else if (stat == SM_FAIL_CANC)
        {
            return "message send failed, canceled during send";
        }
        else if (stat == SM_FAIL_TICKET)
        {
            return "message send failed, ticketing error";
        }
        else if (stat == SM_ALLOC_ERR)
        {
            return "message send failed, buffer allocation error";
        }
        else if (stat == SM_NO_BUFF)
        {
            return "message send failed, no more buffers available";
        }
        else if (stat == SM_ENC_ERR)
        {
            return "message send failed, encoding error";
        }
        else if (stat == SM_DEC_ERR)
        {
            return "message send failed, decoding error";
        }
        else if (stat == SM_UNEXP)
        {
            return "unexpected reply received";
        }
        else
        {
            return "message send failed, unknown error";
        }
    }

    static const char* getACKC10Desc(eACKC10 ACKC10)
    {
        if(ACKC10 == S10_OK)
        {
            return "OK";
        }
        else if(ACKC10 == S10_WILL_NOT_BE_DISPL)
        {
            return "message will not be displayed";
        }
        else if(ACKC10 == S10_TERM_NOT_AVAIL)
        {
            return "terminal not available";
        }
        else
        {
            return "ACKC10 other";
        }
    }

    static const char* getACKC7Desc(eACKC7 ACKC7)
    {

        if(ACKC7 == S7_OK)
        {
            return "OK";
        }
        else if(ACKC7 == S7_NOT_GRANTED)
        {
            return "permission not granted";
        }
        else if(ACKC7 == S7_LENGTH_ERR)
        {
            return "length error";
        }
        else if(ACKC7 == S7_MATRIX_OVERFLOW)
        {
            return "matrix overflow";
        }
        else if(ACKC7 == S7_PPID_NOT_FOUND)
        {
            return "PPID not found";
        }
        else if(ACKC7 == S7_MODE_UNSUPPORTED)
        {
            return "mode unsupported";
        }
        else if(ACKC7 == S7_DEFERRED)
        {
            return "command will be performed with completion signaled later";
        }
        else
        {
            return "ACKC7 other";
        }
    }
};

enum eLogVerbosity
{
    cgLV_00,
    cgLV_01,
    cgLV_02,
    cgLV_03
};


class CfgEquip;

/**
* Base class for GEM variable value materialization.
*/
class VarMaterialize  
{
public:

    virtual ~VarMaterialize() {}
    /**
    * Materializes the GEM variable value.
    *
    * @param    pCfg pointer to CfgEquip object
    */   
    virtual void perform(CfgEquip* pCfg) = 0;
};

struct TracePrm
{
    bool            m_bExit;
    unsigned int    m_uiTRID;
    unsigned int    m_uiDSPER;
    unsigned int    m_uiTOTSMP;
    unsigned int    m_uiREPGSZ; 
    CfgEquip*       m_pCfg;

    std::list<VID>  m_lstVID;
    amcl::mt::Mutex m_mutProt;
    amcl::mt::Event m_evtProt;
    
    TracePrm() 
        : m_bExit(false) 
        , m_uiTRID(0)
        , m_uiDSPER(0)
        , m_uiTOTSMP(0)
        , m_uiREPGSZ(0)
        , m_pCfg(NULL)
    {
        m_lstVID.clear();
    }

    TracePrm(unsigned int uiTRID, unsigned int uiDSPER,
        unsigned int uiTOTSMP, unsigned int uiREPGSZ,
        std::list<VID>  lstVID, CfgEquip* pCfg) 
        : m_bExit(false) 
        , m_uiTRID(uiTRID)
        , m_uiDSPER(uiDSPER)
        , m_uiTOTSMP(uiTOTSMP)
        , m_uiREPGSZ(uiREPGSZ)
        , m_pCfg(pCfg)
        , m_lstVID(lstVID)
    {
    }
};

struct DataSet
{
    char m_szDSName[MAX_DSNAME_STR + 1];
    SECS_U4 m_uiCkPnt;
    File* m_pFile;
};

typedef std::map<unsigned int, DataSet*, std::less<unsigned int> > MapDataSet;
typedef std::pair<unsigned int, DataSet*> PairDataSet;

struct TblSendData
{
    std::string m_sObjSpec;
    std::string m_sTblTyp;
    std::string m_sTblID;
    SECS_U1     m_nTblCmd;

    std::list<CDataItem> m_lstAttr;
    std::list<std::string> m_lstCols;
    std::list<CDataItem> m_lstRows;
};

enum eTblReqType
{
    TBRQ_COLS,
    TBRQ_ROWS,
    TBRQ_ALL
};

struct TblReqData
{
    std::string m_sObjSpec;
    std::string m_sTblTyp;
    std::string m_sTblID;
    SECS_U1     m_nTblCmd;
    eTblReqType m_nReqType;

    std::list<std::string> m_lstCols;
    std::list<CDataItem> m_lstRows;
};

struct TblErr
{
    SECS_U4 m_uiErrCode;
    std::string m_sErrText;
};

enum eE5ErrCode
{
    ERC_NO_ERROR = 0,
    ERC_UNKNOWN_OBJ_IN_SPECIFIER = 1,
    ERC_UNKNOWN_TARGET_OBJ_TYPE = 2,
    ERC_UNKNOWN_OBJ_INSTANCE = 3,
    ERC_UNKNOWN_ATTR_NAME = 4,
    ERC_RO_ATTR_ACCESS_DENIED = 5,
    ERC_UNKNOWN_OBJ_TYPE = 6,
    ERC_INVALID_ATTR_VALUE = 7,
    ERC_SYNTAX_ERR = 8,
    ERC_VERIFICATION_ERR = 9,
    ERC_VALIDATION_ERR = 10,
    ERC_OBJ_IDENTIFIER_IN_USE = 11,
    ERC_PARAMS_IMPROPERLY_SPECIFIED = 12,
    ERC_INSUFFICIENT_PARAMS = 13,
    ERC_UNSUPPORTED_OPTION = 14,
    ERC_BUSY = 15,
    ERC_NA_FOR_PROCESSING = 16,
    ERC_CMD_NOT_VALID_FOR_CUR_STATE = 17,
    ERC_NO_MATERIAL_ALTERED = 18,
    ERC_MATERIAL_PARTIALLY_PROCESSED = 19,
    ERC_ALL_MATERIAL_PROCESSED = 20,
    ERC_RECIPE_SPECIF_ERR = 21,
    ERC_FAILED_DURING_PROC = 22,
    ERC_FAILED_WHILE_NOT_PROC = 23,
    ERC_FAILED_LACK_MATERIAL = 24,
    ERC_JOB_ABORTED = 25,
    ERC_JOB_STOPPED = 26,
    ERC_JOB_CANCELLED = 27,
    ERC_CAN_NOT_CHANGE_RECIPE = 28,
    ERC_UNKNOWN_EVT = 29,
    ERC_DUPLICATE_REPORT_ID = 30,
    ERC_UNKNOWN_DATA_REPORT = 31,
    ERC_REPORT_NOT_LINKED = 32,
    ERC_UNKNOWN_TRACE_REPORT = 33,
    ERC_DUPLICATE_TRACE_ID = 34,
    ERC_TOO_MANY_DATA_REPORTS = 35,
    ERC_SAMPLE_PERIOD_OUT_OF_RANGE = 36,
    ERC_GROUP_SIZE_TOO_LARGE = 37,
    ERC_RECOVERY_ACTION_INVALID = 38,
    ERC_BUSY_WITH_ANOTHER_RECOVERY = 39,
    ERC_NO_ACTIVE_RECOVERY = 40,
    ERC_EXCEPTION_RECOVERY_FAILED = 41,
    ERC_EXCEPTION_RECOVERY_ABORTED = 42,
    ERC_INVALID_TABLE_ELEMENT = 43,
    ERC_UNKNOWN_TABLE_ELEMENT = 44,
    ERC_CAN_NOT_DELETE_PREDEFINED = 45,        
    ERC_INVALID_TOKEN = 46,        
    ERC_INVALID_PARAM = 47,
    ERC_LOAD_PORT_DOES_NOT_EXSIT = 48,
    ERC_LOAD_PORT_ALREADY_IN_USE = 49,
    ERC_MISSING_CARRIER = 50,

    ERC_ACTION_BE_PERFORMED_LATER = 32768,
    ERC_ACTION_CAN_NOT_PERFORM_NOW = 32769,
    ERC_ACTION_FAILED_ERRORS = 32770,
    ERC_INVALID_COMMAND = 32771,
    ERC_CLIENT_ALREADY_CONNECTED = 32772,
    ERC_DUPLICATE_CLIENT_ID = 32773,
    ERC_INVALID_CLIENT_TYPE = 32774,
    ERC_INCOMPATIBLE_VERSIONS = 32775,
    ERC_UNRECOGNIZED_CLIENT_ID = 32776,
    ERC_FAILED_COMPLETED_UNSUCCESSFULLY = 32777,
    ERC_FAILED_INTERVENTION_REQUIRED = 32778,
    ERC_SENSOR_DETECTED_OBSTACLE = 32779,
    ERC_MATERIAL_NOT_SENT = 32780,
    ERC_MATERIAL_NOT_RECEIVED = 32781,
    ERC_MATERIAL_LOST = 32782,
    ERC_HARDWARE_FAILURE = 32783,
    ERC_TRANSFER_CANCELLED = 32784,
};

}; //namespace cgem

#endif // #ifndef cgem_h_included
