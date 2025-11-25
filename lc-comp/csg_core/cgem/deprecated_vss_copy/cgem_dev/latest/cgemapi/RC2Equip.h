#ifndef RC2Equip_h_included
#define RC2Equip_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       RC2Equip.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           9/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Base class for all equipment dependent classes, that should
//                  communicate with GEM engine.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           9/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifdef WIN32
    #ifdef CGEMAPI_EXPORTS
        #define CGEMAPI_API __declspec(dllexport)
    #else
        #define CGEMAPI_API __declspec(dllimport)
    #endif
#else
    #define CGEMAPI_API
#endif

#ifdef WIN32
    #define PATH_MAX _MAX_PATH
#endif

#include "TypeDef.h"
#include "SECSHelper.h"
#include "cgemStatesDef.h"
#include "secsapi.h"
#include "EquipCntl.h"
#include "Logger.h"
#include "CGEMErr.h"

#include <assert.h>

/**
* Maximum process state description string length
*/
#define MAX_PROCESS_STATE_STR 256

/**
* Process Program operation codes.
*/
enum ePPOperation
{
	
	/**
	* Create Process Program.
	*/
    CreatePP = 0,
		
	/**
	* Edit Process Program.
	*/
    EditPP = 1,

	/**
	* Delete Process Program.
	*/
    DeletePP = 2
};

//forward declarations.
class EquipCntl;

/**
* Base class for all equipment dependent classes. Provides
* an interface between EquipCntl and equipment.
*/
class CGEMAPI_API RC2Equip  
{
public:

    /**
    * Constructor.
    */
	RC2Equip();
    
    /**
    * Destructor.
    */
	virtual ~RC2Equip();
    
    /**
    * Registers an instance of EquipCntl class, used to 
    * communicate with tester dependent class.
    *
    * @param    pEquipCntl pointer to EquipCntl object.
    */
    void regEquipCntl(EquipCntl* pEquipCntl)
    {
        assert(pEquipCntl != NULL);
        m_pEquipCntl = pEquipCntl;
    }

    /**
    * Sets the GemProcessState and GemPreviousProcessState variables
    * according to current process state of equipment and signals
    * GemProcessStateChange collection event to the host. 
    * This function should be called each time, when the process
    * state of equipment is changed.
    * 
    * @param    CurrentState the current process state of equipment.
    *
    * @param    PreviousState the previous process state of equipment.
    *
    * @throws   CGEMErr exception.
    */
    void setProcessState(SECS_U1 CurrentState, 
        SECS_U1 PreviousState) throw (CGEMErr);

    /**
    * Sets the GemPPChangeName, GemPPChangeStatus variables according
    * to performed operation and signal GemPPChangeEvent event 
    * to the host.
    * 
    * @param    pszPPID pointer to zero terminated string, represents
    *           the "modified" PPID
    *
    * @param    ppOper code of performed operation
    *
    * @throws   CGEMErr exception.
    */
    void setPPOperationStatus(const char* pszPPID, 
        ePPOperation ppOper) throw (CGEMErr);

    /**
    * Sets the GemPPExec DV value. This function should be called each
    * time when the PPSelect is done.
    * 
    * @param    pszPPID pointer to zero terminated string represents
    *           the currently selected process program name
    *
    * @throws   CGEMErr exception.
    */
    void setPPExecVar(const char* pszPPID) throw (CGEMErr);

    /**
    * This function is a callback function called by EquipCntl
    * at the time when communications with host should be established as
    * a result of S1F13W - S1F14 transaction. 
    * 
    *
    * @return   0 if equipment allows to connect to the host, other
    *           value represents an error. By default, 0 is returned.
    */
    virtual SECS_B getCommAck();

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host requests equipment to go offline/host offline.
    * (S1F15W - S1F16 transaction initiated by host)
    *
    * @return   0 if equipment accepts the offline request, other
    *           value represents an error
    */
    virtual SECS_B getOfflineAck();

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host requests equipment to go online.
    * (S1F17W - S1F18 transaction initiated by host)
    *
    * @return   0 - if equipment accepts the go online request, 
    *           1 - if equipment is in offline/equipment offline state
    *               and can not go online
    *           2 - if equipment is in online/remote or online/local
    *               state and can not go online
    */
    virtual SECS_B getOnlineAck();
    
