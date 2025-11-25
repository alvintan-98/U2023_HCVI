#ifndef SpoolSM_h_included
#define SpoolSM_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       SpoolSM.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           14/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Spool finite state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           14/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"
#include "cgemStatesDef.h"
#include "GemUtil.h"
#include "secsapi.h"
#include "ASMsg.h"
#include "Threads.h"

#include "FileQueue.h"

#define SPOOLNVM_FILE "zspool.nvm"

#define MAX_STREAMS_COUNT 128
#define MAX_FUNCTIONS_COUNT 256
#define MAX_UINT_PER_STREAM 8

enum eCGSpoolErr
{
    cgSP_OK,
    cgSP_NOT_ALLOWED_STREAM,
    cgSP_UNKNOWN_STREAM,
    cgSP_UNKNOWN_FUNC,
    cgSP_SECONDARY_FUNC
};

/**
* Implements GEM Spool finite state model.
*
* <p>The current Spool state is available through GemSpoolState SV. 
*
* <p>The current state of Spool Load state model is available through
* GemSpoolLoadSubstate SV.</p>
*
* <p>The current state of Spool Unload state model is available through
* GemSpoolUnloadSubstate SV.</p>
* 
* <p>GemSpoolStartTime SV contains the date and time when spooling was 
* most recently activated in YYYYMMDDhhmmsscc 16 byte format.</p>
*
* <p>GemSpoolFullTime SV contains the date and time when spooling was 
* most recently became full in YYYYMMDDhhmmsscc 16 byte format.</p>
*
* <p>GemSpoolCountActual SV contains a count of the number of messages 
* currently existing in the spool file.</p>
*
* <p>GemSpoolCountTotal SV contains a count of the number of messages which
* have been directed to the spooling file since spooling was activated.</p>
*
* <p>GemOverwriteSpool EC specifies the action to perform when the Spool file
* becomes full. (true - overwrite older message, false - discard newer 
* messages).</p>
*
* <p>GemMaxSpoolTransmit EC specifies the maximum number of messages that will
* be sent in response to S6F23 from host(0 - all, other - num of msg).</p>
*
* <p>GemConfigSpool EC allows to disable and enable the spooling 
* (0-disable, 1 enable).</p>
*/
class SpoolSM : public GemUtil 
{
public:
    
    /**
    * Constructor.
    */
	SpoolSM();
    
    /**
    * Destructor.
    */
	virtual ~SpoolSM();
   
    /**
    * Initializes the SpoolSM. This includes reading of previous
    * spool state, saved in spool file.
    *
    * @return   eCGStateErr error code, see eCGStateErr for details.  
    */
    eCGStateErr init();

    
    void terminate();

    /**
    * Gets the spool configuration (GemConfigSpool EC value).
    *
    * @return   spool enable/disable configuration
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolConfig getSpoolConfig() const throw (CGEMErr);

    /**
    * Sets the spool configuration (GemConfigSpool EC value).
    *
    * @param    SpoolConf spool enable/disable configuration
    *
    * @throw    CGEMErr exception.
    */
    void setSpoolConfig(eCGSpoolConfig SpoolConf) throw (CGEMErr);
 
    /**
    * Gets the max number of messages transfered to host
    * in reply to S6F23 from host(GemMaxSpoolTransmit EC value).
    *
    * @return   max number of messages transfered to host
    * in reply to S6F23 from host(GemMaxSpoolTransmit EC value).
    *
    * @throw    CGEMErr exception.
    */
    SECS_U4 getMaxSpoolTransmit() const throw (CGEMErr);

    /**
    * Sets the max number of messages transfered to host
    * in reply to S6F23 from host(GemMaxSpoolTransmit EC value).
    *
    * @param    uiMaxSpoolTransmit SECS_U4 value.
    *
    * @throw    CGEMErr exception.
    */
    void setMaxSpoolTransmit(SECS_U4 uiMaxSpoolTransmit) throw (CGEMErr);

    /**
    * Gets the spool overwrite status (GemOverwriteSpool EC value).
    *
    * @return   true if overwrite older messages activated, false if
    *           discard newer activated.
    *
    * @throw    CGEMErr exception.
    */
    bool getOverwriteSpool() const throw (CGEMErr);

    /**
    * Sets the spool overwrite status (GemOverwriteSpool EC value)
    *
    * @param    bOverwriteSpool true if overwrite older messages 
    *           should be activated, false if discard newer should be activated
    *
    * @throw    CGEMErr exception.
    */
    void setOverwriteSpool(SECS_BOOL bOverwriteSpool) throw (CGEMErr);

