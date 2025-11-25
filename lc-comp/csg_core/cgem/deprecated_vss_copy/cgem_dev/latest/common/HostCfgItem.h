#ifndef HostCfgItem_h_included
#define HostCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       HostCfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    HostCfgItem class represents host application configuration
//					data
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "TypeDef.h"
#include <string>
#include <vector>
#include "libxml/parser.h"

#include <string>
typedef std::vector<std::string> VectorString;

#define MAX_PROCESS_STATE_STR 256

class CfgItemError{};

/**
* Reads and keeps information about configuration item
*/
class HostCfgItem  
{
public:

    /**
    * Constructor
    *
    * @param    XMLNode reference of xmlNodePtr object represents current
    *           node in configuration file
    */
	HostCfgItem(xmlNodePtr& XMLNode) throw (CfgItemError);
    
    /**
    * Destructor
    */
	virtual ~HostCfgItem();
    
    /**
    * Gets id of HostCfgItem object
    *
    * @return   id of HostCfgItem object
    */
    uint32 getId() const 
    {
        return m_uiId;
    }

    /**
    * Gets network address of GEM equipment
    *
    * @return   zero terminated string represents equipment's TCP/IP address
    */
    const char* getNetAddress() const 
    {
        return m_sNetAddress.c_str();
    }

    /**
    * Gets network port number of GEM equipment
    *
    * @return   GEM equipment TCP/IP port number
    */
    uint32 getNetPort() const 
    {
        return m_uiNetPort;
    }

    /**
    * Gets network port number of GEM equipment
    *
    * @return   zero terminated string represents GEM equipment 
    *           TCP/IP port number
    */
    const char* getNetPortStr() const 
    {
        return m_sNetPort.c_str();
    }

    /**
    * Gets SECS2 message buffer size allocated by HSMS driver
    *
    * @return   SECS2 message buffer size allocated by HSMS driver
    */
    uint32 getSECSMsgBufferSize() const 
    {
        return m_uiBufSize;
    }

    /**
    * Gets SECS2 message buffers total count allocated by HSMS driver
    *
    * @return   SECS2 message buffers total count allocated by HSMS driver
    */
    uint32 getSECSMsgBufferCount() const 
    {
        return m_uiBufVectorSize;
    }

    /**
    * Gets HSMS driver's T3 timeout value
    *
    * @return   HSMS driver's T3 timeout value
    */
    uint32 getT3Value() const 
    {
        return m_uiT3;
    }

    /**
    * Gets HSMS driver's T5 timeout value
    *
    * @return   HSMS driver's T5 timeout value
    */
    uint32 getT5Value() const 
    {
        return m_uiT5;
    }

    /**
    * Gets HSMS driver's T6 timeout value
    *
    * @return   HSMS driver's T6 timeout value
    */
    uint32 getT6Value() const 
    {
        return m_uiT6;
    }

    /**
    * Gets HSMS driver's CA timeout value
    *
    * @return   HSMS driver's CA timeout value
    */
    uint32 getCAValue() const 
    {
        return m_uiCA;
    }

    /**
    * Gets GEM equipment's Process State variable ID
    *
    * @return   GEM equipment's Process State variable ID
    */
    VID getProcessState() const 
    {
        return m_uiProcessState;
    }

    /**
    * Gets GEM equipment's Process State Change collection event ID
    *
    * @return   GEM equipment's Process State Change collection event ID
    */
    CEID getProcessStateChange() const 
    {
        return m_uiProcessStateChange;
    }

    /**
    * Gets GEM equipment's Control State variable ID
    *
    * @return   GEM equipment's Control State variable ID
    */
    VID getControlState() const 
    {
        return m_uiControlState;
    }

    /**
    * Gets GEM equipment's Control State Local collection event ID
    *
    * @return   GEM equipment's Control State Local collection event ID
    */
    CEID getControlStateLocal() const 
    {
        return m_uiControlStateLocal;
    }

    /**
    * Gets GEM equipment's Control State Remote collection event ID
    *
    * @return   GEM equipment's Control State Remote collection event ID
    */
    CEID getControlStateRemote() const 
    {
        return m_uiControlStateRemote;
    }

    /**
    * Gets GEM equipment's EC change collection event ID
    *
    * @return   GEM equipment's EC change collection event ID
    */
    CEID getECChange() const 
    {
        return m_uiECChange;
    }
    
    /**
    * Gets GEM equipment's PP exec variable ID
    *
    * @return   GEM equipment's PP exec variable ID
    */
    VID getPPExec() const 
    {
        return m_uiPPExecName;
    }

    /**
    * Gets GEM equipment's PP change collection event ID
    *
    * @return   GEM equipment's PP change collection event ID
    */
    CEID getPPChange() const 
    {
        return m_uiPPChange;
    }

    /**
    * Gets host's Process Programs directory name
    *
    * @return   host's Process Programs directory name
    */
    const char* getUploadPPDir() const 
    {
        return m_sUploadPPDir.c_str();
    }

    void getProcessStateName(uint32 uiID, std::string& sName);

    bool getPurgeSpoolFlag() const
    {
        return m_bPurgeSpool;
    }

private:

    void fillProcessStatesMap(std::string& sProcessStates) throw (CfgItemError);

    uint32 m_uiId;
    std::string m_sNetAddress;
	uint32 m_uiNetPort;
    std::string m_sNetPort;
    uint32 m_uiBufSize;
	uint32 m_uiBufVectorSize;
    uint32 m_uiT3;
    uint32 m_uiT5;
    uint32 m_uiT6;
    uint32 m_uiCA;
    VID m_uiProcessState;
    CEID m_uiProcessStateChange;
    VID m_uiControlState;
    CEID m_uiControlStateLocal;
    CEID m_uiControlStateRemote;
    CEID m_uiECChange;
    VID m_uiPPExecName;
    CEID m_uiPPChange;
    std::string m_sUploadPPDir;
    std::map<int, std::string> m_mapProcessStates;
    
    bool m_bPurgeSpool;
};

#endif // #ifndef HostCfgItem_h_included