    /**
    * This function is a callback function called by EquipCntl
    * at the time when host sets a value of some equipment constant. 
    * Note, that this function will be called only for variables
    * which are defined in equipment configuration XML file with
    * EquipNotify flag set to "yes".
    *
    * @param    uiID equipment constant variable ID.
    *
    * @param    diValue value of equipment constant variable 
    *           set by host.
    *
    * @return   0 - accepted
    *           1 - denied, at least one constant does not exist
    *           2 - denied, busy
    *           3 - denied, at least one constant out of range
    *           4-63 - reserved, other equipment specific error
    *
    * @comment  In some cases equipment can forbid to change
    *           the equipment constant value if this change can interfere
    *           with the current processing state, so in these cases
    *           the 2 code should be returned. It is not necessary to
    *           update the variable value, since it will be performed
    *           by EquipCntl itself.
    */
    virtual SECS_B getEAC(VID uiID, CDataItem& diValue);

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host sets the time value on the equipment
    * (S2F31W-S2F32 transaction initiated by host)
    * or equipment itself request the host for the time
    * (S2F17W-S2F18 transaction, initiated by equipment).
    *
    * The current date/time value is not stored directly
    * in the GEM variables database, but is "materialized"
    * each time when its value is requested. This 
    * allows to not have a timer associated with this variable.
    *
    * At the time when host sets the date/time value at equipment
    * two private EC values are updated:
    *
    * HostTimeWhenHostSetTime - which represents the date time value
    * send by host and the LocalTimeWhenHostSetTime - which represents 
    * the local date/time at the moment, when the host sends the 
    * date/time.
    *
    * GemDateTime value is "materialized" as 
    * hostTimeWhenHostSetTime + (CurrentTime - localTimeWhenHostSetTime).
    *
    * Note: this function should update HostTimeWhenHostSetTime and 
    *       LocalTimeWhenHostSetTime variables if it is implemented 
    *       different way in the derived class, 
    *       otherwise date/time "materialization" will not 
    *       work correctly.            
    *
    * @param    pszDateTime zero terminated string, represents
    *           the date/time value sent by host. There are two
    *           possible formats:
    *           12-byte format: YYMMDDHHmmSS
    *           16-byte format: YYYYMMDDHHmmSScc
    *           where YY -year, MM - month, DD - day,
    *                 HH - hour, mm - minutes, SS - seconds
    *                 cc - centiseconds.
    *           The current format is send through the second
    *           parameter
    *
    * @param    nFormat 0 if 12-byte format is used to represent
    *           the date time and 1 if 16-byte format is used.
    *
    * @return   0 - OK
    *           1 - Error, not done
    *           2-63 Reserved    
    */
    virtual SECS_B getTIAC(const char* pszDateTime, SECS_COUNT nFormat);

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host performs Process Program Load Inquire
    * (S7F1W-S7F2 transaction). The message may be used to initiate
    * the transfer of an unformatted process program (S7F3W-S7F4)
    *
    * @param    pszPPID pointer to zero terminated string represents
    *           the process program ID
    *
    * @param    uiLength length of process program
    *
    * @return   0 - OK
    *           1 - Already have
    *           2 - No space
    *           3 - Invalid PPID
    *           4 - Busy, try later
    *           5 - Will not accept
    *           >5 - Other error
    *           6-63 Reserved
    *
    * @comment  This function currently is implemented to return
    *           0 always(for PPIDs, which are less than 80 symbols), 
    *           however, if equipment has some limitations on
    *           PPID or Process Program length, another logic may be 
    *           implemented in derived classes. 
    *           Note, that it is not required that S7F1-S7F2 
    *           transaction is always performed before Process Program Send 
    *           (S7F3-S7F4 transaction).
    */
    virtual SECS_B getPPGNT(const char* pszPPID, SECS_U8 uiLength);

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host performs Process Program Load Inquire
    * (S7F1W-S7F2 transaction). The message may be used to initiate
    * the transfer of an unformatted process program (S7F3W-S7F4).
    *
    * @param    PPID pointer to zero terminated string represents
    *           the process program ID.
    *
    * @param    pBody pointer to buffer, represents the content
    *           of sent process program.
    *
    * @param    uiSize size/length of process program.
    *
    * @return   0 = Accepted
    *           1 = Permission not granted
    *           2 = Length error
    *           3 = Matrix overflow
    *           4 = PPID not found
    *           5 = Mode unsupported
    *           >5 = Other error
    *           6-63 Reserved
    *
    * @comment  This function currently validates a process program
    *           by calling validatePP function(which should be 
    *           implemented for each equipment separately, see below) 
    *           and if validation is passed, stores it in the
    *           m_pEquipCntl->getPPDir() directory as a file with 
    *           PPID name.
    */
    virtual SECS_B hostPPSend(const char* PPID, unsigned char* pBody, 
        uint32 uiSize);
    
