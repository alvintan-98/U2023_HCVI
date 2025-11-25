#ifndef csc_cgem_hif_h_included
#define csc_cgem_hif_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       csc_cgem_hif.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        30/1/2007 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Host Interface controlling GEM/SECS compliant Equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/4/2007
//  Author:         Armen Margaryan
//  Comment:        added di_isValueExist() function.
//
//  Date:           09/03/2007
//  Author:         Armen Margaryan
//  Comment:        Beta.
//
//  Date:           30/1/2007
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "secstypes.h"

extern "C"
{

/**
* Value used to indicate an error in Data Item related functions.
*/
#define WRONG_COUNT -1

/**
* Status of operation.
*/
enum e_hifStatus
{
    /**
    * No error.
    */
    hif_STAT_OK,

    /**
    * Host Interface instance creation error.
    */
    hif_STAT_ERR_IF_INST_CREATE,

    /**
    * Host Interface initialization error.
    */
    hif_STAT_ERR_IF_INST_INIT,

    /**
    * Host Interface is not initialized.
    */
    hif_STAT_ERR_IF_NOT_INIT,

    /**
    * Host Interface is already initialized.
    */
    hif_STAT_ERR_IF_ALREADY_INIT,

    /**
    * One or more HSMS parameters are wrong.
    */
    hif_STAT_ERR_IF_HSMS_PRM,

    /**
    * Connection to Equipment is not established.
    */
    hif_STAT_ERR_IF_NOT_CONNECTED,

    /**
    * Message content is wrong.
    */
    hif_STAT_ERR_MSG_WRONG_CONTENT,

    /**
    * Message to Equipment is too long.
    */
    hif_STAT_ERR_MSG_TOO_LONG,

    /**
    * Reply Message from Equipment is not received within T3 timeout.
    */
    hif_STAT_ERR_MSG_T3,

    /**
    * Message to Equipment is aborted.
    */
    hif_STAT_ERR_MSG_ABORT,

    /**
    * Message to Equipment send failed.
    */
    hif_STAT_ERR_MSG_SEND_RECV_FAIL,

    /**
    * Command does not exist.
    */
    hif_STAT_ERR_CMD_NOT_EXIST,

    /**
    * Command can not be performed now.
    */
    hif_STAT_ERR_CMD_CAN_NOT_PERFORM_NOW,

    /**
    * At least one parameter of command is invalid.
    */
    hif_STAT_ERR_CMD_WRONG_PARAM,

    /**
    * Command is rejected, Equipment is already in desired condition.
    */
    hif_STAT_ERR_CMD_REJECT,

    /**
    * Variable does not exist.
    */
    hif_STAT_ERR_VAR_NOT_EXIST,

    /**
    * Variable value is out of range.
    */
    hif_STAT_ERR_VAR_OUT_OF_RANGE,

    /**
    * Variable value can not be set now, Equipment is busy.
    */
    hif_STAT_ERR_VAR_BUSY,

    /**
    * Error while performing operation; wrong Control State.
    */
    hif_STAT_ERR_CTRL_STATE,

    /**
    * Error while performing operation; wrong Process State.
    */
    hif_STAT_ERR_PROCESS_STATE,

    /**
    * Equipment specific error.
    */
    hif_STAT_ERR_EQUIP,

    /**
    * Unknown error.
    */
    hif_STAT_UNKNOWN,
};


/**
* Status of operation.
*/
enum e_diStatus
{
    /**
    * No error.
    */
    di_STAT_OK,

    /**
    * SECS2 Data Item is not initialized.
    */
    di_STAT_NOT_INIT,

    /**
    * Error while initializing a SECS2 Data Item for data retrieval.
    */
    di_STAT_FAIL_INIT_GET,

    /**
    * Error while initializing a SECS2 Data Item for data input.
    */
    di_STAT_FAIL_INIT_SET,

    /**
    * Error while allocating a SECS2 Data Item.
    */
    di_STAT_FAIL_ALLOC,

    /**
    * Error while getting current value from SECS2 Data Item.
    */
    di_STAT_FAIL_GET_VALUE,

    /**
    * Error while setting current value to SECS2 Data Item.
    */
    di_STAT_FAIL_SET_VALUE,

    /**
    * Error while getting current data type from SECS2 Data Item.
    */
    di_STAT_FAIL_GET_TYPE,

    /**
    * Error while getting current data count from SECS2 Data Item.
    */
    di_STAT_FAIL_GET_COUNT,

    /**
    * Error while skipping current data value from SECS2 Data Item.
    */
    di_STAT_FAIL_SKIP_VALUE,

    /**
    * Unknown SECS2 Data Item error.
    */
    di_STAT_UNKNOWN
};

/**
* Host Interface instance.
*/
typedef void* hifInst;

/**
* SECS2 Data Item.
*/
typedef void* SECS_DI;

/**
* Notifies user's application about information string message, generated
* by Host Interface instance.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    pszInfoStr string, which represents the information message.
*
* @note     User application should define and "register" a callback
*           function to receive this notification. 
*/
typedef void (*pfn_hif_onInfoStr)(void* pvUsrCtx, const char* pszInfoStr);

/**
* Notifies user's application about error string message, generated
* by Host Interface instance.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    pszErrorStr string, which represents the error 
*           message.
*
* @note     User application should define and "register" a callback
*           function to receive this notification. 
*/
typedef void (*pfn_hif_onErrorStr)(void* pvUsrCtx, const char* pszErrorStr);

/**
* Notifies user's application about connection to Equipment.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @note     User application should define and "register" a callback
*           function to receive this notification. 
*/
typedef void (*pfn_hif_onConnect)(void* pvUsrCtx);

/**
* Notifies user's application about disconnection from Equipment.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @note     User application should define and "register" a callback
*           function to receive this notification. 
*/
typedef void (*pfn_hif_onDisconnect)(void* pvUsrCtx);

/**
* Notifies user's application about collection event report 
* received from Equipment.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    CEID collection event id.
*
* @param    bAnnotated identifies whether the collection event report is 
*           annotated or not.
*
* @param    pRepData pointer to report data. 
*
* @note     User application should define and "register" a callback
*           function to receive this notification. 
*/
typedef void (*pfn_hif_onCollEvent)(void* pvUsrCtx, SECS_U4 CEID, 
                                    bool bAnnotated, const void* pRepData);

/**
* Notifies user's application about alarm report received from Equipment.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    ALID alarm id.
*
* @param    ALCD alarm code byte:
*           bit 8 = 1 means alarm set
*           bit 8 = 0 means alarm cleared
*           bit 7-1 is alarm category
*           0 = Not used
*           1 = Personal safety
*           2 = Equipment safety
*           3 = Parameter control warning
*           4 = Parameter control error
*           5 = Irrecoverable error
*           6 = Equipment status warning
*           7 = Attention flags
*           8 = Data integrity
*           >8 = Other categories
*
* @param    pszALTX string, which represents the alarm 
*           text (limited to 40 characters).
*
* @note     User application should define and "register" a callback
*           function to receive this notification. 
*/
typedef void (*pfn_hif_onAlarm)(void* pvUsrCtx, SECS_U4 ALID, 
                                SECS_B ALCD, const char* pszALTX);

/**
* Notifies user's application about trace report received from Equipment.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    TRID trace request id.
*
* @param    SMPLN sample number.
*
* @param    pszSTIME sample time, 12 or 16 bytes string.
*
* @note     User application should define and "register" a callback
*           function to receive this notification. 
*/
typedef void (*pfn_hif_onTrace)(void* pvUsrCtx, SECS_U4 TRID,
                                SECS_U4 SMPLN, const char* pszSTIME,
                                const void* pSVVals);

/**
* Notifies user's application about custom command completion.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    nHandle user defined unique number of command.
*
* @param    nResultStrLen length of command result string.
*
* @note     User application should define and "register" a callback
*           function to receive this notification.
*/
typedef void (*pfn_hif_onCustomCmd)(void* pvUsrCtx, int nHandle, 
                                    SECS_COUNT nResultStrLen);

/**
* Notifies user's application about Unformatted Process Program Send message 
* received by Host Interface from Equipment. 
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    pszPPID string, which represents the received Process Program ID.
*           
* @param    pPPBody pointer to buffer, which contains the received Process 
*           Program body. The size of buffer can be determined through 
*           nBodySize parameter. Note that the buffer is not null-terminated.
*
* @param    nBodySize size of buffer. pointed by pPPBody.
*
* @return   0 = Accepted, 
*           1 = Permission not granted, 
*           2 = Length error,
*           3 = Matrix overflow, 
*           4 = PPID not found, 
*           5 = Mode unsupported,
*           6 = Command will be performed with completion signaled later.
*           >6 = Other error.
*           Note, that reserved by SECSII standard error values 
*           are 7-63.
*/
typedef SECS_B (*pfn_hif_onSendPP)(void* pvUsrCtx, const char* pszPPID, 
    const char* pPPBody, SECS_COUNT nBodySize);

/**
* Gets the Process Program body size.
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    pszPPID string, which represents the received Process Program ID.
*
* @return   size of given process program body, 0 in case of error.
*/
typedef SECS_COUNT (*pfn_hif_getPPBodySize)(void* pvUsrCtx, 
    const char* pszPPID);

/**
* Notifies user's application about "Unformatted Process Program Request"  
* message received by Host Interface from Equipment. 
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    pszPPID string, which represents the received Process Program ID.
*
* @param    pPPBody pointer to buffer, which contains the Process Program 
*           body to be sent.
*
* @param    nBodySize size of Process Program buffer.
*
* @return   true if operation succeeded, false otherwise.
*/
typedef bool (*pfn_hif_onRequestPP)(void* pvUsrCtx, const char* pszPPID, 
    char* pPPBody, SECS_COUNT nBodySize);

/**
* Notifies user's application about Terminal Text message received by 
* Host Interface from Equipment. 
*
* @param    pvUsrCtx pointer to user-defined "context" data.
*
* @param    TID terminal id.
*
* @param    pszText string, which represents the received terminal text.
*/
typedef void (*pfn_hif_onTerminalText)(void* pvUsrCtx, SECS_B TID, 
    const char* pszText);

/**
* Equipment information.
*/
struct hifEquipInfo
{
    /**
    * Address of Equipment in the Internet standard "." (dotted) notation.
    */
    char m_szEquipInetAddr[256];

    /**
    * TCP/IP port number.
    */
    unsigned short m_nPortID;

    /**
    * Device ID. Sub-entity identifier within the Equipment.
    */
    unsigned short m_nDeviceID;

    /**
    * HSMS Reply Timeout, a value in 1-120 seconds range, 
    * typical value is 30 sec. Specifies maximum amount of time the Host 
    * Interface expecting a reply message will wait for that reply.
    */
    unsigned short m_nT3;

    /**
    * HSMS Connect Separation Timeout, a value in 1-240 seconds range, 
    * typical value is 10 sec. Specifies the amount of time which 
    * must elapse between successive attempts to connect to Equipment.
    */
    unsigned short m_nT5;

    /**
    * HSMS Control Timeout, a value in 1-240 seconds range, 
    * typical value is 10 sec. Specifies the time which a
    * control transaction may remain open before it is considered a 
    * communications failure.
    */
    unsigned short m_nT6;
    
    /**
    * HSMS Network Inter-character Timeout, a value in 1-120 seconds range, 
    * typical value is 10 sec. Maximum time between successive bytes 
    * of a single HSMS message which may expire before it is considered a
    * communications failure.
    */
    unsigned short m_nT8;

    /**
    * HSMS Circuit Assurance Timeout, a value in 1-240 seconds range, 
    * typical value is 10 sec. Specifies the amount of time which 
    * must elapse between successive attempts to check the link state.
    */
    unsigned short m_nCA;

    /**
    * The maximum size of message (in bytes), that can be sent/received 
    * by Host.
    */
    unsigned int m_nMaxMsgSize;

    /**
    * The maximum number of messages, that can be allocated by Host for
    * send/receive transactions.
    */
    unsigned int m_nMaxMsgCount;
};

/**
* User-defined callback functions.
*/
struct hifCB
{
    /**
    * User "context" data pointer.
    */
    void* m_pvUsrCtx;

    /**
    * onInfoStr callback function pointer.
    */
    pfn_hif_onInfoStr m_pfn_onInfoStr;

    /**
    * onErrorStr callback function pointer.
    */
    pfn_hif_onErrorStr m_pfn_onErrorStr;

    /**
    * onConnect callback function pointer.
    */
    pfn_hif_onConnect m_pfn_onConnect;

    /**
    * onDisconnect callback function pointer.
    */
    pfn_hif_onDisconnect m_pfn_onDisconnect;

    /**
    * onCollEvent callback function pointer.
    */
    pfn_hif_onCollEvent m_pfn_onCollEvent;

    /**
    * onAlarm callback function pointer.
    */
    pfn_hif_onAlarm m_pfn_onAlarm;

    /**
    * onTrace callback function pointer.
    */
    pfn_hif_onTrace m_pfn_onTrace;

    /**
    * onSendPP callback function pointer.
    */
    pfn_hif_onSendPP m_pfn_onSendPP;

    /**
    * getPPBodySize callback function pointer.
    */
    pfn_hif_getPPBodySize m_pfn_getPPBodySize;

    /**
    * onRequestPP callback function pointer.
    */
    pfn_hif_onRequestPP m_pfn_onRequestPP;

    /**
    * onTerminalText callback function pointer.
    */
    pfn_hif_onTerminalText m_pfn_onTerminalText;

    /**
    * onCustomCmd callback function pointer.
    */
    pfn_hif_onCustomCmd m_pfn_onCustomCmd;
};

/**
* Gets the version number of Host Interface library. 
*
* @return   string, which represents the version number in the following
*           format: "current.revision.age"
*
* @note     the version numbers are changed as follows:
* @par 
*           1.  If the library/executable source code has changed at all 
*               since the last update, then revision is incremented
*               (`c:r:a' becomes `c:r+1:a').
* @par 
*           2.  If any interfaces have been added, removed, or changed 
*               since  the last update, current is incremented, and revision  
*               is set to 0.
* @par 
*           3.  If any interfaces have been added since the last public 
*               release, then age is incremented.
* @par 
*           4.  If any interfaces have been removed or changed since 
*               the last public release, then age is set to 0.
*/
const char* hif_getVersionStr();

/**
* Gets the name of Host Interface library. 
*
* @return   string, which represents the name of Host Interface library.
*/
const char* hif_getName();

/**
* Gets the description of Host Interface library. 
*
* @return   string, which represents the description of Host Interface.
*/
const char* hif_getDesc();

/**
* Gets the description of operation status. 
*
* @return   string, which represents the description of operation status.
*/
const char* hif_getStatusDesc(e_hifStatus stat);

/**
* Creates a new instance of Host Interface, used to control a 
* GEM/SECS compliant Equipment.
*
* @param    inst instance of Host Interface.
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hifCB, hif_destroyInst
*/
e_hifStatus hif_createInst(hifInst& inst);

/**
* Destroys the instance of Host Interface. The instance parameter   
* should be previously created by hif_createInst function.
*
* @param    inst instance of Host Interface.
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_createInst
*/
e_hifStatus hif_destroyInst(hifInst inst);

/**
* Connects to the Equipment. Upon connect completion the pfn_onConnect is 
* called, if appropriate callback function is registered.
*
* @param    inst instance of Host Interface.
*
* @param    cb user-defined callback functions.
*
* @param    equipInfo Equipment IP address, IP port number 
*           and other related information.
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hifEquipInfo, hif_disconnectEquip,
*           pfn_hif_onConnect 
*/
e_hifStatus hif_connectEquip(hifInst inst, const hifCB& cb, 
                             const hifEquipInfo& equipInfo);

/**
* Disconnects from the Equipment. Upon disconnect completion the
* pfn_onDisconnect is called, if appropriate callback function is registered.
*
* @param    inst instance of Host Interface.
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_connectEquip, pfn_hif_onDisconnect 
*/
e_hifStatus hif_disconnectEquip(hifInst inst);

/**
* Establishes GEM Communications. 
*
* @param    inst instance of Host Interface.
*
* @param    COMMACK code, which represents whether Equipment has accepted
*           "establish communications" request or not. 
*           0 = Accepted.
*           1 = Denied, Try Again.
*
* @param    pszMDLN string, which represents the model name (6 chars max) 
*           of connected Equipment. Valid only if COMMACK = 0.
*
* @param    pszSOFTREV string, which represents the software revision number 
*           (6 chars max) of connected Equipment. Valid only if COMMACK = 0.
*
* @return   code, which represents the status of operation.
* 
* @note     GEM communications should be established immediately after
*           Host Interface notifies about connect.
*
* @see      e_hifStatus, hif_connectEquip
*/
e_hifStatus hif_estabGEMComm(hifInst inst, SECS_B& COMMACK,
                             char* pszMDLN, char* pszSOFTREV);

/**
* Purges Equipment spool. The spool content is discarded.
*
* @param    inst instance of Host Interface.
*
* @param    RSDA code, which represents the acknowledge of purge spool
*           request.
*           0 = OK
*           1 = Denied, busy try later
*           2 = Denied, spooled data does not exist
*
* @return   code, which represents the status of operation.
* 
* @note     If spooling capability is enabled at the Equipment,
*           spooling will be activated upon disconnection, or occurrence of   
*           Reply Timeout at Equipment. If spooling is active, Host will 
*           not receive most of informative messages coming from Equipment;  
*           they will be directed to spool area. After re-establishing the    
*           connection spooling should be deactivated in order to receive all  
*           messages from Equipment. The deactivation is performed by
*           Host through calling either hif_purgeEquipSpool or 
*           hif_transmitEquipSpool.
*
* @see      e_hifStatus, hif_connectEquip, pfn_hif_onDisconnect 
*           hif_transmitEquipSpool
*/
e_hifStatus hif_purgeEquipSpool(hifInst inst, SECS_B& RSDA);

/**
* Transmits Equipment spool content.
*
* @param    inst instance of Host Interface.
*
* @param    RSDA code, which represents the acknowledge of purge spool
*           request.
*           0 = OK
*           1 = Denied, busy try later
*           2 = Denied, spooled data does not exist
*
* @return   code, which represents the status of operation.
* 
* @note     If spooling capability is enabled at the Equipment,
*           spooling will be activated upon disconnection, or occurrence of   
*           Reply Timeout at Equipment. If spooling is active, Host will 
*           not receive most of informative messages coming from Equipment;  
*           they will be directed to spool area. After re-establishing the    
*           connection spooling should be deactivated in order to receive all  
*           messages from Equipment. The deactivation is performed by
*           Host through calling either hif_purgeEquipSpool or 
*           hif_transmitEquipSpool.
*
* @see      e_hifStatus, hif_connectEquip, pfn_hif_onDisconnect,
*           hif_purgeEquipSpool
*/
e_hifStatus hif_transmitEquipSpool(hifInst inst, SECS_B& RSDA);

/**
* Sends an Unformatted Process Program to Equipment.
*
* @param    inst instance of Host Interface.
*
* @param    pszPPID string, which represents the Process Program ID.
*           
* @param    pPPBody pointer to buffer, which contains the Process 
*           Program body. Note that the buffer is not null-terminated.
*
* @param    nBodySize size of buffer. pointed by pPPBody.
*
* @param    ACKC7 code, which represents the acknowledge of operation:
*           0 = Accepted, 
*           1 = Permission not granted, 
*           2 = Length error,
*           3 = Matrix overflow, 
*           4 = PPID not found, 
*           5 = Mode unsupported,
*           6 = Command will be performed with completion signaled later.
*           >6 = Other error.
*           Note, that reserved by SECSII standard error values 
*           are 7-63.
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_requestPP
*/
e_hifStatus hif_sendPP(hifInst inst, const char* pszPPID, 
                       const char* pPPBody, SECS_COUNT nBodySize, 
                       SECS_B& ACKC7);

/**
* Requests an Unformatted Process Program from Equipment.
*
* @param    inst instance of Host Interface.
*
* @param    pszPPID string, which represents the Process Program ID.
*           
* @param    pPPBody pointer to buffer, which contains the received Process 
*           Program body. The buffer is allocated by library and should be 
*           deallocated by using hif_freeString() function
*
* @param    nBodySize size of buffer. pointed by pPPBody.
*
* @param    bStat code, which represents the status of operation
*           true if successful, false otherwise.
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_sendPP
*/
e_hifStatus hif_requestPP(hifInst inst, const char* pszPPID, 
                          char*& pPPBody, SECS_COUNT& nBodySize,
                          bool& bStat);

/**
* Requests the Equipment perform the specified remote command 
* with the associated parameters.
*
* @param    inst instance of Host Interface.
*
* @param    pszRCMD string, which represents the remote command code.
*           
* @param    diCmdParamsIn remote command input parameters.
*
* @param    HCACK code, which represents the status of operation.
*           0 = Acknowledge, command has been performed
*           1 = Command does not exist
*           2 = Cannot perform now
*           3 = At least one parameter is invalid
*           4 = Acknowledge, command will be performed with 
*               completion signaled later by an event
*           5 = Rejected, Already in Desired Condition
*           6 = No such object exists
*           7-63 Reserved
*
* @param    diCmdParamsOut if command is not accepted due to one or 
*           more invalid parameters (i.e., HCACK = 3), then a list of invalid 
*           parameters will be returned containing the parameter name and 
*           reason for being invalid.
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_hostCmdSendEx
*/
e_hifStatus hif_hostCmdSend(hifInst inst, const char* pszRCMD, 
                            const SECS_DI diCmdParamsIn, SECS_B& HCACK,
                            SECS_DI& diCmdParamsOut);

/**
* Requests the Equipment perform the specified enhanced remote command 
* with the associated parameters.
*
* @param    inst instance of Host Interface.
*
* @param    DATAID data id, usually 0.
*
* @param    pszObjSpec string, which has an internal format and that is
*           used to point to a specific object instance, usually NULL.
*
* @param    pszRCMD string, which represents the remote command code.
*           
* @param    diCmdParamsIn remote command input parameters.
*
* @param    HCACK code, which represents the status of operation.
*           0 = Acknowledge, command has been performed
*           1 = Command does not exist
*           2 = Cannot perform now
*           3 = At least one parameter is invalid
*           4 = Acknowledge, command will be performed with 
*               completion signaled later by an event
*           5 = Rejected, Already in Desired Condition
*           6 = No such object exists
*           7-63 Reserved
*
* @param    diCmdParamsOut if command is not accepted due to one or 
*           more invalid parameters (i.e., HCACK = 3), then a list of invalid 
*           parameters will be returned containing the parameter name and 
*           reason for being invalid.
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_hostCmdSendEx
*/
e_hifStatus hif_hostCmdSendEx(hifInst inst, SECS_U4 DATAID, 
                              const char* pszObjSpec, const char* pszRCMD, 
                              const SECS_DI diCmdParamsIn, SECS_B& HCACK,
                              SECS_DI& diCmdParamsOut);
/**
* Defines a group of reports for the Equipment.
*
* @param    inst instance of Host Interface.
*
* @param    DATAID data id, usually 0.
*
* @param    diParams reports definition parameters. The parameters have
*           the following form:
*
*           L,a # reports
*               L,2 report 1
*                   <RPTID1>
*                   L,b # VIDs this report
*                       <VID1>
*                       .
*                       .
*                       <VIDb>
*               L,2 report a
*                   <RPTIDa>
*                   L,c # VIDs this report
*                       <VID1>
*                       .
*                       .
*                       <VIDc>
*
*           A list of zero-length a=0 deletes all report definitions 
*           and associated links. A list of zero-length following 
*           <RPTID> deletes report type RPTID. All CEID links to this 
*           RPTID are also deleted.
*
* @param    DRACK code, which represents the status of operation.
*           0 = Accept
*           1 = Denied. Insufficient space
*           2 = Denied. Invalid format
*           3 = Denied. At least one RPTID already defined
*           4 = Denied. At least VID does not exist
*           >4 = Other errors
*           5-63 Reserved
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_linkEventReport, hif_enableEventReport,
*           hif_disableEventReport
*/
e_hifStatus hif_defineReport(hifInst inst, SECS_U4 DATAID, 
                             const SECS_DI diParams, SECS_B& DRACK);

/**
* Link event report. Link n reports to an event (CEID). These linked event 
* reports will default to ‘disabled’ upon linking. That is, the occurrence of 
* an event would not cause the report to be sent until enabled by using
* hif_enableEventReport() function.
*
* @param    inst instance of Host Interface.
*
* @param    DATAID data id, usually 0.
*
* @param    diParams link parameters. The parameters have
*           the following form:
*
*           L,a # events
*               L,2 event 1
*                   <CEID1>
*                    L,b
*                       <RPTID1>
*                       .
*                       .
*                       <RPTIDb>
*               .
*               .
*               L,2 event a
*                   <CEIDa> # RPTIDS this event
*                   L,c
*                       <RPTID1>
*                       .
*                       .
*                       <RPTIDc>
*
*           A list of zero length following CEID deletes all report links 
*           to that event.
*
* @param    LRACK code, which represents the status of operation.
*           0 = Accepted
*           1 = Denied. Insufficient space
*           2 = Denied. Invalid format
*           3 = Denied. At least one CEID link already defined
*           4 = Denied. At least one CEID does not exist
*           5 = Denied. At least one RPTID does not exist
*           >5 = Other errors
*           6-63 Reserved
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_defineReport, hif_enableEventReport,
*           hif_disableEventReport
*/
e_hifStatus hif_linkEventReport(hifInst inst, SECS_U4 DATAID, 
                                const SECS_DI diParams, SECS_B& LRACK);

/**
* Enables event report.
*
* @param    inst instance of Host Interface.
*
* @param    diParams enable parameters. The parameters have
*           the following form:
*
*           L,n #CEIDs
*               <CEID1>
*               .
*               .
*               <CEIDn>
*
*           A list of zero length following <CEED> enables all CEIDs.
*
* @param    ERACK code, which represents the status of operation.
*           0 = Accepted
*           1 = Denied. At least one CEID does not exist
*           >1 = Other Errors
*           2-63 Reserved
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_defineReport, hif_linkEventReport,
*           hif_disableEventReport
*/
e_hifStatus hif_enableEventReport(hifInst inst, const SECS_DI diParams, 
                                  SECS_B& ERACK);

/**
* Disables event report.
*
* @param    inst instance of Host Interface.
*
* @param    diParams enable parameters. The parameters have
*           the following form:
*
*           L,n #CEIDs
*               <CEID1>
*               .
*               .
*               <CEIDn>
*
*           A list of zero length following <CEED> disables all CEIDs.
*
* @param    ERACK code, which represents the status of operation.
*           0 = Accepted
*           1 = Denied. At least one CEID does not exist
*           >1 = Other Errors
*           2-63 Reserved
*
* @return   code, which represents the status of operation.
*
* @see      e_hifStatus, hif_defineReport, hif_linkEventReport,
*           hif_enableEventReport
*/
e_hifStatus hif_disableEventReport(hifInst inst, const SECS_DI diParams, 
                                   SECS_B& ERACK);

/**
* Requests the Equipment to switch its Control State to Offline. 
*
* @param    inst instance of Host Interface.
*
* @param    OFLACK Acknowledge code for OFFLINE request.
*           0 = OFF-LINE Acknowledge
*           1-63 Reserved
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_goOnline
*/
e_hifStatus hif_goOffline(hifInst inst, SECS_B& OFLACK);

/**
* Requests the Equipment to switch its Control State to Online. Depending on 
* Equipment GEM configuration, the Online state will be switched either 
* to Local or Remote.
*
* @param    inst instance of Host Interface.
*
* @param    ONLACK Acknowledge code for ONLINE request.
*           0 = ON-LINE Accepted
*           1 = ON-LINE Not Allowed
*           2 = Equipment Already ON-LINE
*           3-63 Reserved
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_goOffline
*/
e_hifStatus hif_goOnline(hifInst inst, SECS_B& ONLACK);

/**
* Sets date/time value of Equipment.
*
* @param    inst instance of Host Interface.
*
* @param    pszDateTime 16 byte length string, 
*           which represents the date/time value.
*           The string should be formatted as following:
*           YYYYMMDDhhmmsscc, where:
*           YYYY = Year 0000 to 9999
*           MM   = Month 01 to 12
*           DD   = Day 01 to 31
*           hh   = Hour 00 to 23
*           mm   = Minute 00 to 59
*           ss   = Second 00 to 59
*           cc   = Centisecond 00 to 99
*
* @param    TIACK time acknowledge code.
*           0 = OK
*           1 = Error, not done
*           2-63 Reserved
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_getEquipTime
*/
e_hifStatus hif_setEquipTime(hifInst inst, const char* pszDateTime,
                             SECS_B& TIACK);

/**
* Gets date/time value of Equipment. 
*
* @param    inst instance of Host Interface.
*
* @param    pszDateTime 12 or 16 byte length string, 
*           which represents the date/time value.
*           The string will be formatted as following:
*           YYYYMMDDhhmmsscc or YYMMDDhhmmss , where:
*           YYYY = Year 0000 to 9999
*           MM   = Month 01 to 12
*           DD   = Day 01 to 31
*           hh   = Hour 00 to 23
*           mm   = Minute 00 to 59
*           ss   = Second 00 to 59
*           cc   = Centisecond 00 to 99
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_getEquipTime
*
* @note     the pszDateTime string buffer is allocated by library
*           and it should be deallocated by using hif_freeString() function
*/
e_hifStatus hif_getEquipTime(hifInst inst, char*& pszDateTime);

/**
* Sets an R/W variable (Equipment Constant) value of Equipment. 
*
* @param    inst instance of Host Interface.
*
* @param    ECID id of Equipment Constant value to be set.
*
* @param    diValue value of variable.
*
* @param    EAC Equipment acknowledge code.
*           0 = Acknowledge
*           1 = Denied. At least one constant does not exist
*           2 = Denied. Busy
*           3 = Denied. At least one constant out of range
*           >3 = Other equipment-specific error
*           4-63 Reserved
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_getVarValue
*/
e_hifStatus hif_setVarValueEC(hifInst inst, SECS_U4 ECID,
                              const SECS_DI diValue, SECS_B& EAC);

/**
* Gets variable values of Equipment. 
*
* @param    inst instance of Host Interface.
*
* @param    pVID array of variable ids, if NULL then all variable values
*           are requested.
*
* @param    nVIDCount number of variable ids in pVID array, ignored if 
*           pVID = NULL
*
* @param    diValues variable values, should be deallocated by calling 
*           hif_freeSECS_DI()
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_setVarValueEC
*/
e_hifStatus hif_getVarValues(hifInst inst, const SECS_U4* pVID, 
                            SECS_COUNT nVIDCount, SECS_DI& diValues);

/**
* Sends a Primary SxFy message and receives a reply. See SEMI E5 standard.
*
* @param    inst instance of Host Interface.
*
* @param    S stream number.
*
* @param    F function number.
*
* @param    W reply bit, true if reply is required, false otherwise.
*
* @param    diDataIn message input data.
*
* @param    diDatadiDataOut message output data, should be deallocated by 
*           calling hif_freeSECS_DI().
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus.
*/
e_hifStatus hif_sendSxFy(hifInst inst, unsigned char S, unsigned char F, 
                         bool W, const SECS_DI diDataIn, SECS_DI& diDataOut);

/**
* Sends custom command to Equipment. Upon completion of the command at 
* Equipment the pfn_hif_onCustomCmd is called, if appropriate callback 
* function is registered.
*
* @param    inst instance of Host Interface.
*
* @param    pszCmd string, which represents the custom command.
*
* @param    nCmdHandle the unique number associated with custom command.
*           This handle will be returned to the user application when callback
*           function is called, so the user application will be able to 
*           determine which custom command status is available.
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_getCustomCmdResult
*/
e_hifStatus hif_sendCustomCmd(hifInst inst, const char* pszCmd, 
                              int nCmdHandle);

/**
* Gets custom command result from Equipment. The custom command result can
* be retrieved just after the Equipment notifies about custom command status
* through pfn_hif_onCustomCmd callback function.
*
* @param    inst instance of Host Interface.
*
* @param    pszCmdResult string, which represents the custom command result.
*
* @param    nLen length of buffer, that receives the custom command result 
*           string value.
*
* @return   code, which represents the status of operation.
* 
* @see      e_hifStatus, hif_getCustomCmdResult
*/
e_hifStatus hif_getCustomCmdResult(hifInst inst, char* pszCmdResult,
                                   SECS_COUNT nLen);

/**
* Gets the latest status of data items - related operation.
*
* @return   code, which represents the status of operation.
* 
* @see      di_getLastStatusDesc
*/
e_diStatus di_getLastStatus();

/**
* Gets the latest status of data items - related operation.
*
* @return   string, which represents the status of operation.
* 
* @see      di_getLastStatusDesc
*/
const char* di_getLastStatusDesc();

/**
* Initializes the received SECS2 Data Item for data retrieval. 
* The received Data Item contains series of values, that should be 
* sequentially read, so this function sets the initial position to the 
* begin of Data Item.
*
* @param    di SECS2 Data Item to be initialized.   
*
* @return   true if operation passed successfully, false otherwise.
*/
bool di_initGet(SECS_DI di);

/**
* Initializes the SECS2 Data Item for data input. 
*
* @param    di SECS2 Data Item to be initialized.   
*
* @return   true if operation passed successfully, false otherwise.
*/
bool di_initSet(SECS_DI di);

/**
* Creates a SECS2 Data Item. A Data Item is usually created for data input.
* Such Data Item can be used for sending of custom SECS2 messages and 
* when it is no more needed, should be destroyed by using di_destroy() 
* function.
*
* @param    di SECS2 Data Item to be created.   
*
* @return   true if operation passed successfully, false otherwise.
*/
bool di_create(SECS_DI& di);

/**
* Destroys previously created SECS2 Data Item. 
*
* @param    di SECS2 Data Item to be destroyed.   
*/
void di_destroy(SECS_DI di);

/**
* Skips the current data value of SECS2 Data Item. For List items
* the whole list content is skipped.
*
* @param    di SECS2 Data Item in which a data value should be skipped.
*
* @param    nCount number of data values to be skipped. 
*
* @return   true if operation passed successfully, false otherwise.
*/
bool di_skipValue(const SECS_DI di, SECS_COUNT nCount = 1);

/**
* Gets the current data value from SECS2 Data Item. Each successful "get" will 
* advance the current position within Data Item to the next data value.
*
* @param    di SECS2 Data Item from which a data value should be retrieved.
*
* @param    type type of data value to be retrieved.
*
* @param    pValue pointer to buffer, that receives the data value. Note that
*           this buffer should be allocated by user application before 
*           di_getValue call and should have correct size according to 
*           the type and count of current data value.
*
* @param    nReqCount the number of elements of data value to be retrieved.
*           If value is more or equal 0, then a validation within data value
*           is performed and if data value's count and nReqCount values do not 
*           match then an error will occur and the function will return 
*           WRONG_COUNT. 
*           If value is equal to -1, then no validation is performed and data
*           value's count elements will be retrieved.
*
* @return   Number of elements retrieved from current data value of 
*           SECS 2 Data Item. If an error occurs, function returns WRONG_COUNT.
*
* @note     For list data value (SEMI_L type) pValue should be NULL 
*           and the function returns the number of elements within the list.
*/
SECS_COUNT di_getValue(const SECS_DI di, eSEMISecsType type, void* pValue, 
                       SECS_COUNT nReqCount = -1);

/**
* Sets the current data value of SECS2 Data Item. Each successful "set" will 
* advance the current position within Data Item to the next position. 
*
* @param    di SECS2 Data Item to which a data value should set.
*
* @param    type type of data value to be set.
*
* @param    pValue pointer to buffer, that stores the data value. Note that
*           this buffer should be allocated by user application before 
*           di_setValue call and should have correct size and content 
*           according to the type and count of data value to be set.
*
* @param    nCount number of elements within the pValue buffer.
*
* @return   Number of elements set to data value of SECS 2 Data Item. 
*           If an error occurs, function returns WRONG_COUNT.
*
* @note     For list data value (SEMI_L type) pValue should be NULL.
*/
SECS_COUNT di_setValue(SECS_DI di, eSEMISecsType type, const void* pValue, 
                       SECS_COUNT nCount);

/**
* Gets the type of current data value of SECS2 Data Item. 
*
* @param    di SECS2 Data Item from which a data type should be retrieved.
*
* @return   Type of current data value of SECS 2 Data Item. 
*           If an error occurs, function returns SEMI_UNKNOWN.
*/
eSEMISecsType di_getType(const SECS_DI di);

/**
* Gets the number of elements of current data value of SECS2 Data Item. 
*
* @param    di SECS2 Data Item from which a count should be retrieved.
*
* @return   Number of elements of current data value. 
*           If an error occurs, function returns WRONG_COUNT.
*/
SECS_COUNT di_getCount(const SECS_DI di);

/**
* Determines if a data value exists in current position SECS2 Data Item. 
*
* @param    di SECS2 Data Item.
*
* @return   true if a value exists, false otherwise.
*/
bool di_isValueExist(const SECS_DI di);

/**
* Deallocates a string previously allocated by this library.
*
* @param    pszString pointer to string, previously allocated by this library.
*/
void hif_freeString(char* pszString);

/**
* Deallocates a data item previously allocated by this library.
*
* @param    di data item, previously allocated by this library.
*/
void hif_freeSECS_DI(SECS_DI di);

}; //extern "C"

#endif // #ifndef csc_cgem_hif_h_included
