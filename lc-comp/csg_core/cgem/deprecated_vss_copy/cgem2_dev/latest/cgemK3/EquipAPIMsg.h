#ifndef EquipAPIMsg_h_included
#define EquipAPIMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       EquipAPIMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Defines an interface for GEM standard defined
//                  messages processing.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipAPI.h"

namespace cgem
{

class EquipAPIMsg : public EquipAPI
{
public:
    EquipAPIMsg();
    virtual ~EquipAPIMsg(void);

protected:
    virtual eMsgErr onSECSMsgPrmRecv(const ASMsg& msgRecv, 
        ASMsg& msgSend) throw (SECSError::SECS_error, CGEMErr);

    virtual eMsgErr onSECSMsgSecRecv(const ASMsg& msgRecv)
        throw (SECSError::SECS_error, CGEMErr);

    virtual void afterSECSMsgPrmRecv(const ASMsg& msgRecv, 
        ASMsg& msgSend) throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F1 (const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F3 (const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F11(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F13(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F15(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F17(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F13(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F15(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F17(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F23(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F25(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F29(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F31(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F33(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F35(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F37(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F41(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F43(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F45(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F47(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS2F49(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS5F3(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);
    
    eMsgErr processS5F5(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);
 
    eMsgErr processS5F7(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS6F15(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);
 
    eMsgErr processS6F17(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS6F19(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS6F21(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS6F23(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS7F1(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS7F3(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS7F5(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS7F17(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS7F19(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS10F3(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS10F5(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS13F1(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS13F3(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS13F5(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS13F7(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS13F9(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS13F13(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS13F15(const ASMsg& msgRecv, ASMsg& msgSend)
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F2(const ASMsg& msgRecv) const
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS1F14(const ASMsg& msgRecv) const
        throw (SECSError::SECS_error, CGEMErr);

    eMsgErr processS6F12(const ASMsg& msgRecv) const
        throw (SECSError::SECS_error, CGEMErr);

protected:

    /**
    * This function is a callback function called 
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
    virtual SECS_B onTIAC(const char* pszDateTime, SECS_COUNT nFormat) = 0;

    /**
    * This function is a callback function called by EquipAPI
    * at the time when host performs Process Program Load Inquire
    * (S7F1W-S7F2 transaction). The message may be used to initiate
    * the transfer of an unformatted Process Program (S7F3W-S7F4)
    *
    * @param    pszPPID pointer to zero terminated string represents
    *           the Process Program ID
    *
    * @param    uiLength length of Process Program
    *
    * @return   0 - OK
    *           1 - Already have
    *           2 - No space
    *           3 - Invalid pszPPID
    *           4 - Busy, try later
    *           5 - Will not accept
    *           >5 - Other error
    *           6-63 Reserved
    */
    virtual SECS_B onPPGNT(const char* pszPPID, SECS_U8 uiLength) = 0;

    /**
    * This function is a callback function called by EquipAPI
    * at the time when host performs Process Program Send
    * (S7F3W-S7F4 transaction).
    *
    * @param    pszPPID pointer to zero terminated string represents
    *           the Process Program ID.
    *
    * @param    pBody pointer to buffer, represents the content
    *           of sent Process Program.
    *
    * @param    uiSize size/length of Process Program.
    *
    * @return   0 = Accepted
    *           1 = Permission not granted
    *           2 = Length error
    *           3 = Matrix overflow
    *           4 = pszPPID not found
    *           5 = Mode unsupported
    *           >5 = Other error
    *           6-63 Reserved
    */
    virtual SECS_B onHostPPSend(const char* pszPPID, unsigned char* pBody, 
        unsigned int uiSize) = 0;

    /**
    * Gets the size of stored PP in the equipment Process 
    * Programs directory.
    *
    * @param    pszPPID pointer to zero terminated string represents
    *           the Process Program ID.
    *
    * @return   the size of PP or -1 if an error occurred during getting the
    *           Process Program size.
    */
    virtual long getPPSize(const char* pszPPID) = 0;

    /**
    * Gets the content of stored PP in the equipment Process 
    * Programs directory.
    *
    * @param    pszPPID pointer to zero terminated string represents
    *           the Process Program ID.
    *
    * @param    pBody pointer to buffer, represents the content
    *           of Process Program.
    *
    * @param    uiSize size/length of Process Program.
    *
    * @return   true if data is read from the Process Program file correctly,
    *           false otherwise.
    */
    virtual bool getPPData(const char* pszPPID, unsigned char* pBody, 
        unsigned int uiSize) = 0;

    /**
    * Writes the data to the PP stored in the equipment 
    * Process Programs directory.
    *
    * @param    pszPPID pointer to zero terminated string represents
    *           the Process Program ID.
    *
    * @param    pBody pointer to buffer, represents the content
    *           of Process Program.
    *
    * @param    uiSize size/length of Process Program.
    *
    * @return   true if data is read from the Process Program file correctly,
    *           false otherwise.
    */
    virtual bool writePPData(const char* pszPPID, unsigned char* pBody, 
        unsigned int uiSize) = 0;

    /**
    * Gets the list of currently available Process Programs on the equipment.
    *
    * @param    lstPP reference to the std::list, contains strings, each 
    *           represents the pszPPID 
    */
    virtual void getPPList(std::list<std::string>& lstPP) = 0;

    /**
    * Deletes the Process Program from the equipment's process 
    * program directory.
    *
    * @param    pszPPID pointer to zero terminated string represents
    *           the Process Program ID.
    *
    * @return   true if Process Program is deleted, false otherwise
    */
    virtual bool deletePP(const char* pszPPID) = 0;

    /**
    * This function is a callback function called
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
    *           64-255 - User defined error
    */
    virtual eMsgErr onHostRemoteCommand(const CDataItem& diCommand, 
        CDataItem& diRespond, eHCACK& HCACK) = 0;

    /**
    * This function is a callback function called
    * at the time when host sends an enhanced remote command via the
    * S2F49 SECS message.
    *
    * @param    diCommand reference to CDataItem object represents
    *           the remote command and its parameters.
    *           
    *           diCommand should contain the data in the following format:
    *
    *           <L[4]
    *               <DATAID>
    *               <OBJSPEC>
    *               <RCMD>
    *               <L[m] # of parameter groups
    *                   <L[2]
    *                       <CPNAME1> command parameter 1 name
    *                       <CEPVAL1> command-enhanced parameter 1 value
    *                   >
    *                   <L[2]
    *                       <CPNAME2> command parameter 2 name
    *                       <CEPVAL2> command-enhanced parameter 2 value
    *                   >
    *                   .
    *                   .
    *                   <L[2]
    *                       <CPNAMEm> command parameter m name
    *                       <CEPVALm> command enhanced parameter m value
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
    *                   <CPNAME1> parameter1 name
    *                   <CEPACK1> parameter1 error code
    *                   .
    *                   .
    *               <L[2]
    *                   <CPNAMEn> parameterN name
    *                   <CEPACKn> parameterN error code
    *               >
    *           >
    *
    *           The possible values for CPACK are:
    *
    *           1 - Parameter Name (CPNAME) does not exist
    *           2 - Illegal Value specified for CEPVAL
    *           3 - Illegal Format specified for CEPVAL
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
    *           64-255 - User defined error
    */
    virtual eMsgErr onHostRemoteCommandEnh(const CDataItem& diCommand, 
        CDataItem& diRespond, eHCACK& HCACK) = 0;

    /**
    * This function is a callback function called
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
    */
    virtual SECS_B onTermDispSingle(SECS_B TID, 
        const char* pszText) = 0;

    /**
    * This function is a callback function called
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
    */
    virtual SECS_B onTermDispMulti(SECS_B TID, 
        std::list<std::string>& lstTextLines) = 0;

    virtual void onDSReset() = 0;

    virtual SECS_B onDSSend(const char* pszDSName) throw (CGEMErr) = 0;

    virtual SECS_B onDSOpen(SECS_U4 uiHandle, const char* pszDSName,
        SECS_U4 uiCkPnt) throw (CGEMErr) = 0;

    virtual SECS_B onDSRead(SECS_U4 uiHandle, SECS_U4 uiReadLn,
        SECS_U4& uiCkPnt, SECS_B* pBuf, SECS_U4& uiBufLen) throw (CGEMErr) = 0;

    virtual SECS_B onDSClose(SECS_U4 uiHandle) throw (CGEMErr) = 0;

    virtual SECS_U1 onTableDataSend(TblSendData& tdSend, 
        std::list<TblErr>& lstErr) throw (CGEMErr); 

    virtual SECS_U1 onTableDataRequest(TblReqData& tdReq,
        TblSendData& tdSend, std::list<TblErr>& lstErr) throw (CGEMErr); 

    void readDATAID(const CDataItem& di) const 
        throw (SECSError::SECS_error);

    void readSTR(const CDataItem& di, 
        std::string& sStr) const throw (SECSError::SECS_error);

    void composeRCWrongParam(const std::string& sCPNAME,
        SECS_B CPACK, CDataItem& diWrongParam);

    void composeRCWrongParams(const CDataItem& diCommand, 
        CDataItem& diRespond, SECS_COUNT nParamsCount);

    void fillRCWrongParamsList(const std::list<CDataItem>& lstWrongParams,
        CDataItem& diRespond);

    void addToRCWrongParamsList(const std::string& sCPNAME, SECS_B CPACK, 
        std::list<CDataItem>& lstWrongParams);

    void processCP(const CDataItem& diCommand, 
        std::string& sRCMD) throw (SECSError::SECS_error);

private:

    SECS_B checkECVar(const CDataItem& diRecvVal, VID nVID) 
        throw (SECSError::SECS_error, CGEMErr);

    void ComposeS2F45Error(CDataItem& diError, SECS_U4 uiVID, 
        SECS_B VLAACK, SECS_B LVACK, SECS_B LIMITID = 0, 
        SECS_B LIMITACK = 0);

    void composeS5F6(const std::list<VID>& lstALID, 
        ASMsg& msgSend) throw(CGEMErr);
};

};//namespace cgem

#endif // #ifndef EquipAPIMsg_h_included