    /**
    * This function maps the PPID to the real file name in 
    * equipment's file system.
    *
    * @param    PPID pointer to zero terminated string represents
    *           the process program ID.
    *
    * @param    sFileName string represents the real file name
    *           associated with PPID.
    *
    * @comment  Currently this function is implemented to return
    *           a string in the following format
    *           m_pEquipCntl->getPPDir()/PPID. 
    */
    virtual void mapPPtoFile(const char* PPID, std::string& sFileName);

    /**
    * This function validates the PP sent by host. This function should 
    * be implemented in the derived class according to equipment needs.
    *
    * @param    PPID pointer to zero terminated string represents
    *           the process program ID.
    *
    * @param    pBody pointer to buffer, represents the content
    *           of sent process program.
    *
    * @param    uiSize size/length of process program.
    *
    * @return   true if Process program is valid, false otherwise
    *
    * @comment  Currently this function is implemented to return
    *           true for any process program with the size > 0.
    *           It is necessary to implement this function
    *           in the derived class to validate process programs
    *           dependent on equipment type before they will be stored
    *           in the equipment Process Programs directory.
    */
    virtual bool validatePP(const char* PPID, unsigned char* pBody, 
        uint32 uiSize);

    /**
    * Gets the size of stored PP in the equipment Process Programs directory.
    *
    * @param    PPID pointer to zero terminated string represents
    *           the process program ID.
    *
    * @return   the size of PP or -1 if an error occured during getting the
    *           process program size.
    */
    virtual int getPPSize(const char* PPID);

    /**
    * Gets the content of stored PP in the equipment Process Programs directory.
    *
    * @param    PPID pointer to zero terminated string represents
    *           the process program ID.
    *
    * @param    pBody pointer to buffer, represents the content
    *           of process program.
    *
    * @param    uiSize size/length of process program.
    *
    * @return   true if data is read from the process program file correctly,
    *           false otherwise.
    */
    virtual bool getPPData(const char* PPID, unsigned char* pBody, 
        uint32 uiSize);

    /**
    * Writes the data to the PP stored in the equipment Process Programs directory.
    *
    * @param    PPID pointer to zero terminated string represents
    *           the process program ID.
    *
    * @param    pBody pointer to buffer, represents the content
    *           of process program.
    *
    * @param    uiSize size/length of process program.
    *
    * @return   true if data is read from the process program file correctly,
    *           false otherwise.
    *
    * @comment  this function calls the validatePP() function before
    *           writing the Process Program to the equipment Process Programs 
	*			directory, and if it is not valid, 
	*			signals the host GemBadPPDownload event.
    */
    virtual bool writePPData(const char* PPID, unsigned char* pBody, 
        uint32 uiSize);

    /**
    * Deletes the Process Program from the equipment's process 
    * program directory.
    *
    * @param    PPID pointer to zero terminated string represents
    *           the process program ID.
    *
    * @return   true if process program is deleted, false otherwise
    */
    virtual bool deletePP(const char* PPID);

    /**
    * Gets the list of currently available process programs on the equipment.
    * This function gets the list of all files stored in the 
    * process programs directory.
    *
    * @param    lstPP reference to the std::list, contains strings, each 
    *           represents the PPID 
    */
    virtual void getPPList(std::list<std::string>& lstPP);

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host sends a remote command via the
    * S2F41 SECS message.
    *
    * @param    diCommand reference to CDataItem object represents
    *           the remote command and its parameters.
    *           
    *           diCommand should contain the data in the following format:
    *
    *           <L[2]
    *               <SEMI_A 'RCMD'>  command name
    *               <L[n] number of parameters
    *                   <L[2]
    *                       <SEMI_A CPNAME1> parameter1 name
    *                       <10, 11, 20, 3(), 5() CPVAL1> parameter1 value
    *                       .
    *                       .
    *                   <L[2]
    *                       <SEMI_A CPNAMEn> parameterN name
    *                       <10, 11, 20, 3(), 5() CPVALn> parameterN value
    *                   >
    *               >
    *           >
    *
    * @param    diRespond reference to CDataItem object represents the error
    *           parameters if the return of this function is 
    *           3(see return section), otherwise diRespond value will be 
    *           ignored even if it is changed by this function. The format 
    *           for diRespond should be the following:
    *
    *           <L[n] number of error parameters
    *               <L[2]
    *                   <SEMI_A CPNAME1> parameter1 name
    *                   <CPACK1> parameter1 error code
    *                   .
    *                   .
    *               <L[2]
    *                   <SEMI_A CPNAMEn> parameterN name
    *                   <CPACKn> parameterN error code
    *               >
    *           >
    *
    *           The possible values for CPACK are:
    *
    *           1 - Parameter Name (CPNAME) does not exist
    *           2 - Illegal Value specified for CPVAL
    *           3 - Illegal Format specified for CPVAL
    *           >3 - Other equipment-specific error
    *           4-63 Reserved
    *
    *
    * @return   0 - Acknowledge, command has been performed
    *           1 - Command does not exist
    *           2 - Cannot perform now
    *           3 - At least one parameter is invalid
    *           4 - Acknowledge, command will be performed with 
    *               completion signaled later by an event
    *           5 - Rejected, Already in Desired Condition
    *           6 - No such object exists
    *           7-63 Reserved
    *
    * @comment  This function currently returns 1 - Command does not exist
    *           for any command, sent by host, so this function should 
    *           be implemented in derived class to process correctly
    *           remote commands sent by host.
    */
    virtual eHCACK hostRemoteCommand(CDataItem& diCommand, 
        CDataItem& diRespond);

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host sends a terminal message via the S10F3
    * SECS message.
    *
    * @param    TID the id of terminal, which should receive the message
    *
    * @param    pszText pointer to zero terminated string represents the 
    *           terminal message
    *
    * @return   0 - Accepted for display
    *           1 - Message will not be displayed
    *           2 - Terminal not available
    *           3-63 Reserved
    *
    * @comment  This function currently returns 0 always. It is necessary 
    *           to call this function in derived class to process 
    *           internal TerminalTextReceived flag correctly.
    */
    virtual SECS_B terminalDisplaySingle(SECS_B TID, const char* pszText);