    /**
    * Gets the spool last activation date & time (GemSpoolStartTime SV value).
    *
    * @param    sSpoolStartTime date & time of last spool activation
    *           in <i>YYYYMMDDhhmmsscc</i> format. If spool has never been
    *           activated - an empty string is returned.
    *
    * @throw    CGEMErr exception.
    */
    void getSpoolStartTime(std::string& sSpoolStartTime) const throw (CGEMErr);

    /**
    * Gets the last spooling became full date & time 
    * (GemSpoolFullTime SV value)
    *
    * @param    sSpoolFullTime date & time of last spooling became
    *           full in <i>YYYYMMDDhhmmsscc</i> format. If spool has never
    *           became full - an empty string is returned.
    *
    * @throw    CGEMErr exception.
    */
    void getSpoolFullTime(std::string& sSpoolFullTime) const throw(CGEMErr);

    /**
    * Gets the current number of messages in the spool file
    * (GemSpoolCountActual SV value).
    *
    * @return   current number of messages in the spool file
    *
    * @throw    CGEMErr exception.
    */
    SECS_U4 getSpoolCountActual() const throw(CGEMErr);

    /**
    * Gets the total number of messages in the spool file since activation
    * (GemSpoolCountTotal SV value).
    *
    * @return   total number of messages in the spool file since activation.
    *
    * @throw    CGEMErr exception.
    */
    SECS_U4 getSpoolCountTotal() const throw(CGEMErr);

    /**
    * Gets the current spool state (GemSpoolState SV value).
    *
    * @return   eCGSpoolState current spool state.
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolState getSpoolState() const throw(CGEMErr);

    /**
    * Sets the current spool state (GemSpoolState SV value).
    *
    * @param    eCGSpoolState current spool state.
    *
    * @throw    CGEMErr exception.
    */
    void setSpoolState(eCGSpoolState state) throw(CGEMErr);

    /**
    * Gets the current state of Spool Load state model (GemSpoolLoadSubstate SV).
    *
    * @return   eCGSpoolState state of Spool Load state model.
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolState SpoolSM::getSpoolLoadSubstate() const throw (CGEMErr);

    /**
    * Sets the current state of Spool Load state model (GemSpoolLoadSubstate SV).
    *
    * @param    eCGSpoolState state of Spool Load state model.
    *
    * @throw    CGEMErr exception.
    */
    void SpoolSM::setSpoolLoadSubstate(eCGSpoolState state) throw (CGEMErr);

    /**
    * Gets the current state of Spool Unload state model (GemSpoolUnloadSubstate SV).
    *
    * @return   eCGSpoolState state of Spool Unload state model.
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolState SpoolSM::getSpoolUnloadSubstate() const throw (CGEMErr);

    /**
    * Sets the current state of Spool Unload state model (GemSpoolUnloadSubstate SV).
    *
    * @param    eCGSpoolState state of Spool Unload state model.
    *
    * @throw    CGEMErr exception.
    */
    void SpoolSM::setSpoolUnloadSubstate(eCGSpoolState state) throw (CGEMErr);

    eCGSpoolErr setSpoolFor(unsigned char S, unsigned char F, bool bOn) throw (CGEMErr);
    eCGSpoolErr setSpoolForStream(unsigned char S, bool bOn) throw (CGEMErr);
    void setSpoolForAll(bool bOn) throw (CGEMErr);

    eCGSpoolErr getSpoolFor(unsigned char S, unsigned char F, bool& bOn);


    eCGStateErr activate() throw (CGEMErr);
    eCGStateErr deactivate(bool bPurge) throw (CGEMErr);

    void spoolSECSMsg(const ASMsg& msg) throw (CGEMErr);

    
    
private:

    struct SpoolConf
    {
        eCGSpoolState lastSpoolState;
        //eCGSpoolState lastSpoolUnloadSubstate;
        //eCGSpoolState lastSpoolLoadSubstate;

        char szSpoolStartTime[17];
        char szSpoolFullTime[17];

        uint32 uiSpoolCounActual;
        uint32 uiSpoolCounTotal;
        
        uint32 arrSpoolSF[MAX_STREAMS_COUNT * MAX_UINT_PER_STREAM];
    };

    eCGSpoolErr checkSF(unsigned char S, unsigned char F);
    eCGSpoolErr checkS(unsigned char S);

    void updateSpoolStatesData() throw (CGEMErr);

    static int processTransmit(void* pvParam, Event* pEvent = NULL);

    bool canSwitchTo(eCGSpoolState SpoolState);
    eCGStateErr switchTo(eCGSpoolState SpoolState);
    
    eCGSpoolState m_CurSpoolState;
    eCGSpoolState m_PrevSpoolState;

    Mutex m_mutQue;
    FileQueue m_fqueSpool;
    SpoolConf m_Conf;

    Thread* m_thTransmitThread;

    Mutex m_mutSwitch;
  

    bool m_bExit;
    
};


#endif // #ifndef SpoolSM_h_included
