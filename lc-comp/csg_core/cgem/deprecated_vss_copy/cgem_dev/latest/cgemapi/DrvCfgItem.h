#ifndef DrvCfgItem_h_included
#define DrvCfgItem_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       DrvCfgItem.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    GEM equipment configuration XML file  
//                  DEVICE section parser (HSMS driver configuration)
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <string>
#include "libxml/parser.h"

#include "CGEMErr.h"
#include "strMisc.h"
#include "TypeDef.h"

/**
* GEM equipment configuration XML file DEVICE section parser 
* (HSMS driver configuration)
*/
class DrvCfgItem  
{
public:

    /**
    * Constructor.
    *
    * @param    XMLNode reference of xmlNodePtr object represents current
    *           node in configuration file.
    *
    * @throws   CGEMErr exception.
    */
	DrvCfgItem(xmlNodePtr& XMLNode) throw (CGEMErr);
    
    /**
    * Destructor
    */
	virtual ~DrvCfgItem();

    /**
    * Gets ID of GEM equipment
    *
    * @return   id of GEM equipment
    */
    uint32 getId() const 
    {
        return m_uiId;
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
    * Gets HSMS driver's T7 timeout value
    *
    * @return   HSMS driver's T7 timeout value
    */
    uint32 getT7Value() const 
    {
        return m_uiT7;
    }
   
    /**
    * Gets device dependent configuration file name
    *
    * @return   device dependent configuration file name
    */
    const char* getDeviceCfg() const 
    {
        return m_sDeviceCfg.c_str();
    }

    /**
    * Gets max number of messages in that can contain the spool file
    *
    * @return   max number of messages in that can contain the spool file
    */
    uint32 getMaxSpooledCount() const 
    {
        return m_uiMaxSpooledCount;
    }

private:

    bool validate();

    uint32 m_uiId;
	uint32 m_uiNetPort;
    uint32 m_uiBufSize;
    uint32 m_uiMaxSpooledCount;

	uint32 m_uiBufVectorSize;
    uint32 m_uiT3;
    uint32 m_uiT7;
    
    std::string m_sDeviceCfg;

};

#endif //#ifndef DrvCfgItem_h_included 