    /**
    * This function is a callback function called by EquipCntl
    * at the time when host sends a terminal message via the S10F5
    * SECS message.
    *
    * @param    TID the id of terminal, which should receive the message
    *
    * @param    lstTextLines list of strings represents the lines
    *           of terminal text message
    *
    * @return   0 - Accepted for display
    *           1 - Message will not be displayed
    *           2 - Terminal not available
    *           3-63 Reserved
    *
    * @comment  This function currently returns 0 always. It is necessary 
    *           to call this function in derived class to process 
    *           internal TerminalTextReceived flag correctly.
    */
    virtual SECS_B terminalDisplayMulti(SECS_B TID, 
        std::list<std::string>& lstTextLines);

    /**
    * Send the GemS10Ack event to the host an resets internal 
    * TerminalTextReceived flag. Call this function to confirm
    * that the terminal text message sent by host  
    * is received by the equipment.
    */
    virtual void terminalTextRecognized();

    /**
    * Gets the status of terminal text receive operation.
    *
    * @return   true if a terminal message text is received by the equipment
    *           but not acknowledged by the equipment operator, in other cases
    *           the function returns false.
    */
    virtual bool isTerminalTextReceived();

    /**
    * Sets the status of terminal text receive operation.
    */
    virtual void terminalTextReceived();

    /**
    * This function is a callback function called by EquipCntl
    * when the Control State of equipment is changed.
    *
    * @param    PrevState previous control state of equipment.
    *
    * @param    CurState current(new) control state of equipment.
    *
    * @return   true if equipment accepts the change of control state,
    *           false otherwise.
    */
    virtual bool noteControlStateChange(eCGControlState PrevState, 
        eCGControlState CurState);

    /**
    * This function is a callback function called by EquipCntl
    * when the Link State of equipment is changed.
    *
    * @param    PrevState previous link state of equipment.
    *
    * @param    CurState current(new) link state of equipment.
    */
    virtual void noteLinkStateChange(eCGLinkState PrevState, 
        eCGLinkState CurState);

    /**
    * This function is a callback function called by EquipCntl
    * when the Spool State of equipment is changed.
    *
    * @param    PrevState previous spool state of equipment.
    *
    * @param    CurState current(new) spool state of equipment.
    */
    virtual void noteSpoolStateChange(eCGSpoolState PrevState, 
        eCGSpoolState CurState);

    /**
    * This function is a callback function called by EquipCntl
    * when the value of Equipment Constant variable is changed. This
    * variable should be defined in equipment configuration XML file with
    * EquipNotify flag set to "yes".
    *
    * @param    uiVarID ID of variable which value is changed
    */
    virtual void noteVarValueChange(VID uiVarID);

protected:

#ifdef WIN32
    void addFoundPPtoList(WIN32_FIND_DATA& FileData, 
        std::list<std::string>& lstPP);
#endif

    EquipCntl* m_pEquipCntl;
    bool m_bTerminalTextReceived;

};

#endif // #ifndef RC2Equip_h_included
