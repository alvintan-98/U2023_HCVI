#ifndef SMSpool_h_included
#define SMSpool_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       SMSpool.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM Spool finite state model.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemapi2.h"

namespace cgem
{

class EquipAPI;
class FileQueue;

#define MAX_STREAMS_COUNT   128
#define MAX_FUNCTIONS_COUNT 256
#define MAX_UINT_PER_STREAM 8

enum CGEMAPI2_API eCGSpoolErr
{
    cgSP_OK,
    cgSP_NOT_ALLOWED_STREAM,
    cgSP_UNKNOWN_STREAM,
    cgSP_UNKNOWN_FUNC,
    cgSP_SECONDARY_FUNC
};

class CGEMAPI2_API SMSpool
{
public:

    SMSpool(EquipAPI* pDrv);
    virtual ~SMSpool(void);

    /**
    * Gets the spool configuration (GemConfigSpool EC value).
    *
    * @return   spool enable/disable configuration
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolConfig getSpoolConfig() const;

    /**
    * Sets the spool configuration (GemConfigSpool EC value).
    *
    * @param    SpoolConf spool enable/disable configuration
    *
    * @throw    CGEMErr exception.
    */
    void setSpoolConfig(eCGSpoolConfig SpoolConf);

    /**
    * Gets the max number of messages transfered to host
    * in reply to S6F23 from host(GemMaxSpoolTransmit EC value).
    *
    * @return   max number of messages transfered to host
    * in reply to S6F23 from host(GemMaxSpoolTransmit EC value).
    *
    * @throw    CGEMErr exception.
    */
    SECS_U4 getMaxSpoolTransmit() const;

    /**
    * Sets the max number of messages transfered to host
    * in reply to S6F23 from host(GemMaxSpoolTransmit EC value).
    *
    * @param    uiMaxSpoolTransmit SECS_U4 value.
    *
    * @throw    CGEMErr exception.
    */
    void setMaxSpoolTransmit(SECS_U4 uiMaxSpoolTransmit);

    /**
    * Gets the spool overwrite status 
    * (GemOverwriteSpool EC value).
    *
    * @return   true if overwrite older messages activated, false if
    *           discard newer activated.
    *
    * @throw    CGEMErr exception.
    */
    bool getOverwriteSpool() const;

    /**
    * Sets the spool overwrite status 
    * (GemOverwriteSpool EC value)
    *
    * @param    bOverwriteSpool true if overwrite older messages 
    *           should be activated, false if discard newer should 
    *           be activated
    *
    * @throw    CGEMErr exception.
    */
    void setOverwriteSpool(SECS_BOOL bOverwriteSpool);

    /**
    * Gets the spool last activation date & time 
    * (GemSpoolStartTime SV value).
    *
    * @param    sSpoolStartTime date & time of last spool activation
    *           in <i>YYYYMMDDhhmmsscc</i> format. If spool has never been
    *           activated - an empty string is returned.
    *
    * @throw    CGEMErr exception.
    */
    void getSpoolStartTime(std::string& sSpoolStartTime) const;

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
    void getSpoolFullTime(std::string& sSpoolFullTime) const;

    /**
    * Gets the current number of messages in the spool file
    * (GemSpoolCountActual SV value).
    *
    * @return   current number of messages in the spool file
    *
    * @throw    CGEMErr exception.
    */
    SECS_U4 getSpoolCountActual() const;

    /**
    * Gets the total number of messages in the spool file since activation
    * (GemSpoolCountTotal SV value).
    *
    * @return   total number of messages in the spool file since 
    *           activation.
    *
    * @throw    CGEMErr exception.
    */
    SECS_U4 getSpoolCountTotal() const;

    /**
    * Gets the current spool state (GemSpoolState SV value).
    *
    * @return   eCGSpoolState current spool state.
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolState getSpoolState();

    /**
    * Sets the current spool state (GemSpoolState SV value).
    *
    * @param    eCGSpoolState current spool state.
    *
    * @throw    CGEMErr exception.
    */
    void setSpoolState(eCGSpoolState state);

    /**
    * Gets the current state of Spool Load state model 
    * (GemSpoolLoadSubstate SV).
    *
    * @return   eCGSpoolState state of Spool Load state model.
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolState getSpoolLoadSubstate() const;

    /**
    * Sets the current state of Spool Load state model 
    * (GemSpoolLoadSubstate SV).
    *
    * @param    eCGSpoolState state of Spool Load state model.
    *
    * @throw    CGEMErr exception.
    */
    void setSpoolLoadSubstate(eCGSpoolState state);

    /**
    * Gets the current state of Spool Unload state model 
    * (GemSpoolUnloadSubstate SV).
    *
    * @return   eCGSpoolState state of Spool Unload state model.
    *
    * @throw    CGEMErr exception.
    */
    eCGSpoolState getSpoolUnloadSubstate() const;

    /**
    * Sets the current state of Spool Unload state model 
    * (GemSpoolUnloadSubstate SV).
    *
    * @param    eCGSpoolState state of Spool Unload state model.
    *
    * @throw    CGEMErr exception.
    */
    void setSpoolUnloadSubstate(eCGSpoolState state);

    eCGSpoolErr setSpoolFor(unsigned char S, 
        unsigned char F, bool bOn);
    
    eCGSpoolErr getSpoolFor(unsigned char S, 
        unsigned char F, bool& bOn);

    eCGSpoolErr setSpoolForStream(unsigned char S, 
        bool bOn);

    void setSpoolForAll(bool bOn);

    eCGStateErr activate();
    eCGStateErr deactivate(bool bPurge);

    void spoolSECSMsg(const ASMsg& msg);

protected:

    void init();

    //#pragma pack(push, 1)
    struct SpoolConf
    {
        eCGSpoolState lastSpoolState;
        char szSpoolStartTime[MAX_TIMESTAMP_STR + 1];
        char szSpoolFullTime[MAX_TIMESTAMP_STR + 1];
        unsigned int ulSpoolCounActual;
        unsigned int ulSpoolCounTotal;
        unsigned int arrSpoolSF[MAX_STREAMS_COUNT * MAX_UINT_PER_STREAM];
    };
    //#pragma pack(pop, 1)

    eCGSpoolErr checkSF(unsigned char S, unsigned char F);
    eCGSpoolErr checkS(unsigned char S);

    void storeSpoolStatesData();
    void updateSpoolStatesData(SpoolConf& spoolConf);

    bool canSwitchTo(eCGSpoolState SpoolState);
    eCGStateErr switchTo(eCGSpoolState SpoolState);
    
    static void* processTransmit(void* pvParam);
    void transmitSpoolContent();
    void deactivateSpoolAndUpdate();

    EquipAPI*           m_pDrv;

    eCGSpoolState       m_CurSpoolState;
    eCGSpoolState       m_PrevSpoolState;

    amcl::mt::Mutex         m_mutSpooplState;
    amcl::mt::Mutex         m_mutQue;
    amcl::mt::Thread*       m_thTransmit;
    
    FileQueue*          m_pFQueSpool;
    SpoolConf           m_Conf;

    bool                m_bExit;
};

}; // namespace cgem

#endif // #ifndef SMSpool_h_included
