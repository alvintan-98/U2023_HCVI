#ifndef cgemStatesDef_h_included
#define cgemStatesDef_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemStatesDef.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           12/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    CGEM finite state models types, descriptions and codes.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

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
    cgLinkEnabledComm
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
    cgSpoolFull 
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
            return "state change is rejected";
        }
        else if (err == cgSE_EquipRefuse)
        {
            return "state change error, equipment refuses the change";
        }
        else if (err == cgSE_VarSetErr)
        {
            return "state change error, variable(s) set error";
        }
        else if (err == cgSE_VarGetErr)
        {
            return "state change error, variable(s) get error";
        }
        else if (err == cgSE_MsgSendErr)
        {
            return "state change error, SECS2 msg send error";
        }
        else if (err == cgSE_HostEvtSigErr)
        {
            return "state change error, host event signaling err";
        }
        else if (err == cgSE_SysError)
        {
            return "state change error, system error";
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
};

#endif //#ifndef cgemStatesDef_h_included

